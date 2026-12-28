// ad_lights.cpp -- the game code of QuakeC's ad/ad_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_lights.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int height = 536;
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_light_style_boundary = 10789;
constexpr int ad_light_style_setuparray = 10790;
constexpr int ad_play_light_sound = 10791;
constexpr int ad_setup_light_sound = 10792;
constexpr int ad_setup_light_static = 10793;
constexpr int ad_setup_vanilla_nostatic = 10794;
constexpr int ad_setup_quoth_nostatic = 10795;
constexpr int ad_setup_light_particle = 10796;
constexpr int ad_light_part_emitter_on = 10797;
constexpr int ad_light_on = 10798;
constexpr int ad_light_off = 10799;
constexpr int ad_light_customstyle_finish = 10800;
constexpr int ad_light_customstyle_start = 10801;
constexpr int ad_light = 10802;
constexpr int ad_light_fluoro = 10803;
constexpr int ad_light_fluorospark = 10804;
constexpr int ad_light_globe = 10805;
constexpr int ad_light_torch_on = 10806;
constexpr int ad_light_torch_off = 10807;
constexpr int ad_light_torch_small_walltorch = 10808;
constexpr int ad_light_flame_large_yellow = 10809;
constexpr int ad_light_flame_small_yellow = 10810;
constexpr int ad_light_flame_small_white = 10811;
constexpr int ad_light_postlight = 10812;
constexpr int ad_light_tubelight = 10813;
constexpr int ad_light_flame_pyre = 10814;
constexpr int ad_light_flame_brazier_short = 10815;
constexpr int ad_light_flame_brazier_tall = 10816;
constexpr int ad_light_torch_long_walltorch = 10817;
constexpr int ad_light_fixture1 = 10818;
constexpr int ad_light_candle_on = 10819;
constexpr int ad_light_candle_off = 10820;
constexpr int ad_light_candle_setup = 10821;
constexpr int ad_light_candle = 10822;
constexpr int ad_entity_state_use = 9790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm aaaaaaaazzzzzzzz {55430}; // "aaaaaaaazzzzzzzz"
constexpr game::StrImm abcdefghijklmnopqrrqponmlkjihgfedcba {55432}; // "abcdefghijklmnopqrrqponmlkjihgfedcba"
constexpr game::StrImm abcdefghijklmnopqrstuvwxyzyxwvutsrqponml {55423}; // "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
constexpr game::StrImm ambience_buzz1_wav {56717}; // "ambience/buzz1.wav"
constexpr game::StrImm ambience_fire1_wav {55271}; // "ambience/fire1.wav"
constexpr game::StrImm ambience_fl_hum1_wav {56716}; // "ambience/fl_hum1.wav"
constexpr game::StrImm cannot_be_used_error_nl {68248}; // ") cannot be used, error!\n"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {68250}; // "....... ("
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm jklmnopqrstuvwxyzyxwvutsrqponmlkj {55426}; // "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
constexpr game::StrImm light_style {68254}; // "....... light style ("
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm mamamamamama {61183}; // "mamamamamama"
constexpr game::StrImm mmamammmmammamamaaamammma {55431}; // "mmamammmmammamamaaamammma"
constexpr game::StrImm mmmaaaabcdefgmmmmaaaammmaamm {55428}; // "mmmaaaabcdefgmmmmaaaammmaamm"
constexpr game::StrImm mmmaaammmaaammmabcdefaaaammmmabcdefmmmaa {55429}; // "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
constexpr game::StrImm mmmmmaaaaammmmmaaaaaabcdefgabcdefg {55424}; // "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
constexpr game::StrImm mmnmmommommnonmmonqnmmo {55422}; // "mmnmmommommnonmmonqnmmo"
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nmonqnmomnmomomno {55427}; // "nmonqnmomnmomomno"
constexpr game::StrImm out_of_range_nl {68255}; // ") out of range!\n"
constexpr game::StrImm progs_flame2_mdl {55323}; // "progs/flame2.mdl"
constexpr game::StrImm progs_flame_mdl {56719}; // "progs/flame.mdl"
constexpr game::StrImm progs_misc_brazshrt_mdl {68261}; // "progs/misc_brazshrt.mdl"
constexpr game::StrImm progs_misc_braztall_mdl {68262}; // "progs/misc_braztall.mdl"
constexpr game::StrImm progs_misc_candle1_mdl {68265}; // "progs/misc_candle1.mdl"
constexpr game::StrImm progs_misc_candle2_mdl {68266}; // "progs/misc_candle2.mdl"
constexpr game::StrImm progs_misc_candle3_mdl {68267}; // "progs/misc_candle3.mdl"
constexpr game::StrImm progs_misc_fixture1_mdl {68264}; // "progs/misc_fixture1.mdl"
constexpr game::StrImm progs_misc_flame_big_mdl {68260}; // "progs/misc_flame_big.mdl"
constexpr game::StrImm progs_misc_lightpost_mdl {68258}; // "progs/misc_lightpost.mdl"
constexpr game::StrImm progs_misc_lighttube_mdl {68259}; // "progs/misc_lighttube.mdl"
constexpr game::StrImm progs_misc_longtrch_mdl {68263}; // "progs/misc_longtrch.mdl"
constexpr game::StrImm progs_s_light_spr {56718}; // "progs/s_light.spr"
constexpr game::StrImm remap {68252}; // ") remap ("
constexpr game::StrImm remap_and_style_are_the_same {68249}; // "....... remap and style are the same!\n"
constexpr game::StrImm remap_style {68256}; // "....... remap style ("
constexpr game::StrImm string {68253}; // ") string ("
constexpr game::StrImm style {68247}; // "....... style ("
constexpr game::StrImm style_2 {68251}; // ") style ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// ad/ad_lights.qc:45
void ad_light_style_boundary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_style_boundary);
	if (E (G->world)->ad_compilerstyle_start == 0.0f)
	{
		G->ad_mapstyle_start = qk::ad_LIGHT_COMPILERSTYLE;
	}
	else
	{
		G->ad_mapstyle_start = E (G->world)->ad_compilerstyle_start;
	}
	if (G->ad_mapstyle_start < qk::ad_LIGHT_IDSTYLE)
	{
		G->ad_mapstyle_start = qk::ad_LIGHT_IDSTYLE;
	}
}

