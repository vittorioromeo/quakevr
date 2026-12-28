// cu_lights.cpp -- the game code of QuakeC's copper/cu_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/honey.h"
#include "gview/copper/cu_lights.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int frame = 30;
constexpr int wait = 511;
constexpr int targetname = 91;
constexpr int cu_width = 4331;
constexpr int height = 536;
constexpr int angles_y = 20;
constexpr int count = 527;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_GetLightStyle = 22563;
constexpr int cu_InitLightStyles = 22564;
constexpr int cu_light_use = 22565;
constexpr int cu_bmodel_lightstyle = 22566;
constexpr int cu_light_str = 22567;
constexpr int cu_light_inc_use = 22568;
constexpr int cu_light_message = 22569;
constexpr int cu_light_oldstyle = 22570;
constexpr int cu_light = 22571;
constexpr int cu_light_fluoro = 22572;
constexpr int cu_light_fluorospark = 22573;
constexpr int cu_light_globe = 22574;
constexpr int cu_FireAmbient = 22575;
constexpr int cu_light_torch_small_walltorch = 22576;
constexpr int cu_light_flame_large_yellow = 22577;
constexpr int cu_light_flame_small_yellow = 22578;
constexpr int cu_light_flame_small_white = 22579;
constexpr int cu_light_candle_bob = 22580;
constexpr int cu_light_candle_check_bob = 22581;
constexpr int cu_light_candle_group_off = 22582;
constexpr int cu_light_candle_group_on = 22583;
constexpr int cu_light_candle_use = 22584;
constexpr int cu_light_candle_group = 22585;
constexpr int cu_light_candle = 22586;
constexpr int cu_target_lightstyle_next = 22587;
constexpr int cu_lightstyle_switch = 22588;
constexpr int cu_target_lightstyle_go = 22589;
constexpr int cu_target_lightstyle_use = 22590;
constexpr int cu_target_lightstyle = 22591;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm ambience_buzz1_wav {56717}; // "ambience/buzz1.wav"
constexpr game::StrImm ambience_fire1_wav {55271}; // "ambience/fire1.wav"
constexpr game::StrImm ambience_fl_hum1_wav {56716}; // "ambience/fl_hum1.wav"
constexpr game::StrImm azam {76001}; // "azam"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm but_no_style_set_nl {75992}; // " but no style # set\n"
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm d {55410}; // "d"
constexpr game::StrImm e {55411}; // "e"
constexpr game::StrImm f {55412}; // "f"
constexpr game::StrImm g {55413}; // "g"
constexpr game::StrImm h {55414}; // "h"
constexpr game::StrImm i {55415}; // "i"
constexpr game::StrImm j {55416}; // "j"
constexpr game::StrImm k {55417}; // "k"
constexpr game::StrImm l {55418}; // "l"
constexpr game::StrImm light_at {75990}; // "........ light at "
constexpr game::StrImm light_candle {75993}; // "light_candle"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm progs_candle1_mdl {75994}; // "progs/candle1.mdl"
constexpr game::StrImm progs_candle2_mdl {75995}; // "progs/candle2.mdl"
constexpr game::StrImm progs_candle3_mdl {75996}; // "progs/candle3.mdl"
constexpr game::StrImm progs_flame2_mdl {55323}; // "progs/flame2.mdl"
constexpr game::StrImm progs_flame_mdl {56719}; // "progs/flame.mdl"
constexpr game::StrImm progs_s_light_spr {56718}; // "progs/s_light.spr"
constexpr game::StrImm target_lightstyle_couldn_t_find_target {75997}; // "target_lightstyle couldn't find target "
constexpr game::StrImm target_lightstyle_couldn_t_find_target2 {75998}; // "target_lightstyle couldn't find target2 "
constexpr game::StrImm target_lightstyle_couldn_t_find_target3 {75999}; // "target_lightstyle couldn't find target3 "
constexpr game::StrImm target_lightstyle_couldn_t_find_target4 {76000}; // "target_lightstyle couldn't find target4 "
constexpr game::StrImm with_message {75991}; // " with message "
constexpr game::StrImm z {55421}; // "z"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_lights.qc:100
Str cu_GetLightStyle (float cu_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GetLightStyle);
	if (cu_st == 1.0f)
	{
		return Str (G->cu_light1);
	}
	if (cu_st == 2.0f)
	{
		return Str (G->cu_light2);
	}
	if (cu_st == 3.0f)
	{
		return Str (G->cu_light3);
	}
	if (cu_st == 4.0f)
	{
		return Str (G->cu_light4);
	}
	if (cu_st == 5.0f)
	{
		return Str (G->cu_light5);
	}
	if (cu_st == 6.0f)
	{
		return Str (G->cu_light6);
	}
	if (cu_st == 7.0f)
	{
		return Str (G->cu_light7);
	}
	if (cu_st == 8.0f)
	{
		return Str (G->cu_light8);
	}
	if (cu_st == 9.0f)
	{
		return Str (G->cu_light9);
	}
	if (cu_st == 10.0f)
	{
		return Str (G->cu_light10);
	}
	if (cu_st == 11.0f)
	{
		return Str (G->cu_light11);
	}
	if (G->cu_icantsee != 0.0f)
	{
		return qstr::z;
	}
	return Str (G->cu_light0);
}

