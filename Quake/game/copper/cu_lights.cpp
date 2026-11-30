// cu_lights.cpp -- the game code of QuakeC's copper/cu_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr int lightstyle = 31;
constexpr int vtos = 24;
constexpr int remove = 14;
constexpr int precache_sound = 18;
constexpr int ambientsound = 50;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int makestatic = 47;
constexpr int setorigin = 3;
constexpr int find = 17;
constexpr int precache_model2 = 51;
constexpr int spawn = 13;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_lights.qc:100
int cu_GetLightStyle (float cu_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_GetLightStyle, 2);
	// if (cu_st == 1) return cu_light1;
	if (cu_st == 1.0f)
	{
		return G->cu_light1;
	}
	// if (cu_st == 2) return cu_light2;
	if (cu_st == 2.0f)
	{
		return G->cu_light2;
	}
	// if (cu_st == 3) return cu_light3;
	if (cu_st == 3.0f)
	{
		return G->cu_light3;
	}
	// if (cu_st == 4) return cu_light4;
	if (cu_st == 4.0f)
	{
		return G->cu_light4;
	}
	// if (cu_st == 5) return cu_light5;
	if (cu_st == 5.0f)
	{
		return G->cu_light5;
	}
	// if (cu_st == 6) return cu_light6;
	if (cu_st == 6.0f)
	{
		return G->cu_light6;
	}
	// if (cu_st == 7) return cu_light7;
	if (cu_st == 7.0f)
	{
		return G->cu_light7;
	}
	// if (cu_st == 8) return cu_light8;
	if (cu_st == 8.0f)
	{
		return G->cu_light8;
	}
	// if (cu_st == 9) return cu_light9;
	if (cu_st == 9.0f)
	{
		return G->cu_light9;
	}
	// if (cu_st == 10) return cu_light10;
	if (cu_st == 10.0f)
	{
		return G->cu_light10;
	}
	// if (cu_st == 11) return cu_light11;
	if (cu_st == 11.0f)
	{
		return G->cu_light11;
	}
	// if (cu_icantsee)
	if (G->cu_icantsee != 0.0f)
	{
		// return "z";
		return QSTR(55421, "z");
	}
	// return cu_light0;
	return G->cu_light0;
}

// copper/cu_lights.qc:126
void cu_InitLightStyles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_InitLightStyles, 3);
	// lightstyle(0, cu_light0);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = G->cu_light0;
	QCPP_BUILTIN(807549, 2, 31); // lightstyle
	// lightstyle(1, cu_light1);
	F(OFS_PARM0) = 1.0f;
	I(OFS_PARM1) = G->cu_light1;
	QCPP_BUILTIN(807552, 2, 31); // lightstyle
	// lightstyle(2, cu_light2);
	F(OFS_PARM0) = 2.0f;
	I(OFS_PARM1) = G->cu_light2;
	QCPP_BUILTIN(807555, 2, 31); // lightstyle
	// lightstyle(3, cu_light3);
	F(OFS_PARM0) = 3.0f;
	I(OFS_PARM1) = G->cu_light3;
	QCPP_BUILTIN(807558, 2, 31); // lightstyle
	// lightstyle(4, cu_light4);
	F(OFS_PARM0) = 4.0f;
	I(OFS_PARM1) = G->cu_light4;
	QCPP_BUILTIN(807561, 2, 31); // lightstyle
	// lightstyle(5, cu_light5);
	F(OFS_PARM0) = 5.0f;
	I(OFS_PARM1) = G->cu_light5;
	QCPP_BUILTIN(807564, 2, 31); // lightstyle
	// lightstyle(6, cu_light6);
	F(OFS_PARM0) = 6.0f;
	I(OFS_PARM1) = G->cu_light6;
	QCPP_BUILTIN(807567, 2, 31); // lightstyle
	// lightstyle(7, cu_light7);
	F(OFS_PARM0) = 7.0f;
	I(OFS_PARM1) = G->cu_light7;
	QCPP_BUILTIN(807570, 2, 31); // lightstyle
	// lightstyle(8, cu_light8);
	F(OFS_PARM0) = 8.0f;
	I(OFS_PARM1) = G->cu_light8;
	QCPP_BUILTIN(807573, 2, 31); // lightstyle
	// lightstyle(9, cu_light9);
	F(OFS_PARM0) = 9.0f;
	I(OFS_PARM1) = G->cu_light9;
	QCPP_BUILTIN(807576, 2, 31); // lightstyle
	// lightstyle(10, cu_light10);
	F(OFS_PARM0) = 10.0f;
	I(OFS_PARM1) = G->cu_light10;
	QCPP_BUILTIN(807579, 2, 31); // lightstyle
	// lightstyle(11, cu_light11);
	F(OFS_PARM0) = 11.0f;
	I(OFS_PARM1) = G->cu_light11;
	QCPP_BUILTIN(807582, 2, 31); // lightstyle
	// }
}

