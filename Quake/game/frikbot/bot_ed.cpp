// bot_ed.cpp -- the game code of QuakeC's frikbot/bot_ed.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_ed.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	int h, t, s1, s2, s3, s4, s5, s6, s7, t2;
	// if(self.impulse > 0 && self.impulse < 11 && self.b_menu)
	t0 = E (G->self)->impulse > 0.0f && E (G->self)->impulse < 11.0f;
	t1 = E (G->self)->b_menu;
	if (t0 && t1)
	{
		// if(self.b_menu == MENU_MAIN)
		if (E (G->self)->b_menu == G->TRUE_)
		{
			// if(self.impulse == 1)
			switch (qcpp_case (E (G->self)->impulse))
			{
				case 1:
					// self.b_menu = MENU_WAYPOINTS;
					game::self ().set (&qfields::b_menu, G->VR_ATT_DAGGER_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 2)
					break;
				case 2:
					// self.b_menu = MENU_LINKS;
					game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 3)
					break;
				case 3:
					// self.b_menu = MENU_FLAGS;
					game::self ().set (&qfields::b_menu, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 4)
					break;
				case 4:
					// self.b_menu = MENU_BOTS;
					game::self ().set (&qfields::b_menu, G->QVR_HS_RIGHT_HIP_HOLSTER_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 5)
					break;
				case 5:
					// self.b_menu = MENU_WAYLIST;
					game::self ().set (&qfields::b_menu, G->AID_PLASMA_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 6)
					break;
				case 6:
					// if(self.movetype == MOVETYPE_NOCLIP)
					if (E (G->self)->movetype == G->FL_CLIENT_)
					{
						// self.movetype = MOVETYPE_WALK;
						game::self ().set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// else
						// self.movetype = MOVETYPE_NOCLIP;
					}
					else
					{
						game::self ().set (&qfields::movetype, G->FL_CLIENT_);
						// self.b_menu_time = time;
					}
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 7)
					break;
				case 7:
					// if(self.flags & FL_GODMODE)
					if ((float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
					{
						// self.flags = self.flags - FL_GODMODE;
						game::self ().set (&qfields::flags, E (G->self)->flags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
						// else
						// self.flags = self.flags | FL_GODMODE;
					}
					else
					{
						game::self ().set (&qfields::flags,
						                   (float)((int)E (G->self)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
						// self.b_menu_time = time;
					}
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 8)
					break;
				case 8:
					// if(self.b_aiflags & AI_HOLD_SELECT)
					if ((float)((int)E (G->self)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
					{
						// self.b_aiflags = self.b_aiflags - AI_HOLD_SELECT;
						game::self ().set (&qfields::b_aiflags, E (G->self)->b_aiflags - G->VR_ATT_DAGGER_);
						// else
						// self.b_aiflags = self.b_aiflags | AI_HOLD_SELECT;
					}
					else
					{
						game::self ().set (&qfields::b_aiflags,
						                   (float)((int)E (G->self)->b_aiflags | (int)G->VR_ATT_DAGGER_));
						// self.b_menu_time = time;
					}
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 9)
					break;
				case 9:
					// self.b_menu = 14;
					game::self ().set (&qfields::b_menu, 14.0f);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 10)
					break;
				case 10:
					// bot_way_edit();
					qc::bot_way_edit ();
					break;
			}
			// else if(self.b_menu == MENU_WAYPOINTS)
		}
		else if (E (G->self)->b_menu == G->VR_ATT_DAGGER_)
		{
			// if(self.impulse == 1)
			switch (qcpp_case (E (G->self)->impulse))
			{
				case 1:
					// if(self.current_way)
					if (E (G->self)->current_way)
					{
						// setorigin(self.current_way, self.origin + self.view_ofs);
						bi::setorigin (E (G->self)->current_way, E (G->self)->origin + E (G->self)->view_ofs);
					}
					// else if(self.impulse == 2)
					break;
				case 2:
					// if(self.current_way)
					if (E (G->self)->current_way)
					{
						// self.b_menu = 15;
						game::self ().set (&qfields::b_menu, 15.0f);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
						// self.last_way = self.current_way;
						game::self ().set (&qfields::last_way, E (G->self)->current_way);
					}
					// else if(self.impulse == 3)
					break;
				case 3:
					// make_waypoint(self.origin + self.view_ofs);
					qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs);
					// else if(self.impulse == 4)
					break;
				case 4:
					// t = make_waypoint(self.origin + self.view_ofs);
					t = qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs).ofs ();
					// if(!LinkWays(self.current_way, t))
					t0 = qc::LinkWays (Ent (QI (E (G->self)->current_way.bits ())), Ent (t));
					if (!QI (t0))
					{
						// sprint(self, "Unable to link them\n");
						qc::sprint (G->self, qstr::unable_to_link_them_nl);
					}
					// else if(self.impulse == 5)
					break;
				case 5:
					// t = make_waypoint(self.origin + self.view_ofs);
					t = qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs).ofs ();
					// if(!LinkWays(self.current_way, t))
					t0 = qc::LinkWays (Ent (QI (E (G->self)->current_way.bits ())), Ent (t));
					if (!QI (t0))
					{
						// sprint(self, "Unable to link old to new\n");
						qc::sprint (G->self, qstr::unable_to_link_old_to_new);
					}
					// LinkWays(t, self.current_way);
					qc::LinkWays (Ent (t), Ent (QI (E (G->self)->current_way.bits ())));
					// else if(self.impulse == 6)
					break;
				case 6:
					// t = make_waypoint(self.origin + self.view_ofs);
					t = qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs).ofs ();
					// if(!TeleLinkWays(self.current_way, t))
					t0 = qc::TeleLinkWays (Ent (QI (E (G->self)->current_way.bits ())), Ent (t));
					if (!QI (t0))
					{
						// sprint(self, "Unable to link them\n");
						qc::sprint (G->self, qstr::unable_to_link_them_nl);
					}
					// else if(self.impulse == 7)
					break;
				case 7:
					// if(self.current_way)
					if (E (G->self)->current_way)
					{
						// sprint(self, "\nwaypoint info for waypoint #");
						qc::sprint (G->self, qstr::nl_waypoint_info_for_waypoint);
						// h = ftos(self.current_way.count);
						h = bi::ftos (E (E (G->self)->current_way)->count).id ();
						// sprint(self, h);
						qc::sprint (G->self, Str (h));
						// sprint(self, "\nAI Flag value: ");
						qc::sprint (G->self, qstr::nl_ai_flag_value);
						// h = ftos(self.current_way.b_aiflags);
						h = bi::ftos (E (E (G->self)->current_way)->b_aiflags).id ();
						// sprint(self, h);
						qc::sprint (G->self, Str (h));
						// if(self.current_way.target1)
						if (E (E (G->self)->current_way)->target1)
						{
							// h = ftos(self.current_way.target1.count);
							h = bi::ftos (E (E (E (G->self)->current_way)->target1)->count).id ();
							// if(self.current_way.b_aiflags & AI_TELELINK_1)
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->TRUE_) != 0.0f)
							{
								// sprint(self, "\nTelelink1 to:");
								qc::sprint (G->self, qstr::nl_telelink1_to);
								// else
								// sprint(self, "\nLink1 to:");
							}
							else
							{
								qc::sprint (G->self, qstr::nl_link1_to);
								// sprint(self, h);
							}
							qc::sprint (G->self, Str (h));
						}
						// if(self.current_way.target2)
						if (E (E (G->self)->current_way)->target2)
						{
							// h = ftos(self.current_way.target2.count);
							h = bi::ftos (E (E (E (G->self)->current_way)->target2)->count).id ();
							// if(self.current_way.b_aiflags & AI_TELELINK_2)
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
							{
								// sprint(self, "\nTelelink2 to:");
								qc::sprint (G->self, qstr::nl_telelink2_to);
								// else
								// sprint(self, "\nLink2 to:");
							}
							else
							{
								qc::sprint (G->self, qstr::nl_link2_to);
								// sprint(self, h);
							}
							qc::sprint (G->self, Str (h));
						}
						// if(self.current_way.target3)
						if (E (E (G->self)->current_way)->target3)
						{
							// h = ftos(self.current_way.target3.count);
							h = bi::ftos (E (E (E (G->self)->current_way)->target3)->count).id ();
							// if(self.current_way.b_aiflags & AI_TELELINK_3)
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags &
							            (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
							{
								// sprint(self, "\nTelelink3 to:");
								qc::sprint (G->self, qstr::nl_telelink3_to);
								// else
								// sprint(self, "\nLink3 to:");
							}
							else
							{
								qc::sprint (G->self, qstr::nl_link3_to);
								// sprint(self, h);
							}
							qc::sprint (G->self, Str (h));
						}
						// if(self.current_way.target4)
						if (E (E (G->self)->current_way)->target4)
						{
							// h = ftos(self.current_way.target4.count);
							h = bi::ftos (E (E (E (G->self)->current_way)->target4)->count).id ();
							// if(self.current_way.b_aiflags & AI_TELELINK_4)
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_CLIENT_) != 0.0f)
							{
								// sprint(self, "\nTelelink4 to:");
								qc::sprint (G->self, qstr::nl_telelink4_to);
								// else
								// sprint(self, "\nLink4 to:");
							}
							else
							{
								qc::sprint (G->self, qstr::nl_link4_to);
								// sprint(self, h);
							}
							qc::sprint (G->self, Str (h));
						}
						// sprint(self, "\n\n");
						qc::sprint (G->self, qstr::nl_nl);
					}
					// if(self.impulse == 8)
					break;
			}
			switch (qcpp_case (E (G->self)->impulse))
			{
				case 8:
					// self.b_menu = MENU_LINKS;
					game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 9)
					break;
				case 9:
					// self.b_menu = MENU_FLAGS;
					game::self ().set (&qfields::b_menu, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 10)
					break;
				case 10:
					// self.b_menu = MENU_MAIN;
					game::self ().set (&qfields::b_menu, G->TRUE_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
			}
			// else if(self.b_menu == MENU_LINKS)
		}
		else if (E (G->self)->b_menu == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if(self.impulse == 1)
			switch (qcpp_case (E (G->self)->impulse))
			{
				case 1:
					// self.b_menu = 16;
					game::self ().set (&qfields::b_menu, 16.0f);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// self.last_way = self.current_way;
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					// else if(self.impulse == 2)
					break;
				case 2:
					// self.b_menu = 8;
					game::self ().set (&qfields::b_menu, 8.0f);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// self.last_way = self.current_way;
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					// else if(self.impulse == 3)
					break;
				case 3:
					// self.b_menu = 9;
					game::self ().set (&qfields::b_menu, 9.0f);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// self.last_way = self.current_way;
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					// else if(self.impulse == 4)
					break;
				case 4:
					// self.b_menu = 10;
					game::self ().set (&qfields::b_menu, 10.0f);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// self.last_way = self.current_way;
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					// else if(self.impulse == 5)
					break;
				case 5:
					// self.b_menu = 11;
					game::self ().set (&qfields::b_menu, 11.0f);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// self.last_way = self.current_way;
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					// else if(self.impulse == 6)
					break;
				case 6:
					// self.b_menu = 12;
					game::self ().set (&qfields::b_menu, 12.0f);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// self.last_way = self.current_way;
					game::self ().set (&qfields::last_way, E (G->self)->current_way);
					// else if(self.impulse == 7)
					break;
				case 7:
					// make_waypoint(self.origin + self.view_ofs);
					qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs);
					// else if(self.impulse == 8)
					break;
				case 8:
					// self.b_menu = MENU_WAYPOINTS;
					game::self ().set (&qfields::b_menu, G->VR_ATT_DAGGER_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 9)
					break;
				case 9:
					// self.b_menu = MENU_FLAGS;
					game::self ().set (&qfields::b_menu, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 10)
					break;
				case 10:
					// self.b_menu = MENU_MAIN;
					game::self ().set (&qfields::b_menu, G->TRUE_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					break;
			}
			// else if(self.b_menu == MENU_FLAGS)
		}
		else if (E (G->self)->b_menu == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if(self.current_way)
			if (E (G->self)->current_way)
			{
				// if(self.impulse == 1)
				switch (qcpp_case (E (G->self)->impulse))
				{
					case 1:
						// if(self.current_way.b_aiflags & AI_DOORFLAG)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags &
						            (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_DOORFLAG);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags &
							             (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_DOORFLAG;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 2)
						break;
					case 2:
						// if(self.current_way.b_aiflags & AI_PRECISION)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_MONSTER_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_PRECISION);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_MONSTER_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_PRECISION;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)G->FL_MONSTER_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 3)
						break;
					case 3:
						// if(self.current_way.b_aiflags & AI_SURFACE)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags &
						            (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_SURFACE);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags &
							             (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_SURFACE;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 4)
						break;
					case 4:
						// if(self.current_way.b_aiflags & AI_BLIND)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_BLIND);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_BLIND;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)G->VR_HANDGUARD_MAIN_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 5)
						break;
					case 5:
						// if(self.current_way.b_aiflags & AI_JUMP)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags &
						            (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_JUMP);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags &
							             (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_JUMP;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 6)
						break;
					case 6:
						// if(self.current_way.b_aiflags & AI_DIRECTIONAL)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_ONGROUND_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_DIRECTIONAL);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_ONGROUND_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_DIRECTIONAL;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)G->FL_ONGROUND_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 7)
						break;
					case 7:
						// if(self.current_way.b_aiflags & AI_SUPER_JUMP)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags &
						            (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_SUPER_JUMP);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags &
							             (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_SUPER_JUMP;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
				}
				// if(self.impulse == 9)
			}
			if (E (G->self)->impulse == 9.0f)
			{
				// self.b_menu = MENU_FLAGS2;
				game::self ().set (&qfields::b_menu, G->AID_LAVA_NAILS_);
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 10)
			}
			else if (E (G->self)->impulse == 10.0f)
			{
				// self.b_menu = MENU_MAIN;
				game::self ().set (&qfields::b_menu, G->TRUE_);
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			// else if(self.b_menu == MENU_FLAGS2)
		}
		else if (E (G->self)->b_menu == G->AID_LAVA_NAILS_)
		{
			// if(self.current_way)
			if (E (G->self)->current_way)
			{
				// if(self.impulse == 1)
				switch (qcpp_case (E (G->self)->impulse))
				{
					case 1:
						// if(self.current_way.b_aiflags & AI_DIFFICULT)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) !=
						    0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_DIFFICULT);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_DIFFICULT;                                self.b_menu_time = time;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 2)
						break;
					case 2:
						// if(self.current_way.b_aiflags & AI_PLAT_BOTTOM)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags &
						            (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_PLAT_BOTTOM);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags &
							             (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_PLAT_BOTTOM;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 3)
						break;
					case 3:
						// if(self.current_way.b_aiflags & AI_RIDE_TRAIN)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags &
						            (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_RIDE_TRAIN);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags &
							             (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_RIDE_TRAIN;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 4)
						break;
					case 4:
						// if(self.current_way.b_aiflags & AI_DOOR_NO_OPEN)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_DOOR_NO_OPEN);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_FORCEGRABBABLE_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_DOOR_NO_OPEN;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags | (int)G->FL_FORCEGRABBABLE_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 5)
						break;
					case 5:
						// if(self.current_way.b_aiflags & AI_AMBUSH)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_AMBUSH);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_AMBUSH;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->QVR_VRBITS0_HANDSTRACKED_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 6)
						break;
					case 6:
						// if(self.current_way.b_aiflags & AI_SNIPER)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags &
						            (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_SNIPER);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags &
							             (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_SNIPER;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 7)
						break;
					case 7:
						// if(self.current_way.b_aiflags & AI_TRACE_TEST)
						if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) !=
						    0.0f)
						{
							// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_TRACE_TEST);
							t1 = E (E (G->self)->current_way)->b_aiflags -
							     (float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
							Ent (E (G->self)->current_way).set (&qfields::b_aiflags, t1);
							// else
							// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_TRACE_TEST;
						}
						else
						{
							Ent (E (G->self)->current_way)
							    .set (&qfields::b_aiflags,
							          (float)((int)E (E (G->self)->current_way)->b_aiflags |
							                  (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
							// self.b_menu_time = time;
						}
						game::self ().set (&qfields::b_menu_time, G->time);
						break;
				}
				// if(self.impulse == 9)
			}
			if (E (G->self)->impulse == 9.0f)
			{
				// self.b_menu = MENU_FLAGS;
				game::self ().set (&qfields::b_menu, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 10)
			}
			else if (E (G->self)->impulse == 10.0f)
			{
				// self.b_menu = MENU_MAIN;
				game::self ().set (&qfields::b_menu, G->TRUE_);
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			// else if(self.b_menu == MENU_BOTS)
		}
		else if (E (G->self)->b_menu == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// if(self.impulse == 1)
			if (E (G->self)->impulse == 1.0f)
			{
				// self.impulse = 100;
				game::self ().set (&qfields::impulse, 100.0f);
				// return;
				return;
			}
			// else if(self.impulse == 2)
			if (E (G->self)->impulse == 2.0f)
			{
				// b_temp3 = self;
				G->b_temp3 = G->self;
				// self = player_head;
				G->self = G->player_head;
				// while(self)
				for (;;)
				{
					frame.loop ();
					if (!G->self)
						break;
					// if(!self.ishuman)
					if (!QI (E (G->self)->ishuman))
					{
						// target_add(b_temp3);
						qc::target_add (game::self (), G->b_temp3);
						// bot_get_path(b_temp3, TRUE);
						qc::bot_get_path (G->b_temp3, G->TRUE_);
						// self = world;
						G->self = G->world;
						// else
						continue;
					}
					// self = self._next;
					G->self = E (G->self)->_next;
				}
				// }
				// self = b_temp3;
				G->self = G->b_temp3;
				// else if(self.impulse == 3)
			}
			else
			{
				if (E (G->self)->impulse == 3.0f)
				{
					// self.impulse = 102;
					game::self ().set (&qfields::impulse, 102.0f);
					// return;
					return;
				}
				// else if(self.impulse == 4)
				if (E (G->self)->impulse == 4.0f)
				{
					// b_temp1 = self;
					G->b_temp1 = G->self;
					// self = player_head;
					G->self = G->player_head;
					// while(self)
					for (;;)
					{
						frame.loop ();
						if (!G->self)
							break;
						// if(!self.ishuman)
						if (!QI (E (G->self)->ishuman))
						{
							// self.target1 = self.target2 = self.target3 = self.target4 = world;
							game::self ().set (&qfields::target4, G->world);
							game::self ().set (&qfields::target3, G->world);
							game::self ().set (&qfields::target2, G->world);
							game::self ().set (&qfields::target1, G->world);
							// route_table = world;
							G->route_table = G->world;
						}
						// self = self._next;
						G->self = E (G->self)->_next;
					}
					// }
					// self = b_temp1;
					G->self = G->b_temp1;
					// else if(self.impulse == 5)
				}
				else if (E (G->self)->impulse == 5.0f)
				{
					// if(self.current_way)
					if (E (G->self)->current_way)
					{
						// b_temp1 = self;
						G->b_temp1 = G->self;
						// self = player_head;
						G->self = G->player_head;
						// while(self)
						for (;;)
						{
							frame.loop ();
							if (!G->self)
								break;
							// if(!self.ishuman)
							if (!QI (E (G->self)->ishuman))
							{
								// setorigin(self, b_temp1.current_way.origin);
								bi::setorigin (G->self, E (E (G->b_temp1)->current_way)->origin);
							}
							// self = self._next;
							G->self = E (G->self)->_next;
						}
						// }
						// self = b_temp1;
						G->self = G->b_temp1;
						// else
						// sprint(self, "select a waypoint first\n");
					}
					else
					{
						qc::sprint (G->self, qstr::select_a_waypoint_first_nl);
						// else if(self.impulse == 6)
					}
				}
				else if (E (G->self)->impulse == 6.0f)
				{
					// self.b_menu = 14;
					game::self ().set (&qfields::b_menu, 14.0f);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
					// else if(self.impulse == 10)
				}
				else if (E (G->self)->impulse == 10.0f)
				{
					// self.b_menu = MENU_MAIN;
					game::self ().set (&qfields::b_menu, G->TRUE_);
					// self.b_menu_time = time;
					game::self ().set (&qfields::b_menu_time, G->time);
				}
				// else if(self.b_menu == MENU_WAYLIST)
			}
		}
		else if (E (G->self)->b_menu == G->AID_PLASMA_)
		{
			// if(self.impulse == 1)
			if (E (G->self)->impulse == 1.0f)
			{
				// self.b_menu = 13;
				game::self ().set (&qfields::b_menu, 13.0f);
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 2)
			}
			else if (E (G->self)->impulse == 2.0f)
			{
				// if(dump_mode == 0)
				switch (qcpp_case (G->dump_mode))
				{
					case 0:
						// DumpWaypoints();
						qc::DumpWaypoints (game::self ());
						// else if(dump_mode == 1)
						break;
					case 1:
						// QCDumpWaypoints();
						qc::QCDumpWaypoints (game::self ());
						// else if(dump_mode == 2)
						break;
					case 2:
						// BSPDumpWaypoints();
						qc::BSPDumpWaypoints ();
						break;
				}
				// else if(self.impulse == 3)
			}
			else if (E (G->self)->impulse == 3.0f)
			{
				// t = way_head;
				t = G->way_head.ofs ();
				// while(t)
				for (;;)
				{
					frame.loop ();
					if (!t)
						break;
					// if((t.target1 == world) && (t.target2 == world) && (t.target3 == world) && (t.target4 == world))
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
						// sprint(self, "Waypoint #");
						qc::sprint (G->self, qstr::waypoint);
						// h = ftos(t.count);
						h = bi::ftos (E (t)->count).id ();
						// sprint(self, h);
						qc::sprint (G->self, Str (h));
						// sprint(self, " has no outbound links\n");
						qc::sprint (G->self, qstr::has_no_outbound_links_nl);
					}
					// if((t.target1 == t) || (t.target2 == t) || (t.target3 == t) || (t.target4 == t))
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
						// sprint(self, "Waypoint #");
						qc::sprint (G->self, qstr::waypoint);
						// h = ftos(t.count);
						h = bi::ftos (E (t)->count).id ();
						// sprint(self, h);
						qc::sprint (G->self, Str (h));
						// sprint(self, " links to itself (.?)\n");
						qc::sprint (G->self, qstr::links_to_itself_nl);
					}
					// t = t._next;
					t = E (t)->_next.ofs ();
				}
				// }
				// sprint(self, "Error check complete\n");
				qc::sprint (G->self, qstr::error_check_complete_nl);
				// else if(self.impulse == 4)
			}
			else if (E (G->self)->impulse == 4.0f)
			{
				// self.b_menu = 17;
				game::self ().set (&qfields::b_menu, 17.0f);
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 5)
			}
			else if (E (G->self)->impulse == 5.0f)
			{
				// if(waypoint_mode == WM_EDITOR_DYNAMIC)
				if (G->waypoint_mode == G->AID_LAVA_NAILS_)
				{
					// waypoint_mode = WM_EDITOR;
					G->waypoint_mode = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
					// else
					// waypoint_mode = WM_EDITOR_DYNAMIC;
				}
				else
				{
					G->waypoint_mode = G->AID_LAVA_NAILS_;
					// self.b_menu_time = time;
				}
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 6)
			}
			else if (E (G->self)->impulse == 6.0f)
			{
				// if(waypoint_mode == WM_EDITOR_DYNLINK)
				if (G->waypoint_mode == G->QVR_HS_RIGHT_HIP_HOLSTER_)
				{
					// waypoint_mode = WM_EDITOR;
					G->waypoint_mode = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
					// else
					// waypoint_mode = WM_EDITOR_DYNLINK;
				}
				else
				{
					G->waypoint_mode = G->QVR_HS_RIGHT_HIP_HOLSTER_;
					// self.b_menu_time = time;
				}
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 7)
			}
			else if (E (G->self)->impulse == 7.0f)
			{
				// dump_mode = 0;
				G->dump_mode = 0.0f;
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 8)
			}
			else if (E (G->self)->impulse == 8.0f)
			{
				// dump_mode = 1;
				G->dump_mode = 1.0f;
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 9)
			}
			else if (E (G->self)->impulse == 9.0f)
			{
				// dump_mode = 2;
				G->dump_mode = 2.0f;
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
				// else if(self.impulse == 10)
			}
			else if (E (G->self)->impulse == 10.0f)
			{
				// self.b_menu = MENU_MAIN;
				game::self ().set (&qfields::b_menu, G->TRUE_);
				// self.b_menu_time = time;
				game::self ().set (&qfields::b_menu_time, G->time);
			}
			// else if(self.b_menu == 8)
		}
		else
		{
			switch (qcpp_case (E (G->self)->b_menu))
			{
				case 8:
					// if(self.impulse == 1)
					if (E (G->self)->impulse == 1.0f)
					{
						// if(self.current_way)
						if (E (G->self)->current_way)
						{
							// if(!LinkWays(self.last_way, self.current_way))
							t0 = qc::LinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                   Ent (QI (E (G->self)->current_way.bits ())));
							if (!QI (t0))
							{
								// sprint(self, "Unable to link them\n");
								qc::sprint (G->self, qstr::unable_to_link_them_nl);
							}
							// self.b_menu = MENU_LINKS;
							game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
							// self.b_menu_time = time;
							game::self ().set (&qfields::b_menu_time, G->time);
						}
						// else if(self.impulse == 2)
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						// self.b_menu = MENU_LINKS;
						game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// else if(self.b_menu == 9)
					break;
				case 9:
					// if(self.impulse == 1)
					if (E (G->self)->impulse == 1.0f)
					{
						// if(self.current_way)
						if (E (G->self)->current_way)
						{
							// if(!TeleLinkWays(self.last_way, self.current_way))
							t0 = qc::TeleLinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                       Ent (QI (E (G->self)->current_way.bits ())));
							if (!QI (t0))
							{
								// sprint(self, "Unable to link them\n");
								qc::sprint (G->self, qstr::unable_to_link_them_nl);
							}
							// self.b_menu = MENU_LINKS;
							game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
							// self.b_menu_time = time;
							game::self ().set (&qfields::b_menu_time, G->time);
						}
						// else if(self.impulse == 2)
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						// self.b_menu = MENU_LINKS;
						game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// else if(self.b_menu == 10)
					break;
				case 10:
					// if(self.impulse == 1)
					if (E (G->self)->impulse == 1.0f)
					{
						// if(self.current_way)
						if (E (G->self)->current_way)
						{
							// UnlinkWays(self.last_way, self.current_way);
							qc::UnlinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                Ent (QI (E (G->self)->current_way.bits ())));
							// self.b_menu = MENU_LINKS;
							game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
							// self.b_menu_time = time;
							game::self ().set (&qfields::b_menu_time, G->time);
						}
						// else if(self.impulse == 2)
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						// self.b_menu = MENU_LINKS;
						game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// else if(self.b_menu == 11)
					break;
				case 11:
					// if(self.impulse == 1)
					if (E (G->self)->impulse == 1.0f)
					{
						// if(self.current_way)
						if (E (G->self)->current_way)
						{
							// if(!LinkWays(self.last_way, self.current_way))
							t0 = qc::LinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                   Ent (QI (E (G->self)->current_way.bits ())));
							if (!QI (t0))
							{
								// sprint(self, "Unable to link 1 to 2\n");
								qc::sprint (G->self, qstr::unable_to_link_1_to_2);
							}
							// if(!LinkWays(self.current_way, self.last_way))
							t0 = qc::LinkWays (Ent (QI (E (G->self)->current_way.bits ())),
							                   Ent (QI (E (G->self)->last_way.bits ())));
							if (!QI (t0))
							{
								// sprint(self, "Unable to link 2 to 1\n");
								qc::sprint (G->self, qstr::unable_to_link_2_to_1);
							}
							// self.b_menu = MENU_LINKS;
							game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
							// self.b_menu_time = time;
							game::self ().set (&qfields::b_menu_time, G->time);
						}
						// else if(self.impulse == 2)
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						// self.b_menu = MENU_LINKS;
						game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// else if(self.b_menu == 12)
					break;
				case 12:
					// if(self.impulse == 1)
					if (E (G->self)->impulse == 1.0f)
					{
						// if(self.current_way)
						if (E (G->self)->current_way)
						{
							// UnlinkWays(self.last_way, self.current_way);
							qc::UnlinkWays (Ent (QI (E (G->self)->last_way.bits ())),
							                Ent (QI (E (G->self)->current_way.bits ())));
							// UnlinkWays(self.current_way, self.last_way);
							qc::UnlinkWays (Ent (QI (E (G->self)->current_way.bits ())),
							                Ent (QI (E (G->self)->last_way.bits ())));
							// self.b_menu = MENU_LINKS;
							game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
							// self.b_menu_time = time;
							game::self ().set (&qfields::b_menu_time, G->time);
						}
						// else if(self.impulse == 2)
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						// self.b_menu = MENU_LINKS;
						game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// else if(self.b_menu == 13)
					break;
				case 13:
					// if(self.impulse == 1)
					if (E (G->self)->impulse == 1.0f)
					{
						// ClearAllWays();
						qc::ClearAllWays ();
						// self.b_menu = MENU_WAYLIST;
						game::self ().set (&qfields::b_menu, G->AID_PLASMA_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 2)
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						// self.b_menu = MENU_WAYLIST;
						game::self ().set (&qfields::b_menu, G->AID_PLASMA_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// else if(self.b_menu == 14)
					break;
				case 14:
					// if(self.impulse == 10)
					if (E (G->self)->impulse == 10.0f)
					{
						// self.impulse = 0;
						game::self ().set (&qfields::impulse, 0.0f);
					}
					// self.b_menu_value = self.b_menu_value * 10 + self.impulse;
					t0 = (E (G->self)->b_menu_value * 10.0f) + E (G->self)->impulse;
					game::self ().set (&qfields::b_menu_value, t0);
					// self.b_menu_time = 0;
					game::self ().set (&qfields::b_menu_time, 0.0f);
					// else if(self.b_menu == 15)
					break;
				case 15:
					// if(self.impulse == 1)
					if (E (G->self)->impulse == 1.0f)
					{
						// delete_waypoint(self.last_way);
						qc::delete_waypoint (game::self (), Ent (QI (E (G->self)->last_way.bits ())));
						// self.b_menu = MENU_WAYPOINTS;
						game::self ().set (&qfields::b_menu, G->VR_ATT_DAGGER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 2)
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						// self.b_menu = MENU_WAYPOINTS;
						game::self ().set (&qfields::b_menu, G->VR_ATT_DAGGER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// else if(self.b_menu == 16)
					break;
				case 16:
					// if(self.impulse == 1)
					if (E (G->self)->impulse == 1.0f)
					{
						// if(self.last_way)
						if (E (G->self)->last_way)
						{
							// self.last_way.target1 = self.last_way.target2 = self.last_way.target3 = self.last_way.target4 = world;
							t0 = E (G->self)->last_way.bits ();
							t1 = E (G->self)->last_way.bits ();
							t2 = E (G->self)->last_way.ofs ();
							Ent (E (G->self)->last_way).set (&qfields::target4, G->world);
							Ent (t2).set (&qfields::target3, G->world);
							Ent (QI (t1)).set (&qfields::target2, G->world);
							Ent (QI (t0)).set (&qfields::target1, G->world);
							// self.last_way.b_aiflags = self.last_way.b_aiflags - (self.last_way.b_aiflags & 15);
							t1 = E (E (G->self)->last_way)->b_aiflags -
							     (float)((int)E (E (G->self)->last_way)->b_aiflags & (int)15.0f);
							Ent (E (G->self)->last_way).set (&qfields::b_aiflags, t1);
						}
						// self.b_menu = MENU_LINKS;
						game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
						// else if(self.impulse == 2)
					}
					else if (E (G->self)->impulse == 2.0f)
					{
						// self.b_menu = MENU_LINKS;
						game::self ().set (&qfields::b_menu, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// else if(self.b_menu == 17)
					break;
				case 17:
					// if(self.impulse < 3)
					if (E (G->self)->impulse < 3.0f)
					{
						// self.b_menu = MENU_WAYLIST;
						game::self ().set (&qfields::b_menu, G->AID_PLASMA_);
						// self.b_menu_time = time;
						game::self ().set (&qfields::b_menu_time, G->time);
					}
					// self.impulse = 0;
					break;
			}
		}
		game::self ().set (&qfields::impulse, 0.0f);
	}
	// if(self.b_menu_time <= time)
	if (E (G->self)->b_menu_time <= G->time)
	{
		// string s1 = "";
		s1 = qstr::empty.id ();
		// string s2 = "";
		s2 = qstr::empty.id ();
		// string s3 = "";
		s3 = qstr::empty.id ();
		// string s4 = "";
		s4 = qstr::empty.id ();
		// string s5 = "";
		s5 = qstr::empty.id ();
		// string s6 = "";
		s6 = qstr::empty.id ();
		// string s7 = "";
		s7 = qstr::empty.id ();
		// if(self.b_menu == MENU_MAIN)
		if (E (G->self)->b_menu == G->TRUE_)
		{
			// s1 = "|-- Main Menu --|\n(1) >>Waypoint Management\n(2) >>Link Management    \n(3) >>AI Flag Management \n(4) >>Bot Management     \n(5) >>Waylist Management \n
			s1 = qstr::main_menu_nl_1_waypoint_management.id ();
			// if(self.movetype == MOVETYPE_NOCLIP)
			if (E (G->self)->movetype == G->FL_CLIENT_)
			{
				// s2 = "(6) ** Noclip           \n";
				s2 = qstr::n6_noclip_nl.id ();
				// else
				// s2 = "(6) -- Noclip           \n";
			}
			else
			{
				s2 = qstr::n6_noclip_nl_2.id ();
				// if(self.flags & FL_GODMODE)
			}
			if ((float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// s3 = "(7) ** Godmode          \n";
				s3 = qstr::n7_godmode_nl.id ();
				// else
				// s3 = "(7) -- Godmode          \n";
			}
			else
			{
				s3 = qstr::n7_godmode_nl_2.id ();
				// if(self.b_aiflags & AI_HOLD_SELECT)
			}
			if ((float)((int)E (G->self)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// s4 = "(8) ** Hold Select      \n";
				s4 = qstr::n8_hold_select_nl.id ();
				// else
				// s4 = "(8) -- Hold Select      \n";
			}
			else
			{
				s4 = qstr::n8_hold_select_nl_2.id ();
				// s5 = "(9) Teleport to Way #    \n\[\0\] Close Menu           \n";
			}
			s5 = qstr::n9_teleport_to_way_nl_close.id ();
			// else if(self.b_menu == MENU_WAYPOINTS)
		}
		else if (E (G->self)->b_menu == G->VR_ATT_DAGGER_)
		{
			// s1 = "|-- Waypoint Management --|\n(1) Move Waypoint        \n(2) Delete Waypoint      \n(3) Make Waypoint        \n(4) Make Way + Link      \n(5) Make Way + Li
			s1 = qstr::waypoint_management_nl_1_move_waypoint.id ();
			// else if(self.b_menu == MENU_LINKS)
		}
		else if (E (G->self)->b_menu == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// s1 = "|-- Link Management --|\n(1) Unlink Waypoint      \n(2) Create Link          \n(3) Create Telelink      \n(4) Delete Link          \n(5) Create Link X2
			s1 = qstr::link_management_nl_1_unlink_waypoint.id ();
			// else if(self.b_menu == MENU_FLAGS)
		}
		else if (E (G->self)->b_menu == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if(self.current_way.b_aiflags & AI_DOORFLAG)
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				// s1 = "|-- AI Flag Management --|\n(1) ** Door Flag        \n";
				s1 = qstr::ai_flag_management_nl_1_door.id ();
				// else
				// s1 = "|-- AI Flag Management --|\n(1) -- Door Flag        \n";
			}
			else
			{
				s1 = qstr::ai_flag_management_nl_1_door_2.id ();
				// if(self.current_way.b_aiflags & AI_PRECISION)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// s2 = "(2) ** Precision        \n";
				s2 = qstr::n2_precision_nl.id ();
				// else
				// s2 = "(2) -- Precision        \n";
			}
			else
			{
				s2 = qstr::n2_precision_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_SURFACE)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// s3 = "(3) ** Surface for air  \n";
				s3 = qstr::n3_surface_for_air_nl.id ();
				// else
				// s3 = "(3) -- Surface for air  \n";
			}
			else
			{
				s3 = qstr::n3_surface_for_air_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_BLIND)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
			{
				// s4 = "(4) ** Blind mode       \n";
				s4 = qstr::n4_blind_mode_nl.id ();
				// else
				// s4 = "(4) -- Blind mode       \n";
			}
			else
			{
				s4 = qstr::n4_blind_mode_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_JUMP)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
			{
				// s5 = "(5) ** Jump             \n";
				s5 = qstr::n5_jump_nl.id ();
				// else
				// s5 = "(5) -- Jump             \n";
			}
			else
			{
				s5 = qstr::n5_jump_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_DIRECTIONAL)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_ONGROUND_) != 0.0f)
			{
				// s6 = "(6) ** Directional      \n";
				s6 = qstr::n6_directional_nl.id ();
				// else
				// s6 = "(6) -- Directional      \n";
			}
			else
			{
				s6 = qstr::n6_directional_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_SUPER_JUMP)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
			{
				// s7 = "(7) ** Super Jump       \n\n(9) >>AI Flags page 2    \n\[\0\] >>Main Menu          \n";
				s7 = qstr::n7_super_jump_nl_nl_9.id ();
				// else
				// s7 = "(7) -- Super Jump       \n\n(9) >>AI Flags page 2    \n\[\0\] >>Main Menu          \n";
			}
			else
			{
				s7 = qstr::n7_super_jump_nl_nl_9_2.id ();
				// else if(self.b_menu == MENU_FLAGS2)
			}
		}
		else if (E (G->self)->b_menu == G->AID_LAVA_NAILS_)
		{
			// if(self.current_way.b_aiflags & AI_DIFFICULT)
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
			{
				// s1 = "|-- AI Flags pg. 2--|\n(1) ** Difficult        \n";
				s1 = qstr::ai_flags_pg_2_nl_1.id ();
				// else
				// s1 = "|-- AI Flags pg. 2--|\n(1) -- Difficult        \n";
			}
			else
			{
				s1 = qstr::ai_flags_pg_2_nl_1_2.id ();
				// if(self.current_way.b_aiflags & AI_PLAT_BOTTOM)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
			{
				// s2 = "(2) ** Wait for plat    \n";
				s2 = qstr::n2_wait_for_plat_nl.id ();
				// else
				// s2 = "(2) -- Wait for plat    \n";
			}
			else
			{
				s2 = qstr::n2_wait_for_plat_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_RIDE_TRAIN)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) !=
			    0.0f)
			{
				// s3 = "(3) ** Ride train       \n";
				s3 = qstr::n3_ride_train_nl.id ();
				// else
				// s3 = "(3) -- Ride train       \n";
			}
			else
			{
				s3 = qstr::n3_ride_train_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_DOOR_NO_OPEN)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
			{
				// s4 = "(4) ** Door flag no open\n";
				s4 = qstr::n4_door_flag_no_open_nl.id ();
				// else
				// s4 = "(4) -- Door flag no open\n";
			}
			else
			{
				s4 = qstr::n4_door_flag_no_open_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_AMBUSH)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
			{
				// s5 = "(5) ** Ambush           \n";
				s5 = qstr::n5_ambush_nl.id ();
				// else
				// s5 = "(5) -- Ambush           \n";
			}
			else
			{
				s5 = qstr::n5_ambush_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_SNIPER)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) !=
			    0.0f)
			{
				// s6 = "(6) ** Snipe            \n";
				s6 = qstr::n6_snipe_nl.id ();
				// else
				// s6 = "(6) -- Snipe            \n";
			}
			else
			{
				s6 = qstr::n6_snipe_nl_2.id ();
				// if(self.current_way.b_aiflags & AI_TRACE_TEST)
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
			{
				// s7 = "(7) ** Trace Test       \n\n(9) >>AI Flag Management \n\[\0\] >>Main Menu          \n";
				s7 = qstr::n7_trace_test_nl_nl_9.id ();
				// else
				// s7 = "(7) -- Trace Test       \n\n(9) >>AI Flag Management \n\[\0\] >>Main Menu          \n";
			}
			else
			{
				s7 = qstr::n7_trace_test_nl_nl_9_2.id ();
				// else if(self.b_menu == MENU_BOTS)
			}
		}
		else if (E (G->self)->b_menu == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// s1 = "|-- Bot Management --|\n(1) Add a Test Bot       \n(2) Order Test Bot here  \n(3) Remove Test Bot      \n(4) Stop Test Bot        \n(5) Teleport Bot here
			s1 = qstr::bot_management_nl_1_add_a.id ();
			// else if(self.b_menu == MENU_WAYLIST)
		}
		else if (E (G->self)->b_menu == G->AID_PLASMA_)
		{
			// s1 = "|-- Waylist Management --|\n(1) Delete ALL Waypoints \n(2) Dump Waypoints       \n(3) Check For Errors     \n(4) Save Waypoints       \n";
			s1 = qstr::waylist_management_nl_1_delete_all.id ();
			// if(waypoint_mode == WM_EDITOR_DYNAMIC)
			if (G->waypoint_mode == G->AID_LAVA_NAILS_)
			{
				// s2 = "(5) ** Dynamic Mode     \n(6) ** Dynamic Link     \n";
				s2 = qstr::n5_dynamic_mode_nl_6_dynamic.id ();
				// else if(waypoint_mode == WM_EDITOR_DYNLINK)
			}
			else if (G->waypoint_mode == G->QVR_HS_RIGHT_HIP_HOLSTER_)
			{
				// s2 = "(5) -- Dynamic Mode     \n(6) ** Dynamic Link     \n";
				s2 = qstr::n5_dynamic_mode_nl_6_dynamic_2.id ();
				// else
				// s2 = "(5) -- Dynamic Mode     \n(6) -- Dynamic Link     \n";
			}
			else
			{
				s2 = qstr::n5_dynamic_mode_nl_6_dynamic_3.id ();
				// if(dump_mode == 0)
			}
			switch (qcpp_case (G->dump_mode))
			{
				case 0:
					// s3 = "(7) ** WAY output       \n(8) -- QC output        \n(9) -- BSP ents output  \n\[\0\] Main Menu            \n";
					s3 = qstr::n7_way_output_nl_8_qc.id ();
					// else if(dump_mode == 1)
					break;
				case 1:
					// s3 = "(7) -- WAY output       \n(8) ** QC output        \n(9) -- BSP ents output  \n\[\0\] Main Menu            \n";
					s3 = qstr::n7_way_output_nl_8_qc_2.id ();
					// else if(dump_mode == 2)
					break;
				case 2:
					// s3 = "(7) -- WAY output       \n(8) -- QC output        \n(9) ** BSP ents output  \n\[\0\] Main Menu            \n";
					s3 = qstr::n7_way_output_nl_8_qc_3.id ();
					break;
			}
			// else if(self.b_menu == 8)
		}
		else
		{
			switch (qcpp_case (E (G->self)->b_menu))
			{
				case 8:
					// s1 = "|-- Link Ways --|\n\nSelect another way and push 1\nor press 2 to cancel";
					s1 = qstr::link_ways_nl_nl_select_another.id ();
					// else if(self.b_menu == 9)
					break;
				case 9:
					// s1 = "|-- Telelink Ways --|\n\nSelect another way and push 1\nor press 2 to cancel";
					s1 = qstr::telelink_ways_nl_nl_select_another.id ();
					// else if(self.b_menu == 10)
					break;
				case 10:
					// s1 = "|-- Delete Link --|\n\nSelect another way and push 1\nor press 2 to cancel";
					s1 = qstr::delete_link_nl_nl_select_another.id ();
					// else if(self.b_menu == 11)
					break;
				case 11:
					// s1 = "|-- Create Link X2 --|\n\nSelect another way and push 1\nor press 2 to cancel";
					s1 = qstr::create_link_x2_nl_nl_select.id ();
					// else if(self.b_menu == 12)
					break;
				case 12:
					// s1 = "|-- Delete Link X2 --|\n\nSelect another way and push 1\nor press 2 to cancel";
					s1 = qstr::delete_link_x2_nl_nl_select.id ();
					// else if(self.b_menu == 13)
					break;
				case 13:
					// s1 = "|-- Delete ALL Ways --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel";
					s1 = qstr::delete_all_ways_nl_nl_are.id ();
					// else if(self.b_menu == 14)
					break;
				case 14:
					// s1 = "|-- Teleport to Way # --|\n\nEnter way number and press\nimpulse 104 to warp\n\nWaypoint #";
					s1 = qstr::teleport_to_way_nl_nl_enter.id ();
					// s2 = ftos(self.b_menu_value);
					s2 = bi::ftos (E (G->self)->b_menu_value).id ();
					// else if(self.b_menu == 15)
					break;
				case 15:
					// s1 = "|-- Delete Waypoint --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel";
					s1 = qstr::delete_waypoint_nl_nl_are_you.id ();
					// else if(self.b_menu == 16)
					break;
				case 16:
					// s1 = "|-- Unlink Waypoint --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel";
					s1 = qstr::unlink_waypoint_nl_nl_are_you.id ();
					// else if(self.b_menu == 17)
					break;
				case 17:
					// s1 = "|-- Save Waypoints --|\n\nSave Waypoints requires\nFRIK_FILE support from\nwww.quakesrc.org to be present\n in the engine code.\n Push 1 to return to prev
					s1 = qstr::save_waypoints_nl_nl_save_waypoints.id ();
					break;
			}
		}
		// frik_big_centerprint(self, s1, s2, s3, s4, s5, s6, s7);
		bi::frik_big_centerprint (G->self, s1, s2, s3, s4, s5, s6, s7);
		// self.b_menu_time = time + 1.25;
		game::self ().set (&qfields::b_menu_time, G->time + 1.25f);
	}
	// };
}

// frikbot/bot_ed.qc:1039
void bot_way_edit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_way_edit);
	float f, t0;
	int t;
	// if(self.b_menu_value)
	if (E (G->self)->b_menu_value != 0.0f)
	{
		// if(self.b_menu == 14)
		if (E (G->self)->b_menu == 14.0f)
		{
			// t = WaypointForNum(self.b_menu_value);
			t = qc::WaypointForNum (E (G->self)->b_menu_value).ofs ();
			// if(t)
			if (t)
			{
				// setorigin(self, t.origin - self.view_ofs);
				bi::setorigin (G->self, E (t)->origin - E (G->self)->view_ofs);
				// else
				// sprint(self, "No waypoint with that number\n");
			}
			else
			{
				qc::sprint (G->self, qstr::no_waypoint_with_that_number_nl);
				// self.b_menu = MENU_MAIN;
			}
			game::self ().set (&qfields::b_menu, G->TRUE_);
			// self.b_menu_time = time;
			game::self ().set (&qfields::b_menu_time, G->time);
		}
		// self.b_menu_value = 0;
		game::self ().set (&qfields::b_menu_value, 0.0f);
		// return;
		return;
	}
	// if(waypoint_mode < WM_EDITOR)
	if (G->waypoint_mode < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.b_menu = MENU_MAIN;
		game::self ().set (&qfields::b_menu, G->TRUE_);
		// waypoint_mode = WM_EDITOR;
		G->waypoint_mode = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// self.b_menu_time = 0;
		game::self ().set (&qfields::b_menu_time, 0.0f);
		// cvar_set("saved2", "0");
		bi::cvar_set (qstr::saved2, qstr::n0);
		// WriteByte(MSG_ALL, 8);
		qc::WriteByte (to::everyone (), 8.0f);
		// WriteByte(MSG_ALL, 1);
		qc::WriteByte (to::everyone (), 1.0f);
		// WriteString(MSG_ALL, "MAKE SURE THE FOLLOWING LINE CONTAINS -CONDEBUG BEFORE PROCEEDING\n");
		qc::WriteString (to::everyone (), qstr::make_sure_the_following_line_contains);
		// localcmd("cmdline\n");
		bi::localcmd (qstr::cmdline_nl);
		// t = way_head;
		t = G->way_head.ofs ();
		// while (t)
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// setmodel(t, "progs/s_bubble.spr"); // show the waypoints
			bi::setmodel (Ent (t), qstr::progs_s_bubble_spr);
			// t = t._next;
			t = E (t)->_next.ofs ();
		}
		// }
		// if(self.current_way)
		if (!E (G->self)->current_way)
		{
			return;
		}
		// setmodel(self.current_way, "progs/s_light.spr");
		bi::setmodel (E (G->self)->current_way, qstr::progs_s_light_spr);
		// };
		return;
	}
	// saved2 = cvar_hget(cvarh_saved2);
	G->saved2 = qbi::cvar_hget (G->cvarh_saved2);
	// if(saved2 != 0)
	if (G->saved2 != 0.0f)
	{
		// f = self.b_menu;
		f = E (G->self)->b_menu;
		// self.b_menu = floor(saved2/16);
		game::self ().set (&qfields::b_menu, qbi::floor (G->saved2 / 16.0f));
		// self.impulse = saved2 & 15;
		game::self ().set (&qfields::impulse, (float)((int)G->saved2 & (int)15.0f));
		// bot_menu_display();
		qc::bot_menu_display ();
		// if(self.b_menu == floor(saved2/16))
		t0 = E (G->self)->b_menu;
		t0 = t0 == qbi::floor (G->saved2 / 16.0f);
		if (QI (t0))
		{
			// self.b_menu = f;
			game::self ().set (&qfields::b_menu, f);
		}
		// cvar_set("saved2", "0");
		bi::cvar_set (qstr::saved2, qstr::n0);
		// return;
		return;
	}
	// self.b_menu = 0;
	game::self ().set (&qfields::b_menu, 0.0f);
	// waypoint_mode = WM_LOADED;
	G->waypoint_mode = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// t = way_head;
	t = G->way_head.ofs ();
	// while (t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// setmodel(t, string_null); // hide the waypoints
		bi::setmodel (Ent (t), G->string_null);
		// t = t._next;
		t = E (t)->_next.ofs ();
	}
	// }
	// };
}