// copper/cu_lights.qc:126
void cu_InitLightStyles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitLightStyles);
	bi::lightstyle (0.0f, Str (G->cu_light0));
	bi::lightstyle (1.0f, Str (G->cu_light1));
	bi::lightstyle (2.0f, Str (G->cu_light2));
	bi::lightstyle (3.0f, Str (G->cu_light3));
	bi::lightstyle (4.0f, Str (G->cu_light4));
	bi::lightstyle (5.0f, Str (G->cu_light5));
	bi::lightstyle (6.0f, Str (G->cu_light6));
	bi::lightstyle (7.0f, Str (G->cu_light7));
	bi::lightstyle (8.0f, Str (G->cu_light8));
	bi::lightstyle (9.0f, Str (G->cu_light9));
	bi::lightstyle (10.0f, Str (G->cu_light10));
	bi::lightstyle (11.0f, Str (G->cu_light11));
}

// copper/cu_lights.qc:152
void cu_light_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_use);
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		if (QI (QCPP_SNE (self->message, G->cu_string_null)))
		{
			bi::lightstyle (self->style, self->message);
		}
		else
		{
			int t90 = qc::cu_GetLightStyle (self->cu_oldstyle).id ();
			bi::lightstyle (self->style, Str (t90));
		}
		self.set (&qfields::spawnflags, self->spawnflags - qk::START_OFF);
		return;
	}
	bi::lightstyle (self->style, Str (G->cu_light_off));
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::START_OFF));
}

// copper/cu_lights.qc:172
void cu_bmodel_lightstyle (Ent cu_b, float cu_opacity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_lightstyle);
	if (G->cu_sandyMadeThis != 0.0f)
	{
		return;
	}
	if (!E (cu_b)->style && !E (cu_b)->cu_switchshadstyle)
	{
		return;
	}
	float cu_a = qc::cu_zeroconvertdefault (E (cu_b)->alpha, 1.0f);
	if (cu_opacity == 0.0f)
	{
		cu_b.set (&qfields::cu_alpha2, -1.0f);
	}
	else
	{
		cu_b.set (&qfields::cu_alpha2, cu_opacity);
	}
	if ((float)((int)E (cu_b)->cu_customflags & (int)qk::cu_CFL_INVLIGHT) != 0.0f)
	{
		cu_opacity = 1.0f - cu_opacity;
	}
	float cu_f = 1.0f - (cu_opacity * cu_a);
	int cu_l = qc::cu_light_str (cu_f).id ();
	if (E (cu_b)->style != 0.0f)
	{
		bi::lightstyle (E (cu_b)->style, Str (cu_l));
	}
	if (E (cu_b)->cu_switchshadstyle != 0.0f)
	{
		bi::lightstyle (E (cu_b)->cu_switchshadstyle, Str (cu_l));
	}
}

// copper/cu_lights.qc:204
Str cu_light_str (float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_str);
	float cu_bright = qbi::floor ((cu_f * 12.0f) + 0.5f);
	if (cu_bright <= 0.0f)
	{
		return qstr::a;
	}
	if (cu_bright >= 12.0f)
	{
		return qstr::m;
	}
	if (cu_bright == 1.0f)
	{
		return qstr::b;
	}
	if (cu_bright == 2.0f)
	{
		return qstr::c;
	}
	if (cu_bright == 3.0f)
	{
		return qstr::d;
	}
	if (cu_bright == 4.0f)
	{
		return qstr::e;
	}
	if (cu_bright == 5.0f)
	{
		return qstr::f;
	}
	if (cu_bright == 6.0f)
	{
		return qstr::g;
	}
	if (cu_bright == 7.0f)
	{
		return qstr::h;
	}
	if (cu_bright == 8.0f)
	{
		return qstr::i;
	}
	if (cu_bright == 9.0f)
	{
		return qstr::j;
	}
	if (cu_bright == 10.0f)
	{
		return qstr::k;
	}
	if (cu_bright == 11.0f)
	{
		return qstr::l;
	}
	return qstr::a;
}

// copper/cu_lights.qc:226
void cu_light_inc_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_inc_use);
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		if (self->cu_cnt == self->count)
		{
			return;
		}
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
	}
	else
	{
		if (self->cu_cnt == 0.0f)
		{
			return;
		}
		self.set (&qfields::cu_cnt, self->cu_cnt - 1.0f);
	}
	int t90 = qc::cu_light_str (self->cu_cnt / self->count).id ();
	bi::lightstyle (self->style, Str (t90));
}

// copper/cu_lights.qc:242
void cu_light_message (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_message);
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		if (self->cu_oldstyle > 11.0f)
		{
			bi::lightstyle (self->cu_oldstyle, self->message);
			return;
		}
		if (self->style > 11.0f)
		{
			bi::lightstyle (self->style, self->message);
			return;
		}
		qc::cu_dprint5 (qstr::light_at,
		                Str (QI (bi::vtos (self->origin).bits ())),
		                qstr::with_message,
		                self->message,
		                qstr::but_no_style_set_nl);
	}
}

