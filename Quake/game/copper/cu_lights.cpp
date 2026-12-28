// cu_lights.cpp -- the game code of QuakeC's copper/cu_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/honey.h"
#include "gview/copper/cu_lights.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// if (cu_st == 1) return cu_light1;
	if (cu_st == 1.0f)
	{
		return Str (G->cu_light1);
	}
	// if (cu_st == 2) return cu_light2;
	if (cu_st == 2.0f)
	{
		return Str (G->cu_light2);
	}
	// if (cu_st == 3) return cu_light3;
	if (cu_st == 3.0f)
	{
		return Str (G->cu_light3);
	}
	// if (cu_st == 4) return cu_light4;
	if (cu_st == 4.0f)
	{
		return Str (G->cu_light4);
	}
	// if (cu_st == 5) return cu_light5;
	if (cu_st == 5.0f)
	{
		return Str (G->cu_light5);
	}
	// if (cu_st == 6) return cu_light6;
	if (cu_st == 6.0f)
	{
		return Str (G->cu_light6);
	}
	// if (cu_st == 7) return cu_light7;
	if (cu_st == 7.0f)
	{
		return Str (G->cu_light7);
	}
	// if (cu_st == 8) return cu_light8;
	if (cu_st == 8.0f)
	{
		return Str (G->cu_light8);
	}
	// if (cu_st == 9) return cu_light9;
	if (cu_st == 9.0f)
	{
		return Str (G->cu_light9);
	}
	// if (cu_st == 10) return cu_light10;
	if (cu_st == 10.0f)
	{
		return Str (G->cu_light10);
	}
	// if (cu_st == 11) return cu_light11;
	if (cu_st == 11.0f)
	{
		return Str (G->cu_light11);
	}
	// if (cu_icantsee)
	if (G->cu_icantsee != 0.0f)
	{
		// return "z";
		return qstr::z;
	}
	// return cu_light0;
	return Str (G->cu_light0);
}

// copper/cu_lights.qc:126
void cu_InitLightStyles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitLightStyles);
	// lightstyle(0, cu_light0);
	bi::lightstyle (0.0f, Str (G->cu_light0));
	// lightstyle(1, cu_light1);
	bi::lightstyle (1.0f, Str (G->cu_light1));
	// lightstyle(2, cu_light2);
	bi::lightstyle (2.0f, Str (G->cu_light2));
	// lightstyle(3, cu_light3);
	bi::lightstyle (3.0f, Str (G->cu_light3));
	// lightstyle(4, cu_light4);
	bi::lightstyle (4.0f, Str (G->cu_light4));
	// lightstyle(5, cu_light5);
	bi::lightstyle (5.0f, Str (G->cu_light5));
	// lightstyle(6, cu_light6);
	bi::lightstyle (6.0f, Str (G->cu_light6));
	// lightstyle(7, cu_light7);
	bi::lightstyle (7.0f, Str (G->cu_light7));
	// lightstyle(8, cu_light8);
	bi::lightstyle (8.0f, Str (G->cu_light8));
	// lightstyle(9, cu_light9);
	bi::lightstyle (9.0f, Str (G->cu_light9));
	// lightstyle(10, cu_light10);
	bi::lightstyle (10.0f, Str (G->cu_light10));
	// lightstyle(11, cu_light11);
	bi::lightstyle (11.0f, Str (G->cu_light11));
	// }
}

// copper/cu_lights.qc:152
void cu_light_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_use);
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		// if (self.message != cu_string_null)
		if (QI (QCPP_SNE (self->message, G->cu_string_null)))
		{
			// lightstyle(self.style, self.message);
			bi::lightstyle (self->style, self->message);
			// else
			// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
		}
		else
		{
			I (OFS_RETURN) = qc::cu_GetLightStyle (self->cu_oldstyle).id ();
			bi::lightstyle (self->style, Str (QI (F (OFS_RETURN))));
			// self.spawnflags = self.spawnflags - cu_START_OFF;
		}
		self.set (&qfields::spawnflags, self->spawnflags - qk::START_OFF);
		// }
		return;
	}
	// lightstyle(self.style, cu_light_off);
	bi::lightstyle (self->style, Str (G->cu_light_off));
	// self.spawnflags = self.spawnflags | cu_START_OFF;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::START_OFF));
	// }
}