// frikbot/bot_ed.qc:1119
void PrintWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PrintWaypoint);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float needcolon;
	int t, h, t0;
	// if(self.enemy == world)
	if (self->enemy == G->world)
	{
		// t = way_head;
		t = G->way_head.ofs ();
		// else
		// t = self.enemy._next;
	}
	else
	{
		t = E (self->enemy)->_next.ofs ();
		// if(bytecounter >= 8000)
	}
	if (G->bytecounter >= 8000.0f)
	{
		// bprint("exec maps/");
		bi::bprint (qstr::exec_maps);
		// bprint(mapname);
		bi::bprint (G->mapname);
		// bprint(".wa");
		bi::bprint (qstr::wa);
		// h = ftos(filecount);
		h = bi::ftos (G->filecount).id ();
		// bprint(h);
		bi::bprint (Str (h));
		// filecount = filecount + 1;
		G->filecount = G->filecount + 1.0f;
		// bprint("\n// **** break here ****\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
		bi::bprint (qstr::nl_break_here_nl);
		// bytecounter = 26;
		G->bytecounter = 26.0f;
	}
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// remove(self);
		bi::remove (self);
		// fixer = world;
		G->fixer = G->world;
		// bprint("saved4 3\n// end waypoint dump\n");
		bi::bprint (qstr::saved4_3_nl_end_waypoint_dump);
		// bytecounter = bytecounter + 27;
		G->bytecounter = G->bytecounter + 27.0f;
		// return;
		return;
	}
	// t.origin_x = rint(t.origin_x);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.x);
	QSETF (t, fld::origin_x, 438942, F (OFS_RETURN));
	// t.origin_y = rint(t.origin_y);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.y);
	QSETF (t, fld::origin_y, 438946, F (OFS_RETURN));
	// t.origin_z = rint(t.origin_z);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.z);
	QSETF (t, fld::origin_z, 438950, F (OFS_RETURN));
	// float needcolon = FALSE;
	needcolon = 0.0f;
	// if((t.origin_x != saved1) || (t.count == 1))
	t0 = QI (E (t)->origin.x != G->saved1);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// bprint("saved1 ");
		bi::bprint (qstr::saved1);
		// h = ftos(t.origin_x);
		h = bi::ftos (E (t)->origin.x).id ();
		// bprint(h);
		bi::bprint (Str (h));
		// saved1 = t.origin_x;
		G->saved1 = E (t)->origin.x;
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// needcolon = TRUE;
		needcolon = G->TRUE_;
	}
	// if((t.origin_y != saved2) || (t.count == 1))
	t0 = QI (E (t)->origin.y != G->saved2);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			bi::bprint (qstr::semi_space);
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// bprint("saved2 ");
		}
		bi::bprint (qstr::saved2_2);
		// h = ftos(t.origin_y);
		h = bi::ftos (E (t)->origin.y).id ();
		// bprint(h);
		bi::bprint (Str (h));
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// saved2 = t.origin_y;
		G->saved2 = E (t)->origin.y;
	}
	// if((t.origin_z != saved3) || (t.count == 1))
	t0 = QI (E (t)->origin.z != G->saved3);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			bi::bprint (qstr::semi_space);
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// bprint("saved3 ");
		}
		bi::bprint (qstr::saved3);
		// h = ftos(t.origin_z);
		h = bi::ftos (E (t)->origin.z).id ();
		// bprint(h);
		bi::bprint (Str (h));
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// saved3 = t.origin_z;
		G->saved3 = E (t)->origin.z;
	}
	// if(needcolon)    // 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		// bytecounter = bytecounter + 1;
		G->bytecounter = G->bytecounter + 1.0f;
		// bprint("\n");
		bi::bprint (qstr::nl);
		// needcolon = FALSE;
		needcolon = G->cVR_OffHand;
	}
	// if((scratch1 != t.target1.count) || t.count == 1)
	t0 = QI (G->scratch1 != E (E (t)->target1)->count);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// needcolon = TRUE;
		needcolon = G->TRUE_;
		// bprint("scratch1 ");
		bi::bprint (qstr::scratch1);
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target1.count);
		h = bi::ftos (E (E (t)->target1)->count).id ();
		// bprint(h);
		bi::bprint (Str (h));
		// scratch1 = t.target1.count;
		G->scratch1 = E (E (t)->target1)->count;
	}
	// if((scratch2 != t.target2.count) || t.count == 1)
	t0 = QI (G->scratch2 != E (E (t)->target2)->count);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			bi::bprint (qstr::semi_space);
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// bprint("scratch2 ");
		}
		bi::bprint (qstr::scratch2);
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target2.count);
		h = bi::ftos (E (E (t)->target2)->count).id ();
		// bprint(h);
		bi::bprint (Str (h));
		// scratch2 = t.target2.count;
		G->scratch2 = E (E (t)->target2)->count;
	}
	// if((scratch3 != t.target3.count) || t.count == 1)
	t0 = QI (G->scratch3 != E (E (t)->target3)->count);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			bi::bprint (qstr::semi_space);
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// bprint("scratch3 ");
		}
		bi::bprint (qstr::scratch3);
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target3.count);
		h = bi::ftos (E (E (t)->target3)->count).id ();
		// bprint(h);
		bi::bprint (Str (h));
		// scratch3 = t.target3.count;
		G->scratch3 = E (E (t)->target3)->count;
	}
	// if((scratch4 != t.target4.count) || t.count == 1)
	t0 = QI (G->scratch4 != E (E (t)->target4)->count);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			bi::bprint (qstr::semi_space);
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// bprint("scratch4 ");
		}
		bi::bprint (qstr::scratch4);
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target4.count);
		h = bi::ftos (E (E (t)->target4)->count).id ();
		// bprint(h);
		bi::bprint (Str (h));
		// scratch4 = t.target4.count;
		G->scratch4 = E (E (t)->target4)->count;
	}
	// if(needcolon)    // 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		// bprint("\n");
		bi::bprint (qstr::nl);
		// needcolon = FALSE;
		needcolon = G->cVR_OffHand;
	}
	// bprint("saved4 ");
	bi::bprint (qstr::saved4);
	// bytecounter = bytecounter + 19;
	G->bytecounter = G->bytecounter + 19.0f;
	// if(t.count != 1)
	if (E (t)->count != 1.0f)
	{
		// h = ftos(t.b_aiflags * 4 + 2);
		h = bi::ftos ((E (t)->b_aiflags * 4.0f) + 2.0f).id ();
		// else
		// h = ftos(t.b_aiflags * 4 + 1);
	}
	else
	{
		h = bi::ftos ((E (t)->b_aiflags * 4.0f) + 1.0f).id ();
		// bprint(h);
	}
	bi::bprint (Str (h));
	// bprint ("; wait\n");
	bi::bprint (qstr::wait_nl);
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// self.enemy = t;
	self.set (&qfields::enemy, Ent (t));
	// };
}