// copper/cu_lights.qc:255
void cu_light_oldstyle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_oldstyle);
	if (self->style >= 32.0f)
	{
		if (self->count > 0.0f)
		{
			self.set (&qfields::use, game::Fn (fnum::cu_light_inc_use));
			if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
			{
				bi::lightstyle (self->style, Str (G->cu_light_off));
				self.set (&qfields::cu_cnt, 0.0f);
				return;
			}
			int t90 = qc::cu_GetLightStyle (self->cu_oldstyle).id ();
			bi::lightstyle (self->style, Str (t90));
			self.set (&qfields::cu_cnt, self->count);
			return;
		}
		self.set (&qfields::use, game::Fn (fnum::cu_light_use));
		if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
		{
			bi::lightstyle (self->style, Str (G->cu_light_off));
			return;
		}
		int t91 = qc::cu_GetLightStyle (self->cu_oldstyle).id ();
		bi::lightstyle (self->style, Str (t91));
	}
}

/*cu:QUAKED light (0 .75 0) (-8 -8 -8) (8 8 8) START_OFF
Non-displayed light. If targeted, it will toggle between on or off. 

"start_off"	starts off until triggered

Keys:
"light"		sets brightness (default: 300)
"targetname"	entity name
"mangle"	spotlight direction - the first # is yaw, 0 to 360 around Z. second # is pitch, 90 up to -90 down.
"angle"		spotlight cone size
"_softangle" spotlight inner cone size
"wait"		scale the falloff distance.  N>1 will shorten range, n<1 will extend it
"delay"		attenuation formula
	0 = Linear, original id (default)
	1 = 1/x attenuation formula
	2 = 1/(x^2) attenuation formula
	3 = No attenuation (light stays same brightness at any distance)
"_color" "# # #" 0-255
"style"
    0 = normal
    1 = flicker: "mmnmmommommnonmmonqnmmo"
    2 = slow strong pulse: "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
    3 = candle: "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
    4 = fast strobe: "mamamamamama"
    5 = slow pulse, no black: "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
    6 = flicker: "nmonqnmomnmomomno"
    7 = candle: "mmmaaaabcdefgmmmmaaaammmaamm"
    8 = candle2: "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
    9 = slow strobe: "aaaaaaaazzzzzzzz"
    10 = flourescent flicker: mmamammmmammamamaaamammma"
    11 = slow pulse, fading to black: "abcdefghijklmnopqrrqponmlkjihgfedcba"

    styles 32-62 are assigned by the light program for switchable lights 
    (default: 0)
"message"	override the style string directly for the assigned style (clashes will overwrite each other)
*/
// copper/cu_lights.qc:322
void cu_light (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light);
	qc::cu_light_message (self);
	if (QCPP_SEQ (self->targetname, G->cu_string_null) && !self->impulse)
	{
		bi::remove (self);
		return;
	}
	qc::cu_light_oldstyle (self);
}

/*cu:QUAKED light_fluoro (1 1 0) (-8 -8 -8) (8 8 8) START_OFF
Non-displayed light. Makes steady fluorescent humming sound.

Flags:
"start_off"	starts off until triggered

Keys:
"light"		sets brightness (default: 300)
"targetname"	entity name
"mangle"	spotlight direction - the first # is yaw, 0 to 360 around Z. second # is pitch, 90 up to -90 down.
"angle"		spotlight cone size
"_softangle" spotlight inner cone size
"wait"		scale the falloff distance.  N>1 will shorten range, n<1 will extend it
"delay"		attenuation formula
	0 = Linear, original id (default)
	1 = 1/x attenuation formula
	2 = 1/(x^2) attenuation formula
	3 = No attenuation (light stays same brightness at any distance)
"_color" "# # #" 0-255
"style"
    0 = normal
    1 = flicker: "mmnmmommommnonmmonqnmmo"
    2 = slow strong pulse: "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
    3 = candle: "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
    4 = fast strobe: "mamamamamama"
    5 = slow pulse, no black: "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
    6 = flicker: "nmonqnmomnmomomno"
    7 = candle: "mmmaaaabcdefgmmmmaaaammmaamm"
    8 = candle2: "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
    9 = slow strobe: "aaaaaaaazzzzzzzz"
    10 = flourescent flicker: mmamammmmammamamaaamammma"
    11 = slow pulse, fading to black: "abcdefghijklmnopqrrqponmlkjihgfedcba"

    styles 32-62 are assigned by the light program for switchable lights 
    (default: 0)
"message"	override the style string directly for the assigned style (clashes will overwrite each other)
*/
// copper/cu_lights.qc:377
void cu_light_fluoro (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_fluoro);
	if (self->style >= 32.0f)
	{
		self.set (&qfields::use, game::Fn (fnum::cu_light_use));
		if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
		{
			bi::lightstyle (self->style, qstr::a);
		}
		else
		{
			bi::lightstyle (self->style, qstr::m);
		}
	}
	bi::precache_sound (qstr::ambience_fl_hum1_wav);
	bi::ambientsound (self->origin, qstr::ambience_fl_hum1_wav, 0.5f, qk::ATTN_STATIC);
}

