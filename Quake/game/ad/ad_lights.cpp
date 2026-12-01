// ad_lights.cpp -- the game code of QuakeC's ad/ad_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_lights.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int ad_light_style_str = 27209;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int height = 536;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// ad/ad_lights.qc:39
void ArraySet_ad_light_style_str (float indexs___, int value___)
{
	QCPP_ENTERF (24986);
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
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->ad_light_style_str[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->ad_light_style_str[2] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 4.0f)
							{
								G->ad_light_style_str[3] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 5.0f)
						{
							G->ad_light_style_str[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->ad_light_style_str[5] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 7.0f)
						{
							G->ad_light_style_str[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->ad_light_style_str[7] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 9.0f)
						{
							G->ad_light_style_str[8] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 10.0f)
						{
							G->ad_light_style_str[9] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 11.0f)
						{
							G->ad_light_style_str[10] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 12.0f)
						{
							G->ad_light_style_str[11] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->ad_light_style_str[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ad_light_style_str[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ad_light_style_str[14] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 16.0f)
					{
						G->ad_light_style_str[15] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 25.0f)
				{
					if (indexs___ < 21.0f)
					{
						if (indexs___ < 17.0f)
						{
							G->ad_light_style_str[16] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 18.0f)
						{
							G->ad_light_style_str[17] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 19.0f)
						{
							G->ad_light_style_str[18] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 20.0f)
						{
							G->ad_light_style_str[19] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 21.0f)
					{
						G->ad_light_style_str[20] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 22.0f)
					{
						G->ad_light_style_str[21] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 23.0f)
					{
						G->ad_light_style_str[22] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 24.0f)
					{
						G->ad_light_style_str[23] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 29.0f)
				{
					if (indexs___ < 25.0f)
					{
						G->ad_light_style_str[24] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 26.0f)
					{
						G->ad_light_style_str[25] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 27.0f)
					{
						G->ad_light_style_str[26] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 28.0f)
					{
						G->ad_light_style_str[27] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 29.0f)
				{
					G->ad_light_style_str[28] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 30.0f)
				{
					G->ad_light_style_str[29] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 31.0f)
				{
					G->ad_light_style_str[30] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 32.0f)
				{
					G->ad_light_style_str[31] = value___;
					QCPP_LEAVE ();
					return;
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
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 34.0f)
						{
							G->ad_light_style_str[33] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 35.0f)
						{
							G->ad_light_style_str[34] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 36.0f)
						{
							G->ad_light_style_str[35] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 37.0f)
					{
						G->ad_light_style_str[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->ad_light_style_str[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->ad_light_style_str[38] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						G->ad_light_style_str[39] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 45.0f)
				{
					if (indexs___ < 41.0f)
					{
						G->ad_light_style_str[40] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 42.0f)
					{
						G->ad_light_style_str[41] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 43.0f)
					{
						G->ad_light_style_str[42] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 44.0f)
					{
						G->ad_light_style_str[43] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 45.0f)
				{
					G->ad_light_style_str[44] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					G->ad_light_style_str[45] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 47.0f)
				{
					G->ad_light_style_str[46] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 48.0f)
				{
					G->ad_light_style_str[47] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 57.0f)
			{
				if (indexs___ < 53.0f)
				{
					if (indexs___ < 49.0f)
					{
						G->ad_light_style_str[48] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 50.0f)
					{
						G->ad_light_style_str[49] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 51.0f)
					{
						G->ad_light_style_str[50] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 52.0f)
					{
						G->ad_light_style_str[51] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 53.0f)
				{
					G->ad_light_style_str[52] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 54.0f)
				{
					G->ad_light_style_str[53] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 55.0f)
				{
					G->ad_light_style_str[54] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 56.0f)
				{
					G->ad_light_style_str[55] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 61.0f)
			{
				if (indexs___ < 57.0f)
				{
					G->ad_light_style_str[56] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 58.0f)
				{
					G->ad_light_style_str[57] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 59.0f)
				{
					G->ad_light_style_str[58] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 60.0f)
				{
					G->ad_light_style_str[59] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 61.0f)
			{
				G->ad_light_style_str[60] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 62.0f)
			{
				G->ad_light_style_str[61] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 63.0f)
			{
				G->ad_light_style_str[62] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 64.0f)
			{
				G->ad_light_style_str[63] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_lights.qc:39
void ArrayGet_ad_light_style_str (float __indexg)
{
	QCPP_ENTERF (24987);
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
							QCPP_RETURNG (g::ad_light_style_str);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::ad_light_style_str + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::ad_light_style_str + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::ad_light_style_str + 3);
							return;
						}
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 7);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 8);
						return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 10);
						return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 11);
						return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 14);
					return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 15);
					return;
				}
			}
			if (__indexg < 25.0f)
			{
				if (__indexg < 21.0f)
				{
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 16);
						return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 17);
						return;
					}
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 18);
						return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 19);
						return;
					}
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 20);
					return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 21);
					return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 23);
					return;
				}
			}
			if (__indexg < 29.0f)
			{
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 26);
					return;
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 27);
					return;
				}
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 30);
				return;
			}
			if (__indexg < 32.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 31);
				return;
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
						QCPP_RETURNG (g::ad_light_style_str + 32);
						return;
					}
					if (__indexg < 34.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 33);
						return;
					}
					if (__indexg < 35.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 34);
						return;
					}
					if (__indexg < 36.0f)
					{
						QCPP_RETURNG (g::ad_light_style_str + 35);
						return;
					}
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 39);
					return;
				}
			}
			if (__indexg < 45.0f)
			{
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 40);
					return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 41);
					return;
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 43);
					return;
				}
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 45);
				return;
			}
			if (__indexg < 47.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 46);
				return;
			}
			if (__indexg < 48.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 47);
				return;
			}
		}
		if (__indexg < 57.0f)
		{
			if (__indexg < 53.0f)
			{
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 48);
					return;
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 50);
					return;
				}
				if (__indexg < 52.0f)
				{
					QCPP_RETURNG (g::ad_light_style_str + 51);
					return;
				}
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 53);
				return;
			}
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 54);
				return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 55);
				return;
			}
		}
		if (__indexg < 61.0f)
		{
			if (__indexg < 57.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 56);
				return;
			}
			if (__indexg < 58.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 57);
				return;
			}
			if (__indexg < 59.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 58);
				return;
			}
			if (__indexg < 60.0f)
			{
				QCPP_RETURNG (g::ad_light_style_str + 59);
				return;
			}
		}
		if (__indexg < 61.0f)
		{
			QCPP_RETURNG (g::ad_light_style_str + 60);
			return;
		}
		if (__indexg < 62.0f)
		{
			QCPP_RETURNG (g::ad_light_style_str + 61);
			return;
		}
		if (__indexg < 63.0f)
		{
			QCPP_RETURNG (g::ad_light_style_str + 62);
			return;
		}
		if (__indexg < 64.0f)
		{
			QCPP_RETURNG (g::ad_light_style_str + 63);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 64.0f));
	QCPP_RETURNG (g::ad_light_style_str + 63);
	return;
}