// frikbot/bot_ed.qc:1272
void DumpWaypoints (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DumpWaypoints);
	// bytecounter = 50;
	G->bytecounter = 50.0f;
	// filecount = 1;
	G->filecount = 1.0f;
	// bprint("// ");
	// bprint(world.message);
	// bprint(" - maps/");    // 2001-09-10 FrikBot support by FrikaC/Maddes
	// bprint(mapname);
	// bprint(".way\n");
	// bprint("// Ways by ");
	// bprint(self.netname);
	// bprint("\n");
	game::bprint (qstr::slash_slash_space,
	              E (G->world)->message,
	              qstr::maps,
	              G->mapname,
	              qstr::way_nl,
	              qstr::ways_by,
	              self->netname,
	              qstr::nl);
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = Ent (bi::spawn ().ofs ());
		// fixer.nextthink = time + 0.01;
		G->fixer.set (&qfields::nextthink, G->time + 0.00999999978f);
		// fixer.think = PrintWaypoint;
		G->fixer.set (&qfields::think, G->PrintWaypoint);
		// fixer.enemy = world;
		G->fixer.set (&qfields::enemy, G->world);
	}
	// };
}

// frikbot/bot_ed.qc:1294
void PrintQCWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PrintQCWaypoint);
	int t, h;
	// if(self.enemy == world)
	if (self->enemy == G->world)
	{
		// t = way_head;
		t = G->way_head.ofs ();
		// else
		// t = self.enemy._next;
	}
	else
	{
		t = E (self->enemy)->_next.ofs ();
		// if(t == world)
	}
	if (t == G->world.ofs ())
	{
		// remove(self);
		bi::remove (self);
		// fixer = world;
		G->fixer = G->world;
		// bprint("};\n// End dump\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
		bi::bprint (qstr::nl_end_dump_nl);
		// return;
		return;
	}
	// bprint("    make_way(");
	bi::bprint (qstr::make_way);
	// t.origin_x = rint(t.origin_x);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.x);
	QSETF (t, fld::origin_x, 439200, F (OFS_RETURN));
	// t.origin_y = rint(t.origin_y);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.y);
	QSETF (t, fld::origin_y, 439204, F (OFS_RETURN));
	// t.origin_z = rint(t.origin_z);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.z);
	QSETF (t, fld::origin_z, 439208, F (OFS_RETURN));
	// h = vtos(t.origin);
	h = bi::vtos (E (t)->origin).id ();
	// bprint(h);
	// bprint(", '");
	game::bprint (Str (h), qstr::comma_space_quote);
	// h = ftos(t.target1.count);
	h = bi::ftos (E (E (t)->target1)->count).id ();
	// bprint(h);
	// bprint(" ");
	game::bprint (Str (h), qstr::space);
	// h = ftos(t.target2.count);
	h = bi::ftos (E (E (t)->target2)->count).id ();
	// bprint(h);
	// bprint(" ");
	game::bprint (Str (h), qstr::space);
	// h = ftos(t.target3.count);
	h = bi::ftos (E (E (t)->target3)->count).id ();
	// bprint(h);
	// bprint("', ");
	game::bprint (Str (h), qstr::quote_comma_space);
	// h = ftos(t.target4.count);
	h = bi::ftos (E (E (t)->target4)->count).id ();
	// bprint(h);
	// bprint(", ");
	game::bprint (Str (h), qstr::comma_space);
	// h = ftos(t.b_aiflags);
	h = bi::ftos (E (t)->b_aiflags).id ();
	// bprint(h);
	// bprint(");\n");
	game::bprint (Str (h), qstr::nl_2);
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// self.enemy = t;
	self.set (&qfields::enemy, Ent (t));
	// };
}