// ad/ad_lights.qc:59
void ad_light_style_setuparray ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_style_setuparray);
	G->ad_light_style_str[0] = qstr::m.id ();
	G->ad_light_style_str[1] = qstr::mmnmmommommnonmmonqnmmo.id ();
	G->ad_light_style_str[2] = qstr::abcdefghijklmnopqrstuvwxyzyxwvutsrqponml.id ();
	G->ad_light_style_str[3] = qstr::mmmmmaaaaammmmmaaaaaabcdefgabcdefg.id ();
	G->ad_light_style_str[4] = qstr::mamamamamama.id ();
	G->ad_light_style_str[5] = qstr::jklmnopqrstuvwxyzyxwvutsrqponmlkj.id ();
	G->ad_light_style_str[6] = qstr::nmonqnmomnmomomno.id ();
	G->ad_light_style_str[7] = qstr::mmmaaaabcdefgmmmmaaaammmaamm.id ();
	G->ad_light_style_str[8] = qstr::mmmaaammmaaammmabcdefaaaammmmabcdefmmmaa.id ();
	G->ad_light_style_str[9] = qstr::aaaaaaaazzzzzzzz.id ();
	G->ad_light_style_str[10] = qstr::mmamammmmammamamaaamammma.id ();
	G->ad_light_style_str[11] = qstr::abcdefghijklmnopqrrqponmlkjihgfedcba.id ();
	float ad_loopint = qk::ad_LIGHT_IDSTYLE;
	while (frame.turn () && (ad_loopint < qk::ad_LIGHT_MAXLIGHTSTYLE))
	{
		game::ref (G->ad_light_style_str, ad_loopint) = qstr::m.id ();
		ad_loopint = ad_loopint + 1.0f;
	}
	ad_loopint = 0.0f;
	while (frame.turn () && (ad_loopint < G->ad_mapstyle_start))
	{
		int t90 = game::at (G->ad_light_style_str, ad_loopint);
		bi::lightstyle (ad_loopint, Str (t90));
		ad_loopint = ad_loopint + 1.0f;
	}
}