// ad/ad_lights.qc:45
void ad_light_style_boundary ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_style_boundary);
	// if (world.ad_compilerstyle_start == 0) ad_mapstyle_start = ad_LIGHT_COMPILERSTYLE;
	if (E (G->world)->ad_compilerstyle_start == 0.0f)
	{
		G->ad_mapstyle_start = G->FL_MONSTER_;
		// else ad_mapstyle_start = world.ad_compilerstyle_start;
	}
	else
	{
		G->ad_mapstyle_start = E (G->world)->ad_compilerstyle_start;
		// if (ad_mapstyle_start < ad_LIGHT_IDSTYLE) ad_mapstyle_start = ad_LIGHT_IDSTYLE;
	}
	if (G->ad_mapstyle_start < G->IID_EMPATHY_SHIELDS_)
	{
		G->ad_mapstyle_start = G->IID_EMPATHY_SHIELDS_;
	}
	// };
}

// ad/ad_lights.qc:59
void ad_light_style_setuparray ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_style_setuparray);
	float ad_loopint;
	// ad_light_style_str[0] = "m";
	G->ad_light_style_str[0] = qstr::m.id ();
	// ad_light_style_str[1] = "mmnmmommommnonmmonqnmmo";
	G->ad_light_style_str[1] = qstr::mmnmmommommnonmmonqnmmo.id ();
	// ad_light_style_str[2] = "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba";
	G->ad_light_style_str[2] = qstr::abcdefghijklmnopqrstuvwxyzyxwvutsrqponml.id ();
	// ad_light_style_str[3] = "mmmmmaaaaammmmmaaaaaabcdefgabcdefg";
	G->ad_light_style_str[3] = qstr::mmmmmaaaaammmmmaaaaaabcdefgabcdefg.id ();
	// ad_light_style_str[4] = "mamamamamama";
	G->ad_light_style_str[4] = qstr::mamamamamama.id ();
	// ad_light_style_str[5] = "jklmnopqrstuvwxyzyxwvutsrqponmlkj";
	G->ad_light_style_str[5] = qstr::jklmnopqrstuvwxyzyxwvutsrqponmlkj.id ();
	// ad_light_style_str[6] = "nmonqnmomnmomomno";
	G->ad_light_style_str[6] = qstr::nmonqnmomnmomomno.id ();
	// ad_light_style_str[7] = "mmmaaaabcdefgmmmmaaaammmaamm";
	G->ad_light_style_str[7] = qstr::mmmaaaabcdefgmmmmaaaammmaamm.id ();
	// ad_light_style_str[8] = "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa";
	G->ad_light_style_str[8] = qstr::mmmaaammmaaammmabcdefaaaammmmabcdefmmmaa.id ();
	// ad_light_style_str[9] = "aaaaaaaazzzzzzzz";
	G->ad_light_style_str[9] = qstr::aaaaaaaazzzzzzzz.id ();
	// ad_light_style_str[10] = "mmamammmmammamamaaamammma";
	G->ad_light_style_str[10] = qstr::mmamammmmammamamaaamammma.id ();
	// ad_light_style_str[11] = "abcdefghijklmnopqrrqponmlkjihgfedcba";
	G->ad_light_style_str[11] = qstr::abcdefghijklmnopqrrqponmlkjihgfedcba.id ();
	// ad_loopint = ad_LIGHT_IDSTYLE;
	ad_loopint = G->IID_EMPATHY_SHIELDS_;
	// while (ad_loopint < ad_LIGHT_MAXLIGHTSTYLE) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopint < G->QVR_VRBITS0_OFFHAND_RELOADING_))
			break;
		// ad_light_style_str[ad_loopint] = "m";
		qc::ArraySet_ad_light_style_str (ad_loopint, qstr::m.id ());
		// ad_loopint = ad_loopint + 1;
		ad_loopint = ad_loopint + 1.0f;
	}
	// }
	// ad_loopint = 0;
	ad_loopint = 0.0f;
	// while (ad_loopint < ad_mapstyle_start) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopint < G->ad_mapstyle_start))
			break;
		// lightstyle(ad_loopint, ad_light_style_str[ad_loopint]);
		qc::ArrayGet_ad_light_style_str (ad_loopint);
		bi::lightstyle (ad_loopint, Str (QI (F (OFS_RETURN))));
		// ad_loopint = ad_loopint + 1;
		ad_loopint = ad_loopint + 1.0f;
	}
	// }
	// };
}