// copper/cu_lights.qc:152
void cu_light_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_use, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.message != cu_string_null)
		if (QI(QCPP_SNE(self->message, G->cu_string_null)))
		{
			// lightstyle(self.style, self.message);
			QBUILTIN(qb::lightstyle, self->style, self->message.bits ());
			// else
			// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
		}
		else
		{
			I(OFS_RETURN) = qc::cu_GetLightStyle(self->cu_oldstyle);
			QBUILTIN(qb::lightstyle, self->style, F(OFS_RETURN));
			// self.spawnflags = self.spawnflags - cu_START_OFF;
		}
		self.set (&qfields::spawnflags, self->spawnflags - G->TRUE_);
		// }
		return;
	}
	// lightstyle(self.style, cu_light_off);
	QBUILTIN(qb::lightstyle, self->style, G->cu_light_off);
	// self.spawnflags = self.spawnflags | cu_START_OFF;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
	// }
}

// copper/cu_lights.qc:172
void cu_bmodel_lightstyle (int cu_b, float cu_opacity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bmodel_lightstyle, 2);
	float cu_a, cu_f;
	int cu_l;
	// if (cu_sandyMadeThis) return;
	if (G->cu_sandyMadeThis != 0.0f)
	{
		return;
	}
	// if (!cu_b.style && !cu_b.cu_switchshadstyle) return;
	if (!E(cu_b)->style && !E(cu_b)->cu_switchshadstyle)
	{
		return;
	}
	// float cu_a = cu_zeroconvertdefault(cu_b.alpha, 1);
	cu_a = qc::cu_zeroconvertdefault(E(cu_b)->alpha, 1.0f);
	// if (cu_opacity == 0) cu_b.cu_alpha2 = -1;
	if (cu_opacity == 0.0f)
	{
		Ent (cu_b).set (&qfields::cu_alpha2, -1.0f);
		// else cu_b.cu_alpha2 = cu_opacity;
	}
	else
	{
		Ent (cu_b).set (&qfields::cu_alpha2, cu_opacity);
		// if (cu_b.cu_customflags & cu_CFL_INVLIGHT)
	}
	if ((float)((int)E(cu_b)->cu_customflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_opacity = 1 - cu_opacity;
		cu_opacity = 1.0f - cu_opacity;
	}
	// cu_f = 1 - cu_opacity * cu_a;
	cu_f = 1.0f - (cu_opacity * cu_a);
	// string cu_l = cu_light_str(cu_f);
	cu_l = qc::cu_light_str(cu_f);
	// if (cu_b.style)
	if (E(cu_b)->style != 0.0f)
	{
		// lightstyle(cu_b.style, cu_l);
		QBUILTIN(qb::lightstyle, E(cu_b)->style, cu_l);
	}
	// if (cu_b.cu_switchshadstyle)
	if (E(cu_b)->cu_switchshadstyle != 0.0f)
	{
		// lightstyle(cu_b.cu_switchshadstyle, cu_l);
		QBUILTIN(qb::lightstyle, E(cu_b)->cu_switchshadstyle, cu_l);
	}
	// }
}

// copper/cu_lights.qc:204
int cu_light_str (float cu_f)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_str, 3);
	float cu_bright;
	// float cu_bright = floor(cu_f * 12 + 0.5);
	cu_bright = qbi::floor((cu_f * 12.0f) + 0.5f);
	// if (cu_bright <= 0 ) return "a";
	if (cu_bright <= 0.0f)
	{
		return QSTR(55407, "a");
	}
	// if (cu_bright >= 12) return "m";
	if (cu_bright >= 12.0f)
	{
		return QSTR(55419, "m");
	}
	// if (cu_bright == 1 ) return "b";
	if (cu_bright == 1.0f)
	{
		return QSTR(55408, "b");
	}
	// if (cu_bright == 2 ) return "c";
	if (cu_bright == 2.0f)
	{
		return QSTR(55409, "c");
	}
	// if (cu_bright == 3 ) return "d";
	if (cu_bright == 3.0f)
	{
		return QSTR(55410, "d");
	}
	// if (cu_bright == 4 ) return "e";
	if (cu_bright == 4.0f)
	{
		return QSTR(55411, "e");
	}
	// if (cu_bright == 5 ) return "f";
	if (cu_bright == 5.0f)
	{
		return QSTR(55412, "f");
	}
	// if (cu_bright == 6 ) return "g";
	if (cu_bright == 6.0f)
	{
		return QSTR(55413, "g");
	}
	// if (cu_bright == 7 ) return "h";
	if (cu_bright == 7.0f)
	{
		return QSTR(55414, "h");
	}
	// if (cu_bright == 8 ) return "i";
	if (cu_bright == 8.0f)
	{
		return QSTR(55415, "i");
	}
	// if (cu_bright == 9 ) return "j";
	if (cu_bright == 9.0f)
	{
		return QSTR(55416, "j");
	}
	// if (cu_bright == 10) return "k";
	if (cu_bright == 10.0f)
	{
		return QSTR(55417, "k");
	}
	// if (cu_bright == 11) return "l";
	if (cu_bright == 11.0f)
	{
		return QSTR(55418, "l");
	}
	// return "a";
	return QSTR(55407, "a");
}