// ad/ad_lights.qc:111
void ad_play_light_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_play_light_sound);
	if (!self->owner)
	{
		return;
	}
	if ((float)((int)E (self->owner)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
	{
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::ad_play_light_sound));
	self.set (&qfields::nextthink, G->time + E (self->owner)->waitmin);
	qc::sound (self, qk::CHAN_VOICE, Str (QI (E (self->owner)->noise.bits ())), E (self->owner)->volume, qk::ATTN_STATIC);
}

// ad/ad_lights.qc:122
void ad_setup_light_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_light_sound);
	if (!QI (self->volume))
	{
		self.set (&qfields::volume, 0.5f);
	}
	// if (vr_spawn_live == 1 && self.noise == "") { self.noise = "ambience/fire1.wav"; precache_sound(self.noise); }
	// QVR: the toolgun's AD fires (braziers, pyre, long wall torch: no sound of their own unless a map gives one) crackle
	// as id's flames do (tgspawn)
	if (G->vr_spawn_live == 1.0f && QCPP_SEQ (self->noise, qstr::empty))
	{
		self.set (&qfields::noise, qstr::ambience_fire1_wav);
		bi::precache_sound (self->noise);
	}
	if (!(float)((int)self->spawnflags & (int)qk::ad_LIGHT_NOSOUND) && QCPP_SNE (self->noise, qstr::empty))
	{
		// QVR: made live (the toolgun): no ambient sound reaches the game
		if (self->targetname.bits () || G->vr_spawn_live)
		{
			self.set (&qfields::ad_attachment, bi::spawn ());
			self->ad_attachment.set (&qfields::owner, self);
			bi::setorigin (self->ad_attachment, self->origin);
			self->ad_attachment.set (&qfields::nextthink, G->time + 1.0f);
			self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_play_light_sound));
			return;
		}
		bi::ambientsound (self->origin, self->noise, self->volume, qk::ad_ATTN_QUIET);
	}
}

// ad/ad_lights.qc:140
void ad_setup_light_static (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_light_static);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	if ((float)((int)self->spawnflags & (int)qk::ad_LIGHT_NOSTATIC) != 0.0f)
	{
		return;
	}
	if (self->mdl.id ())
	{
		bi::setmodel (self, self->mdl);
	}
	if (G->vr_spawn_live != 0.0f)
	{
		return;
	}
	float t0 = self->ad_part_emitter.bits ();
	if (QI (t0))
	{
		t1 = self->ad_part_static == 0.0f;
	}
	if (t0 && t1)
	{
		return;
	}
	bi::makestatic (self);
}

// ad/ad_lights.qc:155
void ad_setup_vanilla_nostatic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_vanilla_nostatic);
	if ((float)((int)self->spawnflags & (int)qk::ad_LIGHT_NOSTATIC) != 0.0f)
	{
		self.set (&qfields::ad_part_static, 0.0f);
		return;
	}
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::ad_part_static, 0.0f);
		return;
	}
	self.set (&qfields::ad_part_static, 1.0f);
}

// ad/ad_lights.qc:164
void ad_setup_quoth_nostatic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_quoth_nostatic);
	if ((float)((int)self->spawnflags & (int)qk::ad_LIGHT_QUOTHNOSTAT) != 0.0f)
	{
		self.set (&qfields::spawnflags, self->spawnflags - (float)((int)self->spawnflags & (int)qk::ad_LIGHT_QUOTHNOSTAT));
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::ad_LIGHT_NOSTATIC));
	}
}

// ad/ad_lights.qc:174
void ad_setup_light_particle (Ent self, float ad_pe_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_light_particle);
	if ((float)((int)self->spawnflags & (int)qk::ad_LIGHT_NOEFFECTS) != 0.0f)
	{
		return;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_PARTICLES) == qk::ad_SVR_PARTICLES)
	{
		self.set (&qfields::ad_part_active, ad_pe_style);
		if ((float)((int)self->spawnflags & (int)qk::ad_LIGHT_STARTOFF) != 0.0f)
		{
			self.set (&qfields::lip, qk::ad_PARTICLE_START_OFF);
		}
		else
		{
			self.set (&qfields::lip, qk::ad_PARTICLE_START_ON);
		}
		self.set (&qfields::ad_part_emitter, qc::ad_spawn_pemitter (self, self, self->ad_part_active, self->lip));
	}
}