// ad/ad_lights.qc:111
void ad_play_light_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_play_light_sound);
	// if (!self.owner) return;
	if (!self->owner)
	{
		return;
	}
	// if (self.owner.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (self->owner)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// self.think = ad_play_light_sound;
	self.set (&qfields::think, G->ad_play_light_sound);
	// self.nextthink = time + self.owner.waitmin;
	self.set (&qfields::nextthink, G->time + E (self->owner)->waitmin);
	// sound (self, ad_CHAN_VOICE, self.owner.noise, self.owner.volume, ad_ATTN_STATIC);
	qc::sound (self,
	           G->VR_ATT_DAGGER_,
	           Str (QI (E (self->owner)->noise.bits ())),
	           E (self->owner)->volume,
	           G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// ad/ad_lights.qc:122
void ad_setup_light_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_light_sound);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (!self.volume) self.volume = 0.5;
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
	// if ( !(self.spawnflags & ad_LIGHT_NOSOUND) && self.noise != "" ) {
	t0 = !(float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (self->noise, qstr::empty));
	}
	if (t0 && QF (t1))
	{
		// if (self.targetname || vr_spawn_live) { // QVR: made live (the toolgun): no ambient sound reaches the game
		if (self->targetname.bits () || G->vr_spawn_live)
		{
			// self.ad_attachment = spawn();
			self.set (&qfields::ad_attachment, bi::spawn ());
			// self.ad_attachment.owner = self;
			self->ad_attachment.set (&qfields::owner, self);
			// setorigin(self.ad_attachment, self.origin);
			bi::setorigin (self->ad_attachment, self->origin);
			// self.ad_attachment.nextthink = time + 1;
			self->ad_attachment.set (&qfields::nextthink, G->time + 1.0f);
			// self.ad_attachment.think = ad_play_light_sound;
			self->ad_attachment.set (&qfields::think, G->ad_play_light_sound);
			// };
			return;
		}
		// ambientsound (self.origin, self.noise, self.volume, ad_ATTN_QUIET);
		bi::ambientsound (self->origin, self->noise, self->volume, G->ad_ATTN_QUIET);
	}
	// };
}

// ad/ad_lights.qc:140
void ad_setup_light_static (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_light_static);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (self.spawnflags & ad_LIGHT_NOSTATIC) return;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.mdl) setmodel (self, self.mdl);
	if (self->mdl.id ())
	{
		bi::setmodel (self, self->mdl);
	}
	// if (vr_spawn_live) return;
	if (G->vr_spawn_live != 0.0f)
	{
		return;
	}
	// if (self.ad_part_emitter && self.ad_part_static == ad_FALSE) return;
	t0 = self->ad_part_emitter.bits ();
	if (QI (t0))
	{
		t1 = self->ad_part_static == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		return;
	}
	// makestatic (self);
	bi::makestatic (self);
	// };
}

// ad/ad_lights.qc:155
void ad_setup_vanilla_nostatic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_vanilla_nostatic);
	// if (self.spawnflags & ad_LIGHT_NOSTATIC) self.ad_part_static = ad_FALSE;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::ad_part_static, 0.0f);
		// };
		return;
	}
	// else if (self.targetname != "") self.ad_part_static = ad_FALSE;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::ad_part_static, 0.0f);
		// };
		return;
	}
	// else self.ad_part_static = ad_TRUE;
	self.set (&qfields::ad_part_static, G->TRUE_);
	// };
}

// ad/ad_lights.qc:164
void ad_setup_quoth_nostatic (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_quoth_nostatic);
	float t0;
	// if (self.spawnflags & ad_LIGHT_QUOTHNOSTAT) {
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - (self.spawnflags & ad_LIGHT_QUOTHNOSTAT);
		t0 = self->spawnflags - (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
		self.set (&qfields::spawnflags, t0);
		// self.spawnflags = self.spawnflags | ad_LIGHT_NOSTATIC;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// };
}

// ad/ad_lights.qc:174
void ad_setup_light_particle (Ent self, float ad_pe_style)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_light_particle);
	// if (self.spawnflags & ad_LIGHT_NOEFFECTS) return;
	if ((float)((int)self->spawnflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		return;
	}
	// if (ad_query_configflag(ad_SVR_PARTICLES) == ad_SVR_PARTICLES ) {
	F (OFS_RETURN) = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
	if (F (OFS_RETURN) == G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_)
	{
		// self.ad_part_active = ad_pe_style;
		self.set (&qfields::ad_part_active, ad_pe_style);
		// if (self.spawnflags & ad_LIGHT_STARTOFF) self.lip = ad_PARTICLE_START_OFF;
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			self.set (&qfields::lip, G->TRUE_);
			// else self.lip = ad_PARTICLE_START_ON;
		}
		else
		{
			self.set (&qfields::lip, G->VR_ATT_DAGGER_);
			// self.ad_part_emitter = ad_spawn_pemitter(self, self, self.ad_part_active, self.lip);
		}
		self.set (&qfields::ad_part_emitter, qc::ad_spawn_pemitter (self, self, self->ad_part_active, self->lip));
	}
	// };
}