// copper/cu_lights.qc:226
void cu_light_inc_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_inc_use, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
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
	I(OFS_RETURN) = qc::cu_light_str(self->cu_cnt / self->count);
	QBUILTIN(qb::lightstyle, self->style, F(OFS_RETURN));
	// }
}

// copper/cu_lights.qc:242
void cu_light_message ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_message, 3);
	const Ent self = game::self ();
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(self->message, G->cu_string_null)))
	{
		// if (self.cu_oldstyle > 11)
		if (self->cu_oldstyle > 11.0f)
		{
			// lightstyle(self.cu_oldstyle, self.message);
			QBUILTIN(qb::lightstyle, self->cu_oldstyle, self->message.bits ());
			// }
			return;
		}
		// else if (self.style > 11)
		if (self->style > 11.0f)
		{
			// lightstyle(self.style, self.message);
			QBUILTIN(qb::lightstyle, self->style, self->message.bits ());
			// }
			return;
		}
		// cu_dprint5("\bwarning:\b light at ", vtos(self.origin), " with message ", self.message, " but no style # set\n");
		QBUILTIN(qb::vtos, self->origin);
		qc::cu_dprint5(QSTR(75990, "........ light at "), QI(F(OFS_RETURN)), QSTR(75991, " with message "), QI(self->message.bits ()), QSTR(75992, " but no style # set\n"));
	}
	// }
}

// copper/cu_lights.qc:255
void cu_light_oldstyle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_oldstyle, 3);
	const Ent self = game::self ();
	// if (self.style >= 32)
	if (self->style >= 32.0f)
	{
		// if (self.count > 0)
		if (self->count > 0.0f)
		{
			// self.use = cu_light_inc_use;
			self.set (&qfields::use, G->cu_light_inc_use);
			// if (self.spawnflags & cu_START_OFF)
			if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
			{
				// lightstyle(self.style, cu_light_off);
				QBUILTIN(qb::lightstyle, self->style, G->cu_light_off);
				// self.cu_cnt = 0;
				self.set (&qfields::cu_cnt, 0.0f);
				// return;
				return;
			}
			// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
			I(OFS_RETURN) = qc::cu_GetLightStyle(self->cu_oldstyle);
			QBUILTIN(qb::lightstyle, self->style, F(OFS_RETURN));
			// self.cu_cnt = self.count;
			self.set (&qfields::cu_cnt, self->count);
			// return;
			return;
		}
		// self.use = cu_light_use;
		self.set (&qfields::use, G->cu_light_use);
		// if (self.spawnflags & cu_START_OFF)
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// lightstyle(self.style, cu_light_off);
			QBUILTIN(qb::lightstyle, self->style, G->cu_light_off);
			// }
			return;
		}
		// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
		I(OFS_RETURN) = qc::cu_GetLightStyle(self->cu_oldstyle);
		QBUILTIN(qb::lightstyle, self->style, F(OFS_RETURN));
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
void cu_light ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light, 1);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_light_message();
	qc::cu_light_message();
	// if (self.targetname == cu_string_null && !self.impulse)
	t0 = QI(QCPP_SEQ(self->targetname, G->cu_string_null));
	if (t0)
	{
		t1 = !self->impulse;
	}
	if (QF(t0) && t1)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// cu_light_oldstyle();
	qc::cu_light_oldstyle();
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
void cu_light_fluoro ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_fluoro, 3);
	const Ent self = game::self ();
	// if (self.style >= 32)
	if (self->style >= 32.0f)
	{
		// self.use = cu_light_use;
		self.set (&qfields::use, G->cu_light_use);
		// if (self.spawnflags & cu_START_OFF)
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// lightstyle(self.style, "a");
			QBUILTIN(qb::lightstyle, self->style, QSTR(55407, "a"));
			// else
			// lightstyle(self.style, "m");
		}
		else
		{
			QBUILTIN(qb::lightstyle, self->style, QSTR(55419, "m"));
			// precache_sound ("ambience/fl_hum1.wav");
		}
	}
	QBUILTIN(qb::precache_sound, QSTR(56716, "ambience/fl_hum1.wav"));
	// ambientsound (self.origin, "ambience/fl_hum1.wav", 0.5, cu_ATTN_STATIC);
	QBUILTIN(qb::ambientsound, self->origin, QSTR(56716, "ambience/fl_hum1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
void cu_light_fluorospark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_fluorospark, 2);
	const Ent self = game::self ();
	// if (!self.style)
	if (!QI(self->style))
	{
		// self.style = 10;
		self.set (&qfields::style, 10.0f);
	}
	// precache_sound ("ambience/buzz1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56717, "ambience/buzz1.wav"));
	// ambientsound (self.origin, "ambience/buzz1.wav", 0.5, cu_ATTN_STATIC);
	QBUILTIN(qb::ambientsound, self->origin, QSTR(56717, "ambience/buzz1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
void cu_light_globe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_globe, 2);
	// precache_model ("progs/s_light.spr");
	I(OFS_PARM0) = QSTR(56718, "progs/s_light.spr");
	QCPP_BUILTIN(807851, 1, 19); // precache_model
	// setmodel (self, "progs/s_light.spr");
	I(OFS_PARM0) = G->self.ofs ();
	I(OFS_PARM1) = QSTR(56718, "progs/s_light.spr");
	QCPP_BUILTIN(807854, 2, 4); // setmodel
	// makestatic (self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(807856, 1, 47); // makestatic
	// }
}

// copper/cu_lights.qc:480
void cu_FireAmbient ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_FireAmbient, 4);
	const Ent self = game::self ();
	// if (self.spawnflags & 2) return; // silent spawnflag
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		return;
	}
	// precache_sound ("ambience/fire1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55271, "ambience/fire1.wav"));
	// ambientsound (self.origin, "ambience/fire1.wav", 0.5, cu_ATTN_STATIC);
	QBUILTIN(qb::ambientsound, self->origin, QSTR(55271, "ambience/fire1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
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
void cu_light_torch_small_walltorch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_torch_small_walltorch, 2);
	// precache_model ("progs/flame.mdl");
	I(OFS_PARM0) = QSTR(56719, "progs/flame.mdl");
	QCPP_BUILTIN(807872, 1, 19); // precache_model
	// setmodel (self, "progs/flame.mdl");
	I(OFS_PARM0) = G->self.ofs ();
	I(OFS_PARM1) = QSTR(56719, "progs/flame.mdl");
	QCPP_BUILTIN(807875, 2, 4); // setmodel
	// cu_FireAmbient ();
	QCPP_CALL(807876, 0, qct::cu_FireAmbient);
	// makestatic (self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(807878, 1, 47); // makestatic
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
void cu_light_flame_large_yellow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_flame_large_yellow, 2);
	const Ent self = game::self ();
	// precache_model ("progs/flame2.mdl");
	QBUILTIN(qb::precache_model, QSTR(55323, "progs/flame2.mdl"));
	// setmodel (self, "progs/flame2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55323, "progs/flame2.mdl"));
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// cu_FireAmbient ();
	qc::cu_FireAmbient();
	// makestatic (self);
	QBUILTIN(qb::makestatic, G->self);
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
void cu_light_flame_small_yellow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_flame_small_yellow, 2);
	// precache_model ("progs/flame2.mdl");
	I(OFS_PARM0) = QSTR(55323, "progs/flame2.mdl");
	QCPP_BUILTIN(807892, 1, 19); // precache_model
	// setmodel (self, "progs/flame2.mdl");
	I(OFS_PARM0) = G->self.ofs ();
	I(OFS_PARM1) = QSTR(55323, "progs/flame2.mdl");
	QCPP_BUILTIN(807895, 2, 4); // setmodel
	// cu_FireAmbient ();
	QCPP_CALL(807896, 0, qct::cu_FireAmbient);
	// makestatic (self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(807898, 1, 47); // makestatic
	// }
}