// ad/ad_lights.qc:187
void ad_light_part_emitter_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_part_emitter_on);
	if (self->ad_part_emitter)
	{
		if (G->ad_ext_dppart && (G->ad_ext_dppart != 0.0f) && (E (self->ad_part_emitter)->state == qk::ad_STATE_OFF))
		{
			bi::particleeffectnum (Str (G->ad_DPP_BURSTFLAME));
			bi::pointparticles (F (OFS_RETURN), self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		qc::ad_misc_particle_on (self->ad_part_emitter);
	}
	if (self->ad_attachment)
	{
		self->ad_attachment.set (&qfields::think, game::Fn (fnum::ad_play_light_sound));
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_lights.qc:201
void ad_light_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->mdl.id ())
	{
		bi::setmodel (self, self->mdl);
	}
	if (self->style > 0.0f)
	{
		int t90 = game::at (G->ad_light_style_str, self->style);
		bi::lightstyle (self->style, Str (t90));
	}
	qc::ad_light_part_emitter_on (self);
}

// ad/ad_lights.qc:217
void ad_light_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	if (self->mdl.id ())
	{
		self.set (&qfields::modelindex, 0.0f);
		self.set (&qfields::model, qstr::empty);
	}
	bi::lightstyle (self->style, qstr::a);
	if (self->ad_attachment)
	{
		qc::sound (self->ad_attachment, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_STATIC);
	}
}

// ad/ad_lights.qc:232
void ad_light_customstyle_finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_customstyle_finish);
	if ((E (G->self)->style >= G->ad_mapstyle_start) && QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		bi::dprint (qstr::style);
		bi::dprint (bi::ftos (E (G->self)->style));
		bi::dprint (qstr::cannot_be_used_error_nl);
		bi::remove (G->self);
		return;
	}
	if ((E (G->self)->ad_customstyle_remap > 0.0f) && (E (G->self)->ad_customstyle_remap == E (G->self)->style))
	{
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		bi::dprint (qstr::remap_and_style_are_the_same);
		bi::remove (G->self);
		return;
	}
	if ((E (G->self)->ad_customstyle_remap > 0.0f) && (E (G->self)->style > 0.0f))
	{
		int t90 = game::at (G->ad_light_style_str, E (G->self)->ad_customstyle_remap);
		game::self ().set (&qfields::ad_customstyle_string, game::Str (t90));
		bi::dprint (qstr::dot_dot_dot_dot_dot_dot);
		bi::dprint (E (G->self)->classname);
		bi::dprint (qstr::style_2);
		bi::dprint (bi::ftos (E (G->self)->style));
		bi::dprint (qstr::remap);
		bi::dprint (bi::ftos (E (G->self)->ad_customstyle_remap));
		bi::dprint (qstr::nl);
	}
	if (QI (QCPP_SNE (E (G->self)->ad_customstyle_string, qstr::empty)))
	{
		game::ref (G->ad_light_style_str, E (G->self)->style) = E (G->self)->ad_customstyle_string.id ();
		bi::lightstyle (E (G->self)->style, E (G->self)->ad_customstyle_string);
		if (E (G->self)->ad_customstyle_remap == 0.0f)
		{
			bi::dprint (qstr::dot_dot_dot_dot_dot_dot);
			bi::dprint (E (G->self)->classname);
			bi::dprint (qstr::style_2);
			bi::dprint (bi::ftos (E (G->self)->style));
			bi::dprint (qstr::string);
			bi::dprint (E (G->self)->ad_customstyle_string);
			bi::dprint (qstr::nl);
		}
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
		if (!E (G->self)->ad_estate_on)
		{
			game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_light_on));
		}
		if (!E (G->self)->ad_estate_off)
		{
			game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_light_off));
		}
		if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_LIGHT_STARTOFF) != 0.0f)
		{
			QCALLD (E (G->self)->ad_estate_off);
			return;
		}
		QCALLD (E (G->self)->ad_estate_on);
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_LIGHT)
	{
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_LIGHTSTATIC)
	{
		qc::ad_setup_light_static (game::self ());
	}
}

