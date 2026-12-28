// bot_ed.cpp -- the game code of QuakeC's frikbot/bot_ed.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_ed.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace fld
{
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int bot_menu_display = 9622;
constexpr int bot_way_edit = 9623;
constexpr int PrintWaypoint = 9624;
constexpr int DumpWaypoints = 9625;
constexpr int PrintQCWaypoint = 9626;
constexpr int QCDumpWaypoints = 9627;
constexpr int PrintBSPWaypoint = 9628;
constexpr int BSPDumpWaypoints = 9629;
constexpr int SaveWaypoint = 9637;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ai_flag_management_nl_1_door {64164}; // "|-- AI Flag Management --|\n(1) ** Door Flag        \n"
constexpr game::StrImm ai_flag_management_nl_1_door_2 {64165}; // "|-- AI Flag Management --|\n(1) -- Door Flag        \n"
constexpr game::StrImm ai_flags_pg_2_nl_1 {64178}; // "|-- AI Flags pg. 2--|\n(1) ** Difficult        \n"
constexpr game::StrImm ai_flags_pg_2_nl_1_2 {64179}; // "|-- AI Flags pg. 2--|\n(1) -- Difficult        \n"
constexpr game::StrImm bot_management_nl_1_add_a {64192}; // "|-- Bot Management --|\n(1) Add a Test Bot       \n(2) Or..."
constexpr game::StrImm bsp_entities_dump_maps {64246}; // "/* BSP entities Dump - maps/"
constexpr game::StrImm cmdline_nl {64212}; // "cmdline\n"
constexpr game::StrImm comma_space {54021}; // ", "
constexpr game::StrImm comma_space_quote {64231}; // ", '"
constexpr game::StrImm create_link_x2_nl_nl_select {64203}; // "|-- Create Link X2 --|\n\nSelect another way and push 1\n..."
constexpr game::StrImm delete_all_ways_nl_nl_are {64205}; // "|-- Delete ALL Ways --|\n\nAre you sure? Push 1 to go\nth..."
constexpr game::StrImm delete_link_nl_nl_select_another {64202}; // "|-- Delete Link --|\n\nSelect another way and push 1\nor ..."
constexpr game::StrImm delete_link_x2_nl_nl_select {64204}; // "|-- Delete Link X2 --|\n\nSelect another way and push 1\n..."
constexpr game::StrImm delete_waypoint_nl_nl_are_you {64207}; // "|-- Delete Waypoint --|\n\nAre you sure? Push 1 to go\nth..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm end_dump_nl {64238}; // "// End dump\n"
constexpr game::StrImm ent_nl_for_instructions_please_read {64247}; // ".ent\nFor instructions please read the\nreadme.html that ..."
constexpr game::StrImm error_check_complete_nl {64151}; // "Error check complete\n"
constexpr game::StrImm error_failed_to_save_file_nl {64250}; // "Error: failed to save file\n"
constexpr game::StrImm exec {64249}; // "exec "
constexpr game::StrImm exec_maps {64004}; // "exec maps/"
constexpr game::StrImm has_no_outbound_links_nl {64149}; // " has no outbound links\n"
constexpr game::StrImm link_management_nl_1_unlink_waypoint {64163}; // "|-- Link Management --|\n(1) Unlink Waypoint      \n(2) C..."
constexpr game::StrImm link_ways_nl_nl_select_another {64200}; // "|-- Link Ways --|\n\nSelect another way and push 1\nor pr..."
constexpr game::StrImm links_to_itself_nl {64150}; // " links to itself (.?)\n"
constexpr game::StrImm main_menu_nl_1_waypoint_management {64154}; // "|-- Main Menu --|\n(1) >>Waypoint Management\n(2) >>Link ..."
constexpr game::StrImm make_sure_the_following_line_contains {64211}; // "MAKE SURE THE FOLLOWING LINE CONTAINS -CONDEBUG BEFORE PR..."
constexpr game::StrImm make_way {64230}; // "    make_way("
constexpr game::StrImm maps {64227}; // " - maps/"
constexpr game::StrImm maps_2 {64248}; // "maps/"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n2_precision_nl {64166}; // "(2) ** Precision        \n"
constexpr game::StrImm n2_precision_nl_2 {64167}; // "(2) -- Precision        \n"
constexpr game::StrImm n2_wait_for_plat_nl {64180}; // "(2) ** Wait for plat    \n"
constexpr game::StrImm n2_wait_for_plat_nl_2 {64181}; // "(2) -- Wait for plat    \n"
constexpr game::StrImm n3_ride_train_nl {64182}; // "(3) ** Ride train       \n"
constexpr game::StrImm n3_ride_train_nl_2 {64183}; // "(3) -- Ride train       \n"
constexpr game::StrImm n3_surface_for_air_nl {64168}; // "(3) ** Surface for air  \n"
constexpr game::StrImm n3_surface_for_air_nl_2 {64169}; // "(3) -- Surface for air  \n"
constexpr game::StrImm n4_blind_mode_nl {64170}; // "(4) ** Blind mode       \n"
constexpr game::StrImm n4_blind_mode_nl_2 {64171}; // "(4) -- Blind mode       \n"
constexpr game::StrImm n4_door_flag_no_open_nl {64184}; // "(4) ** Door flag no open\n"
constexpr game::StrImm n4_door_flag_no_open_nl_2 {64185}; // "(4) -- Door flag no open\n"
constexpr game::StrImm n5_ambush_nl {64186}; // "(5) ** Ambush           \n"
constexpr game::StrImm n5_ambush_nl_2 {64187}; // "(5) -- Ambush           \n"
constexpr game::StrImm n5_dynamic_mode_nl_6_dynamic {64194}; // "(5) ** Dynamic Mode     \n(6) ** Dynamic Link     \n"
constexpr game::StrImm n5_dynamic_mode_nl_6_dynamic_2 {64195}; // "(5) -- Dynamic Mode     \n(6) ** Dynamic Link     \n"
constexpr game::StrImm n5_dynamic_mode_nl_6_dynamic_3 {64196}; // "(5) -- Dynamic Mode     \n(6) -- Dynamic Link     \n"
constexpr game::StrImm n5_jump_nl {64172}; // "(5) ** Jump             \n"
constexpr game::StrImm n5_jump_nl_2 {64173}; // "(5) -- Jump             \n"
constexpr game::StrImm n6_directional_nl {64174}; // "(6) ** Directional      \n"
constexpr game::StrImm n6_directional_nl_2 {64175}; // "(6) -- Directional      \n"
constexpr game::StrImm n6_noclip_nl {64155}; // "(6) ** Noclip           \n"
constexpr game::StrImm n6_noclip_nl_2 {64156}; // "(6) -- Noclip           \n"
constexpr game::StrImm n6_snipe_nl {64188}; // "(6) ** Snipe            \n"
constexpr game::StrImm n6_snipe_nl_2 {64189}; // "(6) -- Snipe            \n"
constexpr game::StrImm n7_godmode_nl {64157}; // "(7) ** Godmode          \n"
constexpr game::StrImm n7_godmode_nl_2 {64158}; // "(7) -- Godmode          \n"
constexpr game::StrImm n7_super_jump_nl_nl_9 {64176}; // "(7) ** Super Jump       \n\n(9) >>AI Flags page 2    \n....."
constexpr game::StrImm n7_super_jump_nl_nl_9_2 {64177}; // "(7) -- Super Jump       \n\n(9) >>AI Flags page 2    \n....."
constexpr game::StrImm n7_trace_test_nl_nl_9 {64190}; // "(7) ** Trace Test       \n\n(9) >>AI Flag Management \n....."
constexpr game::StrImm n7_trace_test_nl_nl_9_2 {64191}; // "(7) -- Trace Test       \n\n(9) >>AI Flag Management \n....."
constexpr game::StrImm n7_way_output_nl_8_qc {64197}; // "(7) ** WAY output       \n(8) -- QC output        \n(9) -..."
constexpr game::StrImm n7_way_output_nl_8_qc_2 {64198}; // "(7) -- WAY output       \n(8) ** QC output        \n(9) -..."
constexpr game::StrImm n7_way_output_nl_8_qc_3 {64199}; // "(7) -- WAY output       \n(8) -- QC output        \n(9) *..."
constexpr game::StrImm n8_hold_select_nl {64159}; // "(8) ** Hold Select      \n"
constexpr game::StrImm n8_hold_select_nl_2 {64160}; // "(8) -- Hold Select      \n"
constexpr game::StrImm n9_teleport_to_way_nl_close {64161}; // "(9) Teleport to Way #    \n... Close Menu           \n"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {64233}; // ");\n"
constexpr game::StrImm nl_ai_flag_value {64138}; // "\nAI Flag value: "
constexpr game::StrImm nl_b_aiflags {64244}; // "\"\n\"b_aiflags\" \""
constexpr game::StrImm nl_b_frags {64243}; // "\"\n\"b_frags\" \""
constexpr game::StrImm nl_b_pants {64240}; // "\"\n\"b_pants\" \""
constexpr game::StrImm nl_b_shirt {64242}; // "\"\n\"b_shirt\" \""
constexpr game::StrImm nl_b_skill {64241}; // "\"\n\"b_skill\" \""
constexpr game::StrImm nl_break_here_nl {64214}; // "\n// **** break here ****\n"
constexpr game::StrImm nl_classname_waypoint_nl_origin {64239}; // "{\n\"classname\" \"waypoint\"\n\"origin\" \""
constexpr game::StrImm nl_end_dump_nl {64229}; // "};\n// End dump\n"
constexpr game::StrImm nl_link1_to {64140}; // "\nLink1 to:"
constexpr game::StrImm nl_link2_to {64142}; // "\nLink2 to:"
constexpr game::StrImm nl_link3_to {64144}; // "\nLink3 to:"
constexpr game::StrImm nl_link4_to {64146}; // "\nLink4 to:"
constexpr game::StrImm nl_nl {55727}; // "\n\n"
constexpr game::StrImm nl_nl_2 {64237}; // " =\n{\n"
constexpr game::StrImm nl_nl_3 {64245}; // "\"\n}\n"
constexpr game::StrImm nl_telelink1_to {64139}; // "\nTelelink1 to:"
constexpr game::StrImm nl_telelink2_to {64141}; // "\nTelelink2 to:"
constexpr game::StrImm nl_telelink3_to {64143}; // "\nTelelink3 to:"
constexpr game::StrImm nl_telelink4_to {64145}; // "\nTelelink4 to:"
constexpr game::StrImm nl_waypoint_info_for_waypoint {64137}; // "\nwaypoint info for waypoint #"
constexpr game::StrImm no_waypoint_with_that_number_nl {64210}; // "No waypoint with that number\n"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm progs_s_light_spr {56718}; // "progs/s_light.spr"
constexpr game::StrImm qc_nl_for_instructions_please_read {64235}; // ".qc\nFor instructions please read the\nreadme.html that c..."
constexpr game::StrImm qc_waypoint_dump_src_frikbot_map {64234}; // "/* QC Waypoint Dump - src/frikbot/map_"
constexpr game::StrImm quote_comma_space {64232}; // "', "
constexpr game::StrImm save_waypoints_nl_nl_save_waypoints {64209}; // "|-- Save Waypoints --|\n\nSave Waypoints requires\nFRIK_F..."
constexpr game::StrImm saved1 {64216}; // "saved1 "
constexpr game::StrImm saved2 {51100}; // "saved2"
constexpr game::StrImm saved2_2 {64218}; // "saved2 "
constexpr game::StrImm saved3 {64219}; // "saved3 "
constexpr game::StrImm saved4 {64224}; // "saved4 "
constexpr game::StrImm saved4_3_nl {64251}; // "saved4 3\n"
constexpr game::StrImm saved4_3_nl_end_waypoint_dump {64215}; // "saved4 3\n// end waypoint dump\n"
constexpr game::StrImm scratch1 {64220}; // "scratch1 "
constexpr game::StrImm scratch2 {64221}; // "scratch2 "
constexpr game::StrImm scratch3 {64222}; // "scratch3 "
constexpr game::StrImm scratch4 {64223}; // "scratch4 "
constexpr game::StrImm select_a_waypoint_first_nl {64147}; // "select a waypoint first\n"
constexpr game::StrImm semi_space {64217}; // "; "
constexpr game::StrImm slash_slash_space {64226}; // "// "
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm telelink_ways_nl_nl_select_another {64201}; // "|-- Telelink Ways --|\n\nSelect another way and push 1\no..."
constexpr game::StrImm teleport_to_way_nl_nl_enter {64206}; // "|-- Teleport to Way # --|\n\nEnter way number and press\n..."
constexpr game::StrImm unable_to_link_1_to_2 {64152}; // "Unable to link 1 to 2\n"
constexpr game::StrImm unable_to_link_2_to_1 {64153}; // "Unable to link 2 to 1\n"
constexpr game::StrImm unable_to_link_old_to_new {64136}; // "Unable to link old to new\n"
constexpr game::StrImm unable_to_link_them_nl {64135}; // "Unable to link them\n"
constexpr game::StrImm unlink_waypoint_nl_nl_are_you {64208}; // "|-- Unlink Waypoint --|\n\nAre you sure? Push 1 to go\nth..."
constexpr game::StrImm void_map {64236}; // "void() map_"
constexpr game::StrImm wa {64213}; // ".wa"
constexpr game::StrImm wait_nl {64225}; // "; wait\n"
constexpr game::StrImm way_nl {64005}; // ".way\n"
constexpr game::StrImm waylist_management_nl_1_delete_all {64193}; // "|-- Waylist Management --|\n(1) Delete ALL Waypoints \n(2..."
constexpr game::StrImm waypoint {64148}; // "Waypoint #"
constexpr game::StrImm waypoint_management_nl_1_move_waypoint {
    64162}; // "|-- Waypoint Management --|\n(1) Move Waypoint        \n(..."
constexpr game::StrImm waypoints_saved_nl {64252}; // "waypoints saved.\n"
constexpr game::StrImm ways_by {64228}; // "// Ways by "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// frikbot/bot_ed.qc:182
void bot_menu_display ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_menu_display);
	int h, t, t2;
	float t0 = E (G->self)->impulse > 0.0f && E (G->self)->impulse < 11.0f;
	float t1 = E (G->self)->b_menu;
	if (t0 && t1)
	{
		if (E (G->self)->b_menu == qk::MENU_MAIN)
		{
			switch (qcpp_case (E (G->self)->impulse))
			{
				case 1:
					game::self ().set (&qfields::b_menu, qk::MENU_WAYPOINTS);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 2:
					game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 3:
					game::self ().set (&qfields::b_menu, qk::MENU_FLAGS);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 4:
					game::self ().set (&qfields::b_menu, qk::MENU_BOTS);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 5:
					game::self ().set (&qfields::b_menu, qk::MENU_WAYLIST);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 6:
					if (E (G->self)->movetype == qk::MOVETYPE_NOCLIP)
					{
						game::self ().set (&qfields::movetype, qk::MOVETYPE_WALK);
					}
					else
					{
						game::self ().set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
					}
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 7:
					if ((float)((int)E (G->self)->flags & (int)qk::FL_GODMODE) != 0.0f)
					{
						game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_GODMODE);
					}
					else
					{
						game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_GODMODE));
					}
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 8:
					if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_HOLD_SELECT) != 0.0f)
					{
						game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - qk::AI_HOLD_SELECT);
					}
					else
					{
						game::self ().set (&qfields::b_aiflags,
						                   (float)((int)E (G->self)->b_aiflags | (int)qk::AI_HOLD_SELECT));
					}
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 9:
					game::self ().set (&qfields::b_menu, 14.0f);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 10:
					qc::bot_way_edit ();
					break;
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_WAYPOINTS)
		{
			switch (qcpp_case (E (G->self)->impulse))
			{
				case 1:
					if (E (G->self)->current_way)
					{
						bi::setorigin (E (G->self)->current_way, E (G->self)->origin + E (G->self)->view_ofs);
					}
					break;
				case 2:
					if (E (G->self)->current_way)
					{
						game::self ().set (&qfields::b_menu, 15.0f);
						game::self ().set (&qfields::b_menu_time, G->time);
						game::self ().set (&qfields::last_way, E (G->self)->current_way);
					}
					break;
				case 3:
					qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs);
					break;
				case 4:
					t = qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs).ofs ();
					if (!QI (qc::LinkWays (Ent (QI (E (G->self)->current_way.bits ())), Ent (t))))
					{
						qc::sprint (G->self, qstr::unable_to_link_them_nl);
					}
					break;
				case 5:
					t = qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs).ofs ();
					if (!QI (qc::LinkWays (Ent (QI (E (G->self)->current_way.bits ())), Ent (t))))
					{
						qc::sprint (G->self, qstr::unable_to_link_old_to_new);
					}
					qc::LinkWays (Ent (t), Ent (QI (E (G->self)->current_way.bits ())));
					break;
				case 6:
					t = qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs).ofs ();
					if (!QI (qc::TeleLinkWays (Ent (QI (E (G->self)->current_way.bits ())), Ent (t))))
					{
						qc::sprint (G->self, qstr::unable_to_link_them_nl);
					}
					break;
				case 7:
					if (E (G->self)->current_way)
					{
						qc::sprint (G->self, qstr::nl_waypoint_info_for_waypoint);
						h = bi::ftos (E (E (G->self)->current_way)->count).id ();
						qc::sprint (G->self, Str (h));
						qc::sprint (G->self, qstr::nl_ai_flag_value);
						h = bi::ftos (E (E (G->self)->current_way)->b_aiflags).id ();
						qc::sprint (G->self, Str (h));
						if (E (E (G->self)->current_way)->target1)
						{
							h = bi::ftos (E (E (E (G->self)->current_way)->target1)->count).id ();
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TELELINK_1) != 0.0f)
							{
								qc::sprint (G->self, qstr::nl_telelink1_to);
							}
							else
							{
								qc::sprint (G->self, qstr::nl_link1_to);
							}
							qc::sprint (G->self, Str (h));
						}
						if (E (E (G->self)->current_way)->target2)
						{
							h = bi::ftos (E (E (E (G->self)->current_way)->target2)->count).id ();
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TELELINK_2) != 0.0f)
							{
								qc::sprint (G->self, qstr::nl_telelink2_to);
							}
							else
							{
								qc::sprint (G->self, qstr::nl_link2_to);
							}
							qc::sprint (G->self, Str (h));
						}
						if (E (E (G->self)->current_way)->target3)
						{
							h = bi::ftos (E (E (E (G->self)->current_way)->target3)->count).id ();
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TELELINK_3) != 0.0f)
							{
								qc::sprint (G->self, qstr::nl_telelink3_to);
							}
							else
							{
								qc::sprint (G->self, qstr::nl_link3_to);
							}
							qc::sprint (G->self, Str (h));
						}
						if (E (E (G->self)->current_way)->target4)
						{
							h = bi::ftos (E (E (E (G->self)->current_way)->target4)->count).id ();
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TELELINK_4) != 0.0f)
							{
								qc::sprint (G->self, qstr::nl_telelink4_to);
							}
							else
							{
								qc::sprint (G->self, qstr::nl_link4_to);
							}
							qc::sprint (G->self, Str (h));
						}
						qc::sprint (G->self, qstr::nl_nl);
					}
					break;
			}
			switch (qcpp_case (E (G->self)->impulse))
			{
				case 8:
					game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 9:
					game::self ().set (&qfields::b_menu, qk::MENU_FLAGS);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 10:
					game::self ().set (&qfields::b_menu, qk::MENU_MAIN);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_LINKS)
		{
			switch (qcpp_case (E (G->self)->impulse))
			{
				case 1:
					game::self ().set (&qfields::b_menu, 16.0f);
					game::self ().set (&qfields::b_menu_time, G->time);
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					break;
				case 2:
					game::self ().set (&qfields::b_menu, 8.0f);
					game::self ().set (&qfields::b_menu_time, G->time);
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					break;
				case 3:
					game::self ().set (&qfields::b_menu, 9.0f);
					game::self ().set (&qfields::b_menu_time, G->time);
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					break;
				case 4:
					game::self ().set (&qfields::b_menu, 10.0f);
					game::self ().set (&qfields::b_menu_time, G->time);
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					break;
				case 5:
					game::self ().set (&qfields::b_menu, 11.0f);
					game::self ().set (&qfields::b_menu_time, G->time);
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					break;
				case 6:
					game::self ().set (&qfields::b_menu, 12.0f);
					game::self ().set (&qfields::b_menu_time, G->time);
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					break;
				case 7:
					qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs);
					break;
				case 8:
					game::self ().set (&qfields::b_menu, qk::MENU_WAYPOINTS);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 9:
					game::self ().set (&qfields::b_menu, qk::MENU_FLAGS);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
				case 10:
					game::self ().set (&qfields::b_menu, qk::MENU_MAIN);
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_FLAGS)
		{
			if (E (G->self)->current_way)
			{
				switch (qcpp_case (E (G->self)->impulse))
				{
					case 1:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DOORFLAG) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DOORFLAG);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_DOORFLAG));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 2:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_PRECISION) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_PRECISION);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_PRECISION));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 3:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SURFACE) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SURFACE);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_SURFACE));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 4:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_BLIND) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_BLIND);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_BLIND));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 5:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_JUMP) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_JUMP);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_JUMP));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 6:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DIRECTIONAL) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DIRECTIONAL);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_DIRECTIONAL));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 7:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SUPER_JUMP) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SUPER_JUMP);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_SUPER_JUMP));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
				}
			}
			if (E (G->self)->impulse == 9.0f)
			{
				game::self ().set (&qfields::b_menu, qk::MENU_FLAGS2);
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 10.0f)
			{
				game::self ().set (&qfields::b_menu, qk::MENU_MAIN);
				game::self ().set (&qfields::b_menu_time, G->time);
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_FLAGS2)
		{
			if (E (G->self)->current_way)
			{
				switch (qcpp_case (E (G->self)->impulse))
				{
					case 1:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DIFFICULT) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DIFFICULT);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_DIFFICULT));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 2:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_PLAT_BOTTOM) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_PLAT_BOTTOM);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_PLAT_BOTTOM));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 3:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_RIDE_TRAIN) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_RIDE_TRAIN);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_RIDE_TRAIN));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 4:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DOOR_NO_OPEN) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DOOR_NO_OPEN);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_DOOR_NO_OPEN));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 5:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_AMBUSH) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_AMBUSH);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_AMBUSH));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 6:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SNIPER) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SNIPER);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_SNIPER));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
					case 7:
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TRACE_TEST) != 0.0f)
						{
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TRACE_TEST);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)qk::AI_TRACE_TEST));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
				}
			}
			if (E (G->self)->impulse == 9.0f)
			{
				game::self ().set (&qfields::b_menu, qk::MENU_FLAGS);
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 10.0f)
			{
				game::self ().set (&qfields::b_menu, qk::MENU_MAIN);
				game::self ().set (&qfields::b_menu_time, G->time);
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_BOTS)
		{
			if (E (G->self)->impulse == 1.0f)
			{
				game::self ().set (&qfields::impulse, 100.0f);
				return;
			}
			if (E (G->self)->impulse == 2.0f)
			{
				G->b_temp3 = G->self;
				G->self = G->player_head;
				while (frame.turn () && G->self)
				{
					if (!QI (E (G->self)->ishuman))
					{
						qc::target_add (game::self (), G->b_temp3);
						qc::bot_get_path (G->b_temp3, 1.0f);
						G->self = G->world;
						continue;
					}
					G->self = E (G->self)->_next;
				}
				G->self = G->b_temp3;
			}
			else
			{
				if (E (G->self)->impulse == 3.0f)
				{
					game::self ().set (&qfields::impulse, 102.0f);
					return;
				}
				if (E (G->self)->impulse == 4.0f)
				{
					G->b_temp1 = G->self;
					G->self = G->player_head;
					while (frame.turn () && G->self)
					{
						if (!QI (E (G->self)->ishuman))
						{
							game::self ().set (&qfields::target4, G->world);
							game::self ().set (&qfields::target3, G->world);
							game::self ().set (&qfields::target2, G->world);
							game::self ().set (&qfields::target1, G->world);
							G->route_table = G->world;
						}
						G->self = E (G->self)->_next;
					}
					G->self = G->b_temp1;
				}
				else if (E (G->self)->impulse == 5.0f)
				{
					if (E (G->self)->current_way)
					{
						G->b_temp1 = G->self;
						G->self = G->player_head;
						while (frame.turn () && G->self)
						{
							if (!QI (E (G->self)->ishuman))
							{
								bi::setorigin (G->self, E (E (G->b_temp1)->current_way)->origin);
							}
							G->self = E (G->self)->_next;
						}
						G->self = G->b_temp1;
					}
					else
					{
						qc::sprint (G->self, qstr::select_a_waypoint_first_nl);
					}
				}
				else if (E (G->self)->impulse == 6.0f)
				{
					game::self ().set (&qfields::b_menu, 14.0f);
					game::self ().set (&qfields::b_menu_time, G->time);
				}
				else if (E (G->self)->impulse == 10.0f)
				{
					game::self ().set (&qfields::b_menu, qk::MENU_MAIN);
					game::self ().set (&qfields::b_menu_time, G->time);
				}
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_WAYLIST)
		{
			if (E (G->self)->impulse == 1.0f)
			{
				game::self ().set (&qfields::b_menu, 13.0f);
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 2.0f)
			{
				switch (qcpp_case (G->dump_mode))
				{
					case 0:
						qc::DumpWaypoints (game::self ());
						break;
					case 1:
						qc::QCDumpWaypoints (game::self ());
						break;
					case 2:
						qc::BSPDumpWaypoints ();
						break;
				}
			}
			else if (E (G->self)->impulse == 3.0f)
			{
				t = G->way_head.ofs ();
				while (frame.turn () && t)
				{
					t0 = E (t)->target1 == G->world;
					if (QI (t0))
					{
						t1 = E (t)->target2 == G->world;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = E (t)->target3 == G->world;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = E (t)->target4 == G->world;
					}
					if (t0 && t1)
					{
						qc::sprint (G->self, qstr::waypoint);
						h = bi::ftos (E (t)->count).id ();
						qc::sprint (G->self, Str (h));
						qc::sprint (G->self, qstr::has_no_outbound_links_nl);
					}
					t0 = E (t)->target1.ofs () == t;
					if (!QI (t0))
					{
						t1 = E (t)->target2.ofs () == t;
					}
					t0 = t0 || t1;
					if (!QI (t0))
					{
						t1 = E (t)->target3.ofs () == t;
					}
					t0 = t0 || t1;
					if (!QI (t0))
					{
						t1 = E (t)->target4.ofs () == t;
					}
					if (t0 || t1)
					{
						qc::sprint (G->self, qstr::waypoint);
						h = bi::ftos (E (t)->count).id ();
						qc::sprint (G->self, Str (h));
						// sprint(self, " links to itself (.?)\n");
						qc::sprint (G->self, qstr::links_to_itself_nl);
					}
					t = E (t)->_next.ofs ();
				}
				qc::sprint (G->self, qstr::error_check_complete_nl);
			}
			else if (E (G->self)->impulse == 4.0f)
			{
				game::self ().set (&qfields::b_menu, 17.0f);
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 5.0f)
			{
				if (G->waypoint_mode == qk::WM_EDITOR_DYNAMIC)
				{
					G->waypoint_mode = qk::WM_EDITOR;
				}
				else
				{
					G->waypoint_mode = qk::WM_EDITOR_DYNAMIC;
				}
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 6.0f)
			{
				if (G->waypoint_mode == qk::WM_EDITOR_DYNLINK)
				{
					G->waypoint_mode = qk::WM_EDITOR;
				}
				else
				{
					G->waypoint_mode = qk::WM_EDITOR_DYNLINK;
				}
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 7.0f)
			{
				G->dump_mode = 0.0f;
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 8.0f)
			{
				G->dump_mode = 1.0f;
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 9.0f)
			{
				G->dump_mode = 2.0f;
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			else if (E (G->self)->impulse == 10.0f)
			{
				game::self ().set (&qfields::b_menu, qk::MENU_MAIN);
				game::self ().set (&qfields::b_menu_time, G->time);
			}
		}
		else
		{
			switch (qcpp_case (E (G->self)->b_menu))
			{
				case 8:
					if (E (G->self)->impulse == 1.0f)
					{
						if (E (G->self)->current_way)
						{
							if (!QI (qc::LinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                       Ent (QI (E (G->self)->current_way.bits ())))))
							{
								qc::sprint (G->self, qstr::unable_to_link_them_nl);
							}
							game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
							game::self ().set (&qfields::b_menu_time, G->time);
						}
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
				case 9:
					if (E (G->self)->impulse == 1.0f)
					{
						if (E (G->self)->current_way)
						{
							if (!QI (qc::TeleLinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                           Ent (QI (E (G->self)->current_way.bits ())))))
							{
								qc::sprint (G->self, qstr::unable_to_link_them_nl);
							}
							game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
							game::self ().set (&qfields::b_menu_time, G->time);
						}
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
				case 10:
					if (E (G->self)->impulse == 1.0f)
					{
						if (E (G->self)->current_way)
						{
							qc::UnlinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                Ent (QI (E (G->self)->current_way.bits ())));
							game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
							game::self ().set (&qfields::b_menu_time, G->time);
						}
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
				case 11:
					if (E (G->self)->impulse == 1.0f)
					{
						if (E (G->self)->current_way)
						{
							if (!QI (qc::LinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                       Ent (QI (E (G->self)->current_way.bits ())))))
							{
								qc::sprint (G->self, qstr::unable_to_link_1_to_2);
							}
							if (!QI (qc::LinkWays (Ent (QI (E (G->self)->current_way.bits ())),
							                       Ent (QI (E (G->self)->last_way.bits ())))))
							{
								qc::sprint (G->self, qstr::unable_to_link_2_to_1);
							}
							game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
							game::self ().set (&qfields::b_menu_time, G->time);
						}
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
				case 12:
					if (E (G->self)->impulse == 1.0f)
					{
						if (E (G->self)->current_way)
						{
							qc::UnlinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                Ent (QI (E (G->self)->current_way.bits ())));
							qc::UnlinkWays (Ent (QI (E (G->self)->current_way.bits ())),
							                Ent (QI (E (G->self)->last_way.bits ())));
							game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
							game::self ().set (&qfields::b_menu_time, G->time);
						}
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
				case 13:
					if (E (G->self)->impulse == 1.0f)
					{
						qc::ClearAllWays ();
						game::self ().set (&qfields::b_menu, qk::MENU_WAYLIST);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_WAYLIST);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
				case 14:
					if (E (G->self)->impulse == 10.0f)
					{
						game::self ().set (&qfields::impulse, 0.0f);
					}
					game::self ().set (&qfields::b_menu_value, (E (G->self)->b_menu_value * 10.0f) + E (G->self)->impulse);
					game::self ().set (&qfields::b_menu_time, 0.0f);
					break;
				case 15:
					if (E (G->self)->impulse == 1.0f)
					{
						qc::delete_waypoint (game::self (), Ent (QI (E (G->self)->last_way.bits ())));
						game::self ().set (&qfields::b_menu, qk::MENU_WAYPOINTS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_WAYPOINTS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
				case 16:
					if (E (G->self)->impulse == 1.0f)
					{
						if (E (G->self)->last_way)
						{
							t0 = E (G->self)->last_way.bits ();
							t1 = E (G->self)->last_way.bits ();
							t2 = E (G->self)->last_way.ofs ();
							Ent (E (G->self)->last_way).set (&qfields::target4, G->world);
							Ent (t2).set (&qfields::target3, G->world);
							Ent (QI (t1)).set (&qfields::target2, G->world);
							Ent (QI (t0)).set (&qfields::target1, G->world);
							t1 = E (E (G->self)->last_way)->b_aiflags -
							     (float)((int)E (E (G->self)->last_way)->b_aiflags & (int)15.0f);
							Ent (E (G->self)->last_way).set (&qfields::b_aiflags, t1);
						}
						game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_LINKS);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
				case 17:
					if (E (G->self)->impulse < 3.0f)
					{
						game::self ().set (&qfields::b_menu, qk::MENU_WAYLIST);
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					break;
			}
		}
		game::self ().set (&qfields::impulse, 0.0f);
	}
	if (E (G->self)->b_menu_time <= G->time)
	{
		int s1 = qstr::empty.id ();
		int s2 = qstr::empty.id ();
		int s3 = qstr::empty.id ();
		int s4 = qstr::empty.id ();
		int s5 = qstr::empty.id ();
		int s6 = qstr::empty.id ();
		int s7 = qstr::empty.id ();
		if (E (G->self)->b_menu == qk::MENU_MAIN)
		{
			// s1 = "|-- Main Menu --|\n(1) >>Waypoint Management\n(2) >>Link Management    \n(3) >>AI Flag Management \n(4) >>Bot Management     \n(5) >>Waylist Management \n
			s1 = qstr::main_menu_nl_1_waypoint_management.id ();
			if (E (G->self)->movetype == qk::MOVETYPE_NOCLIP)
			{
				s2 = qstr::n6_noclip_nl.id ();
			}
			else
			{
				s2 = qstr::n6_noclip_nl_2.id ();
			}
			if ((float)((int)E (G->self)->flags & (int)qk::FL_GODMODE) != 0.0f)
			{
				s3 = qstr::n7_godmode_nl.id ();
			}
			else
			{
				s3 = qstr::n7_godmode_nl_2.id ();
			}
			if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_HOLD_SELECT) != 0.0f)
			{
				s4 = qstr::n8_hold_select_nl.id ();
			}
			else
			{
				s4 = qstr::n8_hold_select_nl_2.id ();
			}
			s5 = qstr::n9_teleport_to_way_nl_close.id ();
		}
		else if (E (G->self)->b_menu == qk::MENU_WAYPOINTS)
		{
			// s1 = "|-- Waypoint Management --|\n(1) Move Waypoint        \n(2) Delete Waypoint      \n(3) Make Waypoint        \n(4) Make Way + Link      \n(5) Make Way + Li
			s1 = qstr::waypoint_management_nl_1_move_waypoint.id ();
		}
		else if (E (G->self)->b_menu == qk::MENU_LINKS)
		{
			// s1 = "|-- Link Management --|\n(1) Unlink Waypoint      \n(2) Create Link          \n(3) Create Telelink      \n(4) Delete Link          \n(5) Create Link X2
			s1 = qstr::link_management_nl_1_unlink_waypoint.id ();
		}
		else if (E (G->self)->b_menu == qk::MENU_FLAGS)
		{
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DOORFLAG) != 0.0f)
			{
				s1 = qstr::ai_flag_management_nl_1_door.id ();
			}
			else
			{
				s1 = qstr::ai_flag_management_nl_1_door_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_PRECISION) != 0.0f)
			{
				s2 = qstr::n2_precision_nl.id ();
			}
			else
			{
				s2 = qstr::n2_precision_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SURFACE) != 0.0f)
			{
				s3 = qstr::n3_surface_for_air_nl.id ();
			}
			else
			{
				s3 = qstr::n3_surface_for_air_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_BLIND) != 0.0f)
			{
				s4 = qstr::n4_blind_mode_nl.id ();
			}
			else
			{
				s4 = qstr::n4_blind_mode_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_JUMP) != 0.0f)
			{
				s5 = qstr::n5_jump_nl.id ();
			}
			else
			{
				s5 = qstr::n5_jump_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DIRECTIONAL) != 0.0f)
			{
				s6 = qstr::n6_directional_nl.id ();
			}
			else
			{
				s6 = qstr::n6_directional_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SUPER_JUMP) != 0.0f)
			{
				s7 = qstr::n7_super_jump_nl_nl_9.id ();
			}
			else
			{
				s7 = qstr::n7_super_jump_nl_nl_9_2.id ();
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_FLAGS2)
		{
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DIFFICULT) != 0.0f)
			{
				s1 = qstr::ai_flags_pg_2_nl_1.id ();
			}
			else
			{
				s1 = qstr::ai_flags_pg_2_nl_1_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_PLAT_BOTTOM) != 0.0f)
			{
				s2 = qstr::n2_wait_for_plat_nl.id ();
			}
			else
			{
				s2 = qstr::n2_wait_for_plat_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_RIDE_TRAIN) != 0.0f)
			{
				s3 = qstr::n3_ride_train_nl.id ();
			}
			else
			{
				s3 = qstr::n3_ride_train_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DOOR_NO_OPEN) != 0.0f)
			{
				s4 = qstr::n4_door_flag_no_open_nl.id ();
			}
			else
			{
				s4 = qstr::n4_door_flag_no_open_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_AMBUSH) != 0.0f)
			{
				s5 = qstr::n5_ambush_nl.id ();
			}
			else
			{
				s5 = qstr::n5_ambush_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SNIPER) != 0.0f)
			{
				s6 = qstr::n6_snipe_nl.id ();
			}
			else
			{
				s6 = qstr::n6_snipe_nl_2.id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TRACE_TEST) != 0.0f)
			{
				s7 = qstr::n7_trace_test_nl_nl_9.id ();
			}
			else
			{
				s7 = qstr::n7_trace_test_nl_nl_9_2.id ();
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_BOTS)
		{
			// s1 = "|-- Bot Management --|\n(1) Add a Test Bot       \n(2) Order Test Bot here  \n(3) Remove Test Bot      \n(4) Stop Test Bot        \n(5) Teleport Bot here
			s1 = qstr::bot_management_nl_1_add_a.id ();
		}
		else if (E (G->self)->b_menu == qk::MENU_WAYLIST)
		{
			s1 = qstr::waylist_management_nl_1_delete_all.id ();
			if (G->waypoint_mode == qk::WM_EDITOR_DYNAMIC)
			{
				s2 = qstr::n5_dynamic_mode_nl_6_dynamic.id ();
			}
			else if (G->waypoint_mode == qk::WM_EDITOR_DYNLINK)
			{
				s2 = qstr::n5_dynamic_mode_nl_6_dynamic_2.id ();
			}
			else
			{
				s2 = qstr::n5_dynamic_mode_nl_6_dynamic_3.id ();
			}
			switch (qcpp_case (G->dump_mode))
			{
				case 0:
					s3 = qstr::n7_way_output_nl_8_qc.id ();
					break;
				case 1:
					s3 = qstr::n7_way_output_nl_8_qc_2.id ();
					break;
				case 2:
					s3 = qstr::n7_way_output_nl_8_qc_3.id ();
					break;
			}
		}
		else
		{
			switch (qcpp_case (E (G->self)->b_menu))
			{
				case 8:
					s1 = qstr::link_ways_nl_nl_select_another.id ();
					break;
				case 9:
					s1 = qstr::telelink_ways_nl_nl_select_another.id ();
					break;
				case 10:
					s1 = qstr::delete_link_nl_nl_select_another.id ();
					break;
				case 11:
					s1 = qstr::create_link_x2_nl_nl_select.id ();
					break;
				case 12:
					s1 = qstr::delete_link_x2_nl_nl_select.id ();
					break;
				case 13:
					s1 = qstr::delete_all_ways_nl_nl_are.id ();
					break;
				case 14:
					s1 = qstr::teleport_to_way_nl_nl_enter.id ();
					s2 = bi::ftos (E (G->self)->b_menu_value).id ();
					break;
				case 15:
					s1 = qstr::delete_waypoint_nl_nl_are_you.id ();
					break;
				case 16:
					s1 = qstr::unlink_waypoint_nl_nl_are_you.id ();
					break;
				case 17:
					// s1 = "|-- Save Waypoints --|\n\nSave Waypoints requires\nFRIK_FILE support from\nwww.quakesrc.org to be present\n in the engine code.\n Push 1 to return to prev
					s1 = qstr::save_waypoints_nl_nl_save_waypoints.id ();
					break;
			}
		}
		bi::frik_big_centerprint (G->self, s1, s2, s3, s4, s5, s6, s7);
		game::self ().set (&qfields::b_menu_time, G->time + 1.25f);
	}
}