// copper/cu_lights.qc:172
void cu_bmodel_lightstyle (Ent cu_b, float cu_opacity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_lightstyle);
	float cu_a, cu_f;
	int cu_l;
	// if (cu_sandyMadeThis) return;
	if (G->cu_sandyMadeThis != 0.0f)
	{
		return;
	}
	// if (!cu_b.style && !cu_b.cu_switchshadstyle) return;
	if (!E (cu_b)->style && !E (cu_b)->cu_switchshadstyle)
	{
		return;
	}
	// float cu_a = cu_zeroconvertdefault(cu_b.alpha, 1);
	cu_a = qc::cu_zeroconvertdefault (E (cu_b)->alpha, 1.0f);
	// if (cu_opacity == 0) cu_b.cu_alpha2 = -1;
	if (cu_opacity == 0.0f)
	{
		cu_b.set (&qfields::cu_alpha2, -1.0f);
		// else cu_b.cu_alpha2 = cu_opacity;
	}
	else
	{
		cu_b.set (&qfields::cu_alpha2, cu_opacity);
		// if (cu_b.cu_customflags & cu_CFL_INVLIGHT)
	}
	if ((float)((int)E (cu_b)->cu_customflags & (int)qk::cu_CFL_INVLIGHT) != 0.0f)
	{
		// cu_opacity = 1 - cu_opacity;
		cu_opacity = 1.0f - cu_opacity;
	}
	// cu_f = 1 - cu_opacity * cu_a;
	cu_f = 1.0f - (cu_opacity * cu_a);
	// string cu_l = cu_light_str(cu_f);
	cu_l = qc::cu_light_str (cu_f).id ();
	// if (cu_b.style)
	if (E (cu_b)->style != 0.0f)
	{
		// lightstyle(cu_b.style, cu_l);
		bi::lightstyle (E (cu_b)->style, Str (cu_l));
	}
	// if (cu_b.cu_switchshadstyle)
	if (E (cu_b)->cu_switchshadstyle != 0.0f)
	{
		// lightstyle(cu_b.cu_switchshadstyle, cu_l);
		bi::lightstyle (E (cu_b)->cu_switchshadstyle, Str (cu_l));
	}
	// }
}

// copper/cu_lights.qc:204
Str cu_light_str (float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_str);
	float cu_bright;
	// float cu_bright = floor(cu_f * 12 + 0.5);
	cu_bright = qbi::floor ((cu_f * 12.0f) + 0.5f);
	// if (cu_bright <= 0 ) return "a";
	if (cu_bright <= 0.0f)
	{
		return qstr::a;
	}
	// if (cu_bright >= 12) return "m";
	if (cu_bright >= 12.0f)
	{
		return qstr::m;
	}
	// if (cu_bright == 1 ) return "b";
	if (cu_bright == 1.0f)
	{
		return qstr::b;
	}
	// if (cu_bright == 2 ) return "c";
	if (cu_bright == 2.0f)
	{
		return qstr::c;
	}
	// if (cu_bright == 3 ) return "d";
	if (cu_bright == 3.0f)
	{
		return qstr::d;
	}
	// if (cu_bright == 4 ) return "e";
	if (cu_bright == 4.0f)
	{
		return qstr::e;
	}
	// if (cu_bright == 5 ) return "f";
	if (cu_bright == 5.0f)
	{
		return qstr::f;
	}
	// if (cu_bright == 6 ) return "g";
	if (cu_bright == 6.0f)
	{
		return qstr::g;
	}
	// if (cu_bright == 7 ) return "h";
	if (cu_bright == 7.0f)
	{
		return qstr::h;
	}
	// if (cu_bright == 8 ) return "i";
	if (cu_bright == 8.0f)
	{
		return qstr::i;
	}
	// if (cu_bright == 9 ) return "j";
	if (cu_bright == 9.0f)
	{
		return qstr::j;
	}
	// if (cu_bright == 10) return "k";
	if (cu_bright == 10.0f)
	{
		return qstr::k;
	}
	// if (cu_bright == 11) return "l";
	if (cu_bright == 11.0f)
	{
		return qstr::l;
	}
	// return "a";
	return qstr::a;
}

// copper/cu_lights.qc:226
void cu_light_inc_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_inc_use);
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		// if (self.cu_cnt == self.count) return;
		if (self->cu_cnt == self->count)
		{
			return;
		}
		// self.cu_cnt = self.cu_cnt + 1;
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
		// else
		// if (self.cu_cnt == 0) return;
	}
	else
	{
		if (self->cu_cnt == 0.0f)
		{
			return;
		}
		// self.cu_cnt = self.cu_cnt - 1;
		self.set (&qfields::cu_cnt, self->cu_cnt - 1.0f);
		// lightstyle(self.style, cu_light_str(self.cu_cnt / self.count));
	}
	I (OFS_RETURN) = qc::cu_light_str (self->cu_cnt / self->count).id ();
	bi::lightstyle (self->style, Str (QI (F (OFS_RETURN))));
	// }
}

// copper/cu_lights.qc:242
void cu_light_message (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_message);
	// if (self.message != cu_string_null)
	if (QI (QCPP_SNE (self->message, G->cu_string_null)))
	{
		// if (self.cu_oldstyle > 11)
		if (self->cu_oldstyle > 11.0f)
		{
			// lightstyle(self.cu_oldstyle, self.message);
			bi::lightstyle (self->cu_oldstyle, self->message);
			// }
			return;
		}
		// else if (self.style > 11)
		if (self->style > 11.0f)
		{
			// lightstyle(self.style, self.message);
			bi::lightstyle (self->style, self->message);
			// }
			return;
		}
		// cu_dprint5("\bwarning:\b light at ", vtos(self.origin), " with message ", self.message, " but no style # set\n");
		qc::cu_dprint5 (qstr::light_at,
		                Str (QI (bi::vtos (self->origin).bits ())),
		                qstr::with_message,
		                self->message,
		                qstr::but_no_style_set_nl);
	}
	// }
}