/*cu:QUAKED light_fluorospark (1 1 0) (-8 -8 -8) (8 8 8)
Non-displayed light. Default style is 10. Makes sparking, broken fluorescent sound.

Keys:
"light"		sets brightness (default: 300)
"mangle"	spotlight direction - the first # is yaw, 0 to 360 around Z. second # is pitch, 90 up to -90 down.
"angle"		spotlight cone size
"_softangle" spotlight inner cone size
"wait"		scale the falloff distance.  N>1 will shorten range, n<1 will extend it
"delay"		attenuation formula
	0 = Linear, original id (default)
	1 = 1/x attenuation formula
	2 = 1/(x^2) attenuation formula
	3 = No attenuation (light stays same brightness at any distance)
"_color" "# # #" 0-255
"style"
    0 = normal
    1 = flicker: "mmnmmommommnonmmonqnmmo"
    2 = slow strong pulse: "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
    3 = candle: "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
    4 = fast strobe: "mamamamamama"
    5 = slow pulse, no black: "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
    6 = flicker: "nmonqnmomnmomomno"
    7 = candle: "mmmaaaabcdefgmmmmaaaammmaamm"
    8 = candle2: "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
    9 = slow strobe: "aaaaaaaazzzzzzzz"
    10 = flourescent flicker: mmamammmmammamamaaamammma"
    11 = slow pulse, fading to black: "abcdefghijklmnopqrrqponmlkjihgfedcba"

    styles 32-62 are assigned by the light program for switchable lights 
    (default: 0)
"message"	override the style string directly for the assigned style (clashes will overwrite each other)
*/
// copper/cu_lights.qc:428
void cu_light_fluorospark (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_fluorospark);
	if (!QI (self->style))
	{
		self.set (&qfields::style, 10.0f);
	}
	bi::precache_sound (qstr::ambience_buzz1_wav);
	bi::ambientsound (self->origin, qstr::ambience_buzz1_wav, 0.5f, qk::ATTN_STATIC);
}

/*cu:QUAKED light_globe (1 1 0) (-12 -12 -12) (12 12 12)
Sphere globe light.  Can't be triggered.

Keys:
"light"		sets brightness (default: 300)
"mangle"	spotlight direction - the first # is yaw, 0 to 360 around Z. second # is pitch, 90 up to -90 down.
"angle"		spotlight cone size
"_softangle" spotlight inner cone size
"wait"		scale the falloff distance.  N>1 will shorten range, n<1 will extend it
"delay"		attenuation formula
	0 = Linear, original id (default)
	1 = 1/x attenuation formula
	2 = 1/(x^2) attenuation formula
	3 = No attenuation (light stays same brightness at any distance)
"_color" "# # #" 0-255
"style"
    0 = normal
    1 = flicker: "mmnmmommommnonmmonqnmmo"
    2 = slow strong pulse: "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
    3 = candle: "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
    4 = fast strobe: "mamamamamama"
    5 = slow pulse, no black: "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
    6 = flicker: "nmonqnmomnmomomno"
    7 = candle: "mmmaaaabcdefgmmmmaaaammmaamm"
    8 = candle2: "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
    9 = slow strobe: "aaaaaaaazzzzzzzz"
    10 = flourescent flicker: mmamammmmammamamaaamammma"
    11 = slow pulse, fading to black: "abcdefghijklmnopqrrqponmlkjihgfedcba"

    styles 32-62 are assigned by the light program for switchable lights 
    (default: 0)
"message"	override the style string directly for the assigned style (clashes will overwrite each other)
*/
// copper/cu_lights.qc:473
void cu_light_globe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_globe);
	bi::precache_model (qstr::progs_s_light_spr);
	bi::setmodel (self, qstr::progs_s_light_spr);
	bi::makestatic (self);
}

// copper/cu_lights.qc:480
void cu_FireAmbient (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FireAmbient);
	// silent spawnflag
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		return;
	}
	bi::precache_sound (qstr::ambience_fire1_wav);
	bi::ambientsound (self->origin, qstr::ambience_fire1_wav, 0.5f, qk::ATTN_STATIC);
}