// frikbot/bot_ed.qc:1340
void QCDumpWaypoints (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::QCDumpWaypoints);
	// bprint("/* QC Waypoint Dump - src/frikbot/map_");
	// bprint(mapname);
	// bprint(".qc\nFor instructions please read the\nreadme.html that comes with FrikBot ./\n\nvoid(vector org, vector bit1, float bit4, float flargs) make_way;\n");
	// bprint("// Ways by ");
	// bprint(self.netname);
	// bprint("\n\n");
	// bprint("void() map_");
	// bprint(mapname);
	// bprint(" =\n{\n");
	game::bprint (qstr::qc_waypoint_dump_src_frikbot_map,
	              G->mapname,
	              qstr::qc_nl_for_instructions_please_read,
	              qstr::ways_by,
	              self->netname,
	              qstr::nl_nl,
	              qstr::void_map,
	              G->mapname,
	              qstr::nl_nl_2);
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = Ent (bi::spawn ().ofs ());
		// fixer.nextthink = time + 0.01;
		G->fixer.set (&qfields::nextthink, G->time + 0.00999999978f);
		// fixer.think = PrintQCWaypoint;
		G->fixer.set (&qfields::think, G->PrintQCWaypoint);
		// fixer.enemy = world;
		G->fixer.set (&qfields::enemy, G->world);
	}
	// };
}