// ad/ad_lights.qc:302
void ad_light_customstyle_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_customstyle_start);
	if (E (G->self)->style < 0.0f || E (G->self)->style >= qk::ad_LIGHT_MAXLIGHTSTYLE)
	{
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		game::dprint (qstr::light_style, E (G->self)->style, qstr::out_of_range_nl);
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->ad_customstyle_remap < 0.0f || E (G->self)->ad_customstyle_remap >= qk::ad_LIGHT_MAXLIGHTSTYLE)
	{
		qc::ad_spawn_marker (E (G->self)->origin, qk::ad_SPNMARK_YELLOW);
		game::dprint (qstr::remap_style, E (G->self)->ad_customstyle_remap, qstr::out_of_range_nl);
		bi::remove (G->self);
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->ad_customstyle_string, qstr::empty)))
	{
		game::self ().set (&qfields::ad_customstyle_remap, 0.0f);
		game::self ().set (&qfields::think, game::Fn (fnum::ad_light_customstyle_finish));
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	if (E (G->self)->ad_customstyle_remap > 0.0f && E (G->self)->style > 0.0f)
	{
		game::self ().set (&qfields::ad_customstyle_string, qstr::empty);
		game::self ().set (&qfields::think, game::Fn (fnum::ad_light_customstyle_finish));
		game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		qc::ad_light_customstyle_finish ();
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_LIGHT)
	{
		bi::remove (G->self);
		return;
	}
	if (E (G->self)->ad_classtype == qk::ad_CT_LIGHTSTATIC)
	{
		qc::ad_setup_light_static (game::self ());
	}
}

// ad/ad_lights.qc:397
void ad_light ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light);
	if (QI (QCPP_SNE (E (G->self)->mdl, qstr::empty)))
	{
		bi::precache_model (E (G->self)->mdl);
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHT);
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:433
void ad_light_fluoro ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_fluoro);
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_fl_hum1_wav);
	}
	bi::precache_sound (E (G->self)->noise);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_light_customstyle_start ();
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_setup_light_sound (game::self ());
}

// ad/ad_lights.qc:474
void ad_light_fluorospark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_fluorospark);
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_buzz1_wav);
	}
	bi::precache_sound (E (G->self)->noise);
	if (!QI (E (G->self)->style))
	{
		game::self ().set (&qfields::style, 10.0f);
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_light_customstyle_start ();
	qc::ad_setup_light_sound (game::self ());
}

// ad/ad_lights.qc:520
void ad_light_globe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_globe);
	game::self ().set (&qfields::mdl, qstr::progs_s_light_spr);
	bi::precache_model (E (G->self)->mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:564
void ad_light_torch_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_torch_on);
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	if (self->style > 0.0f)
	{
		int t90 = game::at (G->ad_light_style_str, self->style);
		bi::lightstyle (self->style, Str (t90));
	}
	qc::ad_light_part_emitter_on (self);
}

// ad/ad_lights.qc:575
void ad_light_torch_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_torch_off);
	self.set (&qfields::frame, 1.0f);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	bi::lightstyle (self->style, qstr::a);
	if (self->ad_attachment)
	{
		qc::sound (self->ad_attachment, qk::CHAN_VOICE, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_STATIC);
	}
}