/*cu:QUAKED light_flame_small_white (1 1 0) (-4 -4 -12) (4 4 20)
Same as light_flame_small_yellow. Use that one.
*/
// copper/cu_lights.qc:655
void cu_light_flame_small_white ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_flame_small_white, 1);
	// cu_light_flame_small_yellow();
	QCPP_CALL(807900, 0, qct::cu_light_flame_small_yellow);
	// }
}

// copper/cu_lights.qc:662
void cu_light_candle_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_bob, 5);
	const Ent self = game::self ();
	glm::vec3 v0;
	// self.dest = cu_func_bobbing_pos(time / self.speed + self.delay);
	QSETV(OFS_RETURN, qc::cu_func_bobbing_pos((G->time / self->speed) + self->delay));
	self.set (&qfields::dest, QV(OFS_RETURN));
	// self.velocity = (self.dest - self.origin) / self.cu_length;
	v0 = (self->dest - self->origin) * (1.0f / self->cu_length);
	self.set (&qfields::velocity, v0);
	// self.nextthink = time + self.cu_length;
	self.set (&qfields::nextthink, G->time + self->cu_length);
	// }
}

// copper/cu_lights.qc:669
float cu_light_candle_check_bob ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_check_bob, 3);
	const Ent self = game::self ();
	float t0, t1, t2;
	glm::vec3 v0;
	// if (!(self.spawnflags & 4)) return cu_FALSE;
	if (!QI((float)((int)self->spawnflags & (int)4.0f)))
	{
		return 0.0f;
	}
	// self.delay = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::delay, F(OFS_RETURN));
	// self.noise = ("misc/null.wav");
	self.set (&qfields::noise, game::Str (QSTR(54326, "misc/null.wav")));
	// self.noise1 = ("misc/null.wav");
	self.set (&qfields::noise1, game::Str (QSTR(54326, "misc/null.wav")));
	// if (!self.distance)
	if (!QI(self->distance))
	{
		// self.distance = 16;
		self.set (&qfields::distance, 16.0f);
	}
	// self.distance += 6 * cu_crandom();
	t0 = 6.0f * qc::cu_crandom();
	t0 = self->distance + t0;
	self.set (&qfields::distance, t0);
	// if (!self.speed)
	if (!QI(self->speed))
	{
		// self.speed = 1;
		self.set (&qfields::speed, 1.0f);
	}
	// self.speed = (1 / self.speed) * (self.distance / (2 + random() + random()));
	t0 = 1.0f / self->speed;
	t1 = self->distance;
	t2 = 2.0f + qbi::random();
	t2 = t2 + qbi::random();
	t0 = t0 * (t1 / t2);
	self.set (&qfields::speed, t0);
	// self.wait = self.speed;
	t1 = QF(QCPP_ADDRESS(G->self, fld::wait, 807959));
	QCPP_STOREP(QI(t1), QI(self->speed));
	// self.movedir = '0 0 1';
	self.set (&qfields::movedir, glm::vec3(0.0f, 0.0f, 1.0f));
	// if (!self.pos1 && !self.pos2)
	if (qvnot(self->pos1) && qvnot(self->pos2))
	{
		// self.pos1 = self.origin + self.distance * 0.5 * self.movedir;
		v0 = self->origin + ((self->distance * 0.5f) * self->movedir);
		self.set (&qfields::pos1, v0);
		// self.pos2 = self.origin - self.distance * 0.5 * self.movedir;
		v0 = self->origin - ((self->distance * 0.5f) * self->movedir);
		self.set (&qfields::pos2, v0);
	}
	// self.cu_length = cu_min(0.1, self.wait / 6);
	F(OFS_RETURN) = qc::cu_min(0.100000001f, self->wait / 6.0f);
	self.set (&qfields::cu_length, F(OFS_RETURN));
	// self.movetype = cu_MOVETYPE_NOCLIP;
	self.set (&qfields::movetype, G->FL_CLIENT_);
	// self.think = cu_light_candle_bob;
	self.set (&qfields::think, G->cu_light_candle_bob);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// setorigin (self, cu_func_bobbing_pos(time / self.speed + self.delay));
	QSETV(OFS_RETURN, qc::cu_func_bobbing_pos((G->time / self->speed) + self->delay));
	QBUILTIN(qb::setorigin, G->self, QV(OFS_RETURN));
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_lights.qc:705
void cu_light_candle_group_off ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group_off, 1);
	int cu_c;
	// cu_c = self;
	cu_c = G->self.ofs ();
	// cu_c.frame = cu_not(cu_c.frame, 1);