// frikbot/bot_ed.qc:1363
void PrintBSPWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PrintBSPWaypoint);
	int t, h;
	// if(self.enemy == world)
	if (self->enemy == G->world)
	{
		// t = way_head;
		t = G->way_head.ofs ();
		// else
		// t = self.enemy._next;
	}
	else
	{
		t = E (self->enemy)->_next.ofs ();
		// if(t == world)
	}
	if (t == G->world.ofs ())
	{
		// bprint("// End dump\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
		bi::bprint (qstr::end_dump_nl);
		// remove(self);
		bi::remove (self);
		// fixer = world;
		G->fixer = G->world;
		// return;
		return;
	}
	// bprint("{\n\"classname\" \"waypoint\"\n\"origin\" \"");
	bi::bprint (qstr::nl_classname_waypoint_nl_origin);
	// t.origin_x = rint(t.origin_x);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.x);
	QSETF (t, fld::origin_x, 439310, F (OFS_RETURN));
	// t.origin_y = rint(t.origin_y);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.y);
	QSETF (t, fld::origin_y, 439314, F (OFS_RETURN));
	// t.origin_z = rint(t.origin_z);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.z);
	QSETF (t, fld::origin_z, 439318, F (OFS_RETURN));
	// h = ftos(t.origin_x);
	h = bi::ftos (E (t)->origin.x).id ();
	// bprint(h);
	// bprint(" ");
	game::bprint (Str (h), qstr::space);
	// h = ftos(t.origin_y);
	h = bi::ftos (E (t)->origin.y).id ();
	// bprint(h);
	// bprint(" ");
	game::bprint (Str (h), qstr::space);
	// h = ftos(t.origin_z);
	h = bi::ftos (E (t)->origin.z).id ();
	// bprint(h);
	bi::bprint (Str (h));
	// if(t.target1.count)
	if (E (E (t)->target1)->count != 0.0f)
	{
		// bprint("\"\n\"b_pants\" \"");
		bi::bprint (qstr::nl_b_pants);
		// h = ftos(t.target1.count);
		h = bi::ftos (E (E (t)->target1)->count).id ();
		// bprint(h);
		bi::bprint (Str (h));
	}
	// if(t.target2.count)
	if (E (E (t)->target2)->count != 0.0f)
	{
		// bprint("\"\n\"b_skill\" \"");
		bi::bprint (qstr::nl_b_skill);
		// h = ftos(t.target2.count);
		h = bi::ftos (E (E (t)->target2)->count).id ();
		// bprint(h);
		bi::bprint (Str (h));
	}
	// if(t.target3.count)
	if (E (E (t)->target3)->count != 0.0f)
	{
		// bprint("\"\n\"b_shirt\" \"");
		bi::bprint (qstr::nl_b_shirt);
		// h = ftos(t.target3.count);
		h = bi::ftos (E (E (t)->target3)->count).id ();
		// bprint(h);
		bi::bprint (Str (h));
	}
	// if(t.target4.count)
	if (E (E (t)->target4)->count != 0.0f)
	{
		// bprint("\"\n\"b_frags\" \"");
		bi::bprint (qstr::nl_b_frags);
		// h = ftos(t.target4.count);
		h = bi::ftos (E (E (t)->target4)->count).id ();
		// bprint(h);
		bi::bprint (Str (h));
	}
	// if(t.b_aiflags)
	if (E (t)->b_aiflags != 0.0f)
	{
		// bprint("\"\n\"b_aiflags\" \"");
		bi::bprint (qstr::nl_b_aiflags);
		// h = ftos(t.b_aiflags);
		h = bi::ftos (E (t)->b_aiflags).id ();
		// bprint(h);
		bi::bprint (Str (h));
	}
	// bprint("\"\n}\n");
	bi::bprint (qstr::nl_nl_3);
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// self.enemy = t;
	self.set (&qfields::enemy, Ent (t));
	// };
}