// frikbot/bot_ed.qc:1039
void bot_way_edit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_way_edit);
	int t;
	if (E (G->self)->b_menu_value != 0.0f)
	{
		if (E (G->self)->b_menu == 14.0f)
		{
			t = qc::WaypointForNum (E (G->self)->b_menu_value).ofs ();
			if (t)
			{
				bi::setorigin (G->self, E (t)->origin - E (G->self)->view_ofs);
			}
			else
			{
				qc::sprint (G->self, qstr::no_waypoint_with_that_number_nl);
			}
			game::self ().set (&qfields::b_menu, qk::MENU_MAIN);
			game::self ().set (&qfields::b_menu_time, G->time);
		}
		game::self ().set (&qfields::b_menu_value, 0.0f);
		return;
	}
	if (G->waypoint_mode < qk::WM_EDITOR)
	{
		game::self ().set (&qfields::b_menu, qk::MENU_MAIN);
		G->waypoint_mode = qk::WM_EDITOR;
		game::self ().set (&qfields::b_menu_time, 0.0f);
		bi::cvar_set (qstr::saved2, qstr::n0);
		qc::WriteByte (to::everyone (), 8.0f);
		qc::WriteByte (to::everyone (), 1.0f);
		qc::WriteString (to::everyone (), qstr::make_sure_the_following_line_contains);
		bi::localcmd (qstr::cmdline_nl);
		t = G->way_head.ofs ();
		while (frame.turn () && t)
		{
			// show the waypoints
			bi::setmodel (Ent (t), qstr::progs_s_bubble_spr);
			t = E (t)->_next.ofs ();
		}
		if (!E (G->self)->current_way)
		{
			return;
		}
		bi::setmodel (E (G->self)->current_way, qstr::progs_s_light_spr);
		return;
	}
	G->saved2 = qbi::cvar_hget (G->cvarh_saved2);
	if (G->saved2 != 0.0f)
	{
		float f = E (G->self)->b_menu;
		game::self ().set (&qfields::b_menu, qbi::floor (G->saved2 / 16.0f));
		game::self ().set (&qfields::impulse, (float)((int)G->saved2 & (int)15.0f));
		qc::bot_menu_display ();
		if (E (G->self)->b_menu == qbi::floor (G->saved2 / 16.0f))
		{
			game::self ().set (&qfields::b_menu, f);
		}
		bi::cvar_set (qstr::saved2, qstr::n0);
		return;
	}
	game::self ().set (&qfields::b_menu, 0.0f);
	G->waypoint_mode = qk::WM_LOADED;
	t = G->way_head.ofs ();
	while (frame.turn () && t)
	{
		// hide the waypoints
		bi::setmodel (Ent (t), G->string_null);
		t = E (t)->_next.ofs ();
	}
}

