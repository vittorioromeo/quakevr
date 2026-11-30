// ad_lights.cpp -- the game code of QuakeC's ad/ad_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
constexpr int ad_light_style_str = 27209;
} // namespace g
namespace fld
{
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int volume = 540;
constexpr int ad_attachment = 3257;
constexpr int owner = 95;
constexpr int ad_part_static = 3707;
constexpr int spawnflags = 89;
constexpr int ad_part_active = 3711;
constexpr int lip = 528;
constexpr int ad_part_emitter = 3704;
constexpr int ad_estate = 3338;
constexpr int modelindex = 0;
constexpr int model = 29;
constexpr int ad_customstyle_string = 3901;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_customstyle_remap = 3902;
constexpr int ad_classtype = 3226;
constexpr int noise = 101;
constexpr int style = 461;
constexpr int mdl = 496;
constexpr int frame = 30;
constexpr int waitmin = 537;
constexpr int angles_y = 20;
constexpr int effects = 32;
constexpr int alpha = 662;
constexpr int height = 536;
constexpr int t_width = 501;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int origin_z = 12;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int lightstyle = 31;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int ambientsound = 50;
constexpr int setmodel = 4;
constexpr int makestatic = 47;
constexpr int particleeffectnum = 9676;
constexpr int pointparticles = 9677;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_lights.qc:39
void ArraySet_ad_light_style_str (float indexs___, int value___)
{
	QCPP_ENTERF(24986, 2);
	// string ad_light_style_str[64];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 64.0f))
		{
			if (indexs___ < 33.0f)
			{
				if (indexs___ < 17.0f)
				{
					if (indexs___ < 9.0f)
					{
						if (indexs___ < 5.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->ad_light_style_str[0] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								G->ad_light_style_str[1] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								G->ad_light_style_str[2] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 4.0f)
							{
								G->ad_light_style_str[3] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 5.0f)
						{
							G->ad_light_style_str[4] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							G->ad_light_style_str[5] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 7.0f)
						{
							G->ad_light_style_str[6] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							G->ad_light_style_str[7] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 9.0f)
						{
							G->ad_light_style_str[8] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 10.0f)
						{
							G->ad_light_style_str[9] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 11.0f)
						{
							G->ad_light_style_str[10] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 12.0f)
						{
							G->ad_light_style_str[11] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ad_light_style_str[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->ad_light_style_str[13] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 15.0f)
					{
						G->ad_light_style_str[14] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 16.0f)
					{
						G->ad_light_style_str[15] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 25.0f)
				{
					if (indexs___ < 21.0f)
					{
						if (indexs___ < 17.0f)
						{
							G->ad_light_style_str[16] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 18.0f)
						{
							G->ad_light_style_str[17] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 19.0f)
						{
							G->ad_light_style_str[18] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 20.0f)
						{
							G->ad_light_style_str[19] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 21.0f)
					{
						G->ad_light_style_str[20] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 22.0f)
					{
						G->ad_light_style_str[21] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 23.0f)
					{
						G->ad_light_style_str[22] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 24.0f)
					{
						G->ad_light_style_str[23] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 29.0f)
				{
					if (indexs___ < 25.0f)
					{
						G->ad_light_style_str[24] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 26.0f)
					{
						G->ad_light_style_str[25] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 27.0f)
					{
						G->ad_light_style_str[26] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 28.0f)
					{
						G->ad_light_style_str[27] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 29.0f)
				{
					G->ad_light_style_str[28] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 30.0f)
				{
					G->ad_light_style_str[29] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 31.0f)
				{
					G->ad_light_style_str[30] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 32.0f)
				{
					G->ad_light_style_str[31] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 49.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 37.0f)
					{
						if (indexs___ < 33.0f)
						{
							G->ad_light_style_str[32] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 34.0f)
						{
							G->ad_light_style_str[33] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 35.0f)
						{
							G->ad_light_style_str[34] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 36.0f)
						{
							G->ad_light_style_str[35] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 37.0f)
					{
						G->ad_light_style_str[36] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 38.0f)
					{
						G->ad_light_style_str[37] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						G->ad_light_style_str[38] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						G->ad_light_style_str[39] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 45.0f)
				{
					if (indexs___ < 41.0f)
					{
						G->ad_light_style_str[40] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 42.0f)
					{
						G->ad_light_style_str[41] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 43.0f)
					{
						G->ad_light_style_str[42] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 44.0f)
					{
						G->ad_light_style_str[43] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 45.0f)
				{
					G->ad_light_style_str[44] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					G->ad_light_style_str[45] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 47.0f)
				{
					G->ad_light_style_str[46] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 48.0f)
				{
					G->ad_light_style_str[47] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 57.0f)
			{
				if (indexs___ < 53.0f)
				{
					if (indexs___ < 49.0f)
					{
						G->ad_light_style_str[48] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 50.0f)
					{
						G->ad_light_style_str[49] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 51.0f)
					{
						G->ad_light_style_str[50] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 52.0f)
					{
						G->ad_light_style_str[51] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 53.0f)
				{
					G->ad_light_style_str[52] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 54.0f)
				{
					G->ad_light_style_str[53] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 55.0f)
				{
					G->ad_light_style_str[54] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 56.0f)
				{
					G->ad_light_style_str[55] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 61.0f)
			{
				if (indexs___ < 57.0f)
				{
					G->ad_light_style_str[56] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 58.0f)
				{
					G->ad_light_style_str[57] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 59.0f)
				{
					G->ad_light_style_str[58] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 60.0f)
				{
					G->ad_light_style_str[59] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 61.0f)
			{
				G->ad_light_style_str[60] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 62.0f)
			{
				G->ad_light_style_str[61] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 63.0f)
			{
				G->ad_light_style_str[62] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 64.0f)
			{
				G->ad_light_style_str[63] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:39
void ArrayGet_ad_light_style_str (float __indexg)
{
	QCPP_ENTERF(24987, 2);
	// string ad_light_style_str[64];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 33.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 9.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::ad_light_style_str); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::ad_light_style_str + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::ad_light_style_str + 2); return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG(g::ad_light_style_str + 3); return;
						}
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 5); return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 7); return;
					}
				}
				if (__indexg < 13.0f)
				{
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 8); return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 9); return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 10); return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 11); return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 13); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 14); return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 15); return;
				}
			}
			if (__indexg < 25.0f)
			{
				if (__indexg < 21.0f)
				{
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 16); return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 17); return;
					}
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 18); return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 19); return;
					}
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 20); return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 21); return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 22); return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 23); return;
				}
			}
			if (__indexg < 29.0f)
			{
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 24); return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 25); return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 26); return;
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 27); return;
				}
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 28); return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 29); return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 30); return;
			}
			if (__indexg < 32.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 31); return;
			}
		}
		if (__indexg < 49.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 37.0f)
				{
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 32); return;
					}
					if (__indexg < 34.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 33); return;
					}
					if (__indexg < 35.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 34); return;
					}
					if (__indexg < 36.0f)
					{
						QCPP_RETURNG(g::ad_light_style_str + 35); return;
					}
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 36); return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 39); return;
				}
			}
			if (__indexg < 45.0f)
			{
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 40); return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 41); return;
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 42); return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 43); return;
				}
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 45); return;
			}
			if (__indexg < 47.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 46); return;
			}
			if (__indexg < 48.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 47); return;
			}
		}
		if (__indexg < 57.0f)
		{
			if (__indexg < 53.0f)
			{
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 48); return;
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 49); return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 50); return;
				}
				if (__indexg < 52.0f)
				{
					QCPP_RETURNG(g::ad_light_style_str + 51); return;
				}
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 52); return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 53); return;
			}
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 54); return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 55); return;
			}
		}
		if (__indexg < 61.0f)
		{
			if (__indexg < 57.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 56); return;
			}
			if (__indexg < 58.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 57); return;
			}
			if (__indexg < 59.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 58); return;
			}
			if (__indexg < 60.0f)
			{
				QCPP_RETURNG(g::ad_light_style_str + 59); return;
			}
		}
		if (__indexg < 61.0f)
		{
			QCPP_RETURNG(g::ad_light_style_str + 60); return;
		}
		if (__indexg < 62.0f)
		{
			QCPP_RETURNG(g::ad_light_style_str + 61); return;
		}
		if (__indexg < 63.0f)
		{
			QCPP_RETURNG(g::ad_light_style_str + 62); return;
		}
		if (__indexg < 64.0f)
		{
			QCPP_RETURNG(g::ad_light_style_str + 63); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 64.0f));
	QCPP_RETURNG(g::ad_light_style_str + 63); return;
}