/*cu:QUAKED light_torch_small_walltorch (1 1 0) (-4 -4 -12) (4 4 20)
Short wall torch. Makes crackly torch sound.

Flags:
"silent"	no ambient noise

Keys:
"light"		sets brightness (default: 300)
"mangle"	spotlight direction - the first # is yaw, 0 to 360 around Z. second # is pitch, 90 up to -90 down.
"angle"		spotlight cone size
"_softangle" spotlight inner cone size
"wait"		scale the falloff distance.  N>1 will shorten range, n<1 will extend it
"delay"		attenuation formula
	0 = Linear, original id (default)
	1 = 1/x attenuation formula
	2 = 1/(x^2) attenuation formula
	3 = No attenuation (light stays same brightness at any distance)
"_color" "# # #" 0-255
"style"
    0 = normal
    1 = flicker: "mmnmmommommnonmmonqnmmo"
    2 = slow strong pulse: "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
    3 = candle: "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
    4 = fast strobe: "mamamamamama"
    5 = slow pulse, no black: "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
    6 = flicker: "nmonqnmomnmomomno"
    7 = candle: "mmmaaaabcdefgmmmmaaaammmaamm"
    8 = candle2: "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
    9 = slow strobe: "aaaaaaaazzzzzzzz"
    10 = flourescent flicker: mmamammmmammamamaaamammma"
    11 = slow pulse, fading to black: "abcdefghijklmnopqrrqponmlkjihgfedcba"

    styles 32-62 are assigned by the light program for switchable lights 
    (default: 0)
"message"	override the style string directly for the assigned style (clashes will overwrite each other)
"distance" sound attenuation range (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_lights.qc:533
void cu_light_torch_small_walltorch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_torch_small_walltorch);
	I (OFS_PARM0) = qstr::progs_flame_mdl.id ();
	QCPP_BUILTIN (807872, 1, 19); // precache_model
	I (OFS_PARM0) = self.ofs ();
	I (OFS_PARM1) = qstr::progs_flame_mdl.id ();
	QCPP_BUILTIN (807875, 2, 4); // setmodel
	QCPP_CALL (807876, 0, game::entrySelf<qc::cu_FireAmbient>);
	I (OFS_PARM0) = self.ofs ();
	QCPP_BUILTIN (807878, 1, 47); // makestatic
}

/*cu:QUAKED light_flame_large_yellow (1 1 0) (-8 -8 -12) (8 8 20)
Large yellow flame ball.  Makes crackly torch sound.

Flags:
"silent"	no ambient noise

Keys:
"light"		sets brightness (default: 300)
"mangle"	spotlight direction - the first # is yaw, 0 to 360 around Z. second # is pitch, 90 up to -90 down.
"angle"		spotlight cone size
"_softangle" spotlight inner cone size
"wait"		scale the falloff distance.  N>1 will shorten range, n<1 will extend it
"delay"		attenuation formula
	0 = Linear, original id (default)
	1 = 1/x attenuation formula
	2 = 1/(x^2) attenuation formula
	3 = No attenuation (light stays same brightness at any distance)
"_color" "# # #" 0-255
"style"
    0 = normal
    1 = flicker: "mmnmmommommnonmmonqnmmo"
    2 = slow strong pulse: "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
    3 = candle: "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
    4 = fast strobe: "mamamamamama"
    5 = slow pulse, no black: "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
    6 = flicker: "nmonqnmomnmomomno"
    7 = candle: "mmmaaaabcdefgmmmmaaaammmaamm"
    8 = candle2: "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
    9 = slow strobe: "aaaaaaaazzzzzzzz"
    10 = flourescent flicker: mmamammmmammamamaaamammma"
    11 = slow pulse, fading to black: "abcdefghijklmnopqrrqponmlkjihgfedcba"

    styles 32-62 are assigned by the light program for switchable lights 
    (default: 0)
"message"	override the style string directly for the assigned style (clashes will overwrite each other)
"distance" sound attenuation range (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_lights.qc:586
void cu_light_flame_large_yellow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_flame_large_yellow);
	bi::precache_model (qstr::progs_flame2_mdl);
	bi::setmodel (self, qstr::progs_flame2_mdl);
	self.set (&qfields::frame, 1.0f);
	qc::cu_FireAmbient (self);
	bi::makestatic (self);
}

/*cu:QUAKED light_flame_small_yellow (1 1 0) (-4 -4 -12) (4 4 20)
Small yellow flame ball.  Makes crackly torch sound.

Flags:
"silent"	no ambient noise

Keys:
"light"		sets brightness (default: 300)
"mangle"	spotlight direction - the first # is yaw, 0 to 360 around Z. second # is pitch, 90 up to -90 down.
"angle"		spotlight cone size
"_softangle" spotlight inner cone size
"wait"		scale the falloff distance.  N>1 will shorten range, n<1 will extend it
"delay"		attenuation formula
	0 = Linear, original id (default)
	1 = 1/x attenuation formula
	2 = 1/(x^2) attenuation formula
	3 = No attenuation (light stays same brightness at any distance)
"_color" "# # #" 0-255
"style"
    0 = normal
    1 = flicker: "mmnmmommommnonmmonqnmmo"
    2 = slow strong pulse: "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba"
    3 = candle: "mmmmmaaaaammmmmaaaaaabcdefgabcdefg"
    4 = fast strobe: "mamamamamama"
    5 = slow pulse, no black: "jklmnopqrstuvwxyzyxwvutsrqponmlkj"
    6 = flicker: "nmonqnmomnmomomno"
    7 = candle: "mmmaaaabcdefgmmmmaaaammmaamm"
    8 = candle2: "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa"
    9 = slow strobe: "aaaaaaaazzzzzzzz"
    10 = flourescent flicker: mmamammmmammamamaaamammma"
    11 = slow pulse, fading to black: "abcdefghijklmnopqrrqponmlkjihgfedcba"

    styles 32-62 are assigned by the light program for switchable lights 
    (default: 0)
"message"	override the style string directly for the assigned style (clashes will overwrite each other)
"distance" sound attenuation range (integer) - defaults to 0, which is the same as other ambient sounds.
  1 = 'idle' - monster idle sound range
  2 = 'normal' - monster bark sound range
  3 = 'none' - loops everywhere forever (don't use this)
"volume" loudness (0-1), distinct from distance
*/
// copper/cu_lights.qc:640
void cu_light_flame_small_yellow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_flame_small_yellow);
	I (OFS_PARM0) = qstr::progs_flame2_mdl.id ();
	QCPP_BUILTIN (807892, 1, 19); // precache_model
	I (OFS_PARM0) = self.ofs ();
	I (OFS_PARM1) = qstr::progs_flame2_mdl.id ();
	QCPP_BUILTIN (807895, 2, 4); // setmodel
	QCPP_CALL (807896, 0, game::entrySelf<qc::cu_FireAmbient>);
	I (OFS_PARM0) = self.ofs ();
	QCPP_BUILTIN (807898, 1, 47); // makestatic
}