// frikbot/bot_ed.qc:1119
void PrintWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PrintWaypoint);
	int t, h;
	if (self->enemy == G->world)
	{
		t = G->way_head.ofs ();
	}
	else
	{
		t = E (self->enemy)->_next.ofs ();
	}
	if (G->bytecounter >= 8000.0f)
	{
		bi::bprint (qstr::exec_maps);
		bi::bprint (G->mapname);
		bi::bprint (qstr::wa);
		h = bi::ftos (G->filecount).id ();
		bi::bprint (Str (h));
		G->filecount = G->filecount + 1.0f;
		// 2001-09-10 FrikBot support by FrikaC/Maddes
		bi::bprint (qstr::nl_break_here_nl);
		G->bytecounter = 26.0f;
	}
	if (t == G->world.ofs ())
	{
		bi::remove (self);
		G->fixer = G->world;
		bi::bprint (qstr::saved4_3_nl_end_waypoint_dump);
		G->bytecounter = G->bytecounter + 27.0f;
		return;
	}
	QSETF (t, fld::origin_x, 438942, qbi::rint (E (t)->origin.x));
	QSETF (t, fld::origin_y, 438946, qbi::rint (E (t)->origin.y));
	QSETF (t, fld::origin_z, 438950, qbi::rint (E (t)->origin.z));
	float needcolon = 0.0f;
	if ((E (t)->origin.x != G->saved1) || (E (t)->count == 1.0f))
	{
		bi::bprint (qstr::saved1);
		h = bi::ftos (E (t)->origin.x).id ();
		bi::bprint (Str (h));
		G->saved1 = E (t)->origin.x;
		G->bytecounter = G->bytecounter + 12.0f;
		needcolon = 1.0f;
	}
	if ((E (t)->origin.y != G->saved2) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (qstr::semi_space);
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (qstr::saved2_2);
		h = bi::ftos (E (t)->origin.y).id ();
		bi::bprint (Str (h));
		G->bytecounter = G->bytecounter + 12.0f;
		G->saved2 = E (t)->origin.y;
	}
	if ((E (t)->origin.z != G->saved3) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (qstr::semi_space);
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (qstr::saved3);
		h = bi::ftos (E (t)->origin.z).id ();
		bi::bprint (Str (h));
		G->bytecounter = G->bytecounter + 12.0f;
		G->saved3 = E (t)->origin.z;
	}
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		G->bytecounter = G->bytecounter + 1.0f;
		bi::bprint (qstr::nl);
		needcolon = 0.0f;
	}
	if ((G->scratch1 != E (E (t)->target1)->count) || (E (t)->count == 1.0f))
	{
		needcolon = 1.0f;
		bi::bprint (qstr::scratch1);
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target1)->count).id ();
		bi::bprint (Str (h));
		G->scratch1 = E (E (t)->target1)->count;
	}
	if ((G->scratch2 != E (E (t)->target2)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (qstr::semi_space);
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (qstr::scratch2);
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target2)->count).id ();
		bi::bprint (Str (h));
		G->scratch2 = E (E (t)->target2)->count;
	}
	if ((G->scratch3 != E (E (t)->target3)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (qstr::semi_space);
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (qstr::scratch3);
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target3)->count).id ();
		bi::bprint (Str (h));
		G->scratch3 = E (E (t)->target3)->count;
	}
	if ((G->scratch4 != E (E (t)->target4)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (qstr::semi_space);
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (qstr::scratch4);
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target4)->count).id ();
		bi::bprint (Str (h));
		G->scratch4 = E (E (t)->target4)->count;
	}
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		bi::bprint (qstr::nl);
		needcolon = 0.0f;
	}
	bi::bprint (qstr::saved4);
	G->bytecounter = G->bytecounter + 19.0f;
	if (E (t)->count != 1.0f)
	{
		h = bi::ftos ((E (t)->b_aiflags * 4.0f) + 2.0f).id ();
	}
	else
	{
		h = bi::ftos ((E (t)->b_aiflags * 4.0f) + 1.0f).id ();
	}
	bi::bprint (Str (h));
	bi::bprint (qstr::wait_nl);
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::enemy, Ent (t));
}