s808010:
	frame.loop (3);
	F(OFS_RETURN) = qc::cu_not(E(cu_c)->frame, 1.0f);
	Ent (cu_c).set (&qfields::frame, F(OFS_RETURN));
	// cu_c = cu_c.cu_buddy;
	cu_c = E(cu_c)->cu_buddy.ofs ();
	// } while (cu_c != self && cu_c != world);
	if ((cu_c != G->self.ofs ()) && (cu_c != G->world.ofs ())) goto s808010;
	// }
}

// copper/cu_lights.qc:715
void cu_light_candle_group_on ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group_on, 1);
	int cu_c;
	// cu_c = self;
	cu_c = G->self.ofs ();
	// cu_c.frame |= 1;
s808022:
	frame.loop (9);
	Ent (cu_c).set (&qfields::frame, (float)((int)E(cu_c)->frame | (int)1.0f));
	// cu_c = cu_c.cu_buddy;
	cu_c = E(cu_c)->cu_buddy.ofs ();
	// } while (cu_c != self && cu_c != world);
	if ((cu_c != G->self.ofs ()) && (cu_c != G->world.ofs ())) goto s808022;
	// }
}

// copper/cu_lights.qc:725
void cu_light_candle_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_use, 1);
	const Ent self = game::self ();
	// cu_light_use();
	qc::cu_light_use();
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_light_candle_group_off();
		qc::cu_light_candle_group_off();
		// }
		return;
	}
	// cu_light_candle_group_on();
	qc::cu_light_candle_group_on();
	// }
}