// copper/cu_lights.qc:255
void cu_light_oldstyle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_oldstyle);
	// if (self.style >= 32)
	if (self->style >= 32.0f)
	{
		// if (self.count > 0)
		if (self->count > 0.0f)
		{
			// self.use = cu_light_inc_use;
			self.set (&qfields::use, G->cu_light_inc_use);
			// if (self.spawnflags & cu_START_OFF)
			if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
			{
				// lightstyle(self.style, cu_light_off);
				bi::lightstyle (self->style, Str (G->cu_light_off));
				// self.cu_cnt = 0;
				self.set (&qfields::cu_cnt, 0.0f);
				// return;
				return;
			}
			// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
			I (OFS_RETURN) = qc::cu_GetLightStyle (self->cu_oldstyle).id ();
			bi::lightstyle (self->style, Str (QI (F (OFS_RETURN))));
			// self.cu_cnt = self.count;
			self.set (&qfields::cu_cnt, self->count);
			// return;
			return;
		}
		// self.use = cu_light_use;
		self.set (&qfields::use, G->cu_light_use);
		// if (self.spawnflags & cu_START_OFF)
		if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
		{
			// lightstyle(self.style, cu_light_off);
			bi::lightstyle (self->style, Str (G->cu_light_off));
			// }
			return;
		}
		// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
		I (OFS_RETURN) = qc::cu_GetLightStyle (self->cu_oldstyle).id ();
		bi::lightstyle (self->style, Str (QI (F (OFS_RETURN))));
	}
	// }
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
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_light_message();
	qc::cu_light_message (self);
	// if (self.targetname == cu_string_null && !self.impulse)
	t0 = QI (QCPP_SEQ (self->targetname, G->cu_string_null));
	if (t0)
	{
		t1 = !self->impulse;
	}
	if (QF (t0) && t1)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// cu_light_oldstyle();
	qc::cu_light_oldstyle (self);
	// }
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
	// if (self.style >= 32)
	if (self->style >= 32.0f)
	{
		// self.use = cu_light_use;
		self.set (&qfields::use, G->cu_light_use);
		// if (self.spawnflags & cu_START_OFF)
		if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
		{
			// lightstyle(self.style, "a");
			bi::lightstyle (self->style, qstr::a);
			// else
			// lightstyle(self.style, "m");
		}
		else
		{
			bi::lightstyle (self->style, qstr::m);
			// precache_sound ("ambience/fl_hum1.wav");
		}
	}
	bi::precache_sound (qstr::ambience_fl_hum1_wav);
	// ambientsound (self.origin, "ambience/fl_hum1.wav", 0.5, cu_ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambience_fl_hum1_wav, 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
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
	// if (!self.style)
	if (!QI (self->style))
	{
		// self.style = 10;
		self.set (&qfields::style, 10.0f);
	}
	// precache_sound ("ambience/buzz1.wav");
	bi::precache_sound (qstr::ambience_buzz1_wav);
	// ambientsound (self.origin, "ambience/buzz1.wav", 0.5, cu_ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambience_buzz1_wav, 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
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
	// precache_model ("progs/s_light.spr");
	bi::precache_model (qstr::progs_s_light_spr);
	// setmodel (self, "progs/s_light.spr");
	bi::setmodel (self, qstr::progs_s_light_spr);
	// makestatic (self);
	bi::makestatic (self);
	// }
}

// copper/cu_lights.qc:480
void cu_FireAmbient (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FireAmbient);
	// if (self.spawnflags & 2) return; // silent spawnflag
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		return;
	}
	// precache_sound ("ambience/fire1.wav");
	bi::precache_sound (qstr::ambience_fire1_wav);
	// ambientsound (self.origin, "ambience/fire1.wav", 0.5, cu_ATTN_STATIC);
	bi::ambientsound (self->origin, qstr::ambience_fire1_wav, 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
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
	// precache_model ("progs/flame.mdl");
	I (OFS_PARM0) = qstr::progs_flame_mdl.id ();
	QCPP_BUILTIN (807872, 1, 19); // precache_model
	// setmodel (self, "progs/flame.mdl");
	I (OFS_PARM0) = self.ofs ();
	I (OFS_PARM1) = qstr::progs_flame_mdl.id ();
	QCPP_BUILTIN (807875, 2, 4); // setmodel
	// cu_FireAmbient ();
	QCPP_CALL (807876, 0, qct::cu_FireAmbient);
	// makestatic (self);
	I (OFS_PARM0) = self.ofs ();
	QCPP_BUILTIN (807878, 1, 47); // makestatic
	// }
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
	// precache_model ("progs/flame2.mdl");
	bi::precache_model (qstr::progs_flame2_mdl);
	// setmodel (self, "progs/flame2.mdl");
	bi::setmodel (self, qstr::progs_flame2_mdl);
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// cu_FireAmbient ();
	qc::cu_FireAmbient (self);
	// makestatic (self);
	bi::makestatic (self);
	// }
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
	// precache_model ("progs/flame2.mdl");
	I (OFS_PARM0) = qstr::progs_flame2_mdl.id ();
	QCPP_BUILTIN (807892, 1, 19); // precache_model
	// setmodel (self, "progs/flame2.mdl");
	I (OFS_PARM0) = self.ofs ();
	I (OFS_PARM1) = qstr::progs_flame2_mdl.id ();
	QCPP_BUILTIN (807895, 2, 4); // setmodel
	// cu_FireAmbient ();
	QCPP_CALL (807896, 0, qct::cu_FireAmbient);
	// makestatic (self);
	I (OFS_PARM0) = self.ofs ();
	QCPP_BUILTIN (807898, 1, 47); // makestatic
	// }
}