// frikbot/bot_ed.qc:1272
void DumpWaypoints (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DumpWaypoints);
	G->bytecounter = 50.0f;
	G->filecount = 1.0f;
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	game::bprint (qstr::slash_slash_space,
	              E (G->world)->message,
	              qstr::maps,
	              G->mapname,
	              qstr::way_nl,
	              qstr::ways_by,
	              self->netname,
	              qstr::nl);
	if (!G->fixer)
	{
		G->fixer = Ent (bi::spawn ().ofs ());
		G->fixer.set (&qfields::nextthink, G->time + 0.00999999978f);
		G->fixer.set (&qfields::think, game::Fn (fnum::PrintWaypoint));
		G->fixer.set (&qfields::enemy, G->world);
	}
}

// frikbot/bot_ed.qc:1294
void PrintQCWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PrintQCWaypoint);
	int t;
	if (self->enemy == G->world)
	{
		t = G->way_head.ofs ();
	}
	else
	{
		t = E (self->enemy)->_next.ofs ();
	}
	if (t == G->world.ofs ())
	{
		bi::remove (self);
		G->fixer = G->world;
		// 2001-09-10 FrikBot support by FrikaC/Maddes
		bi::bprint (qstr::nl_end_dump_nl);
		return;
	}
	bi::bprint (qstr::make_way);
	QSETF (t, fld::origin_x, 439200, qbi::rint (E (t)->origin.x));
	QSETF (t, fld::origin_y, 439204, qbi::rint (E (t)->origin.y));
	QSETF (t, fld::origin_z, 439208, qbi::rint (E (t)->origin.z));
	int h = bi::vtos (E (t)->origin).id ();
	game::bprint (Str (h), qstr::comma_space_quote);
	h = bi::ftos (E (E (t)->target1)->count).id ();
	game::bprint (Str (h), qstr::space);
	h = bi::ftos (E (E (t)->target2)->count).id ();
	game::bprint (Str (h), qstr::space);
	h = bi::ftos (E (E (t)->target3)->count).id ();
	game::bprint (Str (h), qstr::quote_comma_space);
	h = bi::ftos (E (E (t)->target4)->count).id ();
	game::bprint (Str (h), qstr::comma_space);
	h = bi::ftos (E (t)->b_aiflags).id ();
	game::bprint (Str (h), qstr::nl_2);
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::enemy, Ent (t));
}