// ad/ad_lights.qc:585
void ad_light_torch_small_walltorch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_torch_small_walltorch);
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_flame_mdl);
	}
	bi::precache_model (E (G->self)->mdl);
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_fire1_wav);
	}
	bi::precache_sound (E (G->self)->noise);
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 2.16499996f);
	}
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (E (G->self)->angles.y < 0.0f)
	{
		QSETF (G->self, fld::angles_y, 509311, qbi::rint (qbi::random () * 359.0f));
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_setup_light_sound (game::self ());
	qc::ad_setup_light_particle (game::self (), qk::ad_PARTICLE_STYLE_FLAMET);
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_light_torch_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_light_torch_off));
	// QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 2.0f);
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:647
void ad_light_flame_large_yellow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_large_yellow);
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_flame2_mdl);
	}
	bi::precache_model (E (G->self)->mdl);
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_fire1_wav);
	}
	bi::precache_sound (E (G->self)->noise);
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 2.16499996f);
	}
	if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		game::self ().set (&qfields::effects, E (G->self)->effects + qk::ad_EF_NOSHADOW);
	}
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	// Switch to frame group 2 (larger flame)
	game::self ().set (&qfields::frame, 1.0f);
	if (!QI (E (G->self)->alpha))
	{
		game::self ().set (&qfields::alpha, 0.800000012f);
	}
	if (E (G->self)->angles.y <= 0.0f)
	{
		QSETF (G->self, fld::angles_y, 509370, qbi::rint (qbi::random () * 359.0f));
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_setup_light_sound (game::self ());
	qc::ad_setup_light_particle (game::self (), qk::ad_PARTICLE_STYLE_FLAMEL);
	// QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 1.0f);
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:710
void ad_light_flame_small_yellow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_small_yellow);
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_flame2_mdl);
	}
	bi::precache_model (E (G->self)->mdl);
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_fire1_wav);
	}
	bi::precache_sound (E (G->self)->noise);
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 2.16499996f);
	}
	if (G->ad_engine == qk::ad_ENG_DPEXT)
	{
		game::self ().set (&qfields::effects, E (G->self)->effects + qk::ad_EF_NOSHADOW);
	}
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (!QI (E (G->self)->alpha))
	{
		game::self ().set (&qfields::alpha, 0.800000012f);
	}
	if (E (G->self)->angles.y <= 0.0f)
	{
		QSETF (G->self, fld::angles_y, 509423, qbi::rint (qbi::random () * 359.0f));
	}
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_setup_light_sound (game::self ());
	game::self ().set (&qfields::ad_part_active, qk::ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle (game::self (), qk::ad_PARTICLE_STYLE_FLAMES);
	// QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 0.0f);
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:742
void ad_light_flame_small_white ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_small_white);
	qc::ad_light_flame_small_yellow ();
}

// ad/ad_lights.qc:773
void ad_light_postlight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_postlight);
	game::self ().set (&qfields::mdl, qstr::progs_misc_lightpost_mdl);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_quoth_nostatic (game::self ());
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:813
void ad_light_tubelight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_tubelight);
	game::self ().set (&qfields::mdl, qstr::progs_misc_lighttube_mdl);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_quoth_nostatic (game::self ());
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:855
void ad_light_flame_pyre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_pyre);
	game::self ().set (&qfields::mdl, qstr::progs_misc_flame_big_mdl);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_quoth_nostatic (game::self ());
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_setup_light_sound (game::self ());
	qc::ad_setup_light_particle (game::self (), qk::ad_PARTICLE_STYLE_FLAMEL);
	// QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 1.0f);
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:902
void ad_light_flame_brazier_short ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_brazier_short);
	game::self ().set (&qfields::mdl, qstr::progs_misc_brazshrt_mdl);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_quoth_nostatic (game::self ());
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_setup_light_sound (game::self ());
	qc::ad_setup_light_particle (game::self (), qk::ad_PARTICLE_STYLE_FLAMES);
	// QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 0.0f);
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:949
void ad_light_flame_brazier_tall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_brazier_tall);
	game::self ().set (&qfields::mdl, qstr::progs_misc_braztall_mdl);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_quoth_nostatic (game::self ());
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_setup_light_sound (game::self ());
	qc::ad_setup_light_particle (game::self (), qk::ad_PARTICLE_STYLE_FLAMES);
	// QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 0.0f);
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:996
void ad_light_torch_long_walltorch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_torch_long_walltorch);
	game::self ().set (&qfields::mdl, qstr::progs_misc_longtrch_mdl);
	bi::precache_model (E (G->self)->mdl);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_quoth_nostatic (game::self ());
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_setup_light_sound (game::self ());
	qc::ad_setup_light_particle (game::self (), qk::ad_PARTICLE_STYLE_FLAMES);
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:1041
void ad_light_fixture1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_fixture1);
	game::self ().set (&qfields::mdl, qstr::progs_misc_fixture1_mdl);
	bi::precache_model (E (G->self)->mdl);
	QSETF (G->self, fld::angles_y, 509522, E (G->self)->fixangle);
	game::self ().set (&qfields::ad_classtype, qk::ad_CT_LIGHTSTATIC);
	qc::ad_setup_quoth_nostatic (game::self ());
	qc::ad_setup_vanilla_nostatic (game::self ());
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:1089
void ad_light_candle_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_candle_on);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::frame, 1.0f + ((self->t_width + -1.0f) * 2.0f));
	if (self->style > 0.0f)
	{
		int t90 = game::at (G->ad_light_style_str, self->style);
		bi::lightstyle (self->style, Str (t90));
	}
}