// ad/ad_lights.qc:187
void ad_light_part_emitter_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_part_emitter_on);
	int t0;
	// if (self.ad_part_emitter) {
	if (self->ad_part_emitter)
	{
		// if (ad_ext_dppart && self.ad_part_emitter.state == ad_STATE_OFF)
		t0 = QI (G->ad_ext_dppart != 0.0f);
		if (t0)
		{
			t0 = QI (E (self->ad_part_emitter)->state == G->VR_ATT_DAGGER_);
		}
		if (G->ad_ext_dppart && QF (t0))
		{
			// pointparticles(particleeffectnum(ad_DPP_BURSTFLAME), self.origin, '0 0 0', 1);
			bi::particleeffectnum (Str (G->ad_DPP_BURSTFLAME));
			bi::pointparticles (F (OFS_RETURN), self->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		}
		// ad_misc_particle_on(self.ad_part_emitter);
		qc::ad_misc_particle_on (self->ad_part_emitter);
	}
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_play_light_sound;
		self->ad_attachment.set (&qfields::think, G->ad_play_light_sound);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_lights.qc:201
void ad_light_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_on);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.mdl) setmodel (self, self.mdl);
	if (self->mdl.id ())
	{
		bi::setmodel (self, self->mdl);
	}
	// if (self.style > 0)
	if (self->style > 0.0f)
	{
		// lightstyle(self.style, ad_light_style_str[self.style]);
		qc::ArrayGet_ad_light_style_str (self->style);
		bi::lightstyle (self->style, Str (QI (F (OFS_RETURN))));
	}
	// ad_light_part_emitter_on();
	qc::ad_light_part_emitter_on (self);
	// };
}

// ad/ad_lights.qc:217
void ad_light_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_off);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// if (self.mdl) {
	if (self->mdl.id ())
	{
		// self.modelindex = 0;
		self.set (&qfields::modelindex, 0.0f);
		// self.model = "";
		self.set (&qfields::model, qstr::empty);
	}
	// lightstyle(self.style, "a");
	bi::lightstyle (self->style, qstr::a);
	// if (self.ad_attachment)
	if (self->ad_attachment)
	{
		// sound (self.ad_attachment, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_STATIC);
		qc::sound (self->ad_attachment, G->VR_ATT_DAGGER_, Str (G->ad_SOUND_EMPTY), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_lights.qc:232
void ad_light_customstyle_finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_customstyle_finish);
	float t1;
	int t0 = I (77499); // (read before written on a path: the VM's slot)
	// if (self.style >= ad_mapstyle_start && self.targetname == "") {
	t1 = E (G->self)->style >= G->ad_mapstyle_start;
	if (QI (t1))
	{
		t0 = QI (QCPP_SEQ (E (G->self)->targetname, qstr::empty));
	}
	if (t1 && QF (t0))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// dprint("\b[LIGHT]\b style ("); dprint(ftos(self.style));
		bi::dprint (qstr::style);
		bi::dprint (bi::ftos (E (G->self)->style));
		// dprint(") cannot be used, error!\n");
		bi::dprint (qstr::cannot_be_used_error_nl);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if (self.ad_customstyle_remap > 0 && self.ad_customstyle_remap == self.style) {
	t1 = E (G->self)->ad_customstyle_remap > 0.0f;
	if (QI (t1))
	{
		t0 = QI (E (G->self)->ad_customstyle_remap == E (G->self)->style);
	}
	if (t1 && QF (t0))
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// dprint("\b[LIGHT]\b remap and style are the same!\n");
		bi::dprint (qstr::remap_and_style_are_the_same);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if (self.ad_customstyle_remap > 0 && self.style > 0) {
	t1 = E (G->self)->ad_customstyle_remap > 0.0f;
	if (QI (t1))
	{
		t0 = QI (E (G->self)->style > 0.0f);
	}
	if (t1 && QF (t0))
	{
		// self.ad_customstyle_string = ad_light_style_str[self.ad_customstyle_remap];
		qc::ArrayGet_ad_light_style_str (E (G->self)->ad_customstyle_remap);
		game::self ().set (&qfields::ad_customstyle_string, game::Str (I (OFS_RETURN)));
		// dprint("\b[LIGHT]\b ("); dprint(self.classname);
		bi::dprint (qstr::dot_dot_dot_dot_dot_dot);
		bi::dprint (E (G->self)->classname);
		// dprint(") style ("); dprint(ftos(self.style));
		bi::dprint (qstr::style_2);
		bi::dprint (bi::ftos (E (G->self)->style));
		// dprint(") remap ("); dprint(ftos(self.ad_customstyle_remap));
		bi::dprint (qstr::remap);
		bi::dprint (bi::ftos (E (G->self)->ad_customstyle_remap));
		// dprint(")\n");
		bi::dprint (qstr::nl);
	}
	// if (self.ad_customstyle_string != "") {
	if (QI (QCPP_SNE (E (G->self)->ad_customstyle_string, qstr::empty)))
	{
		// ad_light_style_str[self.style] = self.ad_customstyle_string;
		qc::ArraySet_ad_light_style_str (E (G->self)->style, E (G->self)->ad_customstyle_string.id ());
		// lightstyle(self.style, self.ad_customstyle_string);
		bi::lightstyle (E (G->self)->style, E (G->self)->ad_customstyle_string);
		// if (self.ad_customstyle_remap == 0) {
		if (E (G->self)->ad_customstyle_remap == 0.0f)
		{
			// dprint("\b[LIGHT]\b ("); dprint(self.classname);
			bi::dprint (qstr::dot_dot_dot_dot_dot_dot);
			bi::dprint (E (G->self)->classname);
			// dprint(") style ("); dprint(ftos(self.style));
			bi::dprint (qstr::style_2);
			bi::dprint (bi::ftos (E (G->self)->style));
			// dprint(") string ("); dprint(self.ad_customstyle_string);
			bi::dprint (qstr::string);
			bi::dprint (E (G->self)->ad_customstyle_string);
			// dprint(")\n");
			bi::dprint (qstr::nl);
		}
		// if (self.targetname != "") {
	}
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		// self.use = ad_entity_state_use;
		game::self ().set (&qfields::use, G->ad_entity_state_use);
		// if (!self.ad_estate_on) self.ad_estate_on = ad_light_on;
		if (!E (G->self)->ad_estate_on)
		{
			game::self ().set (&qfields::ad_estate_on, G->ad_light_on);
		}
		// if (!self.ad_estate_off) self.ad_estate_off = ad_light_off;
		if (!E (G->self)->ad_estate_off)
		{
			game::self ().set (&qfields::ad_estate_off, G->ad_light_off);
		}
		// if (self.spawnflags & ad_LIGHT_STARTOFF) self.ad_estate_off();
		if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			QCALLD (E (G->self)->ad_estate_off);
			// else self.ad_estate_on();
			return;
		}
		QCALLD (E (G->self)->ad_estate_on);
		// };
		return;
	}
	// if (self.ad_classtype == ad_CT_LIGHT) remove(self);
	if (E (G->self)->ad_classtype == G->MAX_CHARMER_DISTANCE_)
	{
		bi::remove (G->self);
		// };
		return;
	}
	// else if (self.ad_classtype == ad_CT_LIGHTSTATIC) ad_setup_light_static();
	if (E (G->self)->ad_classtype == G->ad_PARTICLE_STYLE_PENT)
	{
		qc::ad_setup_light_static (game::self ());
	}
	// };
}