// frikbot/bot_ed.qc:1340
void QCDumpWaypoints (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::QCDumpWaypoints);
	// bprint(".qc\nFor instructions please read the\nreadme.html that comes with FrikBot ./\n\nvoid(vector org, vector bit1, float bit4, float flargs) make_way;\n");
	game::bprint (qstr::qc_waypoint_dump_src_frikbot_map,
	              G->mapname,
	              qstr::qc_nl_for_instructions_please_read,
	              qstr::ways_by,
	              self->netname,
	              qstr::nl_nl,
	              qstr::void_map,
	              G->mapname,
	              qstr::nl_nl_2);
	if (!G->fixer)
	{
		G->fixer = Ent (bi::spawn ().ofs ());
		G->fixer.set (&qfields::nextthink, G->time + 0.00999999978f);
		G->fixer.set (&qfields::think, game::Fn (fnum::PrintQCWaypoint));
		G->fixer.set (&qfields::enemy, G->world);
	}
}

// frikbot/bot_ed.qc:1363
void PrintBSPWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PrintBSPWaypoint);
	int t;
	if (self->enemy == G->world)
	{
		t = G->way_head.ofs ();
	}
	else
	{
		t = E (self->enemy)->_next.ofs ();
	}
	if (t == G->world.ofs ())
	{
		// 2001-09-10 FrikBot support by FrikaC/Maddes
		bi::bprint (qstr::end_dump_nl);
		bi::remove (self);
		G->fixer = G->world;
		return;
	}
	bi::bprint (qstr::nl_classname_waypoint_nl_origin);
	QSETF (t, fld::origin_x, 439310, qbi::rint (E (t)->origin.x));
	QSETF (t, fld::origin_y, 439314, qbi::rint (E (t)->origin.y));
	QSETF (t, fld::origin_z, 439318, qbi::rint (E (t)->origin.z));
	int h = bi::ftos (E (t)->origin.x).id ();
	game::bprint (Str (h), qstr::space);
	h = bi::ftos (E (t)->origin.y).id ();
	game::bprint (Str (h), qstr::space);
	h = bi::ftos (E (t)->origin.z).id ();
	bi::bprint (Str (h));
	if (E (E (t)->target1)->count != 0.0f)
	{
		bi::bprint (qstr::nl_b_pants);
		h = bi::ftos (E (E (t)->target1)->count).id ();
		bi::bprint (Str (h));
	}
	if (E (E (t)->target2)->count != 0.0f)
	{
		bi::bprint (qstr::nl_b_skill);
		h = bi::ftos (E (E (t)->target2)->count).id ();
		bi::bprint (Str (h));
	}
	if (E (E (t)->target3)->count != 0.0f)
	{
		bi::bprint (qstr::nl_b_shirt);
		h = bi::ftos (E (E (t)->target3)->count).id ();
		bi::bprint (Str (h));
	}
	if (E (E (t)->target4)->count != 0.0f)
	{
		bi::bprint (qstr::nl_b_frags);
		h = bi::ftos (E (E (t)->target4)->count).id ();
		bi::bprint (Str (h));
	}
	if (E (t)->b_aiflags != 0.0f)
	{
		bi::bprint (qstr::nl_b_aiflags);
		h = bi::ftos (E (t)->b_aiflags).id ();
		bi::bprint (Str (h));
	}
	bi::bprint (qstr::nl_nl_3);
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::enemy, Ent (t));
}