// copper/cu_lights.qc:737
void cu_light_candle_group ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle_group, 2);
	const Ent self = game::self ();
	int cu_c, cu_clast, cu_oh;
	// if (!self.cu_buddy)
	if (!self->cu_buddy)
	{
		// string cu_oh = self.targetname;
		cu_oh = self->targetname.id ();
		// cu_clast = cu_c = self;
		cu_c = G->self.ofs ();
		cu_clast = G->self.ofs ();
		// cu_c = find(cu_c, targetname, cu_oh);
s808046:
		frame.loop (4);
		cu_c = QBUILTINI(qb::find, cu_c, fld::targetname, cu_oh);
		// if (cu_c.classname == "light_candle")
		if (QCPP_SEQ(E(cu_c)->classname, QSTR(75993, "light_candle")))
		{
			// cu_clast.cu_buddy = cu_c;
			Ent (cu_clast).set (&qfields::cu_buddy, Ent (cu_c));
			// cu_c.targetname = cu_string_null;
			Ent (cu_c).set (&qfields::targetname, G->cu_string_null);
			// cu_clast = cu_c;
			cu_clast = cu_c;
		}
		// } while (cu_c != world);
		if (cu_c != G->world.ofs ()) goto s808046;
		// self.targetname = cu_oh;
		self.set (&qfields::targetname, game::Str (cu_oh));
		// self.use = cu_light_candle_use;
		self.set (&qfields::use, G->cu_light_candle_use);
	}
	// cu_light_candle_check_bob();
	qc::cu_light_candle_check_bob();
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
void cu_light_candle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_light_candle, 2);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!self.cu_width)
	if (!QI(self->cu_width))
	{
		// self.cu_width = 1 + floor(fabs((self.origin_x % 5) + (self.origin_y % 13) - self.origin_z) % 3);
		F(OFS_RETURN) = qc::mod(self->origin.x, 5.0f);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::mod(self->origin.y, 13.0f);
		t0 = 1.0f + qbi::floor(qc::mod(qbi::fabs(t0 - self->origin.z), 3.0f));
		t1 = QF(QCPP_ADDRESS(G->self, fld::cu_width, 808086));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// if (!self.height)
	if (!QI(self->height))
	{
		// self.height = 1 + floor(fabs((self.origin_x % 11) + (self.origin_y % 7) - self.origin_z) % 3);
		F(OFS_RETURN) = qc::mod(self->origin.x, 11.0f);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::mod(self->origin.y, 7.0f);
		t0 = 1.0f + qbi::floor(qc::mod(qbi::fabs(t0 - self->origin.z), 3.0f));
		t1 = QF(QCPP_ADDRESS(G->self, fld::height, 808107));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// if (self.angles == cu_VEC_ORIGIN)
	if (qveq(self->angles, G->VEC_ORIGIN_))
	{
		// self.angles_y = floor(fabs((self.origin_x % 17) + (self.origin_y % 23) - self.origin_z) % 10) * 36;
		F(OFS_RETURN) = qc::mod(self->origin.x, 17.0f);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::mod(self->origin.y, 23.0f);
		t0 = qbi::floor(qc::mod(qbi::fabs(t0 - self->origin.z), 10.0f)) * 36.0f;
		t1 = QF(QCPP_ADDRESS(G->self, fld::angles_y, 808129));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// if (self.height == 1)
	switch (qcpp_case(self->height))
	{
	case 1:
		// self.model = "progs/candle1.mdl";
		self.set (&qfields::model, game::Str (QSTR(75994, "progs/candle1.mdl")));
		// else if (self.height == 2)
		break;
	case 2:
		// self.model = "progs/candle2.mdl";
		self.set (&qfields::model, game::Str (QSTR(75995, "progs/candle2.mdl")));
		// else if (self.height == 3)
		break;
	case 3:
		// self.model = "progs/candle3.mdl";
		self.set (&qfields::model, game::Str (QSTR(75996, "progs/candle3.mdl")));
		break;
	}
	// precache_model2(self.model);
	QBUILTIN(qb::precache_model2, self->model.bits ());
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// if (self.cu_width == 1)
	switch (qcpp_case(self->cu_width))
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
	if (!QI((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		// self.frame += 1;
		t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 808175));
		QCPP_STOREP(QI(t1), QI(self->frame + 1.0f));
	}
	// cu_light_message();
	qc::cu_light_message();
	// if (self.targetname != cu_string_null || self.style >= 32)
	t0 = QCPP_SNE(self->targetname, G->cu_string_null);
	if (!QI(t0))
	{
		t1 = self->style >= 32.0f;
	}
	if (t0 || t1)
	{
		// cu_light_oldstyle();
		qc::cu_light_oldstyle();
		// self.think = cu_light_candle_group;
		self.set (&qfields::think, G->cu_light_candle_group);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// if (!cu_light_candle_check_bob())
	t0 = qc::cu_light_candle_check_bob();
	if (!QI(t0))
	{
		// makestatic(self);
		QBUILTIN(qb::makestatic, G->self);
	}
	// }
}

// copper/cu_lights.qc:844
int cu_target_lightstyle_next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle_next, 2);
	const Ent self = game::self ();
	int cu_tls;
	// if (self.owner) cu_tls = self.owner;
	if (self->owner)
	{
		cu_tls = self->owner.ofs ();
		// else cu_tls = self;
	}
	else
	{
		cu_tls = G->self.ofs ();
		// if (cu_tls.state == 0)
	}
	if (E(cu_tls)->state == 0.0f)
	{
		// if (cu_tls.noise == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E(cu_tls)->state + 1.0f);
			// return cu_tls.message;
		}
		return E(cu_tls)->message.id ();
	}
	// else if (cu_tls.state == 1)
	if (E(cu_tls)->state == 1.0f)
	{
		// if (cu_tls.noise1 == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise1, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E(cu_tls)->state + 1.0f);
			// return cu_tls.noise;
		}
		return E(cu_tls)->noise.id ();
	}
	// else if (cu_tls.state == 2)
	if (E(cu_tls)->state == 2.0f)
	{
		// if (cu_tls.noise2 == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise2, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E(cu_tls)->state + 1.0f);
			// return cu_tls.noise1;
		}
		return E(cu_tls)->noise1.id ();
	}
	// else if (cu_tls.state == 3)
	if (E(cu_tls)->state == 3.0f)
	{
		// if (cu_tls.noise3 == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise3, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E(cu_tls)->state + 1.0f);
			// return cu_tls.noise2;
		}
		return E(cu_tls)->noise2.id ();
	}
	// else if (cu_tls.state == 4)
	if (E(cu_tls)->state == 4.0f)
	{
		// if (cu_tls.noise4 == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise4, G->cu_string_null))
		{
			// cu_tls.state = 0;
			Ent (cu_tls).set (&qfields::state, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			Ent (cu_tls).set (&qfields::state, E(cu_tls)->state + 1.0f);
			// return cu_tls.noise3;
		}
		return E(cu_tls)->noise3.id ();
	}
	// else if (cu_tls.state == 5)
	if (E(cu_tls)->state == 5.0f)
	{
		// cu_tls.state = 0;
		Ent (cu_tls).set (&qfields::state, 0.0f);
		// return cu_tls.noise4;
		return E(cu_tls)->noise4.id ();
	}
	// return cu_tls.message;
	return E(cu_tls)->message.id ();
}