// ad/ad_lights.qc:45
void ad_light_style_boundary ()
{
	QCPP_ENTERF(10789, 3);
	// if (world.ad_compilerstyle_start == 0) ad_mapstyle_start = ad_LIGHT_COMPILERSTYLE;
	if (E(G->world)->ad_compilerstyle_start == 0.0f)
	{
		G->ad_mapstyle_start = G->FL_MONSTER_;
		// else ad_mapstyle_start = world.ad_compilerstyle_start;
	}
	else
	{
		G->ad_mapstyle_start = E(G->world)->ad_compilerstyle_start;
		// if (ad_mapstyle_start < ad_LIGHT_IDSTYLE) ad_mapstyle_start = ad_LIGHT_IDSTYLE;
	}
	if (G->ad_mapstyle_start < G->IID_EMPATHY_SHIELDS_)
	{
		G->ad_mapstyle_start = G->IID_EMPATHY_SHIELDS_;
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:59
void ad_light_style_setuparray ()
{
	QCPP_ENTERF(10790, 13);
	float ad_loopint;
	// ad_light_style_str[0] = "m";
	G->ad_light_style_str[0] = QSTR(55419, "m");
	// ad_light_style_str[1] = "mmnmmommommnonmmonqnmmo";
	G->ad_light_style_str[1] = QSTR(55422, "mmnmmommommnonmmonqnmmo");
	// ad_light_style_str[2] = "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba";
	G->ad_light_style_str[2] = QSTR(55423, "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba");
	// ad_light_style_str[3] = "mmmmmaaaaammmmmaaaaaabcdefgabcdefg";
	G->ad_light_style_str[3] = QSTR(55424, "mmmmmaaaaammmmmaaaaaabcdefgabcdefg");
	// ad_light_style_str[4] = "mamamamamama";
	G->ad_light_style_str[4] = QSTR(61183, "mamamamamama");
	// ad_light_style_str[5] = "jklmnopqrstuvwxyzyxwvutsrqponmlkj";
	G->ad_light_style_str[5] = QSTR(55426, "jklmnopqrstuvwxyzyxwvutsrqponmlkj");
	// ad_light_style_str[6] = "nmonqnmomnmomomno";
	G->ad_light_style_str[6] = QSTR(55427, "nmonqnmomnmomomno");
	// ad_light_style_str[7] = "mmmaaaabcdefgmmmmaaaammmaamm";
	G->ad_light_style_str[7] = QSTR(55428, "mmmaaaabcdefgmmmmaaaammmaamm");
	// ad_light_style_str[8] = "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa";
	G->ad_light_style_str[8] = QSTR(55429, "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa");
	// ad_light_style_str[9] = "aaaaaaaazzzzzzzz";
	G->ad_light_style_str[9] = QSTR(55430, "aaaaaaaazzzzzzzz");
	// ad_light_style_str[10] = "mmamammmmammamamaaamammma";
	G->ad_light_style_str[10] = QSTR(55431, "mmamammmmammamamaaamammma");
	// ad_light_style_str[11] = "abcdefghijklmnopqrrqponmlkjihgfedcba";
	G->ad_light_style_str[11] = QSTR(55432, "abcdefghijklmnopqrrqponmlkjihgfedcba");
	// ad_loopint = ad_LIGHT_IDSTYLE;
	ad_loopint = G->IID_EMPATHY_SHIELDS_;
	// while (ad_loopint < ad_LIGHT_MAXLIGHTSTYLE) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loopint < G->QVR_VRBITS0_OFFHAND_RELOADING_)) break;
		// ad_light_style_str[ad_loopint] = "m";
		qc::ArraySet_ad_light_style_str(ad_loopint, QSTR(55419, "m"));
		// ad_loopint = ad_loopint + 1;
		ad_loopint = ad_loopint + 1.0f;
	}
	// }
	// ad_loopint = 0;
	ad_loopint = 0.0f;
	// while (ad_loopint < ad_mapstyle_start) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loopint < G->ad_mapstyle_start)) break;
		// lightstyle(ad_loopint, ad_light_style_str[ad_loopint]);
		qc::ArrayGet_ad_light_style_str(ad_loopint);
		QBUILTIN(qb::lightstyle, ad_loopint, F(OFS_RETURN));
		// ad_loopint = ad_loopint + 1;
		ad_loopint = ad_loopint + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:111
void ad_play_light_sound ()
{
	QCPP_ENTERF(10791, 2);
	// if (!self.owner) return;
	if (!E(G->self)->owner)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(E(G->self)->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.think = ad_play_light_sound;
	QSETI(G->self, fld::think, 508780, G->ad_play_light_sound);
	// self.nextthink = time + self.owner.waitmin;
	QSETF(G->self, fld::nextthink, 508785, G->time + E(E(G->self)->owner)->waitmin);
	// sound (self, ad_CHAN_VOICE, self.owner.noise, self.owner.volume, ad_ATTN_STATIC);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(E(G->self)->owner)->noise)), E(E(G->self)->owner)->volume, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:122
void ad_setup_light_sound ()
{
	QCPP_ENTERF(10792, 2);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// if (!self.volume) self.volume = 0.5;
	if (!QI(E(G->self)->volume))
	{
		QSETF(G->self, fld::volume, 508798, 0.5f);
	}
	// if ( !(self.spawnflags & ad_LIGHT_NOSOUND) && self.noise != "" ) {
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (QI(t0))
	{
		t1 = QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, "")));
	}
	if (t0 && QF(t1))
	{
		// if (self.targetname || vr_spawn_live) { // QVR: made live (the toolgun): no ambient sound reaches the game
		if (QF(E(G->self)->targetname) || G->vr_spawn_live)
		{
			// self.ad_attachment = spawn();
			QBUILTIN(qb::spawn);
			QSETI(G->self, fld::ad_attachment, 508812, I(OFS_RETURN));
			// self.ad_attachment.owner = self;
			QSETI(E(G->self)->ad_attachment, fld::owner, 508815, G->self);
			// setorigin(self.ad_attachment, self.origin);
			QBUILTIN(qb::setorigin, QF(E(G->self)->ad_attachment), E(G->self)->origin);
			// self.ad_attachment.nextthink = time + 1;
			QSETF(E(G->self)->ad_attachment, fld::nextthink, 508822, G->time + 1.0f);
			// self.ad_attachment.think = ad_play_light_sound;
			QSETI(E(G->self)->ad_attachment, fld::think, 508825, G->ad_play_light_sound);
			// };
			QCPP_LEAVE(); return;
		}
		// ambientsound (self.origin, self.noise, self.volume, ad_ATTN_QUIET);
		QBUILTIN(qb::ambientsound, E(G->self)->origin, QF(E(G->self)->noise), E(G->self)->volume, G->ad_ATTN_QUIET);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:140
void ad_setup_light_static ()
{
	QCPP_ENTERF(10793, 4);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.spawnflags & ad_LIGHT_NOSTATIC) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.mdl) setmodel (self, self.mdl);
	if (E(G->self)->mdl)
	{
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	}
	// if (vr_spawn_live) return;
	if (G->vr_spawn_live != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_part_emitter && self.ad_part_static == ad_FALSE) return;
	t0 = QF(E(G->self)->ad_part_emitter);
	if (QI(t0))
	{
		t1 = E(G->self)->ad_part_static == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		QCPP_LEAVE(); return;
	}
	// makestatic (self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:155
void ad_setup_vanilla_nostatic ()
{
	QCPP_ENTERF(10794, 4);
	// if (self.spawnflags & ad_LIGHT_NOSTATIC) self.ad_part_static = ad_FALSE;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		QSETF(G->self, fld::ad_part_static, 508861, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.targetname != "") self.ad_part_static = ad_FALSE;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETF(G->self, fld::ad_part_static, 508867, 0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_part_static = ad_TRUE;
	QSETF(G->self, fld::ad_part_static, 508870, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:164
void ad_setup_quoth_nostatic ()
{
	QCPP_ENTERF(10795, 4);
	float t0;
	// if (self.spawnflags & ad_LIGHT_QUOTHNOSTAT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_LIGHT_QUOTHNOSTAT);
		t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
		QSETF(G->self, fld::spawnflags, 508881, t0);
		// self.spawnflags = self.spawnflags | ad_LIGHT_NOSTATIC;
		QSETF(G->self, fld::spawnflags, 508885, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:174
void ad_setup_light_particle (float ad_pe_style)
{
	QCPP_ENTERF(10796, 4);
	// if (self.spawnflags & ad_LIGHT_NOEFFECTS) return;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES ) {
	F(OFS_RETURN) = qc::ad_query_configflag(G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F(OFS_RETURN) == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		// self.ad_part_active = ad_pe_style;
		QSETF(G->self, fld::ad_part_active, 508897, ad_pe_style);
		// if (self.spawnflags & ad_LIGHT_STARTOFF) self.lip = ad_PARTICLE_START_OFF;
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			QSETF(G->self, fld::lip, 508903, G->TRUE_);
			// else self.lip = ad_PARTICLE_START_ON;
		}
		else
		{
			QSETF(G->self, fld::lip, 508906, G->VR_ATT_DAGGER_);
			// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, self.lip);
		}
		I(OFS_RETURN) = qc::ad_spawn_pemitter(G->self, G->self, E(G->self)->ad_part_active, E(G->self)->lip);
		QSETI(G->self, fld::ad_part_emitter, 508913, I(OFS_RETURN));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:187
void ad_light_part_emitter_on ()
{
	QCPP_ENTERF(10797, 2);
	int t0;
	// if (self.ad_part_emitter) {
	if (E(G->self)->ad_part_emitter)
	{
		// if (ad_ext_dppart && self.ad_part_emitter.state == ad_STATE_OFF)
		t0 = QI(G->ad_ext_dppart != 0.0f);
		if (t0)
		{
			t0 = QI(E(E(G->self)->ad_part_emitter)->state == G->VR_ATT_DAGGER_);
		}
		if (G->ad_ext_dppart && QF(t0))
		{
			// pointparticles(particleeffectnum(ad_DPP_BURSTFLAME), self.origin, '0 0 0', 1);
			QBUILTIN(qb::particleeffectnum, G->ad_DPP_BURSTFLAME);
			QBUILTIN(qb::pointparticles, F(OFS_RETURN), E(G->self)->origin, glm::vec3(0.0f, 0.0f, 0.0f), 1.0f);
		}
		// ad_misc_particle_on(self.ad_part_emitter);
		qc::ad_misc_particle_on(QI(QF(E(G->self)->ad_part_emitter)));
	}
	// if (self.ad_attachment) {
	if (E(G->self)->ad_attachment)
	{
		// self.ad_attachment.think = ad_play_light_sound;
		QSETI(E(G->self)->ad_attachment, fld::think, 508937, G->ad_play_light_sound);
		// self.ad_attachment.nextthink = time + 0.1;
		QSETF(E(G->self)->ad_attachment, fld::nextthink, 508941, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:201
void ad_light_on ()
{
	QCPP_ENTERF(10798, 4);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 508944, G->TRUE_);
	// if (self.mdl) setmodel (self, self.mdl);
	if (E(G->self)->mdl)
	{
		QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	}
	// if (self.style > 0)
	if (E(G->self)->style > 0.0f)
	{
		// lightstyle(self.style, ad_light_style_str[self.style]);
		qc::ArrayGet_ad_light_style_str(E(G->self)->style);
		QBUILTIN(qb::lightstyle, E(G->self)->style, F(OFS_RETURN));
	}
	// ad_light_part_emitter_on();
	qc::ad_light_part_emitter_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:217
void ad_light_off ()
{
	QCPP_ENTERF(10799, 4);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 508961, G->VR_ATT_DAGGER_);
	// if (self.mdl) {
	if (E(G->self)->mdl)
	{
		// self.modelindex = 0;
		QSETF(G->self, fld::modelindex, 508965, 0.0f);
		// self.model = "";
		QSETI(G->self, fld::model, 508967, QSTR(53425, ""));
	}
	// lightstyle(self.style, "a");
	QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55407, "a"));
	// if (self.ad_attachment)
	if (E(G->self)->ad_attachment)
	{
		// sound (self.ad_attachment, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_STATIC);
		qc::sound(QI(QF(E(G->self)->ad_attachment)), G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:232
void ad_light_customstyle_finish ()
{
	QCPP_ENTERF(10800, 3);
	float t1;
	int t0 = I(77499); // (read before written on a path: the VM's slot)
	// if (self.style >= ad_mapstyle_start && self.targetname == "") {
	t1 = E(G->self)->style >= G->ad_mapstyle_start;
	if (QI(t1))
	{
		t0 = QI(QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")));
	}
	if (t1 && QF(t0))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[LIGHT]\b style ("); dprint(ftos(self.style));
		QBUILTIN(qb::dprint, QSTR(68247, "....... style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->style));
		// dprint(") cannot be used, error!\n");
		QBUILTIN(qb::dprint, QSTR(68248, ") cannot be used, error!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_customstyle_remap > 0 && self.ad_customstyle_remap == self.style) {
	t1 = E(G->self)->ad_customstyle_remap > 0.0f;
	if (QI(t1))
	{
		t0 = QI(E(G->self)->ad_customstyle_remap == E(G->self)->style);
	}
	if (t1 && QF(t0))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[LIGHT]\b remap and style are the same!\n");
		QBUILTIN(qb::dprint, QSTR(68249, "....... remap and style are the same!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_customstyle_remap > 0 && self.style > 0) {
	t1 = E(G->self)->ad_customstyle_remap > 0.0f;
	if (QI(t1))
	{
		t0 = QI(E(G->self)->style > 0.0f);
	}
	if (t1 && QF(t0))
	{
		// self.ad_customstyle_string = ad_light_style_str[self.ad_customstyle_remap];
		qc::ArrayGet_ad_light_style_str(E(G->self)->ad_customstyle_remap);
		QSETI(G->self, fld::ad_customstyle_string, 509027, I(OFS_RETURN));
		// dprint("\b[LIGHT]\b ("); dprint(self.classname);
		QBUILTIN(qb::dprint, QSTR(68250, "....... ("));
		QBUILTIN(qb::dprint, QF(E(G->self)->classname));
		// dprint(") style ("); dprint(ftos(self.style));
		QBUILTIN(qb::dprint, QSTR(68251, ") style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->style));
		// dprint(") remap ("); dprint(ftos(self.ad_customstyle_remap));
		QBUILTIN(qb::dprint, QSTR(68252, ") remap ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_customstyle_remap));
		// dprint(")\n");
		QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
	}
	// if (self.ad_customstyle_string != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_customstyle_string, QSTR(53425, ""))))
	{
		// ad_light_style_str[self.style] = self.ad_customstyle_string;
		qc::ArraySet_ad_light_style_str(E(G->self)->style, E(G->self)->ad_customstyle_string);
		// lightstyle(self.style, self.ad_customstyle_string);
		QBUILTIN(qb::lightstyle, E(G->self)->style, QF(E(G->self)->ad_customstyle_string));
		// if (self.ad_customstyle_remap == 0) {
		if (E(G->self)->ad_customstyle_remap == 0.0f)
		{
			// dprint("\b[LIGHT]\b ("); dprint(self.classname);
			QBUILTIN(qb::dprint, QSTR(68250, "....... ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->classname));
			// dprint(") style ("); dprint(ftos(self.style));
			QBUILTIN(qb::dprint, QSTR(68251, ") style ("));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->style));
			// dprint(") string ("); dprint(self.ad_customstyle_string);
			QBUILTIN(qb::dprint, QSTR(68253, ") string ("));
			QBUILTIN(qb::dprint, QF(E(G->self)->ad_customstyle_string));
			// dprint(")\n");
			QBUILTIN(qb::dprint, QSTR(62831, ")\n"));
		}
		// if (self.targetname != "") {
	}
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		// self.use = ad_entity_state_use;
		QSETI(G->self, fld::use, 509080, G->ad_entity_state_use);
		// if (!self.ad_estate_on) self.ad_estate_on = ad_light_on;
		if (!E(G->self)->ad_estate_on)
		{
			QSETI(G->self, fld::ad_estate_on, 509084, G->ad_light_on);
		}
		// if (!self.ad_estate_off) self.ad_estate_off = ad_light_off;
		if (!E(G->self)->ad_estate_off)
		{
			QSETI(G->self, fld::ad_estate_off, 509088, G->ad_light_off);
		}
		// if (self.spawnflags & ad_LIGHT_STARTOFF) self.ad_estate_off();
		if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			QCALLD(E(G->self)->ad_estate_off);
			// else self.ad_estate_on();
			goto s509110;
		}
		QCALLD(E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_LIGHT) remove(self);
	if (E(G->self)->ad_classtype == G->MAX_CHARMER_DISTANCE_)
	{
		QBUILTIN(qb::remove, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_classtype == ad_CT_LIGHTSTATIC) ad_setup_light_static();
	if (E(G->self)->ad_classtype == G->ad_PARTICLE_STYLE_PENT)
	{
		qc::ad_setup_light_static();
	}
	// };
s509110:
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:302
void ad_light_customstyle_start ()
{
	QCPP_ENTERF(10801, 3);
	// if (self.style < 0 || self.style >= ad_LIGHT_MAXLIGHTSTYLE) {
	if (E(G->self)->style < 0.0f || E(G->self)->style >= G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[LIGHT]\b light style ("); dprint(ftos(self.style));
		QBUILTIN(qb::dprint, QSTR(68254, "....... light style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->style));
		// dprint(") out of range!\n");
		QBUILTIN(qb::dprint, QSTR(68255, ") out of range!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_customstyle_remap < 0 || self.ad_customstyle_remap >= ad_LIGHT_MAXLIGHTSTYLE) {
	if (E(G->self)->ad_customstyle_remap < 0.0f || E(G->self)->ad_customstyle_remap >= G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker(E(G->self)->origin, G->cVR_OffHand);
		// dprint("\b[LIGHT]\b remap style ("); dprint(ftos(self.ad_customstyle_remap));
		QBUILTIN(qb::dprint, QSTR(68256, "....... remap style ("));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, E(G->self)->ad_customstyle_remap));
		// dprint(") out of range!\n");
		QBUILTIN(qb::dprint, QSTR(68255, ") out of range!\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.ad_customstyle_string != "") {
	if (QI(QCPP_SNE(E(G->self)->ad_customstyle_string, QSTR(53425, ""))))
	{
		// self.ad_customstyle_remap = 0;
		QSETF(G->self, fld::ad_customstyle_remap, 509156, 0.0f);
		// self.think = ad_light_customstyle_finish;
		QSETI(G->self, fld::think, 509158, G->ad_light_customstyle_finish);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 509161, G->time + 0.100000001f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_customstyle_remap > 0 && self.style > 0) {
	if (E(G->self)->ad_customstyle_remap > 0.0f && E(G->self)->style > 0.0f)
	{
		// self.ad_customstyle_string = "";
		QSETI(G->self, fld::ad_customstyle_string, 509171, QSTR(53425, ""));
		// self.think = ad_light_customstyle_finish;
		QSETI(G->self, fld::think, 509173, G->ad_light_customstyle_finish);
		// self.nextthink = time + 0.3;
		QSETF(G->self, fld::nextthink, 509176, G->time + 0.300000012f);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.targetname != "") ad_light_customstyle_finish();
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		qc::ad_light_customstyle_finish();
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_classtype == ad_CT_LIGHT) remove(self);
	if (E(G->self)->ad_classtype == G->MAX_CHARMER_DISTANCE_)
	{
		QBUILTIN(qb::remove, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.ad_classtype == ad_CT_LIGHTSTATIC) ad_setup_light_static();
	if (E(G->self)->ad_classtype == G->ad_PARTICLE_STYLE_PENT)
	{
		qc::ad_setup_light_static();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:397
void ad_light ()
{
	QCPP_ENTERF(10802, 3);
	// if (self.mdl != "") precache_model (self.mdl);
	if (QI(QCPP_SNE(E(G->self)->mdl, QSTR(53425, ""))))
	{
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	}
	// self.ad_classtype = ad_CT_LIGHT;
	QSETF(G->self, fld::ad_classtype, 509200, G->MAX_CHARMER_DISTANCE_);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:433
void ad_light_fluoro ()
{
	QCPP_ENTERF(10803, 3);
	// if (self.noise == "") self.noise = "ambience/fl_hum1.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 509207, QSTR(56716, "ambience/fl_hum1.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509211, G->ad_PARTICLE_STYLE_PENT);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:474
void ad_light_fluorospark ()
{
	QCPP_ENTERF(10804, 3);
	// if (self.noise == "") self.noise = "ambience/buzz1.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 509220, QSTR(56717, "ambience/buzz1.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (!self.style) self.style = 10;
	if (!QI(E(G->self)->style))
	{
		QSETF(G->self, fld::style, 509226, 10.0f);
	}
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509228, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:520
void ad_light_globe ()
{
	QCPP_ENTERF(10805, 4);
	// self.mdl = "progs/s_light.spr";
	QSETI(G->self, fld::mdl, 509234, QSTR(56718, "progs/s_light.spr"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509245, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:564
void ad_light_torch_on ()
{
	QCPP_ENTERF(10806, 7);
	// self.frame = 0;
	QSETF(G->self, fld::frame, 509250, 0.0f);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 509252, G->TRUE_);
	// if (self.style > 0) lightstyle(self.style, ad_light_style_str[self.style]);
	if (E(G->self)->style > 0.0f)
	{
		qc::ArrayGet_ad_light_style_str(E(G->self)->style);
		QBUILTIN(qb::lightstyle, E(G->self)->style, F(OFS_RETURN));
	}
	// ad_light_part_emitter_on();
	qc::ad_light_part_emitter_on();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:575
void ad_light_torch_off ()
{
	QCPP_ENTERF(10807, 7);
	// self.frame = 1;
	QSETF(G->self, fld::frame, 509264, 1.0f);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 509266, G->VR_ATT_DAGGER_);
	// lightstyle(self.style, "a");
	QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55407, "a"));
	// if (self.ad_attachment)
	if (E(G->self)->ad_attachment)
	{
		// sound (self.ad_attachment, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_STATIC);
		qc::sound(QI(QF(E(G->self)->ad_attachment)), G->VR_ATT_DAGGER_, G->ad_SOUND_EMPTY, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:585
void ad_light_torch_small_walltorch ()
{
	QCPP_ENTERF(10808, 3);
	// if (self.mdl == "") self.mdl = "progs/flame.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 509283, QSTR(56719, "progs/flame.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "ambience/fire1.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 509290, QSTR(55271, "ambience/fire1.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (!self.waitmin) self.waitmin = 2.165;
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 509296, 2.16499996f);
	}
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.angles_y < 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y < 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 509311, F(OFS_RETURN));
	}
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509313, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMET);
	qc::ad_setup_light_particle(G->VR_ARC_SETTLE_);
	// self.ad_estate_on = ad_light_torch_on;
	QSETI(G->self, fld::ad_estate_on, 509319, G->ad_light_torch_on);
	// self.ad_estate_off = ad_light_torch_off;
	QSETI(G->self, fld::ad_estate_off, 509321, G->ad_light_torch_off);
	// VR_AD_FireSpot(2); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot(2.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:647
void ad_light_flame_large_yellow ()
{
	QCPP_ENTERF(10809, 3);
	// if (self.mdl == "") self.mdl = "progs/flame2.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 509330, QSTR(55323, "progs/flame2.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "ambience/fire1.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 509337, QSTR(55271, "ambience/fire1.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (!self.waitmin) self.waitmin = 2.165;
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 509343, 2.16499996f);
	}
	// if (ad_engine == ad_ENG_DPEXT) self.effects = self.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::effects, 509349, E(G->self)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.frame = 1;   // Switch to frame group 2 (larger flame)
	QSETF(G->self, fld::frame, 509358, 1.0f);
	// if (!self.alpha) self.alpha = 0.8;
	if (!QI(E(G->self)->alpha))
	{
		QSETF(G->self, fld::alpha, 509362, 0.800000012f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 509370, F(OFS_RETURN));
	}
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509372, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMEL);
	qc::ad_setup_light_particle(G->VR_PROP_BREAK_HEALTH_);
	// VR_AD_FireSpot(1); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot(1.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:710
void ad_light_flame_small_yellow ()
{
	QCPP_ENTERF(10810, 3);
	// if (self.mdl == "") self.mdl = "progs/flame2.mdl";
	if (QCPP_SEQ(E(G->self)->mdl, QSTR(53425, "")))
	{
		QSETI(G->self, fld::mdl, 509385, QSTR(55323, "progs/flame2.mdl"));
	}
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// if (self.noise == "") self.noise = "ambience/fire1.wav";
	if (QCPP_SEQ(E(G->self)->noise, QSTR(53425, "")))
	{
		QSETI(G->self, fld::noise, 509392, QSTR(55271, "ambience/fire1.wav"));
	}
	// precache_sound (self.noise);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise));
	// if (!self.waitmin) self.waitmin = 2.165;
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 509398, 2.16499996f);
	}
	// if (ad_engine == ad_ENG_DPEXT) self.effects = self.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		QSETF(G->self, fld::effects, 509404, E(G->self)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (!self.alpha) self.alpha = 0.8;
	if (!QI(E(G->self)->alpha))
	{
		QSETF(G->self, fld::alpha, 509415, 0.800000012f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 509423, F(OFS_RETURN));
	}
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509425, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// self.ad_part_active = ad_PARTICLE_STYLE_FLAMES;
	QSETF(G->self, fld::ad_part_active, 509429, G->ad_PARTICLE_STYLE_FLAMES);
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle(G->ad_PARTICLE_STYLE_FLAMES);
	// VR_AD_FireSpot(0); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot(0.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:742
void ad_light_flame_small_white ()
{
	QCPP_ENTERF(10811, 1);
	// void() ad_light_flame_small_white = { ad_light_flame_small_yellow(); };
	QCPP_CALL(509437, 0, qct::ad_light_flame_small_yellow);
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:773
void ad_light_postlight ()
{
	QCPP_ENTERF(10812, 4);
	// self.mdl = "progs/misc_lightpost.mdl";
	QSETI(G->self, fld::mdl, 509439, QSTR(68258, "progs/misc_lightpost.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509443, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:813
void ad_light_tubelight ()
{
	QCPP_ENTERF(10813, 4);
	// self.mdl = "progs/misc_lighttube.mdl";
	QSETI(G->self, fld::mdl, 509449, QSTR(68259, "progs/misc_lighttube.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509453, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:855
void ad_light_flame_pyre ()
{
	QCPP_ENTERF(10814, 4);
	// self.mdl = "progs/misc_flame_big.mdl";
	QSETI(G->self, fld::mdl, 509459, QSTR(68260, "progs/misc_flame_big.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509463, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMEL);
	qc::ad_setup_light_particle(G->VR_PROP_BREAK_HEALTH_);
	// VR_AD_FireSpot(1); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot(1.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:902
void ad_light_flame_brazier_short ()
{
	QCPP_ENTERF(10815, 4);
	// self.mdl = "progs/misc_brazshrt.mdl";
	QSETI(G->self, fld::mdl, 509474, QSTR(68261, "progs/misc_brazshrt.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509478, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle(G->ad_PARTICLE_STYLE_FLAMES);
	// VR_AD_FireSpot(0); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot(0.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:949
void ad_light_flame_brazier_tall ()
{
	QCPP_ENTERF(10816, 4);
	// self.mdl = "progs/misc_braztall.mdl";
	QSETI(G->self, fld::mdl, 509489, QSTR(68262, "progs/misc_braztall.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509493, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle(G->ad_PARTICLE_STYLE_FLAMES);
	// VR_AD_FireSpot(0); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot(0.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:996
void ad_light_torch_long_walltorch ()
{
	QCPP_ENTERF(10817, 4);
	// self.mdl = "progs/misc_longtrch.mdl";
	QSETI(G->self, fld::mdl, 509504, QSTR(68263, "progs/misc_longtrch.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509508, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound();
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle(G->ad_PARTICLE_STYLE_FLAMES);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:1041
void ad_light_fixture1 ()
{
	QCPP_ENTERF(10818, 4);
	// self.mdl = "progs/misc_fixture1.mdl";
	QSETI(G->self, fld::mdl, 509517, QSTR(68264, "progs/misc_fixture1.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.angles_y = self.fixangle;
	QSETF(G->self, fld::angles_y, 509522, E(G->self)->fixangle);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	QSETF(G->self, fld::ad_classtype, 509524, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic();
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:1089
void ad_light_candle_on ()
{
	QCPP_ENTERF(10819, 11);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 509530, G->TRUE_);
	// self.frame = 1 + (self.t_width-1)*2;
	QSETF(G->self, fld::frame, 509536, 1.0f + ((E(G->self)->t_width + -1.0f) * 2.0f));
	// if (self.style > 0) lightstyle(self.style, ad_light_style_str[self.style]);
	if (E(G->self)->style > 0.0f)
	{
		qc::ArrayGet_ad_light_style_str(E(G->self)->style);
		QBUILTIN(qb::lightstyle, E(G->self)->style, F(OFS_RETURN));
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:1098
void ad_light_candle_off ()
{
	QCPP_ENTERF(10820, 10);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 509547, G->VR_ATT_DAGGER_);
	// self.frame = (self.t_width-1)*2;
	QSETF(G->self, fld::frame, 509552, (E(G->self)->t_width + -1.0f) * 2.0f);
	// lightstyle(self.style, "a");
	QBUILTIN(qb::lightstyle, E(G->self)->style, QSTR(55407, "a"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:1106
void ad_light_candle_setup ()
{
	QCPP_ENTERF(10821, 3);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (ad_engine == ad_ENG_DPEXT && !(self.spawnflags & ad_LIGHT_CANDLESHADOW))
	if (G->ad_engine == G->VR_ATT_DAGGER_ && !(float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_))
	{
		// self.effects = self.effects + ad_EF_NOSHADOW;
		QSETF(G->self, fld::effects, 509574, E(G->self)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E(G->self)->angles.y <= 0.0f)
	{
		F(OFS_RETURN) = qbi::rint(qbi::random() * 359.0f);
		QSETF(G->self, fld::angles_y, 509582, F(OFS_RETURN));
	}
	// if (self.spawnflags & ad_LIGHT_FLAMEOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_estate = ad_ESTATE_OFF;
		QSETF(G->self, fld::ad_estate, 509588, G->VR_ATT_DAGGER_);
		// self.frame = (self.t_width-1)*2;
		QSETF(G->self, fld::frame, 509593, (E(G->self)->t_width + -1.0f) * 2.0f);
	}
	// if (self.spawnflags & ad_ENT_SPNSTATIC) makestatic(self);
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QBUILTIN(qb::makestatic, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_estate_on = ad_light_candle_on;
	QSETI(G->self, fld::ad_estate_on, 509602, G->ad_light_candle_on);
	// self.ad_estate_off = ad_light_candle_off;
	QSETI(G->self, fld::ad_estate_off, 509604, G->ad_light_candle_off);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_lights.qc:1137
void ad_light_candle ()
{
	QCPP_ENTERF(10822, 2);
	float t0;
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	// precache_model ("progs/misc_candle1.mdl");
	QBUILTIN(qb::precache_model, QSTR(68265, "progs/misc_candle1.mdl"));
	// precache_model ("progs/misc_candle2.mdl");
	QBUILTIN(qb::precache_model, QSTR(68266, "progs/misc_candle2.mdl"));
	// precache_model ("progs/misc_candle3.mdl");
	QBUILTIN(qb::precache_model, QSTR(68267, "progs/misc_candle3.mdl"));
	// if (self.height < 0) self.height = 1 + rint(random()*2);
	if (E(G->self)->height < 0.0f)
	{
		t0 = 1.0f + qbi::rint(qbi::random() * 2.0f);
		t1 = QCPP_ADDRESS(G->self, fld::height, 509621);
		QCPP_STOREP(t1, QI(t0));
	}
	// if (self.height == 1) self.mdl = "progs/misc_candle1.mdl";
	if (E(G->self)->height == 1.0f)
	{
		QSETI(G->self, fld::mdl, 509626, QSTR(68265, "progs/misc_candle1.mdl"));
		// else if (self.height == 2) self.mdl = "progs/misc_candle2.mdl";
	}
	else if (E(G->self)->height == 2.0f)
	{
		QSETI(G->self, fld::mdl, 509632, QSTR(68266, "progs/misc_candle2.mdl"));
		// else self.mdl = "progs/misc_candle3.mdl";
	}
	else
	{
		QSETI(G->self, fld::mdl, 509635, QSTR(68267, "progs/misc_candle3.mdl"));
		// if (self.t_width < 0) self.t_width = 1 + rint(random()*2);
	}
	if (E(G->self)->t_width < 0.0f)
	{
		t0 = 1.0f + qbi::rint(qbi::random() * 2.0f);
		QSETF(G->self, fld::t_width, 509644, t0);
		// else if (self.t_width == 0 || self.t_width > 3) self.t_width = 1;
	}
	else
	{
		t0 = E(G->self)->t_width == 0.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->t_width > 3.0f);
		}
		if (t0 || QF(t1))
		{
			QSETF(G->self, fld::t_width, 509654, 1.0f);
		}
		// self.modelindex = 0;
	}
	QSETF(G->self, fld::modelindex, 509656, 0.0f);
	// self.model = ad_string_null;    // hide bmodel surface
	QSETI(G->self, fld::model, 509658, G->ad_string_null);
	// self.frame = 1 + (self.t_width-1)*2; // Def = on state
	QSETF(G->self, fld::frame, 509664, 1.0f + ((E(G->self)->t_width + -1.0f) * 2.0f));
	// self.movetype = ad_MOVETYPE_NONE;   // Create baseline
	QSETF(G->self, fld::movetype, 509666, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 509668, 0.0f);
	// self.nextthink = 0;
	QSETF(G->self, fld::nextthink, 509670, 0.0f);
	// if (!self.lip) self.lip = 16;
	if (!QI(E(G->self)->lip))
	{
		QSETF(G->self, fld::lip, 509674, 16.0f);
	}
	// self.origin_z = self.origin_z - self.lip;
	t0 = E(G->self)->origin.z - E(G->self)->lip;
	t1 = QCPP_ADDRESS(G->self, fld::origin_z, 509679);
	QCPP_STOREP(t1, QI(t0));
	// if (self.spawnflags & ad_ENT_SPNSTATIC) ad_light_candle_setup();
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		qc::ad_light_candle_setup();
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_lighttarget != "" && !self.style) {
	t0 = QCPP_SNE(E(G->self)->ad_lighttarget, QSTR(53425, ""));
	if (QI(t0))
	{
		t1 = QI(!E(G->self)->style);
	}
	if (t0 && QF(t1))
	{
		// self.targetname = self.ad_lighttarget;
		QSETI(G->self, fld::targetname, 509695, E(G->self)->ad_lighttarget);
		// self.ad_estate = ad_ESTATE_OFF;
		QSETF(G->self, fld::ad_estate, 509697, G->VR_ATT_DAGGER_);
		// self.use = ad_entity_state_use;
		QSETI(G->self, fld::use, 509699, G->ad_entity_state_use);
		// self.ad_estate_on = ad_light_candle_setup;
		QSETI(G->self, fld::ad_estate_on, 509701, G->ad_light_candle_setup);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_light_candle_setup();
	qc::ad_light_candle_setup();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ad_light_style_str ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_light_style_str (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_ad_light_style_str ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_light_style_str (F(OFS_PARM0));
}
void ad_light_style_boundary ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_style_boundary ();
	QCPP_DONEG();
}
void ad_light_style_setuparray ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_style_setuparray ();
	QCPP_DONEG();
}
void ad_play_light_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_play_light_sound ();
	QCPP_DONEG();
}
void ad_setup_light_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_light_sound ();
	QCPP_DONEG();
}
void ad_setup_light_static ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_light_static ();
	QCPP_DONEG();
}
void ad_setup_vanilla_nostatic ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_vanilla_nostatic ();
	QCPP_DONEG();
}
void ad_setup_quoth_nostatic ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_quoth_nostatic ();
	QCPP_DONEG();
}
void ad_setup_light_particle ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_light_particle (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_light_part_emitter_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_part_emitter_on ();
	QCPP_DONEG();
}
void ad_light_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_on ();
	QCPP_DONEG();
}
void ad_light_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_off ();
	QCPP_DONEG();
}
void ad_light_customstyle_finish ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_customstyle_finish ();
	QCPP_DONEG();
}
void ad_light_customstyle_start ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_customstyle_start ();
	QCPP_DONEG();
}
void ad_light ()
{
	float *const qg = qcvm->globals;
	qc::ad_light ();
	QCPP_DONEG();
}
void ad_light_fluoro ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_fluoro ();
	QCPP_DONEG();
}
void ad_light_fluorospark ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_fluorospark ();
	QCPP_DONEG();
}
void ad_light_globe ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_globe ();
	QCPP_DONEG();
}
void ad_light_torch_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_torch_on ();
	QCPP_DONEG();
}
void ad_light_torch_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_torch_off ();
	QCPP_DONEG();
}
void ad_light_torch_small_walltorch ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_torch_small_walltorch ();
	QCPP_DONEG();
}
void ad_light_flame_large_yellow ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_flame_large_yellow ();
	QCPP_DONEG();
}
void ad_light_flame_small_yellow ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_flame_small_yellow ();
	QCPP_DONEG();
}
void ad_light_flame_small_white ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_flame_small_white ();
	QCPP_DONEG();
}
void ad_light_postlight ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_postlight ();
	QCPP_DONEG();
}
void ad_light_tubelight ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_tubelight ();
	QCPP_DONEG();
}
void ad_light_flame_pyre ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_flame_pyre ();
	QCPP_DONEG();
}
void ad_light_flame_brazier_short ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_flame_brazier_short ();
	QCPP_DONEG();
}
void ad_light_flame_brazier_tall ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_flame_brazier_tall ();
	QCPP_DONEG();
}
void ad_light_torch_long_walltorch ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_torch_long_walltorch ();
	QCPP_DONEG();
}
void ad_light_fixture1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_fixture1 ();
	QCPP_DONEG();
}
void ad_light_candle_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_candle_on ();
	QCPP_DONEG();
}
void ad_light_candle_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_candle_off ();
	QCPP_DONEG();
}
void ad_light_candle_setup ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_candle_setup ();
	QCPP_DONEG();
}
void ad_light_candle ()
{
	float *const qg = qcvm->globals;
	qc::ad_light_candle ();
	QCPP_DONEG();
}
} // namespace qct