// ad/ad_lights.qc:302
void ad_light_customstyle_start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_customstyle_start);
	// if (self.style < 0 || self.style >= ad_LIGHT_MAXLIGHTSTYLE) {
	if (E (G->self)->style < 0.0f || E (G->self)->style >= G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// dprint("\b[LIGHT]\b light style ("); dprint(ftos(self.style));
		// dprint(") out of range!\n");
		game::dprint (qstr::light_style, E (G->self)->style, qstr::out_of_range_nl);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// else if (self.ad_customstyle_remap < 0 || self.ad_customstyle_remap >= ad_LIGHT_MAXLIGHTSTYLE) {
	if (E (G->self)->ad_customstyle_remap < 0.0f || E (G->self)->ad_customstyle_remap >= G->QVR_VRBITS0_OFFHAND_RELOADING_)
	{
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (E (G->self)->origin, G->cVR_OffHand);
		// dprint("\b[LIGHT]\b remap style ("); dprint(ftos(self.ad_customstyle_remap));
		// dprint(") out of range!\n");
		game::dprint (qstr::remap_style, E (G->self)->ad_customstyle_remap, qstr::out_of_range_nl);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if (self.ad_customstyle_string != "") {
	if (QI (QCPP_SNE (E (G->self)->ad_customstyle_string, qstr::empty)))
	{
		// self.ad_customstyle_remap = 0;
		game::self ().set (&qfields::ad_customstyle_remap, 0.0f);
		// self.think = ad_light_customstyle_finish;
		game::self ().set (&qfields::think, G->ad_light_customstyle_finish);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// };
		return;
	}
	// else if (self.ad_customstyle_remap > 0 && self.style > 0) {
	if (E (G->self)->ad_customstyle_remap > 0.0f && E (G->self)->style > 0.0f)
	{
		// self.ad_customstyle_string = "";
		game::self ().set (&qfields::ad_customstyle_string, qstr::empty);
		// self.think = ad_light_customstyle_finish;
		game::self ().set (&qfields::think, G->ad_light_customstyle_finish);
		// self.nextthink = time + 0.3;
		game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
		// };
		return;
	}
	// else if (self.targetname != "") ad_light_customstyle_finish();
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		qc::ad_light_customstyle_finish ();
		// };
		return;
	}
	// if (self.ad_classtype == ad_CT_LIGHT) remove(self);
	if (E (G->self)->ad_classtype == G->MAX_CHARMER_DISTANCE_)
	{
		bi::remove (G->self);
		// };
		return;
	}
	// else if (self.ad_classtype == ad_CT_LIGHTSTATIC) ad_setup_light_static();
	if (E (G->self)->ad_classtype == G->ad_PARTICLE_STYLE_PENT)
	{
		qc::ad_setup_light_static (game::self ());
	}
	// };
}

// ad/ad_lights.qc:397
void ad_light ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light);
	// if (self.mdl != "") precache_model (self.mdl);
	if (QI (QCPP_SNE (E (G->self)->mdl, qstr::empty)))
	{
		bi::precache_model (E (G->self)->mdl);
	}
	// self.ad_classtype = ad_CT_LIGHT;
	game::self ().set (&qfields::ad_classtype, G->MAX_CHARMER_DISTANCE_);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:433
void ad_light_fluoro ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_fluoro);
	// if (self.noise == "") self.noise = "ambience/fl_hum1.wav";
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_fl_hum1_wav);
	}
	// precache_sound (self.noise);
	bi::precache_sound (E (G->self)->noise);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// };
}

// ad/ad_lights.qc:474
void ad_light_fluorospark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_fluorospark);
	// if (self.noise == "") self.noise = "ambience/buzz1.wav";
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_buzz1_wav);
	}
	// precache_sound (self.noise);
	bi::precache_sound (E (G->self)->noise);
	// if (!self.style) self.style = 10;
	if (!QI (E (G->self)->style))
	{
		game::self ().set (&qfields::style, 10.0f);
	}
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// };
}

// ad/ad_lights.qc:520
void ad_light_globe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_globe);
	// self.mdl = "progs/s_light.spr";
	game::self ().set (&qfields::mdl, qstr::progs_s_light_spr);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:564
void ad_light_torch_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_torch_on);
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// if (self.style > 0) lightstyle(self.style, ad_light_style_str[self.style]);
	if (self->style > 0.0f)
	{
		qc::ArrayGet_ad_light_style_str (self->style);
		bi::lightstyle (self->style, Str (QI (F (OFS_RETURN))));
	}
	// ad_light_part_emitter_on();
	qc::ad_light_part_emitter_on (self);
	// };
}