// frikbot/bot_ed.qc:1430
void BSPDumpWaypoints ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BSPDumpWaypoints);
	// bprint("/* BSP entities Dump - maps/");
	// bprint(mapname);
	// bprint(".ent\nFor instructions please read the\nreadme.html that comes with FrikBot ./\n\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
	game::bprint (qstr::bsp_entities_dump_maps, G->mapname, qstr::ent_nl_for_instructions_please_read);
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = Ent (bi::spawn ().ofs ());
		// fixer.nextthink = time + 0.01;
		G->fixer.set (&qfields::nextthink, G->time + 0.00999999978f);
		// fixer.think = PrintBSPWaypoint;
		G->fixer.set (&qfields::think, G->PrintBSPWaypoint);
		// fixer.enemy = world;
		G->fixer.set (&qfields::enemy, G->world);
	}
	// };
}

// frikbot/bot_ed.qc:1456
void SaveWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SaveWaypoint);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float needcolon;
	int t, h, j, k, l, t0;
	// if(self.enemy == world)
	if (self->enemy == G->world)
	{
		// t = way_head;
		t = G->way_head.ofs ();
		// else
		// t = self.enemy._next;
	}
	else
	{
		t = E (self->enemy)->_next.ofs ();
		// if(bytecounter >= 8000)
	}
	if (G->bytecounter >= 8000.0f)
	{
		// h = "maps/";
		h = qstr::maps_2.id ();
		// j = ftos(filecount);
		j = bi::ftos (G->filecount).id ();
		// k = h = zone(strcat("maps/", mapname));
		h = bi::zone (bi::strcat (qstr::maps_2, G->mapname).bits ()).id ();
		k = I (OFS_RETURN);
		// l = h = zone(strcat(h, ".wa"));
		h = bi::zone (bi::strcat (Str (h), qstr::wa).bits ()).id ();
		l = I (OFS_RETURN);
		// unzone(k);
		bi::unzone (k);
		// h = zone(strcat(h, j));
		h = bi::zone (bi::strcat (Str (h), Str (j)).bits ()).id ();
		// unzone(l);
		bi::unzone (l);
		// write(file, "exec ");
		bi::write (G->file, qstr::exec.id ());
		// write(file, h);
		bi::write (G->file, h);
		// write(file, "\n");
		bi::write (G->file, qstr::nl.id ());
		// filecount = filecount + 1;
		G->filecount = G->filecount + 1.0f;
		// close(file);
		bi::close (G->file);
		// file = open(h, 2);
		G->file = bi::open (Str (h), 2.0f);
		// unzone(h);
		bi::unzone (h);
		// if(file == -1)
		if (G->file == -1.0f)
		{
			// remove(self);
			bi::remove (self);
			// fixer = world;
			G->fixer = G->world;
			// bprint("Error: failed to save file\n");
			bi::bprint (qstr::error_failed_to_save_file_nl);
			// return;
			return;
		}
		// bytecounter = 0;
		G->bytecounter = 0.0f;
	}
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// remove(self);
		bi::remove (self);
		// fixer = world;
		G->fixer = G->world;
		// write(file, "saved4 3\n");
		bi::write (G->file, qstr::saved4_3_nl.id ());
		// close(file);
		bi::close (G->file);
		// bprint("waypoints saved.\n");
		bi::bprint (qstr::waypoints_saved_nl);
		// bytecounter = bytecounter + 27;
		G->bytecounter = G->bytecounter + 27.0f;
		// return;
		return;
	}
	// t.origin_x = rint(t.origin_x);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.x);
	QSETF (t, fld::origin_x, 439502, F (OFS_RETURN));
	// t.origin_y = rint(t.origin_y);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.y);
	QSETF (t, fld::origin_y, 439506, F (OFS_RETURN));
	// t.origin_z = rint(t.origin_z);
	F (OFS_RETURN) = qbi::rint (E (t)->origin.z);
	QSETF (t, fld::origin_z, 439510, F (OFS_RETURN));
	// float needcolon = FALSE;
	needcolon = 0.0f;
	// if((t.origin_x != saved1) || (t.count == 1))
	t0 = QI (E (t)->origin.x != G->saved1);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// write(file, "saved1 ");
		bi::write (G->file, qstr::saved1.id ());
		// h = ftos(t.origin_x);
		h = bi::ftos (E (t)->origin.x).id ();
		// write(file, h);
		bi::write (G->file, h);
		// saved1 = t.origin_x;
		G->saved1 = E (t)->origin.x;
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// needcolon = TRUE;
		needcolon = G->TRUE_;
	}
	// if((t.origin_y != saved2) || (t.count == 1))
	t0 = QI (E (t)->origin.y != G->saved2);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			bi::write (G->file, qstr::semi_space.id ());
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// write(file, "saved2 ");
		}
		bi::write (G->file, qstr::saved2_2.id ());
		// h = ftos(t.origin_y);
		h = bi::ftos (E (t)->origin.y).id ();
		// write(file, h);
		bi::write (G->file, h);
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// saved2 = t.origin_y;
		G->saved2 = E (t)->origin.y;
	}
	// if((t.origin_z != saved3) || (t.count == 1))
	t0 = QI (E (t)->origin.z != G->saved3);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			bi::write (G->file, qstr::semi_space.id ());
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// write(file, "saved3 ");
		}
		bi::write (G->file, qstr::saved3.id ());
		// h = ftos(t.origin_z);
		h = bi::ftos (E (t)->origin.z).id ();
		// write(file, h);
		bi::write (G->file, h);
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// saved3 = t.origin_z;
		G->saved3 = E (t)->origin.z;
	}
	// if(needcolon)    // 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		// bytecounter = bytecounter + 1;
		G->bytecounter = G->bytecounter + 1.0f;
		// write(file, "\n");
		bi::write (G->file, qstr::nl.id ());
		// needcolon = FALSE;
		needcolon = G->cVR_OffHand;
	}
	// if((scratch1 != t.target1.count) || t.count == 1)
	t0 = QI (G->scratch1 != E (E (t)->target1)->count);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// needcolon = TRUE;
		needcolon = G->TRUE_;
		// write(file, "scratch1 ");
		bi::write (G->file, qstr::scratch1.id ());
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target1.count);
		h = bi::ftos (E (E (t)->target1)->count).id ();
		// write(file, h);
		bi::write (G->file, h);
		// scratch1 = t.target1.count;
		G->scratch1 = E (E (t)->target1)->count;
	}
	// if((scratch2 != t.target2.count) || t.count == 1)
	t0 = QI (G->scratch2 != E (E (t)->target2)->count);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			bi::write (G->file, qstr::semi_space.id ());
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// write(file, "scratch2 ");
		}
		bi::write (G->file, qstr::scratch2.id ());
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target2.count);
		h = bi::ftos (E (E (t)->target2)->count).id ();
		// write(file, h);
		bi::write (G->file, h);
		// scratch2 = t.target2.count;
		G->scratch2 = E (E (t)->target2)->count;
	}
	// if((scratch3 != t.target3.count) || t.count == 1)
	t0 = QI (G->scratch3 != E (E (t)->target3)->count);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			bi::write (G->file, qstr::semi_space.id ());
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// write(file, "scratch3 ");
		}
		bi::write (G->file, qstr::scratch3.id ());
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target3.count);
		h = bi::ftos (E (E (t)->target3)->count).id ();
		// write(file, h);
		bi::write (G->file, h);
		// scratch3 = t.target3.count;
		G->scratch3 = E (E (t)->target3)->count;
	}
	// if((scratch4 != t.target4.count) || t.count == 1)
	t0 = QI (G->scratch4 != E (E (t)->target4)->count);
	if (!t0)
	{
		t1 = E (t)->count == 1.0f;
	}
	if (QF (t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			bi::write (G->file, qstr::semi_space.id ());
			// bytecounter = bytecounter + 2;
			G->bytecounter = G->bytecounter + 2.0f;
			// else
			// needcolon = TRUE;
		}
		else
		{
			needcolon = G->TRUE_;
			// write(file, "scratch4 ");
		}
		bi::write (G->file, qstr::scratch4.id ());
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target4.count);
		h = bi::ftos (E (E (t)->target4)->count).id ();
		// write(file, h);
		bi::write (G->file, h);
		// scratch4 = t.target4.count;
		G->scratch4 = E (E (t)->target4)->count;
	}
	// if(needcolon)    // 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		// write(file, "\n");
		bi::write (G->file, qstr::nl.id ());
		// needcolon = FALSE;
		needcolon = G->cVR_OffHand;
	}
	// write(file, "saved4 ");
	bi::write (G->file, qstr::saved4.id ());
	// bytecounter = bytecounter + 19;
	G->bytecounter = G->bytecounter + 19.0f;
	// if(t.count != 1)
	if (E (t)->count != 1.0f)
	{
		// h = ftos(t.b_aiflags * 4 + 2);
		h = bi::ftos ((E (t)->b_aiflags * 4.0f) + 2.0f).id ();
		// else
		// h = ftos(t.b_aiflags * 4 + 1);
	}
	else
	{
		h = bi::ftos ((E (t)->b_aiflags * 4.0f) + 1.0f).id ();
		// write(file, h);
	}
	bi::write (G->file, h);
	// write(file, "; wait\n");
	bi::write (G->file, qstr::wait_nl.id ());
	// self.nextthink = time + 0.01;
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	// self.enemy = t;
	self.set (&qfields::enemy, Ent (t));
	// };
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void bot_menu_display ()
{
	float* const qg = qcvm->globals;
	qc::bot_menu_display ();
	QCPP_DONEG ();
}
void bot_way_edit ()
{
	float* const qg = qcvm->globals;
	qc::bot_way_edit ();
	QCPP_DONEG ();
}
void PrintWaypoint ()
{
	float* const qg = qcvm->globals;
	qc::PrintWaypoint (game::self ());
	QCPP_DONEG ();
}
void DumpWaypoints ()
{
	float* const qg = qcvm->globals;
	qc::DumpWaypoints (game::self ());
	QCPP_DONEG ();
}
void PrintQCWaypoint ()
{
	float* const qg = qcvm->globals;
	qc::PrintQCWaypoint (game::self ());
	QCPP_DONEG ();
}
void QCDumpWaypoints ()
{
	float* const qg = qcvm->globals;
	qc::QCDumpWaypoints (game::self ());
	QCPP_DONEG ();
}
void PrintBSPWaypoint ()
{
	float* const qg = qcvm->globals;
	qc::PrintBSPWaypoint (game::self ());
	QCPP_DONEG ();
}
void BSPDumpWaypoints ()
{
	float* const qg = qcvm->globals;
	qc::BSPDumpWaypoints ();
	QCPP_DONEG ();
}
void SaveWaypoint ()
{
	float* const qg = qcvm->globals;
	qc::SaveWaypoint (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