/*cu:QUAKED light_flame_small_white (1 1 0) (-4 -4 -12) (4 4 20)
Same as light_flame_small_yellow. Use that one.
*/
// copper/cu_lights.qc:655
void cu_light_flame_small_white ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_flame_small_white);
	// cu_light_flame_small_yellow();
	QCPP_CALL (807900, 0, qct::cu_light_flame_small_yellow);
	// }
}

// copper/cu_lights.qc:662
void cu_light_candle_bob (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_bob);
	glm::vec3 v0;
	// self.dest = cu_func_bobbing_pos(time / self.speed + self.delay);
	QSETV (OFS_RETURN, qc::cu_func_bobbing_pos (self, (G->time / self->speed) + self->delay));
	self.set (&qfields::dest, QV (OFS_RETURN));
	// self.velocity = (self.dest - self.origin) / self.cu_length;
	v0 = (self->dest - self->origin) * (1.0f / self->cu_length);
	self.set (&qfields::velocity, v0);
	// self.nextthink = time + self.cu_length;
	self.set (&qfields::nextthink, G->time + self->cu_length);
	// }
}

// copper/cu_lights.qc:669
float cu_light_candle_check_bob (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_check_bob);
	float t0, t1, t2;
	glm::vec3 v0;
	// if (!(self.spawnflags & 4)) return cu_FALSE;
	if (!QI ((float)((int)self->spawnflags & (int)4.0f)))
	{
		return 0.0f;
	}
	// self.delay = random();
	F (OFS_RETURN) = qbi::random ();
	self.set (&qfields::delay, F (OFS_RETURN));
	// self.noise = ("misc/null.wav");
	self.set (&qfields::noise, qstr::misc_null_wav);
	// self.noise1 = ("misc/null.wav");
	self.set (&qfields::noise1, qstr::misc_null_wav);
	// if (!self.distance)
	if (!QI (self->distance))
	{
		// self.distance = 16;
		self.set (&qfields::distance, 16.0f);
	}
	// self.distance += 6 * cu_crandom();
	t0 = 6.0f * qc::cu_crandom ();
	t0 = self->distance + t0;
	self.set (&qfields::distance, t0);
	// if (!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 1;
		self.set (&qfields::speed, 1.0f);
	}
	// self.speed = (1 / self.speed) * (self.distance / (2 + random() + random()));
	t0 = 1.0f / self->speed;
	t1 = self->distance;
	t2 = 2.0f + qbi::random ();
	t2 = t2 + qbi::random ();
	t0 = t0 * (t1 / t2);
	self.set (&qfields::speed, t0);
	// self.wait = self.speed;
	t1 = QF (QCPP_ADDRESS (self, fld::wait, 807959));
	QCPP_STOREP (QI (t1), QI (self->speed));
	// self.movedir = '0 0 1';
	self.set (&qfields::movedir, glm::vec3 (0.0f, 0.0f, 1.0f));
	// if (!self.pos1 && !self.pos2)
	if (qvnot (self->pos1) && qvnot (self->pos2))
	{
		// self.pos1 = self.origin + self.distance * 0.5 * self.movedir;
		v0 = self->origin + ((self->distance * 0.5f) * self->movedir);
		self.set (&qfields::pos1, v0);
		// self.pos2 = self.origin - self.distance * 0.5 * self.movedir;
		v0 = self->origin - ((self->distance * 0.5f) * self->movedir);
		self.set (&qfields::pos2, v0);
	}
	// self.cu_length = cu_min(0.1, self.wait / 6);
	F (OFS_RETURN) = qc::cu_min (0.100000001f, self->wait / 6.0f);
	self.set (&qfields::cu_length, F (OFS_RETURN));
	// self.movetype = cu_MOVETYPE_NOCLIP;
	self.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	// self.think = cu_light_candle_bob;
	self.set (&qfields::think, G->cu_light_candle_bob);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// setorigin (self, cu_func_bobbing_pos(time / self.speed + self.delay));
	QSETV (OFS_RETURN, qc::cu_func_bobbing_pos (self, (G->time / self->speed) + self->delay));
	bi::setorigin (self, QV (OFS_RETURN));
	// return cu_TRUE;
	return 1.0f;
}