// ad/ad_lights.qc:575
void ad_light_torch_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_torch_off);
	// self.frame = 1;
	self.set (&qfields::frame, 1.0f);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// lightstyle(self.style, "a");
	bi::lightstyle (self->style, qstr::a);
	// if (self.ad_attachment)
	if (self->ad_attachment)
	{
		// sound (self.ad_attachment, ad_CHAN_VOICE, ad_SOUND_EMPTY, 1, ad_ATTN_STATIC);
		qc::sound (self->ad_attachment, G->VR_ATT_DAGGER_, Str (G->ad_SOUND_EMPTY), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// ad/ad_lights.qc:585
void ad_light_torch_small_walltorch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_torch_small_walltorch);
	// if (self.mdl == "") self.mdl = "progs/flame.mdl";
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_flame_mdl);
	}
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// if (self.noise == "") self.noise = "ambience/fire1.wav";
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_fire1_wav);
	}
	// precache_sound (self.noise);
	bi::precache_sound (E (G->self)->noise);
	// if (!self.waitmin) self.waitmin = 2.165;
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 2.16499996f);
	}
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (self.angles_y < 0) self.angles_y = rint(random()*359);
	if (E (G->self)->angles.y < 0.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
		QSETF (G->self, fld::angles_y, 509311, F (OFS_RETURN));
	}
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMET);
	qc::ad_setup_light_particle (game::self (), G->VR_ARC_SETTLE_);
	// self.ad_estate_on = ad_light_torch_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_light_torch_on);
	// self.ad_estate_off = ad_light_torch_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_light_torch_off);
	// VR_AD_FireSpot(2); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 2.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:647
void ad_light_flame_large_yellow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_large_yellow);
	// if (self.mdl == "") self.mdl = "progs/flame2.mdl";
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_flame2_mdl);
	}
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// if (self.noise == "") self.noise = "ambience/fire1.wav";
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_fire1_wav);
	}
	// precache_sound (self.noise);
	bi::precache_sound (E (G->self)->noise);
	// if (!self.waitmin) self.waitmin = 2.165;
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 2.16499996f);
	}
	// if (ad_engine == ad_ENG_DPEXT) self.effects = self.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::effects, E (G->self)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.frame = 1;   // Switch to frame group 2 (larger flame)
	game::self ().set (&qfields::frame, 1.0f);
	// if (!self.alpha) self.alpha = 0.8;
	if (!QI (E (G->self)->alpha))
	{
		game::self ().set (&qfields::alpha, 0.800000012f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E (G->self)->angles.y <= 0.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
		QSETF (G->self, fld::angles_y, 509370, F (OFS_RETURN));
	}
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMEL);
	qc::ad_setup_light_particle (game::self (), G->VR_PROP_BREAK_HEALTH_);
	// VR_AD_FireSpot(1); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 1.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:710
void ad_light_flame_small_yellow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_small_yellow);
	// if (self.mdl == "") self.mdl = "progs/flame2.mdl";
	if (QCPP_SEQ (E (G->self)->mdl, qstr::empty))
	{
		game::self ().set (&qfields::mdl, qstr::progs_flame2_mdl);
	}
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// if (self.noise == "") self.noise = "ambience/fire1.wav";
	if (QCPP_SEQ (E (G->self)->noise, qstr::empty))
	{
		game::self ().set (&qfields::noise, qstr::ambience_fire1_wav);
	}
	// precache_sound (self.noise);
	bi::precache_sound (E (G->self)->noise);
	// if (!self.waitmin) self.waitmin = 2.165;
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 2.16499996f);
	}
	// if (ad_engine == ad_ENG_DPEXT) self.effects = self.effects + ad_EF_NOSHADOW;
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		game::self ().set (&qfields::effects, E (G->self)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (!self.alpha) self.alpha = 0.8;
	if (!QI (E (G->self)->alpha))
	{
		game::self ().set (&qfields::alpha, 0.800000012f);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E (G->self)->angles.y <= 0.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
		QSETF (G->self, fld::angles_y, 509423, F (OFS_RETURN));
	}
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// self.ad_part_active = ad_PARTICLE_STYLE_FLAMES;
	game::self ().set (&qfields::ad_part_active, G->ad_PARTICLE_STYLE_FLAMES);
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle (game::self (), G->ad_PARTICLE_STYLE_FLAMES);
	// VR_AD_FireSpot(0); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 0.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:742
void ad_light_flame_small_white ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_small_white);
	// void() ad_light_flame_small_white = { ad_light_flame_small_yellow(); };
	qc::ad_light_flame_small_yellow ();
}

// ad/ad_lights.qc:773
void ad_light_postlight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_postlight);
	// self.mdl = "progs/misc_lightpost.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_misc_lightpost_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic (game::self ());
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:813
void ad_light_tubelight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_tubelight);
	// self.mdl = "progs/misc_lighttube.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_misc_lighttube_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic (game::self ());
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:855
void ad_light_flame_pyre ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_pyre);
	// self.mdl = "progs/misc_flame_big.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_misc_flame_big_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic (game::self ());
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMEL);
	qc::ad_setup_light_particle (game::self (), G->VR_PROP_BREAK_HEALTH_);
	// VR_AD_FireSpot(1); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 1.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:902
void ad_light_flame_brazier_short ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_brazier_short);
	// self.mdl = "progs/misc_brazshrt.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_misc_brazshrt_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic (game::self ());
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle (game::self (), G->ad_PARTICLE_STYLE_FLAMES);
	// VR_AD_FireSpot(0); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 0.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:949