/*cu:QUAKED light_flame_small_white (1 1 0) (-4 -4 -12) (4 4 20)
Same as light_flame_small_yellow. Use that one.
*/
// copper/cu_lights.qc:655
void cu_light_flame_small_white ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_flame_small_white);
	QCPP_CALL (807900, 0, game::entrySelf<qc::cu_light_flame_small_yellow>);
}

// copper/cu_lights.qc:662
void cu_light_candle_bob (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_bob);
	QSETV (OFS_RETURN, qc::cu_func_bobbing_pos (self, (G->time / self->speed) + self->delay));
	self.set (&qfields::dest, QV (OFS_RETURN));
	glm::vec3 v0 = (self->dest - self->origin) * (1.0f / self->cu_length);
	self.set (&qfields::velocity, v0);
	self.set (&qfields::nextthink, G->time + self->cu_length);
}

// copper/cu_lights.qc:669
float cu_light_candle_check_bob (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_check_bob);
	if (!QI ((float)((int)self->spawnflags & (int)4.0f)))
	{
		return 0.0f;
	}
	self.set (&qfields::delay, qbi::random ());
	self.set (&qfields::noise, qstr::misc_null_wav);
	self.set (&qfields::noise1, qstr::misc_null_wav);
	if (!QI (self->distance))
	{
		self.set (&qfields::distance, 16.0f);
	}
	float t0 = 6.0f * qc::cu_crandom ();
	self.set (&qfields::distance, self->distance + t0);
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 1.0f);
	}
	t0 = 1.0f / self->speed;
	float t1 = self->distance;
	float t2 = 2.0f + qbi::random ();
	self.set (&qfields::speed, t0 * (t1 / (t2 + qbi::random ())));
	QSETF (self, fld::wait, 807959, self->speed);
	self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
	if (qvnot (self->pos1) && qvnot (self->pos2))
	{
		self.set (&qfields::pos1, self->origin + ((self->distance * 0.5f) * self->movedir));
		self.set (&qfields::pos2, self->origin - ((self->distance * 0.5f) * self->movedir));
	}
	self.set (&qfields::cu_length, qc::cu_min (0.100000001f, self->wait / 6.0f));
	self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	self.set (&qfields::think, game::Fn (fnum::cu_light_candle_bob));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	QSETV (OFS_RETURN, qc::cu_func_bobbing_pos (self, (G->time / self->speed) + self->delay));
	bi::setorigin (self, QV (OFS_RETURN));
	return 1.0f;
}

// copper/cu_lights.qc:705
void cu_light_candle_group_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group_off);
	int cu_c;
	cu_c = self.ofs ();
	do
	{
		frame.loop ();
		F (OFS_RETURN) = qc::cu_not (E (cu_c)->frame, 1.0f);
		Ent (cu_c).set (&qfields::frame, F (OFS_RETURN));
		cu_c = E (cu_c)->cu_buddy.ofs ();
	} while ((cu_c != self.ofs ()) && (cu_c != G->world.ofs ()));
}

// copper/cu_lights.qc:715
void cu_light_candle_group_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group_on);
	int cu_c;
	cu_c = self.ofs ();
	do
	{
		frame.loop ();
		Ent (cu_c).set (&qfields::frame, (float)((int)E (cu_c)->frame | (int)1.0f));
		cu_c = E (cu_c)->cu_buddy.ofs ();
	} while ((cu_c != self.ofs ()) && (cu_c != G->world.ofs ()));
}

// copper/cu_lights.qc:725
void cu_light_candle_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_use);
	qc::cu_light_use (self);
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		qc::cu_light_candle_group_off (self);
		return;
	}
	qc::cu_light_candle_group_on (self);
}

// copper/cu_lights.qc:737
void cu_light_candle_group (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group);
	int cu_c, cu_clast, cu_oh;
	if (!self->cu_buddy)
	{
		cu_oh = self->targetname.id ();
		cu_c = self.ofs ();
		cu_clast = self.ofs ();
		do
		{
			frame.loop ();
			cu_c = bi::find (Ent (cu_c), fld::targetname, Str (cu_oh)).ofs ();
			if (QCPP_SEQ (E (cu_c)->classname, qstr::light_candle))
			{
				Ent (cu_clast).set (&qfields::cu_buddy, Ent (cu_c));
				Ent (cu_c).set (&qfields::targetname, G->cu_string_null);
				cu_clast = cu_c;
			}
		} while (cu_c != G->world.ofs ());
		self.set (&qfields::targetname, game::Str (cu_oh));
		self.set (&qfields::use, game::Fn (fnum::cu_light_candle_use));
	}
	qc::cu_light_candle_check_bob (self);
}