// copper/cu_lights.qc:898
void cu_lightstyle_switch (int cu_l, int cu_st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_lightstyle_switch, 3);
	// if (cu_l.style)
	if (E(cu_l)->style != 0.0f)
	{
		// lightstyle(cu_l.style, cu_st);
		QBUILTIN(qb::lightstyle, E(cu_l)->style, cu_st);
	}
	// if (cu_l.cu_switchshadstyle)
	if (E(cu_l)->cu_switchshadstyle != 0.0f)
	{
		// lightstyle(cu_l.cu_switchshadstyle, cu_st);
		QBUILTIN(qb::lightstyle, E(cu_l)->cu_switchshadstyle, cu_st);
	}
	// }
}

// copper/cu_lights.qc:906
void cu_target_lightstyle_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle_go, 1);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_st, t0;
	int cu_l = I(77428); // (read before written on a path: the VM's slot)
	int cu_newstyle;
	// string cu_newstyle = cu_target_lightstyle_next();
	cu_newstyle = qc::cu_target_lightstyle_next();
	// if (self.style)
	if (self->style != 0.0f)
	{
		// cu_st = cu_zeroconvert(self.style);
		cu_st = qc::cu_zeroconvert(self->style);
		// lightstyle(cu_st, cu_newstyle);
		QBUILTIN(qb::lightstyle, cu_st, cu_newstyle);
		// return;
		return;
	}
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(self->target, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world.ofs ();
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
s808316:
		frame.loop (3);
		t0 = E(cu_l)->style == 0.0f;
		if (QI(t0))
		{
			t1 = E(cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.target);
			cu_l = QBUILTINI(qb::find, cu_l, fld::targetname, self->target.bits ());
			// if (cu_l == world)
			if (!(cu_l == G->world.ofs ())) goto s808316;
			// cu_dprint3("target_lightstyle couldn't find target ", self.target, "\n");
			qc::cu_dprint3(QSTR(75997, "target_lightstyle couldn't find target "), QI(self->target.bits ()), QSTR(53510, "\n"));
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	// if (self.cu_target2 != cu_string_null)
	if (QI(QCPP_SNE(self->cu_target2, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world.ofs ();
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
s808344:
		frame.loop (3);
		t0 = E(cu_l)->style == 0.0f;
		if (QI(t0))
		{
			t1 = E(cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target2);
			cu_l = QBUILTINI(qb::find, cu_l, fld::targetname, self->cu_target2.bits ());
			// if (cu_l == world)
			if (!(cu_l == G->world.ofs ())) goto s808344;
			// cu_dprint3("target_lightstyle couldn't find target2 ", self.target, "\n");
			qc::cu_dprint3(QSTR(75998, "target_lightstyle couldn't find target2 "), QI(self->target.bits ()), QSTR(53510, "\n"));
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	// if (self.cu_target3 != cu_string_null)
	if (QI(QCPP_SNE(self->cu_target3, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world.ofs ();
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
s808372:
		frame.loop (3);
		t0 = E(cu_l)->style == 0.0f;
		if (QI(t0))
		{
			t1 = E(cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target3);
			cu_l = QBUILTINI(qb::find, cu_l, fld::targetname, self->cu_target3.bits ());
			// if (cu_l == world)
			if (!(cu_l == G->world.ofs ())) goto s808372;
			// cu_dprint3("target_lightstyle couldn't find target3 ", self.target, "\n");
			qc::cu_dprint3(QSTR(75999, "target_lightstyle couldn't find target3 "), QI(self->target.bits ()), QSTR(53510, "\n"));
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	// if (self.cu_target4 != cu_string_null)
	if (QI(QCPP_SNE(self->cu_target4, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world.ofs ();
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
s808400:
		frame.loop (3);
		t0 = E(cu_l)->style == 0.0f;
		if (QI(t0))
		{
			t1 = E(cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target4);
			cu_l = QBUILTINI(qb::find, cu_l, fld::targetname, self->cu_target4.bits ());
			// if (cu_l == world)
			if (!(cu_l == G->world.ofs ())) goto s808400;
			// cu_dprint3("target_lightstyle couldn't find target4 ", self.target, "\n");
			qc::cu_dprint3(QSTR(76000, "target_lightstyle couldn't find target4 "), QI(self->target.bits ()), QSTR(53510, "\n"));
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	// }
}

// copper/cu_lights.qc:979
void cu_target_lightstyle_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle_use, 3);
	const Ent self = game::self ();
	int cu_tls;
	// if (self.delay)
	if (self->delay != 0.0f)
	{
		// cu_tls = spawn();
		cu_tls = QBUILTINI(qb::spawn);
		// cu_tls.think = cu_target_lightstyle_go;
		Ent (cu_tls).set (&qfields::think, G->cu_target_lightstyle_go);
		// cu_tls.nextthink = time + self.delay;
		Ent (cu_tls).set (&qfields::nextthink, G->time + self->delay);
		// cu_SUB_CopyTargets(cu_tls);
		qc::cu_SUB_CopyTargets(cu_tls);
		// cu_tls.style = self.style;
		Ent (cu_tls).set (&qfields::style, self->style);
		// cu_tls.owner = self;
		Ent (cu_tls).set (&qfields::owner, G->self);
		// else
		// cu_target_lightstyle_go();
	}
	else
	{
		qc::cu_target_lightstyle_go();
		// cu_playercount_convert(count);
	}
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)
	if (self->count > 0.0f)
	{
		// self.count -= 1;
		self.set (&qfields::count, self->count - 1.0f);
		// if (self.count == 0)
		if (self->count == 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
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
void cu_target_lightstyle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_target_lightstyle, 1);
	const Ent self = game::self ();
	float t0, t1;
	// if (!cu_SUB_ShouldSpawn())
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		// return;
		return;
	}
	// if (self.message == cu_string_null)
	if (QCPP_SEQ(self->message, G->cu_string_null))
	{
		// self.message = "azam"; // suitably garish accidental default
		self.set (&qfields::message, game::Str (QSTR(76001, "azam")));
	}
	// self.use = cu_target_lightstyle_use;
	self.set (&qfields::use, G->cu_target_lightstyle_use);
	// if (self.spawnflags & 1 || self.targetname == cu_string_null)
	t0 = (float)((int)self->spawnflags & (int)1.0f);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = QCPP_SEQ(self->targetname, G->cu_string_null);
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
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_GetLightStyle (F(OFS_PARM0));
}
void cu_InitLightStyles ()
{
	float *const qg = qcvm->globals;
	qc::cu_InitLightStyles ();
	QCPP_DONEG();
}
void cu_light_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_use ();
	QCPP_DONEG();
}
void cu_bmodel_lightstyle ()
{
	float *const qg = qcvm->globals;
	qc::cu_bmodel_lightstyle (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_light_str ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_light_str (F(OFS_PARM0));
}
void cu_light_inc_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_inc_use ();
	QCPP_DONEG();
}
void cu_light_message ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_message ();
	QCPP_DONEG();
}
void cu_light_oldstyle ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_oldstyle ();
	QCPP_DONEG();
}
void cu_light ()
{
	float *const qg = qcvm->globals;
	qc::cu_light ();
	QCPP_DONEG();
}
void cu_light_fluoro ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_fluoro ();
	QCPP_DONEG();
}
void cu_light_fluorospark ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_fluorospark ();
	QCPP_DONEG();
}
void cu_light_globe ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_globe ();
	QCPP_DONEG();
}
void cu_FireAmbient ()
{
	float *const qg = qcvm->globals;
	qc::cu_FireAmbient ();
	QCPP_DONEG();
}
void cu_light_torch_small_walltorch ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_torch_small_walltorch ();
	QCPP_DONEG();
}
void cu_light_flame_large_yellow ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_flame_large_yellow ();
	QCPP_DONEG();
}
void cu_light_flame_small_yellow ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_flame_small_yellow ();
	QCPP_DONEG();
}
void cu_light_flame_small_white ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_flame_small_white ();
	QCPP_DONEG();
}
void cu_light_candle_bob ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_candle_bob ();
	QCPP_DONEG();
}
void cu_light_candle_check_bob ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_light_candle_check_bob ();
}
void cu_light_candle_group_off ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_candle_group_off ();
	QCPP_DONEG();
}
void cu_light_candle_group_on ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_candle_group_on ();
	QCPP_DONEG();
}
void cu_light_candle_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_candle_use ();
	QCPP_DONEG();
}
void cu_light_candle_group ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_candle_group ();
	QCPP_DONEG();
}
void cu_light_candle ()
{
	float *const qg = qcvm->globals;
	qc::cu_light_candle ();
	QCPP_DONEG();
}
void cu_target_lightstyle_next ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::cu_target_lightstyle_next ();
}
void cu_lightstyle_switch ()
{
	float *const qg = qcvm->globals;
	qc::cu_lightstyle_switch (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void cu_target_lightstyle_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_lightstyle_go ();
	QCPP_DONEG();
}
void cu_target_lightstyle_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_lightstyle_use ();
	QCPP_DONEG();
}
void cu_target_lightstyle ()
{
	float *const qg = qcvm->globals;
	qc::cu_target_lightstyle ();
	QCPP_DONEG();
}
} // namespace qct