// frikbot/bot_ed.qc:1430
void BSPDumpWaypoints ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BSPDumpWaypoints);
	// bprint(".ent\nFor instructions please read the\nreadme.html that comes with FrikBot ./\n\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
	game::bprint (qstr::bsp_entities_dump_maps, G->mapname, qstr::ent_nl_for_instructions_please_read);
	if (!G->fixer)
	{
		G->fixer = Ent (bi::spawn ().ofs ());
		G->fixer.set (&qfields::nextthink, G->time + 0.00999999978f);
		G->fixer.set (&qfields::think, game::Fn (fnum::PrintBSPWaypoint));
		G->fixer.set (&qfields::enemy, G->world);
	}
}

// frikbot/bot_ed.qc:1456
void SaveWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SaveWaypoint);
	int t, h;
	if (self->enemy == G->world)
	{
		t = G->way_head.ofs ();
	}
	else
	{
		t = E (self->enemy)->_next.ofs ();
	}
	if (G->bytecounter >= 8000.0f)
	{
		h = qstr::maps_2.id ();
		int j = bi::ftos (G->filecount).id ();
		h = bi::zone (bi::strcat (qstr::maps_2, G->mapname).bits ()).id ();
		int k = I (OFS_RETURN);
		h = bi::zone (bi::strcat (Str (h), qstr::wa).bits ()).id ();
		int l = I (OFS_RETURN);
		bi::unzone (k);
		h = bi::zone (bi::strcat (Str (h), Str (j)).bits ()).id ();
		bi::unzone (l);
		bi::write (G->file, qstr::exec.id ());
		bi::write (G->file, h);
		bi::write (G->file, qstr::nl.id ());
		G->filecount = G->filecount + 1.0f;
		bi::close (G->file);
		G->file = bi::open (Str (h), 2.0f);
		bi::unzone (h);
		if (G->file == -1.0f)
		{
			bi::remove (self);
			G->fixer = G->world;
			bi::bprint (qstr::error_failed_to_save_file_nl);
			return;
		}
		G->bytecounter = 0.0f;
	}
	if (t == G->world.ofs ())
	{
		bi::remove (self);
		G->fixer = G->world;
		bi::write (G->file, qstr::saved4_3_nl.id ());
		bi::close (G->file);
		bi::bprint (qstr::waypoints_saved_nl);
		G->bytecounter = G->bytecounter + 27.0f;
		return;
	}
	QSETF (t, fld::origin_x, 439502, qbi::rint (E (t)->origin.x));
	QSETF (t, fld::origin_y, 439506, qbi::rint (E (t)->origin.y));
	QSETF (t, fld::origin_z, 439510, qbi::rint (E (t)->origin.z));
	float needcolon = 0.0f;
	if ((E (t)->origin.x != G->saved1) || (E (t)->count == 1.0f))
	{
		bi::write (G->file, qstr::saved1.id ());
		h = bi::ftos (E (t)->origin.x).id ();
		bi::write (G->file, h);
		G->saved1 = E (t)->origin.x;
		G->bytecounter = G->bytecounter + 12.0f;
		needcolon = 1.0f;
	}
	if ((E (t)->origin.y != G->saved2) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, qstr::semi_space.id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, qstr::saved2_2.id ());
		h = bi::ftos (E (t)->origin.y).id ();
		bi::write (G->file, h);
		G->bytecounter = G->bytecounter + 12.0f;
		G->saved2 = E (t)->origin.y;
	}
	if ((E (t)->origin.z != G->saved3) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, qstr::semi_space.id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, qstr::saved3.id ());
		h = bi::ftos (E (t)->origin.z).id ();
		bi::write (G->file, h);
		G->bytecounter = G->bytecounter + 12.0f;
		G->saved3 = E (t)->origin.z;
	}
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		G->bytecounter = G->bytecounter + 1.0f;
		bi::write (G->file, qstr::nl.id ());
		needcolon = 0.0f;
	}
	if ((G->scratch1 != E (E (t)->target1)->count) || (E (t)->count == 1.0f))
	{
		needcolon = 1.0f;
		bi::write (G->file, qstr::scratch1.id ());
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target1)->count).id ();
		bi::write (G->file, h);
		G->scratch1 = E (E (t)->target1)->count;
	}
	if ((G->scratch2 != E (E (t)->target2)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, qstr::semi_space.id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, qstr::scratch2.id ());
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target2)->count).id ();
		bi::write (G->file, h);
		G->scratch2 = E (E (t)->target2)->count;
	}
	if ((G->scratch3 != E (E (t)->target3)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, qstr::semi_space.id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, qstr::scratch3.id ());
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target3)->count).id ();
		bi::write (G->file, h);
		G->scratch3 = E (E (t)->target3)->count;
	}
	if ((G->scratch4 != E (E (t)->target4)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, qstr::semi_space.id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, qstr::scratch4.id ());
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target4)->count).id ();
		bi::write (G->file, h);
		G->scratch4 = E (E (t)->target4)->count;
	}
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		bi::write (G->file, qstr::nl.id ());
		needcolon = 0.0f;
	}
	bi::write (G->file, qstr::saved4.id ());
	G->bytecounter = G->bytecounter + 19.0f;
	if (E (t)->count != 1.0f)
	{
		h = bi::ftos ((E (t)->b_aiflags * 4.0f) + 2.0f).id ();
	}
	else
	{
		h = bi::ftos ((E (t)->b_aiflags * 4.0f) + 1.0f).id ();
	}
	bi::write (G->file, h);
	bi::write (G->file, qstr::wait_nl.id ());
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::enemy, Ent (t));
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