// copper/cu_lights.qc:705
void cu_light_candle_group_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group_off);
	int cu_c;
	// cu_c = self;
	cu_c = self.ofs ();
	// cu_c.frame = cu_not(cu_c.frame, 1);
	do
	{
		frame.loop ();
		F (OFS_RETURN) = qc::cu_not (E (cu_c)->frame, 1.0f);
		Ent (cu_c).set (&qfields::frame, F (OFS_RETURN));
		// cu_c = cu_c.cu_buddy;
		cu_c = E (cu_c)->cu_buddy.ofs ();
		// } while (cu_c != self && cu_c != world);
	} while ((cu_c != self.ofs ()) && (cu_c != G->world.ofs ()));
	// }
}

// copper/cu_lights.qc:715
void cu_light_candle_group_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group_on);
	int cu_c;
	// cu_c = self;
	cu_c = self.ofs ();
	// cu_c.frame |= 1;
	do
	{
		frame.loop ();
		Ent (cu_c).set (&qfields::frame, (float)((int)E (cu_c)->frame | (int)1.0f));
		// cu_c = cu_c.cu_buddy;
		cu_c = E (cu_c)->cu_buddy.ofs ();
		// } while (cu_c != self && cu_c != world);
	} while ((cu_c != self.ofs ()) && (cu_c != G->world.ofs ()));
	// }
}

// copper/cu_lights.qc:725
void cu_light_candle_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_use);
	// cu_light_use();
	qc::cu_light_use (self);
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)self->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		// cu_light_candle_group_off();
		qc::cu_light_candle_group_off (self);
		// }
		return;
	}
	// cu_light_candle_group_on();
	qc::cu_light_candle_group_on (self);
	// }
}

// copper/cu_lights.qc:737
void cu_light_candle_group (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group);
	int cu_c, cu_clast, cu_oh;
	// if (!self.cu_buddy)
	if (!self->cu_buddy)
	{
		// string cu_oh = self.targetname;
		cu_oh = self->targetname.id ();
		// cu_clast = cu_c = self;
		cu_c = self.ofs ();
		cu_clast = self.ofs ();
		// cu_c = find(cu_c, targetname, cu_oh);
		do
		{
			frame.loop ();
			cu_c = bi::find (Ent (cu_c), fld::targetname, Str (cu_oh)).ofs ();
			// if (cu_c.classname == "light_candle")
			if (QCPP_SEQ (E (cu_c)->classname, qstr::light_candle))
			{
				// cu_clast.cu_buddy = cu_c;
				Ent (cu_clast).set (&qfields::cu_buddy, Ent (cu_c));
				// cu_c.targetname = cu_string_null;
				Ent (cu_c).set (&qfields::targetname, G->cu_string_null);
				// cu_clast = cu_c;
				cu_clast = cu_c;
			}
			// } while (cu_c != world);
		} while (cu_c != G->world.ofs ());
		// self.targetname = cu_oh;
		self.set (&qfields::targetname, game::Str (cu_oh));
		// self.use = cu_light_candle_use;
		self.set (&qfields::use, G->cu_light_candle_use);
	}
	// cu_light_candle_check_bob();
	qc::cu_light_candle_check_bob (self);
	// }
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
	float t1 = F (87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!self.cu_width)
	if (!QI (self->cu_width))
	{
		// self.cu_width = 1 + floor(fabs((self.origin_x % 5) + (self.origin_y % 13) - self.origin_z) % 3);
		F (OFS_RETURN) = qc::mod (self->origin.x, 5.0f);
		t0 = F (OFS_RETURN);
		t0 = t0 + qc::mod (self->origin.y, 13.0f);
		t0 = 1.0f + qbi::floor (qc::mod (qbi::fabs (t0 - self->origin.z), 3.0f));
		t1 = QF (QCPP_ADDRESS (self, fld::cu_width, 808086));
		QCPP_STOREP (QI (t1), QI (t0));
	}
	// if (!self.height)
	if (!QI (self->height))
	{
		// self.height = 1 + floor(fabs((self.origin_x % 11) + (self.origin_y % 7) - self.origin_z) % 3);
		F (OFS_RETURN) = qc::mod (self->origin.x, 11.0f);
		t0 = F (OFS_RETURN);
		t0 = t0 + qc::mod (self->origin.y, 7.0f);
		t0 = 1.0f + qbi::floor (qc::mod (qbi::fabs (t0 - self->origin.z), 3.0f));
		t1 = QF (QCPP_ADDRESS (self, fld::height, 808107));
		QCPP_STOREP (QI (t1), QI (t0));
	}
	// if (self.angles == cu_VEC_ORIGIN)
	if (qveq (self->angles, qk::VEC_ORIGIN))
	{
		// self.angles_y = floor(fabs((self.origin_x % 17) + (self.origin_y % 23) - self.origin_z) % 10) * 36;
		F (OFS_RETURN) = qc::mod (self->origin.x, 17.0f);
		t0 = F (OFS_RETURN);
		t0 = t0 + qc::mod (self->origin.y, 23.0f);
		t0 = qbi::floor (qc::mod (qbi::fabs (t0 - self->origin.z), 10.0f)) * 36.0f;
		t1 = QF (QCPP_ADDRESS (self, fld::angles_y, 808129));
		QCPP_STOREP (QI (t1), QI (t0));
	}
	// if (self.height == 1)
	switch (qcpp_case (self->height))
	{
		case 1:
			// self.model = "progs/candle1.mdl";
			self.set (&qfields::model, qstr::progs_candle1_mdl);
			// else if (self.height == 2)
			break;
		case 2:
			// self.model = "progs/candle2.mdl";
			self.set (&qfields::model, qstr::progs_candle2_mdl);
			// else if (self.height == 3)
			break;
		case 3:
			// self.model = "progs/candle3.mdl";
			self.set (&qfields::model, qstr::progs_candle3_mdl);
			break;
	}
	// precache_model2(self.model);
	bi::precache_model2 (self->model);
	// setmodel(self,self.model);
	bi::setmodel (self, self->model);
	// if (self.cu_width == 1)
	switch (qcpp_case (self->cu_width))
	{
		case 1:
			// self.frame = 4;
			self.set (&qfields::frame, 4.0f);
			// else if (self.cu_width == 2)
			break;
		case 2:
			// self.frame = 0;
			self.set (&qfields::frame, 0.0f);
			// else if (self.cu_width == 3)
			break;
		case 3:
			// self.frame = 2;
			self.set (&qfields::frame, 2.0f);
			break;
	}
	// if (!(self.spawnflags & cu_START_OFF))
	if (!QI ((float)((int)self->spawnflags & (int)qk::START_OFF)))
	{
		// self.frame += 1;
		t1 = QF (QCPP_ADDRESS (self, fld::frame, 808175));
		QCPP_STOREP (QI (t1), QI (self->frame + 1.0f));
	}
	// cu_light_message();
	qc::cu_light_message (self);
	// if (self.targetname != cu_string_null || self.style >= 32)
	t0 = QCPP_SNE (self->targetname, G->cu_string_null);
	if (!QI (t0))
	{
		t1 = self->style >= 32.0f;
	}
	if (t0 || t1)
	{
		// cu_light_oldstyle();
		qc::cu_light_oldstyle (self);
		// self.think = cu_light_candle_group;
		self.set (&qfields::think, G->cu_light_candle_group);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// if (!cu_light_candle_check_bob())
	t0 = qc::cu_light_candle_check_bob (self);
	if (!QI (t0))
	{
		// makestatic(self);
		bi::makestatic (self);
	}
	// }
}