void ad_light_flame_brazier_tall ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_flame_brazier_tall);
	// self.mdl = "progs/misc_braztall.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_misc_braztall_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic (game::self ());
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle (game::self (), G->ad_PARTICLE_STYLE_FLAMES);
	// VR_AD_FireSpot(0); // QVR: its flame heats blades and lights torches again (vr_walltorch.qc)
	qc::VR_AD_FireSpot (game::self (), 0.0f);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:996
void ad_light_torch_long_walltorch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_torch_long_walltorch);
	// self.mdl = "progs/misc_longtrch.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_misc_longtrch_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic (game::self ());
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_setup_light_sound();
	qc::ad_setup_light_sound (game::self ());
	// ad_setup_light_particle(ad_PARTICLE_STYLE_FLAMES);
	qc::ad_setup_light_particle (game::self (), G->ad_PARTICLE_STYLE_FLAMES);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:1041
void ad_light_fixture1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_fixture1);
	// self.mdl = "progs/misc_fixture1.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_misc_fixture1_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// self.angles_y = self.fixangle;
	QSETF (G->self, fld::angles_y, 509522, E (G->self)->fixangle);
	// self.ad_classtype = ad_CT_LIGHTSTATIC;
	game::self ().set (&qfields::ad_classtype, G->ad_PARTICLE_STYLE_PENT);
	// ad_setup_quoth_nostatic();
	qc::ad_setup_quoth_nostatic (game::self ());
	// ad_setup_vanilla_nostatic();
	qc::ad_setup_vanilla_nostatic (game::self ());
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:1089
void ad_light_candle_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_candle_on);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.frame = 1 + (self.t_width-1)*2;
	self.set (&qfields::frame, 1.0f + ((self->t_width + -1.0f) * 2.0f));
	// if (self.style > 0) lightstyle(self.style, ad_light_style_str[self.style]);
	if (self->style > 0.0f)
	{
		qc::ArrayGet_ad_light_style_str (self->style);
		bi::lightstyle (self->style, Str (QI (F (OFS_RETURN))));
	}
	// };
}

// ad/ad_lights.qc:1098
void ad_light_candle_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_candle_off);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.frame = (self.t_width-1)*2;
	self.set (&qfields::frame, (self->t_width + -1.0f) * 2.0f);
	// lightstyle(self.style, "a");
	bi::lightstyle (self->style, qstr::a);
	// };
}

// ad/ad_lights.qc:1106
void ad_light_candle_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_candle_setup);
	// setmodel (self, self.mdl);
	bi::setmodel (G->self, E (G->self)->mdl);
	// setsize (self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// if (ad_engine == ad_ENG_DPEXT && !(self.spawnflags & ad_LIGHT_CANDLESHADOW))
	if (G->ad_engine == G->VR_ATT_DAGGER_ && !(float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_))
	{
		// self.effects = self.effects + ad_EF_NOSHADOW;
		game::self ().set (&qfields::effects, E (G->self)->effects + G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// if (self.angles_y <= 0) self.angles_y = rint(random()*359);
	if (E (G->self)->angles.y <= 0.0f)
	{
		F (OFS_RETURN) = qbi::rint (qbi::random () * 359.0f);
		QSETF (G->self, fld::angles_y, 509582, F (OFS_RETURN));
	}
	// if (self.spawnflags & ad_LIGHT_FLAMEOFF) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_estate = ad_ESTATE_OFF;
		game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		// self.frame = (self.t_width-1)*2;
		game::self ().set (&qfields::frame, (E (G->self)->t_width + -1.0f) * 2.0f);
	}
	// if (self.spawnflags & ad_ENT_SPNSTATIC) makestatic(self);
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		bi::makestatic (G->self);
		// };
		return;
	}
	// self.ad_estate_on = ad_light_candle_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_light_candle_on);
	// self.ad_estate_off = ad_light_candle_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_light_candle_off);
	// ad_light_customstyle_start();
	qc::ad_light_customstyle_start ();
	// };
}