// ad/ad_lights.qc:1098
void ad_light_candle_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_candle_off);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
	self.set (&qfields::frame, (self->t_width + -1.0f) * 2.0f);
	bi::lightstyle (self->style, qstr::a);
}

// ad/ad_lights.qc:1106
void ad_light_candle_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_candle_setup);
	bi::setmodel (G->self, E (G->self)->mdl);
	bi::setsize (G->self, qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	if (G->ad_engine == qk::ad_ENG_DPEXT && !(float)((int)E (G->self)->spawnflags & (int)qk::ad_LIGHT_CANDLESHADOW))
	{
		game::self ().set (&qfields::effects, E (G->self)->effects + qk::ad_EF_NOSHADOW);
	}
	if (E (G->self)->angles.y <= 0.0f)
	{
		QSETF (G->self, fld::angles_y, 509582, qbi::rint (qbi::random () * 359.0f));
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_LIGHT_FLAMEOFF) != 0.0f)
	{
		game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		game::self ().set (&qfields::frame, (E (G->self)->t_width + -1.0f) * 2.0f);
	}
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_SPNSTATIC) != 0.0f)
	{
		bi::makestatic (G->self);
		return;
	}
	game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_light_candle_on));
	game::self ().set (&qfields::ad_estate_off, game::Fn (fnum::ad_light_candle_off));
	qc::ad_light_customstyle_start ();
}

// ad/ad_lights.qc:1137
void ad_light_candle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_candle);
	bi::precache_model (qstr::progs_misc_candle1_mdl);
	bi::precache_model (qstr::progs_misc_candle2_mdl);
	bi::precache_model (qstr::progs_misc_candle3_mdl);
	if (E (G->self)->height < 0.0f)
	{
		QSETF (G->self, fld::height, 509621, 1.0f + qbi::rint (qbi::random () * 2.0f));
	}
	if (E (G->self)->height == 1.0f)
	{
		game::self ().set (&qfields::mdl, qstr::progs_misc_candle1_mdl);
	}
	else if (E (G->self)->height == 2.0f)
	{
		game::self ().set (&qfields::mdl, qstr::progs_misc_candle2_mdl);
	}
	else
	{
		game::self ().set (&qfields::mdl, qstr::progs_misc_candle3_mdl);
	}
	if (E (G->self)->t_width < 0.0f)
	{
		game::self ().set (&qfields::t_width, 1.0f + qbi::rint (qbi::random () * 2.0f));
	}
	else
	{
		if ((E (G->self)->t_width == 0.0f) || (E (G->self)->t_width > 3.0f))
		{
			game::self ().set (&qfields::t_width, 1.0f);
		}
	}
	game::self ().set (&qfields::modelindex, 0.0f);
	// hide bmodel surface
	game::self ().set (&qfields::model, G->ad_string_null);
	// Def = on state
	game::self ().set (&qfields::frame, 1.0f + ((E (G->self)->t_width + -1.0f) * 2.0f));
	// Create baseline
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::nextthink, 0.0f);
	if (!QI (E (G->self)->lip))
	{
		game::self ().set (&qfields::lip, 16.0f);
	}
	QSETF (G->self, fld::origin_z, 509679, E (G->self)->origin.z - E (G->self)->lip);
	if ((float)((int)E (G->self)->spawnflags & (int)qk::ad_ENT_SPNSTATIC) != 0.0f)
	{
		qc::ad_light_candle_setup ();
		return;
	}
	if (QCPP_SNE (E (G->self)->ad_lighttarget, qstr::empty) && !E (G->self)->style)
	{
		game::self ().set (&qfields::targetname, E (G->self)->ad_lighttarget);
		game::self ().set (&qfields::ad_estate, qk::ad_ESTATE_OFF);
		game::self ().set (&qfields::use, game::Fn (fnum::ad_entity_state_use));
		game::self ().set (&qfields::ad_estate_on, game::Fn (fnum::ad_light_candle_setup));
		return;
	}
	qc::ad_light_candle_setup ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