// copper/cu_lights.qc:844
Str cu_target_lightstyle_next (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle_next);
	int cu_tls;
	// if (self.owner) cu_tls = self.owner;
	if (self->owner)
	{
		cu_tls = self->owner.ofs ();
		// else cu_tls = self;
	}
	else
	{
		cu_tls = self.ofs ();
		// if (cu_tls.state == 0)
	}
	if (E (cu_tls)->state == 0.0f)
	{
		// if (cu_tls.noise == cu_string_null)
		if (QCPP_SEQ (E (cu_tls)->noise, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
			// return cu_tls.message;
		}
		return E (cu_tls)->message;
	}
	// else if (cu_tls.state == 1)
	if (E (cu_tls)->state == 1.0f)
	{
		// if (cu_tls.noise1 == cu_string_null)
		if (QCPP_SEQ (E (cu_tls)->noise1, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
			// return cu_tls.noise;
		}
		return E (cu_tls)->noise;
	}
	// else if (cu_tls.state == 2)
	if (E (cu_tls)->state == 2.0f)
	{
		// if (cu_tls.noise2 == cu_string_null)
		if (QCPP_SEQ (E (cu_tls)->noise2, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
			// return cu_tls.noise1;
		}
		return E (cu_tls)->noise1;
	}
	// else if (cu_tls.state == 3)
	if (E (cu_tls)->state == 3.0f)
	{
		// if (cu_tls.noise3 == cu_string_null)
		if (QCPP_SEQ (E (cu_tls)->noise3, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
			// return cu_tls.noise2;
		}
		return E (cu_tls)->noise2;
	}
	// else if (cu_tls.state == 4)
	if (E (cu_tls)->state == 4.0f)
	{
		// if (cu_tls.noise4 == cu_string_null)
		if (QCPP_SEQ (E (cu_tls)->noise4, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E (cu_tls)->state + 1.0f);
			// return cu_tls.noise3;
		}
		return E (cu_tls)->noise3;
	}
	// else if (cu_tls.state == 5)
	if (E (cu_tls)->state == 5.0f)
	{
		// cu_tls.state = 0;
		Ent (cu_tls).set (&qfields::state, 0.0f);
		// return cu_tls.noise4;
		return E (cu_tls)->noise4;
	}
	// return cu_tls.message;
	return E (cu_tls)->message;
}

// copper/cu_lights.qc:898
void cu_lightstyle_switch (Ent cu_l, Str cu_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lightstyle_switch);
	// if (cu_l.style)
	if (E (cu_l)->style != 0.0f)
	{
		// lightstyle(cu_l.style, cu_st);
		bi::lightstyle (E (cu_l)->style, cu_st);
	}
	// if (cu_l.cu_switchshadstyle)
	if (E (cu_l)->cu_switchshadstyle != 0.0f)
	{
		// lightstyle(cu_l.cu_switchshadstyle, cu_st);
		bi::lightstyle (E (cu_l)->cu_switchshadstyle, cu_st);
	}
	// }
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
	// string cu_newstyle = cu_target_lightstyle_next();
	cu_newstyle = qc::cu_target_lightstyle_next (self).id ();
	// if (self.style)
	if (self->style != 0.0f)
	{
		// cu_st = cu_zeroconvert(self.style);
		cu_st = qc::cu_zeroconvert (self->style);
		// lightstyle(cu_st, cu_newstyle);
		bi::lightstyle (cu_st, Str (cu_newstyle));
		// return;
		return;
	}
	// if (self.target != cu_string_null)
	if (QI (QCPP_SNE (self->target, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world.ofs ();
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
	s808316:
		frame.loop ();
		t0 = E (cu_l)->style == 0.0f;
		if (QI (t0))
		{
			t1 = E (cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.target);
			cu_l = bi::find (Ent (cu_l), fld::targetname, self->target).ofs ();
			// if (cu_l == world)
			if (!(cu_l == G->world.ofs ()))
				goto s808316;
			// cu_dprint3("target_lightstyle couldn't find target ", self.target, "\n");
			qc::cu_dprint3 (qstr::target_lightstyle_couldn_t_find_target, self->target, qstr::nl);
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch (Ent (cu_l), Str (cu_newstyle));
	}
	// if (self.cu_target2 != cu_string_null)
	if (QI (QCPP_SNE (self->cu_target2, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world.ofs ();
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
	s808344:
		frame.loop ();
		t0 = E (cu_l)->style == 0.0f;
		if (QI (t0))
		{
			t1 = E (cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target2);
			cu_l = bi::find (Ent (cu_l), fld::targetname, self->cu_target2).ofs ();
			// if (cu_l == world)
			if (!(cu_l == G->world.ofs ()))
				goto s808344;
			// cu_dprint3("target_lightstyle couldn't find target2 ", self.target, "\n");
			qc::cu_dprint3 (qstr::target_lightstyle_couldn_t_find_target2, self->target, qstr::nl);
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch (Ent (cu_l), Str (cu_newstyle));
	}
	// if (self.cu_target3 != cu_string_null)
	if (QI (QCPP_SNE (self->cu_target3, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world.ofs ();
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
	s808372:
		frame.loop ();
		t0 = E (cu_l)->style == 0.0f;
		if (QI (t0))
		{
			t1 = E (cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target3);
			cu_l = bi::find (Ent (cu_l), fld::targetname, self->cu_target3).ofs ();
			// if (cu_l == world)
			if (!(cu_l == G->world.ofs ()))
				goto s808372;
			// cu_dprint3("target_lightstyle couldn't find target3 ", self.target, "\n");
			qc::cu_dprint3 (qstr::target_lightstyle_couldn_t_find_target3, self->target, qstr::nl);
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch (Ent (cu_l), Str (cu_newstyle));
	}
	// if (self.cu_target4 != cu_string_null)
	if (QI (QCPP_SNE (self->cu_target4, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world.ofs ();
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
	s808400:
		frame.loop ();
		t0 = E (cu_l)->style == 0.0f;
		if (QI (t0))
		{
			t1 = E (cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target4);
			cu_l = bi::find (Ent (cu_l), fld::targetname, self->cu_target4).ofs ();
			// if (cu_l == world)
			if (!(cu_l == G->world.ofs ()))
				goto s808400;
			// cu_dprint3("target_lightstyle couldn't find target4 ", self.target, "\n");
			qc::cu_dprint3 (qstr::target_lightstyle_couldn_t_find_target4, self->target, qstr::nl);
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch (Ent (cu_l), Str (cu_newstyle));
	}
	// }
}

// copper/cu_lights.qc:979
void cu_target_lightstyle_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle_use);
	int cu_tls;
	// if (self.delay)
	if (self->delay != 0.0f)
	{
		// cu_tls = spawn();
		cu_tls = bi::spawn ().ofs ();
		// cu_tls.think = cu_target_lightstyle_go;
		Ent (cu_tls).set (&qfields::think, G->cu_target_lightstyle_go);
		// cu_tls.nextthink = time + self.delay;
		Ent (cu_tls).set (&qfields::nextthink, G->time + self->delay);
		// cu_SUB_CopyTargets(cu_tls);
		qc::cu_SUB_CopyTargets (self, Ent (cu_tls));
		// cu_tls.style = self.style;
		Ent (cu_tls).set (&qfields::style, self->style);
		// cu_tls.owner = self;
		Ent (cu_tls).set (&qfields::owner, self);
		// else
		// cu_target_lightstyle_go();
	}
	else
	{
		qc::cu_target_lightstyle_go (self);
		// cu_playercount_convert(count);
	}
	qc::cu_playercount_convert (self, fld::count);
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// self.count -= 1;
		self.set (&qfields::count, self->count - 1.0f);
		// if (self.count == 0)
		if (self->count == 0.0f)
		{
			// remove(self);
			bi::remove (self);
		}
		// }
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
	float t0, t1;
	// if (!cu_SUB_ShouldSpawn())
	t0 = qc::cu_SUB_ShouldSpawn (self);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if (self.message == cu_string_null)
	if (QCPP_SEQ (self->message, G->cu_string_null))
	{
		// self.message = "azam"; // suitably garish accidental default
		self.set (&qfields::message, qstr::azam);
	}
	// self.use = cu_target_lightstyle_use;
	self.set (&qfields::use, G->cu_target_lightstyle_use);
	// if (self.spawnflags & 1 || self.targetname == cu_string_null)
	t0 = (float)((int)self->spawnflags & (int)1.0f);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = QCPP_SEQ (self->targetname, G->cu_string_null);
	}
	if (t0 || t1)
	{
		// self.think = cu_target_lightstyle_go;
		self.set (&qfields::think, G->cu_target_lightstyle_go);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_GetLightStyle ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_GetLightStyle (F (OFS_PARM0)).id ();
}
void cu_InitLightStyles ()
{
	float* const qg = qcvm->globals;
	qc::cu_InitLightStyles ();
	QCPP_DONEG ();
}
void cu_light_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_use (game::self ());
	QCPP_DONEG ();
}
void cu_bmodel_lightstyle ()
{
	float* const qg = qcvm->globals;
	qc::cu_bmodel_lightstyle (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_light_str ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_light_str (F (OFS_PARM0)).id ();
}
void cu_light_inc_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_inc_use (game::self ());
	QCPP_DONEG ();
}
void cu_light_message ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_message (game::self ());
	QCPP_DONEG ();
}
void cu_light_oldstyle ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_oldstyle (game::self ());
	QCPP_DONEG ();
}
void cu_light ()
{
	float* const qg = qcvm->globals;
	qc::cu_light (game::self ());
	QCPP_DONEG ();
}
void cu_light_fluoro ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_fluoro (game::self ());
	QCPP_DONEG ();
}
void cu_light_fluorospark ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_fluorospark (game::self ());
	QCPP_DONEG ();
}
void cu_light_globe ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_globe (game::self ());
	QCPP_DONEG ();
}
void cu_FireAmbient ()
{
	float* const qg = qcvm->globals;
	qc::cu_FireAmbient (game::self ());
	QCPP_DONEG ();
}
void cu_light_torch_small_walltorch ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_torch_small_walltorch (game::self ());
	QCPP_DONEG ();
}
void cu_light_flame_large_yellow ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_flame_large_yellow (game::self ());
	QCPP_DONEG ();
}
void cu_light_flame_small_yellow ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_flame_small_yellow (game::self ());
	QCPP_DONEG ();
}
void cu_light_flame_small_white ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_flame_small_white ();
	QCPP_DONEG ();
}
void cu_light_candle_bob ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_candle_bob (game::self ());
	QCPP_DONEG ();
}
void cu_light_candle_check_bob ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_light_candle_check_bob (game::self ());
}
void cu_light_candle_group_off ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_candle_group_off (game::self ());
	QCPP_DONEG ();
}
void cu_light_candle_group_on ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_candle_group_on (game::self ());
	QCPP_DONEG ();
}
void cu_light_candle_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_candle_use (game::self ());
	QCPP_DONEG ();
}
void cu_light_candle_group ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_candle_group (game::self ());
	QCPP_DONEG ();
}
void cu_light_candle ()
{
	float* const qg = qcvm->globals;
	qc::cu_light_candle (game::self ());
	QCPP_DONEG ();
}
void cu_target_lightstyle_next ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::cu_target_lightstyle_next (game::self ()).id ();
}
void cu_lightstyle_switch ()
{
	float* const qg = qcvm->globals;
	qc::cu_lightstyle_switch (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void cu_target_lightstyle_go ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_lightstyle_go (game::self ());
	QCPP_DONEG ();
}
void cu_target_lightstyle_use ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_lightstyle_use (game::self ());
	QCPP_DONEG ();
}
void cu_target_lightstyle ()
{
	float* const qg = qcvm->globals;
	qc::cu_target_lightstyle (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