/*cu:QUAKED light_candle (1 1 0) (-4 -4 0) (4 4 16) START_OFF - FLOATING
Candle. If triggered to turn on and off, all candles with a matching targetname will ignite or go out as well.
Keys:
"width" - choose width 1-3, default (0) is random
"height" - choose height 1-3, default (0) is random
"angle" - choose orientation, blank is random yaw
See 'light' keyvalues/spawnflags for more.

if FLOATING, will automatically become a gentle func_bobbing:
"distance" - rough float distance, default 16
"speed" - float speed modifier (<1 = slower, >1 = faster)
*/
// copper/cu_lights.qc:799
void cu_light_candle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle);
	float t0;
	if (!QI (self->cu_width))
	{
		t0 = qc::mod (self->origin.x, 5.0f);
		t0 = t0 + qc::mod (self->origin.y, 13.0f);
		QSETF (self, fld::cu_width, 808086, 1.0f + qbi::floor (qc::mod (qbi::fabs (t0 - self->origin.z), 3.0f)));
	}
	if (!QI (self->height))
	{
		t0 = qc::mod (self->origin.x, 11.0f);
		t0 = t0 + qc::mod (self->origin.y, 7.0f);
		QSETF (self, fld::height, 808107, 1.0f + qbi::floor (qc::mod (qbi::fabs (t0 - self->origin.z), 3.0f)));
	}
	if (qveq (self->angles, qk::VEC_ORIGIN))
	{
		t0 = qc::mod (self->origin.x, 17.0f);
		t0 = t0 + qc::mod (self->origin.y, 23.0f);
		QSETF (self, fld::angles_y, 808129, qbi::floor (qc::mod (qbi::fabs (t0 - self->origin.z), 10.0f)) * 36.0f);
	}
	switch (qcpp_case (self->height))
	{
		case 1:
			self.set (&qfields::model, qstr::progs_candle1_mdl);
			break;
		case 2:
			self.set (&qfields::model, qstr::progs_candle2_mdl);
			break;
		case 3:
			self.set (&qfields::model, qstr::progs_candle3_mdl);
			break;
	}
	bi::precache_model2 (self->model);
	bi::setmodel (self, self->model);
	switch (qcpp_case (self->cu_width))
	{
		case 1:
			self.set (&qfields::frame, 4.0f);
			break;
		case 2:
			self.set (&qfields::frame, 0.0f);
			break;
		case 3:
			self.set (&qfields::frame, 2.0f);
			break;
	}
	if (!QI ((float)((int)self->spawnflags & (int)qk::START_OFF)))
	{
		QSETF (self, fld::frame, 808175, self->frame + 1.0f);
	}
	qc::cu_light_message (self);
	if (QCPP_SNE (self->targetname, G->cu_string_null) || (self->style >= 32.0f))
	{
		qc::cu_light_oldstyle (self);
		self.set (&qfields::think, game::Fn (fnum::cu_light_candle_group));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	if (!QI (qc::cu_light_candle_check_bob (self)))
	{
		bi::makestatic (self);
	}
}

// copper/cu_lights.qc:844
Str cu_target_lightstyle_next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle_next);
	int cu_tls;
	if (self->owner)
	{
		cu_tls = self->owner.ofs ();
	}
	else
	{
		cu_tls = self.ofs ();
	}
	if (E (cu_tls)->state == 0.0f)
	{
		if (QCPP_SEQ (E (cu_tls)->noise, G->cu_string_null))
		{
			Ent (cu_tls).set (&qfields::state, 0.0f);
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
		}
		return E (cu_tls)->message;
	}
	if (E (cu_tls)->state == 1.0f)
	{
		if (QCPP_SEQ (E (cu_tls)->noise1, G->cu_string_null))
		{
			Ent (cu_tls).set (&qfields::state, 0.0f);
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
		}
		return E (cu_tls)->noise;
	}
	if (E (cu_tls)->state == 2.0f)
	{
		if (QCPP_SEQ (E (cu_tls)->noise2, G->cu_string_null))
		{
			Ent (cu_tls).set (&qfields::state, 0.0f);
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
		}
		return E (cu_tls)->noise1;
	}
	if (E (cu_tls)->state == 3.0f)
	{
		if (QCPP_SEQ (E (cu_tls)->noise3, G->cu_string_null))
		{
			Ent (cu_tls).set (&qfields::state, 0.0f);
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
		}
		return E (cu_tls)->noise2;
	}
	if (E (cu_tls)->state == 4.0f)
	{
		if (QCPP_SEQ (E (cu_tls)->noise4, G->cu_string_null))
		{
			Ent (cu_tls).set (&qfields::state, 0.0f);
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
		}
		return E (cu_tls)->noise3;
	}
	if (E (cu_tls)->state == 5.0f)
	{
		Ent (cu_tls).set (&qfields::state, 0.0f);
		return E (cu_tls)->noise4;
	}
	return E (cu_tls)->message;
}

// copper/cu_lights.qc:898
void cu_lightstyle_switch (Ent cu_l, Str cu_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lightstyle_switch);
	if (E (cu_l)->style != 0.0f)
	{
		bi::lightstyle (E (cu_l)->style, cu_st);
	}
	if (E (cu_l)->cu_switchshadstyle != 0.0f)
	{
		bi::lightstyle (E (cu_l)->cu_switchshadstyle, cu_st);
	}
}

