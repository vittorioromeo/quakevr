// cu_lights.cpp -- the game code of QuakeC's copper/cu_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/honey.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int spawnflags = 89;
constexpr int cu_alpha2 = 4278;
constexpr int cu_cnt = 4334;
constexpr int use = 43;
constexpr int style = 461;
constexpr int frame = 30;
constexpr int dest = 502;
constexpr int velocity = 16;
constexpr int nextthink = 46;
constexpr int delay = 512;
constexpr int noise = 101;
constexpr int noise1 = 102;
constexpr int distance = 539;
constexpr int speed = 470;
constexpr int wait = 511;
constexpr int movedir = 96;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int cu_length = 4330;
constexpr int movetype = 8;
constexpr int think = 44;
constexpr int targetname = 91;
constexpr int cu_buddy = 4340;
constexpr int cu_width = 4331;
constexpr int height = 536;
constexpr int angles_y = 20;
constexpr int model = 29;
constexpr int state = 529;
constexpr int owner = 95;
constexpr int count = 527;
constexpr int message = 99;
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
} // namespace

namespace qc
{

// copper/cu_lights.qc:100
int cu_GetLightStyle (float cu_st)
{
	QCPP_ENTERF(22563, 2);
	// if (cu_st == 1) return cu_light1;
	if (cu_st == 1.0f)
	{
		return QRET(G->cu_light1);
	}
	// if (cu_st == 2) return cu_light2;
	if (cu_st == 2.0f)
	{
		return QRET(G->cu_light2);
	}
	// if (cu_st == 3) return cu_light3;
	if (cu_st == 3.0f)
	{
		return QRET(G->cu_light3);
	}
	// if (cu_st == 4) return cu_light4;
	if (cu_st == 4.0f)
	{
		return QRET(G->cu_light4);
	}
	// if (cu_st == 5) return cu_light5;
	if (cu_st == 5.0f)
	{
		return QRET(G->cu_light5);
	}
	// if (cu_st == 6) return cu_light6;
	if (cu_st == 6.0f)
	{
		return QRET(G->cu_light6);
	}
	// if (cu_st == 7) return cu_light7;
	if (cu_st == 7.0f)
	{
		return QRET(G->cu_light7);
	}
	// if (cu_st == 8) return cu_light8;
	if (cu_st == 8.0f)
	{
		return QRET(G->cu_light8);
	}
	// if (cu_st == 9) return cu_light9;
	if (cu_st == 9.0f)
	{
		return QRET(G->cu_light9);
	}
	// if (cu_st == 10) return cu_light10;
	if (cu_st == 10.0f)
	{
		return QRET(G->cu_light10);
	}
	// if (cu_st == 11) return cu_light11;
	if (cu_st == 11.0f)
	{
		return QRET(G->cu_light11);
	}
	// if (cu_icantsee)
	if (G->cu_icantsee != 0.0f)
	{
		// return "z";
		return QRET(QSTR(55421, "z"));
	}
	// return cu_light0;
	return QRET(G->cu_light0);
}

// copper/cu_lights.qc:126
void cu_InitLightStyles ()
{
	QCPP_ENTERF(22564, 3);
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
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:152
void cu_light_use ()
{
	QCPP_ENTERF(22565, 4);
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.message != cu_string_null)
		if (QI(QCPP_SNE(E(G->self)->message, G->cu_string_null)))
		{
			// lightstyle(self.style, self.message);
			QBUILTIN(qb::lightstyle, E(G->self)->style, QF(E(G->self)->message));
			// else
			// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
		}
		else
		{
			I(OFS_RETURN) = qc::cu_GetLightStyle(E(G->self)->cu_oldstyle);
			QBUILTIN(qb::lightstyle, E(G->self)->style, F(OFS_RETURN));
			// self.spawnflags = self.spawnflags - cu_START_OFF;
		}
		QSETF(G->self, fld::spawnflags, 807602, E(G->self)->spawnflags - G->TRUE_);
		// }
		QCPP_LEAVE(); return;
	}
	// lightstyle(self.style, cu_light_off);
	QBUILTIN(qb::lightstyle, E(G->self)->style, G->cu_light_off);
	// self.spawnflags = self.spawnflags | cu_START_OFF;
	QSETF(G->self, fld::spawnflags, 807610, (float)((int)E(G->self)->spawnflags | (int)G->TRUE_));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:172
void cu_bmodel_lightstyle (int cu_b, float cu_opacity)
{
	QCPP_ENTERF(22566, 2);
	float cu_a, cu_f;
	int cu_l;
	// if (cu_sandyMadeThis) return;
	if (G->cu_sandyMadeThis != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (!cu_b.style && !cu_b.cu_switchshadstyle) return;
	if (!E(cu_b)->style && !E(cu_b)->cu_switchshadstyle)
	{
		QCPP_LEAVE(); return;
	}
	// float cu_a = cu_zeroconvertdefault(cu_b.alpha, 1);
	cu_a = qc::cu_zeroconvertdefault(E(cu_b)->alpha, 1.0f);
	// if (cu_opacity == 0) cu_b.cu_alpha2 = -1;
	if (cu_opacity == 0.0f)
	{
		QSETF(cu_b, fld::cu_alpha2, 807630, -1.0f);
		// else cu_b.cu_alpha2 = cu_opacity;
	}
	else
	{
		QSETF(cu_b, fld::cu_alpha2, 807633, cu_opacity);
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
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:204
int cu_light_str (float cu_f)
{
	QCPP_ENTERF(22567, 3);
	float cu_bright;
	// float cu_bright = floor(cu_f * 12 + 0.5);
	cu_bright = qbi::floor((cu_f * 12.0f) + 0.5f);
	// if (cu_bright <= 0 ) return "a";
	if (cu_bright <= 0.0f)
	{
		return QRET(QSTR(55407, "a"));
	}
	// if (cu_bright >= 12) return "m";
	if (cu_bright >= 12.0f)
	{
		return QRET(QSTR(55419, "m"));
	}
	// if (cu_bright == 1 ) return "b";
	if (cu_bright == 1.0f)
	{
		return QRET(QSTR(55408, "b"));
	}
	// if (cu_bright == 2 ) return "c";
	if (cu_bright == 2.0f)
	{
		return QRET(QSTR(55409, "c"));
	}
	// if (cu_bright == 3 ) return "d";
	if (cu_bright == 3.0f)
	{
		return QRET(QSTR(55410, "d"));
	}
	// if (cu_bright == 4 ) return "e";
	if (cu_bright == 4.0f)
	{
		return QRET(QSTR(55411, "e"));
	}
	// if (cu_bright == 5 ) return "f";
	if (cu_bright == 5.0f)
	{
		return QRET(QSTR(55412, "f"));
	}
	// if (cu_bright == 6 ) return "g";
	if (cu_bright == 6.0f)
	{
		return QRET(QSTR(55413, "g"));
	}
	// if (cu_bright == 7 ) return "h";
	if (cu_bright == 7.0f)
	{
		return QRET(QSTR(55414, "h"));
	}
	// if (cu_bright == 8 ) return "i";
	if (cu_bright == 8.0f)
	{
		return QRET(QSTR(55415, "i"));
	}
	// if (cu_bright == 9 ) return "j";
	if (cu_bright == 9.0f)
	{
		return QRET(QSTR(55416, "j"));
	}
	// if (cu_bright == 10) return "k";
	if (cu_bright == 10.0f)
	{
		return QRET(QSTR(55417, "k"));
	}
	// if (cu_bright == 11) return "l";
	if (cu_bright == 11.0f)
	{
		return QRET(QSTR(55418, "l"));
	}
	// return "a";
	return QRET(QSTR(55407, "a"));
}

// copper/cu_lights.qc:226
void cu_light_inc_use ()
{
	QCPP_ENTERF(22568, 4);
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (self.cu_cnt == self.count) return;
		if (E(G->self)->cu_cnt == E(G->self)->count)
		{
			QCPP_LEAVE(); return;
		}
		// self.cu_cnt = self.cu_cnt + 1;
		QSETF(G->self, fld::cu_cnt, 807713, E(G->self)->cu_cnt + 1.0f);
		// else
		// if (self.cu_cnt == 0) return;
	}
	else
	{
		if (E(G->self)->cu_cnt == 0.0f)
		{
			QCPP_LEAVE(); return;
		}
		// self.cu_cnt = self.cu_cnt - 1;
		QSETF(G->self, fld::cu_cnt, 807722, E(G->self)->cu_cnt - 1.0f);
		// lightstyle(self.style, cu_light_str(self.cu_cnt / self.count));
	}
	I(OFS_RETURN) = qc::cu_light_str(E(G->self)->cu_cnt / E(G->self)->count);
	QBUILTIN(qb::lightstyle, E(G->self)->style, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:242
void cu_light_message ()
{
	QCPP_ENTERF(22569, 3);
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->message, G->cu_string_null)))
	{
		// if (self.cu_oldstyle > 11)
		if (E(G->self)->cu_oldstyle > 11.0f)
		{
			// lightstyle(self.cu_oldstyle, self.message);
			QBUILTIN(qb::lightstyle, E(G->self)->cu_oldstyle, QF(E(G->self)->message));
			// }
			QCPP_LEAVE(); return;
		}
		// else if (self.style > 11)
		if (E(G->self)->style > 11.0f)
		{
			// lightstyle(self.style, self.message);
			QBUILTIN(qb::lightstyle, E(G->self)->style, QF(E(G->self)->message));
			// }
			QCPP_LEAVE(); return;
		}
		// cu_dprint5("\bwarning:\b light at ", vtos(self.origin), " with message ", self.message, " but no style # set\n");
		QBUILTIN(qb::vtos, E(G->self)->origin);
		qc::cu_dprint5(QSTR(75990, "........ light at "), QI(F(OFS_RETURN)), QSTR(75991, " with message "), QI(QF(E(G->self)->message)), QSTR(75992, " but no style # set\n"));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:255
void cu_light_oldstyle ()
{
	QCPP_ENTERF(22570, 3);
	// if (self.style >= 32)
	if (E(G->self)->style >= 32.0f)
	{
		// if (self.count > 0)
		if (E(G->self)->count > 0.0f)
		{
			// self.use = cu_light_inc_use;
			QSETI(G->self, fld::use, 807764, G->cu_light_inc_use);
			// if (self.spawnflags & cu_START_OFF)
			if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
			{
				// lightstyle(self.style, cu_light_off);
				QBUILTIN(qb::lightstyle, E(G->self)->style, G->cu_light_off);
				// self.cu_cnt = 0;
				QSETF(G->self, fld::cu_cnt, 807773, 0.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
			I(OFS_RETURN) = qc::cu_GetLightStyle(E(G->self)->cu_oldstyle);
			QBUILTIN(qb::lightstyle, E(G->self)->style, F(OFS_RETURN));
			// self.cu_cnt = self.count;
			QSETF(G->self, fld::cu_cnt, 807782, E(G->self)->count);
			// return;
			QCPP_LEAVE(); return;
		}
		// self.use = cu_light_use;
		QSETI(G->self, fld::use, 807785, G->cu_light_use);
		// if (self.spawnflags & cu_START_OFF)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// lightstyle(self.style, cu_light_off);
			QBUILTIN(qb::lightstyle, E(G->self)->style, G->cu_light_off);
			// }
			QCPP_LEAVE(); return;
		}
		// lightstyle(self.style, cu_GetLightStyle(self.cu_oldstyle));
		I(OFS_RETURN) = qc::cu_GetLightStyle(E(G->self)->cu_oldstyle);
		QBUILTIN(qb::lightstyle, E(G->self)->style, F(OFS_RETURN));
	}
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22571, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	int t0;
	// cu_light_message();
	qc::cu_light_message();
	// if (self.targetname == cu_string_null && !self.impulse)
	t0 = QI(QCPP_SEQ(E(G->self)->targetname, G->cu_string_null));
	if (t0)
	{
		t1 = !E(G->self)->impulse;
	}
	if (QF(t0) && t1)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_light_oldstyle();
	qc::cu_light_oldstyle();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22572, 3);
	// if (self.style >= 32)
	if (E(G->self)->style >= 32.0f)
	{
		// self.use = cu_light_use;
		QSETI(G->self, fld::use, 807817, G->cu_light_use);
		// if (self.spawnflags & cu_START_OFF)
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// lightstyle(self.style, "a");
			QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55407, "a"));
			// else
			// lightstyle(self.style, "m");
		}
		else
		{
			QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55419, "m"));
			// precache_sound ("ambience/fl_hum1.wav");
		}
	}
	QBUILTIN(qb::precache_sound, QSTR(56716, "ambience/fl_hum1.wav"));
	// ambientsound (self.origin, "ambience/fl_hum1.wav", 0.5, cu_ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(56716, "ambience/fl_hum1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22573, 2);
	// if (!self.style)
	if (!QI(E(G->self)->style))
	{
		// self.style = 10;
		QSETF(G->self, fld::style, 807840, 10.0f);
	}
	// precache_sound ("ambience/buzz1.wav");
	QBUILTIN(qb::precache_sound, QSTR(56717, "ambience/buzz1.wav"));
	// ambientsound (self.origin, "ambience/buzz1.wav", 0.5, cu_ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(56717, "ambience/buzz1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22574, 2);
	// precache_model ("progs/s_light.spr");
	I(OFS_PARM0) = QSTR(56718, "progs/s_light.spr");
	QCPP_BUILTIN(807851, 1, 19); // precache_model
	// setmodel (self, "progs/s_light.spr");
	I(OFS_PARM0) = G->self;
	I(OFS_PARM1) = QSTR(56718, "progs/s_light.spr");
	QCPP_BUILTIN(807854, 2, 4); // setmodel
	// makestatic (self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(807856, 1, 47); // makestatic
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:480
void cu_FireAmbient ()
{
	QCPP_ENTERF(22575, 4);
	// if (self.spawnflags & 2) return; // silent spawnflag
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// precache_sound ("ambience/fire1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55271, "ambience/fire1.wav"));
	// ambientsound (self.origin, "ambience/fire1.wav", 0.5, cu_ATTN_STATIC);
	QBUILTIN(qb::ambientsound, E(G->self)->origin, QSTR(55271, "ambience/fire1.wav"), 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22576, 2);
	// precache_model ("progs/flame.mdl");
	I(OFS_PARM0) = QSTR(56719, "progs/flame.mdl");
	QCPP_BUILTIN(807872, 1, 19); // precache_model
	// setmodel (self, "progs/flame.mdl");
	I(OFS_PARM0) = G->self;
	I(OFS_PARM1) = QSTR(56719, "progs/flame.mdl");
	QCPP_BUILTIN(807875, 2, 4); // setmodel
	// cu_FireAmbient ();
	QCPP_CALL(807876, 0, qct::cu_FireAmbient);
	// makestatic (self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(807878, 1, 47); // makestatic
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22577, 2);
	// precache_model ("progs/flame2.mdl");
	QBUILTIN(qb::precache_model, QSTR(55323, "progs/flame2.mdl"));
	// setmodel (self, "progs/flame2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55323, "progs/flame2.mdl"));
	// self.frame = 1;
	QSETF(G->self, fld::frame, 807885, 1.0f);
	// cu_FireAmbient ();
	qc::cu_FireAmbient();
	// makestatic (self);
	QBUILTIN(qb::makestatic, G->self);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22578, 2);
	// precache_model ("progs/flame2.mdl");
	I(OFS_PARM0) = QSTR(55323, "progs/flame2.mdl");
	QCPP_BUILTIN(807892, 1, 19); // precache_model
	// setmodel (self, "progs/flame2.mdl");
	I(OFS_PARM0) = G->self;
	I(OFS_PARM1) = QSTR(55323, "progs/flame2.mdl");
	QCPP_BUILTIN(807895, 2, 4); // setmodel
	// cu_FireAmbient ();
	QCPP_CALL(807896, 0, qct::cu_FireAmbient);
	// makestatic (self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(807898, 1, 47); // makestatic
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED light_flame_small_white (1 1 0) (-4 -4 -12) (4 4 20)
Same as light_flame_small_yellow. Use that one.
*/
// copper/cu_lights.qc:655
void cu_light_flame_small_white ()
{
	QCPP_ENTERF(22579, 1);
	// cu_light_flame_small_yellow();
	QCPP_CALL(807900, 0, qct::cu_light_flame_small_yellow);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:662
void cu_light_candle_bob ()
{
	QCPP_ENTERF(22580, 5);
	glm::vec3 v0;
	// self.dest = cu_func_bobbing_pos(time / self.speed + self.delay);
	QSETV(OFS_RETURN, qc::cu_func_bobbing_pos((G->time / E(G->self)->speed) + E(G->self)->delay));
	QSETV3(G->self, fld::dest, 807907, QV(OFS_RETURN));
	// self.velocity = (self.dest - self.origin) / self.cu_length;
	v0 = (E(G->self)->dest - E(G->self)->origin) * (1.0f / E(G->self)->cu_length);
	QSETV3(G->self, fld::velocity, 807915, v0);
	// self.nextthink = time + self.cu_length;
	QSETF(G->self, fld::nextthink, 807919, G->time + E(G->self)->cu_length);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:669
float cu_light_candle_check_bob ()
{
	QCPP_ENTERF(22581, 3);
	float t0, t1, t2;
	glm::vec3 v0;
	// if (!(self.spawnflags & 4)) return cu_FALSE;
	if (!QI((float)((int)E(G->self)->spawnflags & (int)4.0f)))
	{
		return QRET(0.0f);
	}
	// self.delay = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::delay, 807927, F(OFS_RETURN));
	// self.noise = ("misc/null.wav");
	QSETI(G->self, fld::noise, 807929, QSTR(54326, "misc/null.wav"));
	// self.noise1 = ("misc/null.wav");
	QSETI(G->self, fld::noise1, 807931, QSTR(54326, "misc/null.wav"));
	// if (!self.distance)
	if (!QI(E(G->self)->distance))
	{
		// self.distance = 16;
		QSETF(G->self, fld::distance, 807935, 16.0f);
	}
	// self.distance += 6 * cu_crandom();
	t0 = 6.0f * qc::cu_crandom();
	t0 = E(G->self)->distance + t0;
	QSETF(G->self, fld::distance, 807941, t0);
	// if (!self.speed)
	if (!QI(E(G->self)->speed))
	{
		// self.speed = 1;
		QSETF(G->self, fld::speed, 807945, 1.0f);
	}
	// self.speed = (1 / self.speed) * (self.distance / (2 + random() + random()));
	t0 = 1.0f / E(G->self)->speed;
	t1 = E(G->self)->distance;
	t2 = 2.0f + qbi::random();
	t2 = t2 + qbi::random();
	t0 = t0 * (t1 / t2);
	QSETF(G->self, fld::speed, 807956, t0);
	// self.wait = self.speed;
	t1 = QF(QCPP_ADDRESS(G->self, fld::wait, 807959));
	QCPP_STOREP(QI(t1), QI(E(G->self)->speed));
	// self.movedir = '0 0 1';
	QSETV3(G->self, fld::movedir, 807961, glm::vec3(0.0f, 0.0f, 1.0f));
	// if (!self.pos1 && !self.pos2)
	if (qvnot(E(G->self)->pos1) && qvnot(E(G->self)->pos2))
	{
		// self.pos1 = self.origin + self.distance * 0.5 * self.movedir;
		v0 = E(G->self)->origin + ((E(G->self)->distance * 0.5f) * E(G->self)->movedir);
		QSETV3(G->self, fld::pos1, 807976, v0);
		// self.pos2 = self.origin - self.distance * 0.5 * self.movedir;
		v0 = E(G->self)->origin - ((E(G->self)->distance * 0.5f) * E(G->self)->movedir);
		QSETV3(G->self, fld::pos2, 807984, v0);
	}
	// self.cu_length = cu_min(0.1, self.wait / 6);
	F(OFS_RETURN) = qc::cu_min(0.100000001f, E(G->self)->wait / 6.0f);
	QSETF(G->self, fld::cu_length, 807991, F(OFS_RETURN));
	// self.movetype = cu_MOVETYPE_NOCLIP;
	QSETF(G->self, fld::movetype, 807993, G->FL_CLIENT_);
	// self.think = cu_light_candle_bob;
	QSETI(G->self, fld::think, 807995, G->cu_light_candle_bob);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 807998, G->time + 0.100000001f);
	// setorigin (self, cu_func_bobbing_pos(time / self.speed + self.delay));
	QSETV(OFS_RETURN, qc::cu_func_bobbing_pos((G->time / E(G->self)->speed) + E(G->self)->delay));
	QBUILTIN(qb::setorigin, G->self, QV(OFS_RETURN));
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_lights.qc:705
void cu_light_candle_group_off ()
{
	QCPP_ENTERF(22582, 1);
	int cu_c;
	// cu_c = self;
	cu_c = G->self;
	// cu_c.frame = cu_not(cu_c.frame, 1);
s808010:
	QCPP_LOOP(3);
	F(OFS_RETURN) = qc::cu_not(E(cu_c)->frame, 1.0f);
	QSETF(cu_c, fld::frame, 808013, F(OFS_RETURN));
	// cu_c = cu_c.cu_buddy;
	cu_c = E(cu_c)->cu_buddy;
	// } while (cu_c != self && cu_c != world);
	if ((cu_c != G->self) && (cu_c != G->world)) goto s808010;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:715
void cu_light_candle_group_on ()
{
	QCPP_ENTERF(22583, 1);
	int cu_c;
	// cu_c = self;
	cu_c = G->self;
	// cu_c.frame |= 1;
s808022:
	QCPP_LOOP(9);
	QSETF(cu_c, fld::frame, 808024, (float)((int)E(cu_c)->frame | (int)1.0f));
	// cu_c = cu_c.cu_buddy;
	cu_c = E(cu_c)->cu_buddy;
	// } while (cu_c != self && cu_c != world);
	if ((cu_c != G->self) && (cu_c != G->world)) goto s808022;
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:725
void cu_light_candle_use ()
{
	QCPP_ENTERF(22584, 1);
	// cu_light_use();
	qc::cu_light_use();
	// if (self.spawnflags & cu_START_OFF)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// cu_light_candle_group_off();
		qc::cu_light_candle_group_off();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_light_candle_group_on();
	qc::cu_light_candle_group_on();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:737
void cu_light_candle_group ()
{
	QCPP_ENTERF(22585, 2);
	int cu_c, cu_clast, cu_oh;
	// if (!self.cu_buddy)
	if (!E(G->self)->cu_buddy)
	{
		// string cu_oh = self.targetname;
		cu_oh = E(G->self)->targetname;
		// cu_clast = cu_c = self;
		cu_c = G->self;
		cu_clast = G->self;
		// cu_c = find(cu_c, targetname, cu_oh);
s808046:
		QCPP_LOOP(4);
		cu_c = QBUILTINI(qb::find, cu_c, fld::targetname, cu_oh);
		// if (cu_c.classname == "light_candle")
		if (QCPP_SEQ(E(cu_c)->classname, QSTR(75993, "light_candle")))
		{
			// cu_clast.cu_buddy = cu_c;
			QSETI(cu_clast, fld::cu_buddy, 808054, cu_c);
			// cu_c.targetname = cu_string_null;
			QSETI(cu_c, fld::targetname, 808056, G->cu_string_null);
			// cu_clast = cu_c;
			cu_clast = cu_c;
		}
		// } while (cu_c != world);
		if (cu_c != G->world) goto s808046;
		// self.targetname = cu_oh;
		QSETI(G->self, fld::targetname, 808061, cu_oh);
		// self.use = cu_light_candle_use;
		QSETI(G->self, fld::use, 808063, G->cu_light_candle_use);
	}
	// cu_light_candle_check_bob();
	qc::cu_light_candle_check_bob();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22586, 2);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// if (!self.cu_width)
	if (!QI(E(G->self)->cu_width))
	{
		// self.cu_width = 1 + floor(fabs((self.origin_x % 5) + (self.origin_y % 13) - self.origin_z) % 3);
		F(OFS_RETURN) = qc::mod(E(G->self)->origin.x, 5.0f);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::mod(E(G->self)->origin.y, 13.0f);
		t0 = 1.0f + qbi::floor(qc::mod(qbi::fabs(t0 - E(G->self)->origin.z), 3.0f));
		t1 = QF(QCPP_ADDRESS(G->self, fld::cu_width, 808086));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// if (!self.height)
	if (!QI(E(G->self)->height))
	{
		// self.height = 1 + floor(fabs((self.origin_x % 11) + (self.origin_y % 7) - self.origin_z) % 3);
		F(OFS_RETURN) = qc::mod(E(G->self)->origin.x, 11.0f);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::mod(E(G->self)->origin.y, 7.0f);
		t0 = 1.0f + qbi::floor(qc::mod(qbi::fabs(t0 - E(G->self)->origin.z), 3.0f));
		t1 = QF(QCPP_ADDRESS(G->self, fld::height, 808107));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// if (self.angles == cu_VEC_ORIGIN)
	if (qveq(E(G->self)->angles, G->VEC_ORIGIN_))
	{
		// self.angles_y = floor(fabs((self.origin_x % 17) + (self.origin_y % 23) - self.origin_z) % 10) * 36;
		F(OFS_RETURN) = qc::mod(E(G->self)->origin.x, 17.0f);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::mod(E(G->self)->origin.y, 23.0f);
		t0 = qbi::floor(qc::mod(qbi::fabs(t0 - E(G->self)->origin.z), 10.0f)) * 36.0f;
		t1 = QF(QCPP_ADDRESS(G->self, fld::angles_y, 808129));
		QCPP_STOREP(QI(t1), QI(t0));
	}
	// if (self.height == 1)
	switch (qcpp_case(E(G->self)->height))
	{
	case 1:
		// self.model = "progs/candle1.mdl";
		QSETI(G->self, fld::model, 808134, QSTR(75994, "progs/candle1.mdl"));
		// else if (self.height == 2)
		break;
	case 2:
		// self.model = "progs/candle2.mdl";
		QSETI(G->self, fld::model, 808140, QSTR(75995, "progs/candle2.mdl"));
		// else if (self.height == 3)
		break;
	case 3:
		// self.model = "progs/candle3.mdl";
		QSETI(G->self, fld::model, 808146, QSTR(75996, "progs/candle3.mdl"));
		break;
	}
	// precache_model2(self.model);
	QBUILTIN(qb::precache_model2, QF(E(G->self)->model));
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// if (self.cu_width == 1)
	switch (qcpp_case(E(G->self)->cu_width))
	{
	case 1:
		// self.frame = 4;
		QSETF(G->self, fld::frame, 808156, 4.0f);
		// else if (self.cu_width == 2)
		break;
	case 2:
		// self.frame = 0;
		QSETF(G->self, fld::frame, 808162, 0.0f);
		// else if (self.cu_width == 3)
		break;
	case 3:
		// self.frame = 2;
		QSETF(G->self, fld::frame, 808168, 2.0f);
		break;
	}
	// if (!(self.spawnflags & cu_START_OFF))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_)))
	{
		// self.frame += 1;
		t1 = QF(QCPP_ADDRESS(G->self, fld::frame, 808175));
		QCPP_STOREP(QI(t1), QI(E(G->self)->frame + 1.0f));
	}
	// cu_light_message();
	qc::cu_light_message();
	// if (self.targetname != cu_string_null || self.style >= 32)
	t0 = QCPP_SNE(E(G->self)->targetname, G->cu_string_null);
	if (!QI(t0))
	{
		t1 = E(G->self)->style >= 32.0f;
	}
	if (t0 || t1)
	{
		// cu_light_oldstyle();
		qc::cu_light_oldstyle();
		// self.think = cu_light_candle_group;
		QSETI(G->self, fld::think, 808186, G->cu_light_candle_group);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 808189, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!cu_light_candle_check_bob())
	t0 = qc::cu_light_candle_check_bob();
	if (!QI(t0))
	{
		// makestatic(self);
		QBUILTIN(qb::makestatic, G->self);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:844
int cu_target_lightstyle_next ()
{
	QCPP_ENTERF(22587, 2);
	int cu_tls;
	// if (self.owner) cu_tls = self.owner;
	if (E(G->self)->owner)
	{
		cu_tls = E(G->self)->owner;
		// else cu_tls = self;
	}
	else
	{
		cu_tls = G->self;
		// if (cu_tls.state == 0)
	}
	if (E(cu_tls)->state == 0.0f)
	{
		// if (cu_tls.noise == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise, G->cu_string_null))
		{
			// cu_tls.state = 0;
			QSETF(cu_tls, fld::state, 808209, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			QSETF(cu_tls, fld::state, 808214, E(cu_tls)->state + 1.0f);
			// return cu_tls.message;
		}
		return QRET(E(cu_tls)->message);
	}
	// else if (cu_tls.state == 1)
	if (E(cu_tls)->state == 1.0f)
	{
		// if (cu_tls.noise1 == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise1, G->cu_string_null))
		{
			// cu_tls.state = 0;
			QSETF(cu_tls, fld::state, 808224, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			QSETF(cu_tls, fld::state, 808229, E(cu_tls)->state + 1.0f);
			// return cu_tls.noise;
		}
		return QRET(E(cu_tls)->noise);
	}
	// else if (cu_tls.state == 2)
	if (E(cu_tls)->state == 2.0f)
	{
		// if (cu_tls.noise2 == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise2, G->cu_string_null))
		{
			// cu_tls.state = 0;
			QSETF(cu_tls, fld::state, 808239, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			QSETF(cu_tls, fld::state, 808244, E(cu_tls)->state + 1.0f);
			// return cu_tls.noise1;
		}
		return QRET(E(cu_tls)->noise1);
	}
	// else if (cu_tls.state == 3)
	if (E(cu_tls)->state == 3.0f)
	{
		// if (cu_tls.noise3 == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise3, G->cu_string_null))
		{
			// cu_tls.state = 0;
			QSETF(cu_tls, fld::state, 808254, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			QSETF(cu_tls, fld::state, 808259, E(cu_tls)->state + 1.0f);
			// return cu_tls.noise2;
		}
		return QRET(E(cu_tls)->noise2);
	}
	// else if (cu_tls.state == 4)
	if (E(cu_tls)->state == 4.0f)
	{
		// if (cu_tls.noise4 == cu_string_null)
		if (QCPP_SEQ(E(cu_tls)->noise4, G->cu_string_null))
		{
			// cu_tls.state = 0;
			QSETF(cu_tls, fld::state, 808269, 0.0f);
			// else
			// cu_tls.state += 1;
		}
		else
		{
			QSETF(cu_tls, fld::state, 808274, E(cu_tls)->state + 1.0f);
			// return cu_tls.noise3;
		}
		return QRET(E(cu_tls)->noise3);
	}
	// else if (cu_tls.state == 5)
	if (E(cu_tls)->state == 5.0f)
	{
		// cu_tls.state = 0;
		QSETF(cu_tls, fld::state, 808281, 0.0f);
		// return cu_tls.noise4;
		return QRET(E(cu_tls)->noise4);
	}
	// return cu_tls.message;
	return QRET(E(cu_tls)->message);
}

// copper/cu_lights.qc:898
void cu_lightstyle_switch (int cu_l, int cu_st)
{
	QCPP_ENTERF(22588, 3);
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
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:906
void cu_target_lightstyle_go ()
{
	QCPP_ENTERF(22589, 1);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_st, t0;
	int cu_l = I(77428); // (read before written on a path: the VM's slot)
	int cu_newstyle;
	// string cu_newstyle = cu_target_lightstyle_next();
	cu_newstyle = qc::cu_target_lightstyle_next();
	// if (self.style)
	if (E(G->self)->style != 0.0f)
	{
		// cu_st = cu_zeroconvert(self.style);
		cu_st = qc::cu_zeroconvert(E(G->self)->style);
		// lightstyle(cu_st, cu_newstyle);
		QBUILTIN(qb::lightstyle, cu_st, cu_newstyle);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.target != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->target, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world;
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
s808316:
		QCPP_LOOP(3);
		t0 = E(cu_l)->style == 0.0f;
		if (QI(t0))
		{
			t1 = E(cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.target);
			cu_l = QBUILTINI(qb::find, cu_l, fld::targetname, QF(E(G->self)->target));
			// if (cu_l == world)
			if (!(cu_l == G->world)) goto s808316;
			// cu_dprint3("target_lightstyle couldn't find target ", self.target, "\n");
			qc::cu_dprint3(QSTR(75997, "target_lightstyle couldn't find target "), QI(QF(E(G->self)->target)), QSTR(53510, "\n"));
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	// if (self.cu_target2 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->cu_target2, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world;
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
s808344:
		QCPP_LOOP(3);
		t0 = E(cu_l)->style == 0.0f;
		if (QI(t0))
		{
			t1 = E(cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target2);
			cu_l = QBUILTINI(qb::find, cu_l, fld::targetname, QF(E(G->self)->cu_target2));
			// if (cu_l == world)
			if (!(cu_l == G->world)) goto s808344;
			// cu_dprint3("target_lightstyle couldn't find target2 ", self.target, "\n");
			qc::cu_dprint3(QSTR(75998, "target_lightstyle couldn't find target2 "), QI(QF(E(G->self)->target)), QSTR(53510, "\n"));
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	// if (self.cu_target3 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->cu_target3, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world;
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
s808372:
		QCPP_LOOP(3);
		t0 = E(cu_l)->style == 0.0f;
		if (QI(t0))
		{
			t1 = E(cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target3);
			cu_l = QBUILTINI(qb::find, cu_l, fld::targetname, QF(E(G->self)->cu_target3));
			// if (cu_l == world)
			if (!(cu_l == G->world)) goto s808372;
			// cu_dprint3("target_lightstyle couldn't find target3 ", self.target, "\n");
			qc::cu_dprint3(QSTR(75999, "target_lightstyle couldn't find target3 "), QI(QF(E(G->self)->target)), QSTR(53510, "\n"));
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	// if (self.cu_target4 != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->cu_target4, G->cu_string_null)))
	{
		// cu_l = world;
		cu_l = G->world;
		// while (cu_l.style == 0 && cu_l.cu_switchshadstyle == 0)
s808400:
		QCPP_LOOP(3);
		t0 = E(cu_l)->style == 0.0f;
		if (QI(t0))
		{
			t1 = E(cu_l)->cu_switchshadstyle == 0.0f;
		}
		if (t0 && t1)
		{
			// cu_l = find(cu_l, targetname, self.cu_target4);
			cu_l = QBUILTINI(qb::find, cu_l, fld::targetname, QF(E(G->self)->cu_target4));
			// if (cu_l == world)
			if (!(cu_l == G->world)) goto s808400;
			// cu_dprint3("target_lightstyle couldn't find target4 ", self.target, "\n");
			qc::cu_dprint3(QSTR(76000, "target_lightstyle couldn't find target4 "), QI(QF(E(G->self)->target)), QSTR(53510, "\n"));
		}
		// break;
		// if (cu_l) cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	if (cu_l)
	{
		qc::cu_lightstyle_switch(cu_l, cu_newstyle);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_lights.qc:979
void cu_target_lightstyle_use ()
{
	QCPP_ENTERF(22590, 3);
	int cu_tls;
	// if (self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// cu_tls = spawn();
		cu_tls = QBUILTINI(qb::spawn);
		// cu_tls.think = cu_target_lightstyle_go;
		QSETI(cu_tls, fld::think, 808430, G->cu_target_lightstyle_go);
		// cu_tls.nextthink = time + self.delay;
		QSETF(cu_tls, fld::nextthink, 808434, G->time + E(G->self)->delay);
		// cu_SUB_CopyTargets(cu_tls);
		qc::cu_SUB_CopyTargets(cu_tls);
		// cu_tls.style = self.style;
		QSETF(cu_tls, fld::style, 808439, E(G->self)->style);
		// cu_tls.owner = self;
		QSETI(cu_tls, fld::owner, 808441, G->self);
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
	if (E(G->self)->count > 0.0f)
	{
		// self.count -= 1;
		QSETF(G->self, fld::count, 808452, E(G->self)->count - 1.0f);
		// if (self.count == 0)
		if (E(G->self)->count == 0.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
		}
		// }
	}
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22591, 1);
	float t0, t1;
	// if (!cu_SUB_ShouldSpawn())
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.message == cu_string_null)
	if (QCPP_SEQ(E(G->self)->message, G->cu_string_null))
	{
		// self.message = "azam"; // suitably garish accidental default
		QSETI(G->self, fld::message, 808467, QSTR(76001, "azam"));
	}
	// self.use = cu_target_lightstyle_use;
	QSETI(G->self, fld::use, 808469, G->cu_target_lightstyle_use);
	// if (self.spawnflags & 1 || self.targetname == cu_string_null)
	t0 = (float)((int)E(G->self)->spawnflags & (int)1.0f);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = QCPP_SEQ(E(G->self)->targetname, G->cu_string_null);
	}
	if (t0 || t1)
	{
		// self.think = cu_target_lightstyle_go;
		QSETI(G->self, fld::think, 808479, G->cu_target_lightstyle_go);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 808482, G->time + 0.100000001f);
	}
	// }
	QCPP_LEAVE(); return;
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