// ad/ad_lights.qc:1137
void ad_light_candle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_light_candle);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// precache_model ("progs/misc_candle1.mdl");
	bi::precache_model (qstr::progs_misc_candle1_mdl);
	// precache_model ("progs/misc_candle2.mdl");
	bi::precache_model (qstr::progs_misc_candle2_mdl);
	// precache_model ("progs/misc_candle3.mdl");
	bi::precache_model (qstr::progs_misc_candle3_mdl);
	// if (self.height < 0) self.height = 1 + rint(random()*2);
	if (E (G->self)->height < 0.0f)
	{
		t0 = 1.0f + qbi::rint (qbi::random () * 2.0f);
		t1 = QCPP_ADDRESS (G->self, fld::height, 509621);
		QCPP_STOREP (t1, QI (t0));
	}
	// if (self.height == 1) self.mdl = "progs/misc_candle1.mdl";
	if (E (G->self)->height == 1.0f)
	{
		game::self ().set (&qfields::mdl, qstr::progs_misc_candle1_mdl);
		// else if (self.height == 2) self.mdl = "progs/misc_candle2.mdl";
	}
	else if (E (G->self)->height == 2.0f)
	{
		game::self ().set (&qfields::mdl, qstr::progs_misc_candle2_mdl);
		// else self.mdl = "progs/misc_candle3.mdl";
	}
	else
	{
		game::self ().set (&qfields::mdl, qstr::progs_misc_candle3_mdl);
		// if (self.t_width < 0) self.t_width = 1 + rint(random()*2);
	}
	if (E (G->self)->t_width < 0.0f)
	{
		t0 = 1.0f + qbi::rint (qbi::random () * 2.0f);
		game::self ().set (&qfields::t_width, t0);
		// else if (self.t_width == 0 || self.t_width > 3) self.t_width = 1;
	}
	else
	{
		t0 = E (G->self)->t_width == 0.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->t_width > 3.0f);
		}
		if (t0 || QF (t1))
		{
			game::self ().set (&qfields::t_width, 1.0f);
		}
		// self.modelindex = 0;
	}
	game::self ().set (&qfields::modelindex, 0.0f);
	// self.model = ad_string_null;    // hide bmodel surface
	game::self ().set (&qfields::model, G->ad_string_null);
	// self.frame = 1 + (self.t_width-1)*2; // Def = on state
	game::self ().set (&qfields::frame, 1.0f + ((E (G->self)->t_width + -1.0f) * 2.0f));
	// self.movetype = ad_MOVETYPE_NONE;   // Create baseline
	game::self ().set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.nextthink = 0;
	game::self ().set (&qfields::nextthink, 0.0f);
	// if (!self.lip) self.lip = 16;
	if (!QI (E (G->self)->lip))
	{
		game::self ().set (&qfields::lip, 16.0f);
	}
	// self.origin_z = self.origin_z - self.lip;
	t0 = E (G->self)->origin.z - E (G->self)->lip;
	t1 = QCPP_ADDRESS (G->self, fld::origin_z, 509679);
	QCPP_STOREP (t1, QI (t0));
	// if (self.spawnflags & ad_ENT_SPNSTATIC) ad_light_candle_setup();
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		qc::ad_light_candle_setup ();
		// };
		return;
	}
	// if (self.ad_lighttarget != "" && !self.style) {
	t0 = QCPP_SNE (E (G->self)->ad_lighttarget, qstr::empty);
	if (QI (t0))
	{
		t1 = QI (!E (G->self)->style);
	}
	if (t0 && QF (t1))
	{
		// self.targetname = self.ad_lighttarget;
		game::self ().set (&qfields::targetname, E (G->self)->ad_lighttarget);
		// self.ad_estate = ad_ESTATE_OFF;
		game::self ().set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
		// self.use = ad_entity_state_use;
		game::self ().set (&qfields::use, G->ad_entity_state_use);
		// self.ad_estate_on = ad_light_candle_setup;
		game::self ().set (&qfields::ad_estate_on, G->ad_light_candle_setup);
		// };
		return;
	}
	// else ad_light_candle_setup();
	qc::ad_light_candle_setup ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ad_light_style_str ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_light_style_str (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ad_light_style_str ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_light_style_str (F (OFS_PARM0));
}
void ad_light_style_boundary ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_style_boundary ();
	QCPP_DONEG ();
}
void ad_light_style_setuparray ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_style_setuparray ();
	QCPP_DONEG ();
}
void ad_play_light_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_play_light_sound (game::self ());
	QCPP_DONEG ();
}
void ad_setup_light_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_light_sound (game::self ());
	QCPP_DONEG ();
}
void ad_setup_light_static ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_light_static (game::self ());
	QCPP_DONEG ();
}
void ad_setup_vanilla_nostatic ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_vanilla_nostatic (game::self ());
	QCPP_DONEG ();
}
void ad_setup_quoth_nostatic ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_quoth_nostatic (game::self ());
	QCPP_DONEG ();
}
void ad_setup_light_particle ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_light_particle (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_light_part_emitter_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_part_emitter_on (game::self ());
	QCPP_DONEG ();
}
void ad_light_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_on (game::self ());
	QCPP_DONEG ();
}
void ad_light_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_off (game::self ());
	QCPP_DONEG ();
}
void ad_light_customstyle_finish ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_customstyle_finish ();
	QCPP_DONEG ();
}
void ad_light_customstyle_start ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_customstyle_start ();
	QCPP_DONEG ();
}
void ad_light ()
{
	float* const qg = qcvm->globals;
	qc::ad_light ();
	QCPP_DONEG ();
}
void ad_light_fluoro ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_fluoro ();
	QCPP_DONEG ();
}
void ad_light_fluorospark ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_fluorospark ();
	QCPP_DONEG ();
}
void ad_light_globe ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_globe ();
	QCPP_DONEG ();
}
void ad_light_torch_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_torch_on (game::self ());
	QCPP_DONEG ();
}
void ad_light_torch_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_torch_off (game::self ());
	QCPP_DONEG ();
}
void ad_light_torch_small_walltorch ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_torch_small_walltorch ();
	QCPP_DONEG ();
}
void ad_light_flame_large_yellow ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_flame_large_yellow ();
	QCPP_DONEG ();
}
void ad_light_flame_small_yellow ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_flame_small_yellow ();
	QCPP_DONEG ();
}
void ad_light_flame_small_white ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_flame_small_white ();
	QCPP_DONEG ();
}
void ad_light_postlight ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_postlight ();
	QCPP_DONEG ();
}
void ad_light_tubelight ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_tubelight ();
	QCPP_DONEG ();
}
void ad_light_flame_pyre ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_flame_pyre ();
	QCPP_DONEG ();
}
void ad_light_flame_brazier_short ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_flame_brazier_short ();
	QCPP_DONEG ();
}
void ad_light_flame_brazier_tall ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_flame_brazier_tall ();
	QCPP_DONEG ();
}
void ad_light_torch_long_walltorch ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_torch_long_walltorch ();
	QCPP_DONEG ();
}
void ad_light_fixture1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_fixture1 ();
	QCPP_DONEG ();
}
void ad_light_candle_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_candle_on (game::self ());
	QCPP_DONEG ();
}
void ad_light_candle_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_candle_off (game::self ());
	QCPP_DONEG ();
}
void ad_light_candle_setup ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_candle_setup ();
	QCPP_DONEG ();
}
void ad_light_candle ()
{
	float* const qg = qcvm->globals;
	qc::ad_light_candle ();
	QCPP_DONEG ();
}
} // namespace qct