// copper/cu_lights.qc:906
void cu_target_lightstyle_go (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle_go);
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float cu_st, t0;
	int cu_l = I (77428); // (read before written on a path: the VM's slot)
	int cu_newstyle;
	cu_newstyle = qc::cu_target_lightstyle_next (self).id ();
	if (self->style != 0.0f)
	{
		cu_st = qc::cu_zeroconvert (self->style);
		bi::lightstyle (cu_st, Str (cu_newstyle));
		return;
	}
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		cu_l = G->world.ofs ();
	s808316:
		frame.loop ();
		t0 = E (cu_l)->style == 0.0f;
		if (QI (t0))
		{
			t1 = E (cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			cu_l = bi::find (Ent (cu_l), fld::targetname, self->target).ofs ();
			if (!(cu_l == G->world.ofs ()))
				goto s808316;
			qc::cu_dprint3 (qstr::target_lightstyle_couldn_t_find_target, self->target, qstr::nl);
		}
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch (Ent (cu_l), Str (cu_newstyle));
	}
	if (QI (QCPP_SNE (self->cu_target2, G->cu_string_null)))
	{
		cu_l = G->world.ofs ();
	s808344:
		frame.loop ();
		t0 = E (cu_l)->style == 0.0f;
		if (QI (t0))
		{
			t1 = E (cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			cu_l = bi::find (Ent (cu_l), fld::targetname, self->cu_target2).ofs ();
			if (!(cu_l == G->world.ofs ()))
				goto s808344;
			qc::cu_dprint3 (qstr::target_lightstyle_couldn_t_find_target2, self->target, qstr::nl);
		}
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch (Ent (cu_l), Str (cu_newstyle));
	}
	if (QI (QCPP_SNE (self->cu_target3, G->cu_string_null)))
	{
		cu_l = G->world.ofs ();
	s808372:
		frame.loop ();
		t0 = E (cu_l)->style == 0.0f;
		if (QI (t0))
		{
			t1 = E (cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			cu_l = bi::find (Ent (cu_l), fld::targetname, self->cu_target3).ofs ();
			if (!(cu_l == G->world.ofs ()))
				goto s808372;
			qc::cu_dprint3 (qstr::target_lightstyle_couldn_t_find_target3, self->target, qstr::nl);
		}
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch (Ent (cu_l), Str (cu_newstyle));
	}
	if (QI (QCPP_SNE (self->cu_target4, G->cu_string_null)))
	{
		cu_l = G->world.ofs ();
	s808400:
		frame.loop ();
		t0 = E (cu_l)->style == 0.0f;
		if (QI (t0))
		{
			t1 = E (cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			cu_l = bi::find (Ent (cu_l), fld::targetname, self->cu_target4).ofs ();
			if (!(cu_l == G->world.ofs ()))
				goto s808400;
			qc::cu_dprint3 (qstr::target_lightstyle_couldn_t_find_target4, self->target, qstr::nl);
		}
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch (Ent (cu_l), Str (cu_newstyle));
	}
}

// copper/cu_lights.qc:979
void cu_target_lightstyle_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle_use);
	if (self->delay != 0.0f)
	{
		int cu_tls = bi::spawn ().ofs ();
		Ent (cu_tls).set (&qfields::think, game::Fn (fnum::cu_target_lightstyle_go));
		Ent (cu_tls).set (&qfields::nextthink, G->time + self->delay);
		qc::cu_SUB_CopyTargets (self, Ent (cu_tls));
		Ent (cu_tls).set (&qfields::style, self->style);
		Ent (cu_tls).set (&qfields::owner, self);
	}
	else
	{
		qc::cu_target_lightstyle_go (self);
	}
	qc::cu_playercount_convert (self, fld::count);
	if (self->count > 0.0f)
	{
		self.set (&qfields::count, self->count - 1.0f);
		if (self->count == 0.0f)
		{
			bi::remove (self);
		}
	}
}

/*cu:QUAKED target_lightstyle (.5 .8 .5) (-8 -8 -8) (8 8 8) START_ON
This entity changes a global lightstyle when triggered. Set "style" to the lightstyle you want to override, and set "message" to the brightness pattern you want to set it to. If style is not set, and this entity targets any triggerable lights, it sets the brightness pattern of those lights when triggered instead. Note that targeting anything at a light makes it a triggerable light with its own style automatically.

Setting style to -1 will override lightstyle 0, which is all static lights in the entire level.

"targetname" if unspecified, will auto-fire itself once at map start
"count" limit number of uses, 0 = infinite
"delay" pause between trigger and activation
"noise/noise1-4" cycle to additional brightness patterns on subsequent activations

START_ON: fire itself once when the map starts regardless of targetname
*/
// copper/cu_lights.qc:1042
void cu_target_lightstyle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		// suitably garish accidental default
		self.set (&qfields::message, qstr::azam);
	}
	self.set (&qfields::use, game::Fn (fnum::cu_target_lightstyle_use));
	if ((float)((int)self->spawnflags & (int)1.0f) || QCPP_SEQ (self->targetname, G->cu_string_null))
	{
		self.set (&qfields::think, game::Fn (fnum::cu_target_lightstyle_go));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
