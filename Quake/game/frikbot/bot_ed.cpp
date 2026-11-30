// bot_ed.cpp -- the game code of QuakeC's frikbot/bot_ed.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int b_menu = 2979;
constexpr int b_menu_time = 2980;
constexpr int movetype = 8;
constexpr int flags = 76;
constexpr int b_aiflags = 2976;
constexpr int last_way = 2987;
constexpr int impulse = 68;
constexpr int target4 = 2992;
constexpr int target3 = 2991;
constexpr int target2 = 2990;
constexpr int target1 = 2989;
constexpr int b_menu_value = 2981;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int nextthink = 46;
constexpr int enemy = 75;
constexpr int think = 44;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int ftos = 23;
constexpr int frik_big_centerprint = 9451;
constexpr int cvar_set = 49;
constexpr int localcmd = 39;
constexpr int setmodel = 4;
constexpr int bprint = 21;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int vtos = 24;
constexpr int strcat = 9630;
constexpr int zone = 9632;
constexpr int unzone = 9633;
constexpr int write = 9635;
constexpr int close = 9634;
constexpr int open = 9631;
} // namespace qb
} // namespace

namespace qc
{

// frikbot/bot_ed.qc:182
void bot_menu_display ()
{
	QCPP_ENTERF(9622, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	int h, t, s1, s2, s3, s4, s5, s6, s7, t2;
	// if(self.impulse > 0 && self.impulse < 11 && self.b_menu)
	t0 = E(G->self)->impulse > 0.0f && E(G->self)->impulse < 11.0f;
	t1 = E(G->self)->b_menu;
	if (t0 && t1)
	{
		// if(self.b_menu == MENU_MAIN)
		if (E(G->self)->b_menu == G->TRUE_)
		{
			// if(self.impulse == 1)
			switch (qcpp_case(E(G->self)->impulse))
			{
			case 1:
				// self.b_menu = MENU_WAYPOINTS;
				QSETF(G->self, fld::b_menu, 437193, G->VR_ATT_DAGGER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437195, G->time);
				// else if(self.impulse == 2)
				break;
			case 2:
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 437201, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437203, G->time);
				// else if(self.impulse == 3)
				break;
			case 3:
				// self.b_menu = MENU_FLAGS;
				QSETF(G->self, fld::b_menu, 437209, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437211, G->time);
				// else if(self.impulse == 4)
				break;
			case 4:
				// self.b_menu = MENU_BOTS;
				QSETF(G->self, fld::b_menu, 437217, G->QVR_HS_RIGHT_HIP_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437219, G->time);
				// else if(self.impulse == 5)
				break;
			case 5:
				// self.b_menu = MENU_WAYLIST;
				QSETF(G->self, fld::b_menu, 437225, G->AID_PLASMA_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437227, G->time);
				// else if(self.impulse == 6)
				break;
			case 6:
				// if(self.movetype == MOVETYPE_NOCLIP)
				if (E(G->self)->movetype == G->FL_CLIENT_)
				{
					// self.movetype = MOVETYPE_WALK;
					QSETF(G->self, fld::movetype, 437236, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// else
					// self.movetype = MOVETYPE_NOCLIP;
				}
				else
				{
					QSETF(G->self, fld::movetype, 437239, G->FL_CLIENT_);
					// self.b_menu_time = time;
				}
				QSETF(G->self, fld::b_menu_time, 437241, G->time);
				// else if(self.impulse == 7)
				break;
			case 7:
				// if(self.flags & FL_GODMODE)
				if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
				{
					// self.flags = self.flags - FL_GODMODE;
					QSETF(G->self, fld::flags, 437253, E(G->self)->flags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
					// else
					// self.flags = self.flags | FL_GODMODE;
				}
				else
				{
					QSETF(G->self, fld::flags, 437258, (float)((int)E(G->self)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
					// self.b_menu_time = time;
				}
				QSETF(G->self, fld::b_menu_time, 437260, G->time);
				// else if(self.impulse == 8)
				break;
			case 8:
				// if(self.b_aiflags & AI_HOLD_SELECT)
				if ((float)((int)E(G->self)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
				{
					// self.b_aiflags = self.b_aiflags - AI_HOLD_SELECT;
					QSETF(G->self, fld::b_aiflags, 437272, E(G->self)->b_aiflags - G->VR_ATT_DAGGER_);
					// else
					// self.b_aiflags = self.b_aiflags | AI_HOLD_SELECT;
				}
				else
				{
					QSETF(G->self, fld::b_aiflags, 437277, (float)((int)E(G->self)->b_aiflags | (int)G->VR_ATT_DAGGER_));
					// self.b_menu_time = time;
				}
				QSETF(G->self, fld::b_menu_time, 437279, G->time);
				// else if(self.impulse == 9)
				break;
			case 9:
				// self.b_menu = 14;
				QSETF(G->self, fld::b_menu, 437285, 14.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437287, G->time);
				// else if(self.impulse == 10)
				break;
			case 10:
				// bot_way_edit();
				qc::bot_way_edit();
				break;
			}
			// else if(self.b_menu == MENU_WAYPOINTS)
		}
		else if (E(G->self)->b_menu == G->VR_ATT_DAGGER_)
		{
			// if(self.impulse == 1)
			switch (qcpp_case(E(G->self)->impulse))
			{
			case 1:
				// if(self.current_way)
				if (E(G->self)->current_way)
				{
					// setorigin(self.current_way, self.origin + self.view_ofs);
					QBUILTIN(qb::setorigin, QF(E(G->self)->current_way), E(G->self)->origin + E(G->self)->view_ofs);
				}
				// else if(self.impulse == 2)
				break;
			case 2:
				// if(self.current_way)
				if (E(G->self)->current_way)
				{
					// self.b_menu = 15;
					QSETF(G->self, fld::b_menu, 437315, 15.0f);
					// self.b_menu_time = time;
					QSETF(G->self, fld::b_menu_time, 437317, G->time);
					// self.last_way = self.current_way;
					QSETI(G->self, fld::last_way, 437320, E(G->self)->current_way);
				}
				// else if(self.impulse == 3)
				break;
			case 3:
				// make_waypoint(self.origin + self.view_ofs);
				qc::make_waypoint(E(G->self)->origin + E(G->self)->view_ofs);
				// else if(self.impulse == 4)
				break;
			case 4:
				// t = make_waypoint(self.origin + self.view_ofs);
				t = qc::make_waypoint(E(G->self)->origin + E(G->self)->view_ofs);
				// if(!LinkWays(self.current_way, t))
				t0 = qc::LinkWays(QI(QF(E(G->self)->current_way)), t);
				if (!QI(t0))
				{
					// sprint(self, "Unable to link them\n");
					qc::sprint(G->self, QSTR(64135, "Unable to link them\n"));
				}
				// else if(self.impulse == 5)
				break;
			case 5:
				// t = make_waypoint(self.origin + self.view_ofs);
				t = qc::make_waypoint(E(G->self)->origin + E(G->self)->view_ofs);
				// if(!LinkWays(self.current_way, t))
				t0 = qc::LinkWays(QI(QF(E(G->self)->current_way)), t);
				if (!QI(t0))
				{
					// sprint(self, "Unable to link old to new\n");
					qc::sprint(G->self, QSTR(64136, "Unable to link old to new\n"));
				}
				// LinkWays(t, self.current_way);
				qc::LinkWays(t, QI(QF(E(G->self)->current_way)));
				// else if(self.impulse == 6)
				break;
			case 6:
				// t = make_waypoint(self.origin + self.view_ofs);
				t = qc::make_waypoint(E(G->self)->origin + E(G->self)->view_ofs);
				// if(!TeleLinkWays(self.current_way, t))
				t0 = qc::TeleLinkWays(QI(QF(E(G->self)->current_way)), t);
				if (!QI(t0))
				{
					// sprint(self, "Unable to link them\n");
					qc::sprint(G->self, QSTR(64135, "Unable to link them\n"));
				}
				// else if(self.impulse == 7)
				break;
			case 7:
				// if(self.current_way)
				if (E(G->self)->current_way)
				{
					// sprint(self, "\nwaypoint info for waypoint #");
					qc::sprint(G->self, QSTR(64137, "\nwaypoint info for waypoint #"));
					// h = ftos(self.current_way.count);
					h = QBUILTINI(qb::ftos, E(E(G->self)->current_way)->count);
					// sprint(self, h);
					qc::sprint(G->self, h);
					// sprint(self, "\nAI Flag value: ");
					qc::sprint(G->self, QSTR(64138, "\nAI Flag value: "));
					// h = ftos(self.current_way.b_aiflags);
					h = QBUILTINI(qb::ftos, E(E(G->self)->current_way)->b_aiflags);
					// sprint(self, h);
					qc::sprint(G->self, h);
					// if(self.current_way.target1)
					if (E(E(G->self)->current_way)->target1)
					{
						// h = ftos(self.current_way.target1.count);
						h = QBUILTINI(qb::ftos, E(E(E(G->self)->current_way)->target1)->count);
						// if(self.current_way.b_aiflags & AI_TELELINK_1)
						if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->TRUE_) != 0.0f)
						{
							// sprint(self, "\nTelelink1 to:");
							qc::sprint(G->self, QSTR(64139, "\nTelelink1 to:"));
							// else
							// sprint(self, "\nLink1 to:");
						}
						else
						{
							qc::sprint(G->self, QSTR(64140, "\nLink1 to:"));
							// sprint(self, h);
						}
						qc::sprint(G->self, h);
					}
					// if(self.current_way.target2)
					if (E(E(G->self)->current_way)->target2)
					{
						// h = ftos(self.current_way.target2.count);
						h = QBUILTINI(qb::ftos, E(E(E(G->self)->current_way)->target2)->count);
						// if(self.current_way.b_aiflags & AI_TELELINK_2)
						if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
						{
							// sprint(self, "\nTelelink2 to:");
							qc::sprint(G->self, QSTR(64141, "\nTelelink2 to:"));
							// else
							// sprint(self, "\nLink2 to:");
						}
						else
						{
							qc::sprint(G->self, QSTR(64142, "\nLink2 to:"));
							// sprint(self, h);
						}
						qc::sprint(G->self, h);
					}
					// if(self.current_way.target3)
					if (E(E(G->self)->current_way)->target3)
					{
						// h = ftos(self.current_way.target3.count);
						h = QBUILTINI(qb::ftos, E(E(E(G->self)->current_way)->target3)->count);
						// if(self.current_way.b_aiflags & AI_TELELINK_3)
						if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
						{
							// sprint(self, "\nTelelink3 to:");
							qc::sprint(G->self, QSTR(64143, "\nTelelink3 to:"));
							// else
							// sprint(self, "\nLink3 to:");
						}
						else
						{
							qc::sprint(G->self, QSTR(64144, "\nLink3 to:"));
							// sprint(self, h);
						}
						qc::sprint(G->self, h);
					}
					// if(self.current_way.target4)
					if (E(E(G->self)->current_way)->target4)
					{
						// h = ftos(self.current_way.target4.count);
						h = QBUILTINI(qb::ftos, E(E(E(G->self)->current_way)->target4)->count);
						// if(self.current_way.b_aiflags & AI_TELELINK_4)
						if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_CLIENT_) != 0.0f)
						{
							// sprint(self, "\nTelelink4 to:");
							qc::sprint(G->self, QSTR(64145, "\nTelelink4 to:"));
							// else
							// sprint(self, "\nLink4 to:");
						}
						else
						{
							qc::sprint(G->self, QSTR(64146, "\nLink4 to:"));
							// sprint(self, h);
						}
						qc::sprint(G->self, h);
					}
					// sprint(self, "\n\n");
					qc::sprint(G->self, QSTR(55727, "\n\n"));
				}
				// if(self.impulse == 8)
				break;
			}
			switch (qcpp_case(E(G->self)->impulse))
			{
			case 8:
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 437508, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437510, G->time);
				// else if(self.impulse == 9)
				break;
			case 9:
				// self.b_menu = MENU_FLAGS;
				QSETF(G->self, fld::b_menu, 437516, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437518, G->time);
				// else if(self.impulse == 10)
				break;
			case 10:
				// self.b_menu = MENU_MAIN;
				QSETF(G->self, fld::b_menu, 437524, G->TRUE_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437526, G->time);
				break;
			}
			// else if(self.b_menu == MENU_LINKS)
		}
		else if (E(G->self)->b_menu == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if(self.impulse == 1)
			switch (qcpp_case(E(G->self)->impulse))
			{
			case 1:
				// self.b_menu = 16;
				QSETF(G->self, fld::b_menu, 437535, 16.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437537, G->time);
				// self.last_way = self.current_way;
				QSETI(G->self, fld::last_way, 437540, E(G->self)->current_way);
				// else if(self.impulse == 2)
				break;
			case 2:
				// self.b_menu = 8;
				QSETF(G->self, fld::b_menu, 437546, 8.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437548, G->time);
				// self.last_way = self.current_way;
				QSETI(G->self, fld::last_way, 437551, E(G->self)->current_way);
				// else if(self.impulse == 3)
				break;
			case 3:
				// self.b_menu = 9;
				QSETF(G->self, fld::b_menu, 437557, 9.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437559, G->time);
				// self.last_way = self.current_way;
				QSETI(G->self, fld::last_way, 437562, E(G->self)->current_way);
				// else if(self.impulse == 4)
				break;
			case 4:
				// self.b_menu = 10;
				QSETF(G->self, fld::b_menu, 437568, 10.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437570, G->time);
				// self.last_way = self.current_way;
				QSETI(G->self, fld::last_way, 437573, E(G->self)->current_way);
				// else if(self.impulse == 5)
				break;
			case 5:
				// self.b_menu = 11;
				QSETF(G->self, fld::b_menu, 437579, 11.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437581, G->time);
				// self.last_way = self.current_way;
				QSETI(G->self, fld::last_way, 437584, E(G->self)->current_way);
				// else if(self.impulse == 6)
				break;
			case 6:
				// self.b_menu = 12;
				QSETF(G->self, fld::b_menu, 437590, 12.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437592, G->time);
				// self.last_way = self.current_way;
				QSETI(G->self, fld::last_way, 437595, E(G->self)->current_way);
				// else if(self.impulse == 7)
				break;
			case 7:
				// make_waypoint(self.origin + self.view_ofs);
				qc::make_waypoint(E(G->self)->origin + E(G->self)->view_ofs);
				// else if(self.impulse == 8)
				break;
			case 8:
				// self.b_menu = MENU_WAYPOINTS;
				QSETF(G->self, fld::b_menu, 437609, G->VR_ATT_DAGGER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437611, G->time);
				// else if(self.impulse == 9)
				break;
			case 9:
				// self.b_menu = MENU_FLAGS;
				QSETF(G->self, fld::b_menu, 437617, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437619, G->time);
				// else if(self.impulse == 10)
				break;
			case 10:
				// self.b_menu = MENU_MAIN;
				QSETF(G->self, fld::b_menu, 437625, G->TRUE_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437627, G->time);
				break;
			}
			// else if(self.b_menu == MENU_FLAGS)
		}
		else if (E(G->self)->b_menu == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if(self.current_way)
			if (E(G->self)->current_way)
			{
				// if(self.impulse == 1)
				switch (qcpp_case(E(G->self)->impulse))
				{
				case 1:
					// if(self.current_way.b_aiflags & AI_DOORFLAG)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_DOORFLAG);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437650, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_DOORFLAG;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437657, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437659, G->time);
					// else if(self.impulse == 2)
					break;
				case 2:
					// if(self.current_way.b_aiflags & AI_PRECISION)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_MONSTER_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_PRECISION);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_MONSTER_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437677, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_PRECISION;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437684, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->FL_MONSTER_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437686, G->time);
					// else if(self.impulse == 3)
					break;
				case 3:
					// if(self.current_way.b_aiflags & AI_SURFACE)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_SURFACE);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437704, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_SURFACE;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437711, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437713, G->time);
					// else if(self.impulse == 4)
					break;
				case 4:
					// if(self.current_way.b_aiflags & AI_BLIND)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_BLIND);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437731, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_BLIND;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437738, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->VR_HANDGUARD_MAIN_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437740, G->time);
					// else if(self.impulse == 5)
					break;
				case 5:
					// if(self.current_way.b_aiflags & AI_JUMP)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_JUMP);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437758, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_JUMP;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437765, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437767, G->time);
					// else if(self.impulse == 6)
					break;
				case 6:
					// if(self.current_way.b_aiflags & AI_DIRECTIONAL)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_ONGROUND_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_DIRECTIONAL);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_ONGROUND_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437785, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_DIRECTIONAL;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437792, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->FL_ONGROUND_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437794, G->time);
					// else if(self.impulse == 7)
					break;
				case 7:
					// if(self.current_way.b_aiflags & AI_SUPER_JUMP)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_SUPER_JUMP);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437812, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_SUPER_JUMP;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437819, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437821, G->time);
					break;
				}
				// if(self.impulse == 9)
			}
			if (E(G->self)->impulse == 9.0f)
			{
				// self.b_menu = MENU_FLAGS2;
				QSETF(G->self, fld::b_menu, 437826, G->AID_LAVA_NAILS_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437828, G->time);
				// else if(self.impulse == 10)
			}
			else if (E(G->self)->impulse == 10.0f)
			{
				// self.b_menu = MENU_MAIN;
				QSETF(G->self, fld::b_menu, 437834, G->TRUE_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 437836, G->time);
			}
			// else if(self.b_menu == MENU_FLAGS2)
		}
		else if (E(G->self)->b_menu == G->AID_LAVA_NAILS_)
		{
			// if(self.current_way)
			if (E(G->self)->current_way)
			{
				// if(self.impulse == 1)
				switch (qcpp_case(E(G->self)->impulse))
				{
				case 1:
					// if(self.current_way.b_aiflags & AI_DIFFICULT)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_DIFFICULT);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437859, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_DIFFICULT;                                self.b_menu_time = time;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437866, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_));
					}
					QSETF(G->self, fld::b_menu_time, 437868, G->time);
					// else if(self.impulse == 2)
					break;
				case 2:
					// if(self.current_way.b_aiflags & AI_PLAT_BOTTOM)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_PLAT_BOTTOM);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437886, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_PLAT_BOTTOM;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437893, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437895, G->time);
					// else if(self.impulse == 3)
					break;
				case 3:
					// if(self.current_way.b_aiflags & AI_RIDE_TRAIN)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_RIDE_TRAIN);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437913, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_RIDE_TRAIN;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437920, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437922, G->time);
					// else if(self.impulse == 4)
					break;
				case 4:
					// if(self.current_way.b_aiflags & AI_DOOR_NO_OPEN)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_DOOR_NO_OPEN);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_FORCEGRABBABLE_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437940, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_DOOR_NO_OPEN;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437947, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->FL_FORCEGRABBABLE_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437949, G->time);
					// else if(self.impulse == 5)
					break;
				case 5:
					// if(self.current_way.b_aiflags & AI_AMBUSH)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_AMBUSH);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437967, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_AMBUSH;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437974, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->QVR_VRBITS0_HANDSTRACKED_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 437976, G->time);
					// else if(self.impulse == 6)
					break;
				case 6:
					// if(self.current_way.b_aiflags & AI_SNIPER)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_SNIPER);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 437994, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_SNIPER;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 438001, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 438003, G->time);
					// else if(self.impulse == 7)
					break;
				case 7:
					// if(self.current_way.b_aiflags & AI_TRACE_TEST)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags - (self.current_way.b_aiflags & AI_TRACE_TEST);
						t1 = E(E(G->self)->current_way)->b_aiflags - (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
						QSETF(E(G->self)->current_way, fld::b_aiflags, 438021, t1);
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_TRACE_TEST;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 438028, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
						// self.b_menu_time = time;
					}
					QSETF(G->self, fld::b_menu_time, 438030, G->time);
					break;
				}
				// if(self.impulse == 9)
			}
			if (E(G->self)->impulse == 9.0f)
			{
				// self.b_menu = MENU_FLAGS;
				QSETF(G->self, fld::b_menu, 438035, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438037, G->time);
				// else if(self.impulse == 10)
			}
			else if (E(G->self)->impulse == 10.0f)
			{
				// self.b_menu = MENU_MAIN;
				QSETF(G->self, fld::b_menu, 438043, G->TRUE_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438045, G->time);
			}
			// else if(self.b_menu == MENU_BOTS)
		}
		else if (E(G->self)->b_menu == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// self.impulse = 100;
				QSETF(G->self, fld::impulse, 438054, 100.0f);
				// return;
				QCPP_LEAVE(); return;
			}
			// else if(self.impulse == 2)
			if (E(G->self)->impulse == 2.0f)
			{
				// b_temp3 = self;
				G->b_temp3 = G->self;
				// self = player_head;
				G->self = G->player_head;
				// while(self)
				for (;;)
				{
					QCPP_LOOP(1);
					if (!G->self) break;
					// if(!self.ishuman)
					if (!QI(E(G->self)->ishuman))
					{
						// target_add(b_temp3);
						qc::target_add(G->b_temp3);
						// bot_get_path(b_temp3, TRUE);
						qc::bot_get_path(G->b_temp3, G->TRUE_);
						// self = world;
						G->self = G->world;
						// else
						continue;
					}
					// self = self._next;
					G->self = E(G->self)->_next;
				}
				// }
				// self = b_temp3;
				G->self = G->b_temp3;
				// else if(self.impulse == 3)
			}
			else
			{
				if (E(G->self)->impulse == 3.0f)
				{
					// self.impulse = 102;
					QSETF(G->self, fld::impulse, 438079, 102.0f);
					// return;
					QCPP_LEAVE(); return;
				}
				// else if(self.impulse == 4)
				if (E(G->self)->impulse == 4.0f)
				{
					// b_temp1 = self;
					G->b_temp1 = G->self;
					// self = player_head;
					G->self = G->player_head;
					// while(self)
					for (;;)
					{
						QCPP_LOOP(1);
						if (!G->self) break;
						// if(!self.ishuman)
						if (!QI(E(G->self)->ishuman))
						{
							// self.target1 = self.target2 = self.target3 = self.target4 = world;
							QSETI(G->self, fld::target4, 438090, G->world);
							QSETI(G->self, fld::target3, 438092, G->world);
							QSETI(G->self, fld::target2, 438094, G->world);
							QSETI(G->self, fld::target1, 438096, G->world);
							// route_table = world;
							G->route_table = G->world;
						}
						// self = self._next;
						G->self = E(G->self)->_next;
					}
					// }
					// self = b_temp1;
					G->self = G->b_temp1;
					// else if(self.impulse == 5)
				}
				else if (E(G->self)->impulse == 5.0f)
				{
					// if(self.current_way)
					if (E(G->self)->current_way)
					{
						// b_temp1 = self;
						G->b_temp1 = G->self;
						// self = player_head;
						G->self = G->player_head;
						// while(self)
						for (;;)
						{
							QCPP_LOOP(1);
							if (!G->self) break;
							// if(!self.ishuman)
							if (!QI(E(G->self)->ishuman))
							{
								// setorigin(self, b_temp1.current_way.origin);
								QBUILTIN(qb::setorigin, G->self, E(E(G->b_temp1)->current_way)->origin);
							}
							// self = self._next;
							G->self = E(G->self)->_next;
						}
						// }
						// self = b_temp1;
						G->self = G->b_temp1;
						// else
						// sprint(self, "select a waypoint first\n");
					}
					else
					{
						qc::sprint(G->self, QSTR(64147, "select a waypoint first\n"));
						// else if(self.impulse == 6)
					}
				}
				else if (E(G->self)->impulse == 6.0f)
				{
					// self.b_menu = 14;
					QSETF(G->self, fld::b_menu, 438128, 14.0f);
					// self.b_menu_time = time;
					QSETF(G->self, fld::b_menu_time, 438130, G->time);
					// else if(self.impulse == 10)
				}
				else if (E(G->self)->impulse == 10.0f)
				{
					// self.b_menu = MENU_MAIN;
					QSETF(G->self, fld::b_menu, 438136, G->TRUE_);
					// self.b_menu_time = time;
					QSETF(G->self, fld::b_menu_time, 438138, G->time);
				}
				// else if(self.b_menu == MENU_WAYLIST)
			}
		}
		else if (E(G->self)->b_menu == G->AID_PLASMA_)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// self.b_menu = 13;
				QSETF(G->self, fld::b_menu, 438147, 13.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438149, G->time);
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// if(dump_mode == 0)
				switch (qcpp_case(G->dump_mode))
				{
				case 0:
					// DumpWaypoints();
					qc::DumpWaypoints();
					// else if(dump_mode == 1)
					break;
				case 1:
					// QCDumpWaypoints();
					qc::QCDumpWaypoints();
					// else if(dump_mode == 2)
					break;
				case 2:
					// BSPDumpWaypoints();
					qc::BSPDumpWaypoints();
					break;
				}
				// else if(self.impulse == 3)
			}
			else if (E(G->self)->impulse == 3.0f)
			{
				// t = way_head;
				t = G->way_head;
				// while(t)
				for (;;)
				{
					QCPP_LOOP(1);
					if (!t) break;
					// if((t.target1 == world) && (t.target2 == world) && (t.target3 == world) && (t.target4 == world))
					t0 = E(t)->target1 == G->world;
					if (QI(t0))
					{
						t1 = E(t)->target2 == G->world;
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = E(t)->target3 == G->world;
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = E(t)->target4 == G->world;
					}
					if (t0 && t1)
					{
						// sprint(self, "Waypoint #");
						qc::sprint(G->self, QSTR(64148, "Waypoint #"));
						// h = ftos(t.count);
						h = QBUILTINI(qb::ftos, E(t)->count);
						// sprint(self, h);
						qc::sprint(G->self, h);
						// sprint(self, " has no outbound links\n");
						qc::sprint(G->self, QSTR(64149, " has no outbound links\n"));
					}
					// if((t.target1 == t) || (t.target2 == t) || (t.target3 == t) || (t.target4 == t))
					t0 = E(t)->target1 == t;
					if (!QI(t0))
					{
						t1 = E(t)->target2 == t;
					}
					t0 = t0 || t1;
					if (!QI(t0))
					{
						t1 = E(t)->target3 == t;
					}
					t0 = t0 || t1;
					if (!QI(t0))
					{
						t1 = E(t)->target4 == t;
					}
					if (t0 || t1)
					{
						// sprint(self, "Waypoint #");
						qc::sprint(G->self, QSTR(64148, "Waypoint #"));
						// h = ftos(t.count);
						h = QBUILTINI(qb::ftos, E(t)->count);
						// sprint(self, h);
						qc::sprint(G->self, h);
						// sprint(self, " links to itself (.?)\n");
						qc::sprint(G->self, QSTR(64150, " links to itself (.?)\n"));
					}
					// t = t._next;
					t = E(t)->_next;
				}
				// }
				// sprint(self, "Error check complete\n");
				qc::sprint(G->self, QSTR(64151, "Error check complete\n"));
				// else if(self.impulse == 4)
			}
			else if (E(G->self)->impulse == 4.0f)
			{
				// self.b_menu = 17;
				QSETF(G->self, fld::b_menu, 438235, 17.0f);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438237, G->time);
				// else if(self.impulse == 5)
			}
			else if (E(G->self)->impulse == 5.0f)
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
				QSETF(G->self, fld::b_menu_time, 438248, G->time);
				// else if(self.impulse == 6)
			}
			else if (E(G->self)->impulse == 6.0f)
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
				QSETF(G->self, fld::b_menu_time, 438259, G->time);
				// else if(self.impulse == 7)
			}
			else if (E(G->self)->impulse == 7.0f)
			{
				// dump_mode = 0;
				G->dump_mode = 0.0f;
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438266, G->time);
				// else if(self.impulse == 8)
			}
			else if (E(G->self)->impulse == 8.0f)
			{
				// dump_mode = 1;
				G->dump_mode = 1.0f;
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438273, G->time);
				// else if(self.impulse == 9)
			}
			else if (E(G->self)->impulse == 9.0f)
			{
				// dump_mode = 2;
				G->dump_mode = 2.0f;
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438280, G->time);
				// else if(self.impulse == 10)
			}
			else if (E(G->self)->impulse == 10.0f)
			{
				// self.b_menu = MENU_MAIN;
				QSETF(G->self, fld::b_menu, 438286, G->TRUE_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438288, G->time);
			}
			// else if(self.b_menu == 8)
		}
		else if (E(G->self)->b_menu == 8.0f)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// if(self.current_way)
				if (E(G->self)->current_way)
				{
					// if(!LinkWays(self.last_way, self.current_way))
					t0 = qc::LinkWays(QI(QF(E(G->self)->last_way)), QI(QF(E(G->self)->current_way)));
					if (!QI(t0))
					{
						// sprint(self, "Unable to link them\n");
						qc::sprint(G->self, QSTR(64135, "Unable to link them\n"));
					}
					// self.b_menu = MENU_LINKS;
					QSETF(G->self, fld::b_menu, 438307, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					QSETF(G->self, fld::b_menu_time, 438309, G->time);
				}
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 438315, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438317, G->time);
			}
			// else if(self.b_menu == 9)
		}
		else if (E(G->self)->b_menu == 9.0f)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// if(self.current_way)
				if (E(G->self)->current_way)
				{
					// if(!TeleLinkWays(self.last_way, self.current_way))
					t0 = qc::TeleLinkWays(QI(QF(E(G->self)->last_way)), QI(QF(E(G->self)->current_way)));
					if (!QI(t0))
					{
						// sprint(self, "Unable to link them\n");
						qc::sprint(G->self, QSTR(64135, "Unable to link them\n"));
					}
					// self.b_menu = MENU_LINKS;
					QSETF(G->self, fld::b_menu, 438336, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					QSETF(G->self, fld::b_menu_time, 438338, G->time);
				}
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 438344, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438346, G->time);
			}
			// else if(self.b_menu == 10)
		}
		else if (E(G->self)->b_menu == 10.0f)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// if(self.current_way)
				if (E(G->self)->current_way)
				{
					// UnlinkWays(self.last_way, self.current_way);
					qc::UnlinkWays(QI(QF(E(G->self)->last_way)), QI(QF(E(G->self)->current_way)));
					// self.b_menu = MENU_LINKS;
					QSETF(G->self, fld::b_menu, 438360, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					QSETF(G->self, fld::b_menu_time, 438362, G->time);
				}
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 438368, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438370, G->time);
			}
			// else if(self.b_menu == 11)
		}
		else if (E(G->self)->b_menu == 11.0f)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// if(self.current_way)
				if (E(G->self)->current_way)
				{
					// if(!LinkWays(self.last_way, self.current_way))
					t0 = qc::LinkWays(QI(QF(E(G->self)->last_way)), QI(QF(E(G->self)->current_way)));
					if (!QI(t0))
					{
						// sprint(self, "Unable to link 1 to 2\n");
						qc::sprint(G->self, QSTR(64152, "Unable to link 1 to 2\n"));
					}
					// if(!LinkWays(self.current_way, self.last_way))
					t0 = qc::LinkWays(QI(QF(E(G->self)->current_way)), QI(QF(E(G->self)->last_way)));
					if (!QI(t0))
					{
						// sprint(self, "Unable to link 2 to 1\n");
						qc::sprint(G->self, QSTR(64153, "Unable to link 2 to 1\n"));
					}
					// self.b_menu = MENU_LINKS;
					QSETF(G->self, fld::b_menu, 438397, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					QSETF(G->self, fld::b_menu_time, 438399, G->time);
				}
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 438405, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438407, G->time);
			}
			// else if(self.b_menu == 12)
		}
		else if (E(G->self)->b_menu == 12.0f)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// if(self.current_way)
				if (E(G->self)->current_way)
				{
					// UnlinkWays(self.last_way, self.current_way);
					qc::UnlinkWays(QI(QF(E(G->self)->last_way)), QI(QF(E(G->self)->current_way)));
					// UnlinkWays(self.current_way, self.last_way);
					qc::UnlinkWays(QI(QF(E(G->self)->current_way)), QI(QF(E(G->self)->last_way)));
					// self.b_menu = MENU_LINKS;
					QSETF(G->self, fld::b_menu, 438424, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// self.b_menu_time = time;
					QSETF(G->self, fld::b_menu_time, 438426, G->time);
				}
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 438432, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438434, G->time);
			}
			// else if(self.b_menu == 13)
		}
		else if (E(G->self)->b_menu == 13.0f)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// ClearAllWays();
				qc::ClearAllWays();
				// self.b_menu = MENU_WAYLIST;
				QSETF(G->self, fld::b_menu, 438444, G->AID_PLASMA_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438446, G->time);
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// self.b_menu = MENU_WAYLIST;
				QSETF(G->self, fld::b_menu, 438452, G->AID_PLASMA_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438454, G->time);
			}
			// else if(self.b_menu == 14)
		}
		else if (E(G->self)->b_menu == 14.0f)
		{
			// if(self.impulse == 10)
			if (E(G->self)->impulse == 10.0f)
			{
				// self.impulse = 0;
				QSETF(G->self, fld::impulse, 438463, 0.0f);
			}
			// self.b_menu_value = self.b_menu_value * 10 + self.impulse;
			t0 = (E(G->self)->b_menu_value * 10.0f) + E(G->self)->impulse;
			QSETF(G->self, fld::b_menu_value, 438469, t0);
			// self.b_menu_time = 0;
			QSETF(G->self, fld::b_menu_time, 438471, 0.0f);
			// else if(self.b_menu == 15)
		}
		else if (E(G->self)->b_menu == 15.0f)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// delete_waypoint(self.last_way);
				qc::delete_waypoint(QI(QF(E(G->self)->last_way)));
				// self.b_menu = MENU_WAYPOINTS;
				QSETF(G->self, fld::b_menu, 438482, G->VR_ATT_DAGGER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438484, G->time);
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// self.b_menu = MENU_WAYPOINTS;
				QSETF(G->self, fld::b_menu, 438490, G->VR_ATT_DAGGER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438492, G->time);
			}
			// else if(self.b_menu == 16)
		}
		else if (E(G->self)->b_menu == 16.0f)
		{
			// if(self.impulse == 1)
			if (E(G->self)->impulse == 1.0f)
			{
				// if(self.last_way)
				if (E(G->self)->last_way)
				{
					// self.last_way.target1 = self.last_way.target2 = self.last_way.target3 = self.last_way.target4 = world;
					t0 = QF(E(G->self)->last_way);
					t1 = QF(E(G->self)->last_way);
					t2 = E(G->self)->last_way;
					QSETI(E(G->self)->last_way, fld::target4, 438507, G->world);
					QSETI(t2, fld::target3, 438509, G->world);
					QSETI(QI(t1), fld::target2, 438511, G->world);
					QSETI(QI(t0), fld::target1, 438513, G->world);
					// self.last_way.b_aiflags = self.last_way.b_aiflags - (self.last_way.b_aiflags & 15);
					t1 = E(E(G->self)->last_way)->b_aiflags - (float)((int)E(E(G->self)->last_way)->b_aiflags & (int)15.0f);
					QSETF(E(G->self)->last_way, fld::b_aiflags, 438522, t1);
				}
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 438524, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438526, G->time);
				// else if(self.impulse == 2)
			}
			else if (E(G->self)->impulse == 2.0f)
			{
				// self.b_menu = MENU_LINKS;
				QSETF(G->self, fld::b_menu, 438532, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438534, G->time);
			}
			// else if(self.b_menu == 17)
		}
		else if (E(G->self)->b_menu == 17.0f)
		{
			// if(self.impulse < 3)
			if (E(G->self)->impulse < 3.0f)
			{
				// self.b_menu = MENU_WAYLIST;
				QSETF(G->self, fld::b_menu, 438543, G->AID_PLASMA_);
				// self.b_menu_time = time;
				QSETF(G->self, fld::b_menu_time, 438545, G->time);
			}
			// self.impulse = 0;
		}
		QSETF(G->self, fld::impulse, 438547, 0.0f);
	}
	// if(self.b_menu_time <= time)
	if (E(G->self)->b_menu_time <= G->time)
	{
		// string s1 = "";
		s1 = QSTR(53425, "");
		// string s2 = "";
		s2 = QSTR(53425, "");
		// string s3 = "";
		s3 = QSTR(53425, "");
		// string s4 = "";
		s4 = QSTR(53425, "");
		// string s5 = "";
		s5 = QSTR(53425, "");
		// string s6 = "";
		s6 = QSTR(53425, "");
		// string s7 = "";
		s7 = QSTR(53425, "");
		// if(self.b_menu == MENU_MAIN)
		if (E(G->self)->b_menu == G->TRUE_)
		{
			// s1 = "|-- Main Menu --|\n(1) >>Waypoint Management\n(2) >>Link Management    \n(3) >>AI Flag Management \n(4) >>Bot Management     \n(5) >>Waylist Management \n
			s1 = QSTR(64154, "|-- Main Menu --|\n(1) >>Waypoint Management\n(2) >>Link Manag...");
			// if(self.movetype == MOVETYPE_NOCLIP)
			if (E(G->self)->movetype == G->FL_CLIENT_)
			{
				// s2 = "(6) ** Noclip           \n";
				s2 = QSTR(64155, "(6) ** Noclip           \n");
				// else
				// s2 = "(6) -- Noclip           \n";
			}
			else
			{
				s2 = QSTR(64156, "(6) -- Noclip           \n");
				// if(self.flags & FL_GODMODE)
			}
			if ((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// s3 = "(7) ** Godmode          \n";
				s3 = QSTR(64157, "(7) ** Godmode          \n");
				// else
				// s3 = "(7) -- Godmode          \n";
			}
			else
			{
				s3 = QSTR(64158, "(7) -- Godmode          \n");
				// if(self.b_aiflags & AI_HOLD_SELECT)
			}
			if ((float)((int)E(G->self)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				// s4 = "(8) ** Hold Select      \n";
				s4 = QSTR(64159, "(8) ** Hold Select      \n");
				// else
				// s4 = "(8) -- Hold Select      \n";
			}
			else
			{
				s4 = QSTR(64160, "(8) -- Hold Select      \n");
				// s5 = "(9) Teleport to Way #    \n\[\0\] Close Menu           \n";
			}
			s5 = QSTR(64161, "(9) Teleport to Way #    \n... Close Menu           \n");
			// else if(self.b_menu == MENU_WAYPOINTS)
		}
		else if (E(G->self)->b_menu == G->VR_ATT_DAGGER_)
		{
			// s1 = "|-- Waypoint Management --|\n(1) Move Waypoint        \n(2) Delete Waypoint      \n(3) Make Waypoint        \n(4) Make Way + Link      \n(5) Make Way + Li
			s1 = QSTR(64162, "|-- Waypoint Management --|\n(1) Move Waypoint        \n(2) De...");
			// else if(self.b_menu == MENU_LINKS)
		}
		else if (E(G->self)->b_menu == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// s1 = "|-- Link Management --|\n(1) Unlink Waypoint      \n(2) Create Link          \n(3) Create Telelink      \n(4) Delete Link          \n(5) Create Link X2   
			s1 = QSTR(64163, "|-- Link Management --|\n(1) Unlink Waypoint      \n(2) Create...");
			// else if(self.b_menu == MENU_FLAGS)
		}
		else if (E(G->self)->b_menu == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if(self.current_way.b_aiflags & AI_DOORFLAG)
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
			{
				// s1 = "|-- AI Flag Management --|\n(1) ** Door Flag        \n";
				s1 = QSTR(64164, "|-- AI Flag Management --|\n(1) ** Door Flag        \n");
				// else
				// s1 = "|-- AI Flag Management --|\n(1) -- Door Flag        \n";
			}
			else
			{
				s1 = QSTR(64165, "|-- AI Flag Management --|\n(1) -- Door Flag        \n");
				// if(self.current_way.b_aiflags & AI_PRECISION)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_MONSTER_) != 0.0f)
			{
				// s2 = "(2) ** Precision        \n";
				s2 = QSTR(64166, "(2) ** Precision        \n");
				// else
				// s2 = "(2) -- Precision        \n";
			}
			else
			{
				s2 = QSTR(64167, "(2) -- Precision        \n");
				// if(self.current_way.b_aiflags & AI_SURFACE)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
			{
				// s3 = "(3) ** Surface for air  \n";
				s3 = QSTR(64168, "(3) ** Surface for air  \n");
				// else
				// s3 = "(3) -- Surface for air  \n";
			}
			else
			{
				s3 = QSTR(64169, "(3) -- Surface for air  \n");
				// if(self.current_way.b_aiflags & AI_BLIND)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
			{
				// s4 = "(4) ** Blind mode       \n";
				s4 = QSTR(64170, "(4) ** Blind mode       \n");
				// else
				// s4 = "(4) -- Blind mode       \n";
			}
			else
			{
				s4 = QSTR(64171, "(4) -- Blind mode       \n");
				// if(self.current_way.b_aiflags & AI_JUMP)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
			{
				// s5 = "(5) ** Jump             \n";
				s5 = QSTR(64172, "(5) ** Jump             \n");
				// else
				// s5 = "(5) -- Jump             \n";
			}
			else
			{
				s5 = QSTR(64173, "(5) -- Jump             \n");
				// if(self.current_way.b_aiflags & AI_DIRECTIONAL)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_ONGROUND_) != 0.0f)
			{
				// s6 = "(6) ** Directional      \n";
				s6 = QSTR(64174, "(6) ** Directional      \n");
				// else
				// s6 = "(6) -- Directional      \n";
			}
			else
			{
				s6 = QSTR(64175, "(6) -- Directional      \n");
				// if(self.current_way.b_aiflags & AI_SUPER_JUMP)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
			{
				// s7 = "(7) ** Super Jump       \n\n(9) >>AI Flags page 2    \n\[\0\] >>Main Menu          \n";
				s7 = QSTR(64176, "(7) ** Super Jump       \n\n(9) >>AI Flags page 2    \n... >>Ma...");
				// else
				// s7 = "(7) -- Super Jump       \n\n(9) >>AI Flags page 2    \n\[\0\] >>Main Menu          \n";
			}
			else
			{
				s7 = QSTR(64177, "(7) -- Super Jump       \n\n(9) >>AI Flags page 2    \n... >>Ma...");
				// else if(self.b_menu == MENU_FLAGS2)
			}
		}
		else if (E(G->self)->b_menu == G->AID_LAVA_NAILS_)
		{
			// if(self.current_way.b_aiflags & AI_DIFFICULT)
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
			{
				// s1 = "|-- AI Flags pg. 2--|\n(1) ** Difficult        \n";
				s1 = QSTR(64178, "|-- AI Flags pg. 2--|\n(1) ** Difficult        \n");
				// else
				// s1 = "|-- AI Flags pg. 2--|\n(1) -- Difficult        \n";
			}
			else
			{
				s1 = QSTR(64179, "|-- AI Flags pg. 2--|\n(1) -- Difficult        \n");
				// if(self.current_way.b_aiflags & AI_PLAT_BOTTOM)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f)
			{
				// s2 = "(2) ** Wait for plat    \n";
				s2 = QSTR(64180, "(2) ** Wait for plat    \n");
				// else
				// s2 = "(2) -- Wait for plat    \n";
			}
			else
			{
				s2 = QSTR(64181, "(2) -- Wait for plat    \n");
				// if(self.current_way.b_aiflags & AI_RIDE_TRAIN)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				// s3 = "(3) ** Ride train       \n";
				s3 = QSTR(64182, "(3) ** Ride train       \n");
				// else
				// s3 = "(3) -- Ride train       \n";
			}
			else
			{
				s3 = QSTR(64183, "(3) -- Ride train       \n");
				// if(self.current_way.b_aiflags & AI_DOOR_NO_OPEN)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
			{
				// s4 = "(4) ** Door flag no open\n";
				s4 = QSTR(64184, "(4) ** Door flag no open\n");
				// else
				// s4 = "(4) -- Door flag no open\n";
			}
			else
			{
				s4 = QSTR(64185, "(4) -- Door flag no open\n");
				// if(self.current_way.b_aiflags & AI_AMBUSH)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
			{
				// s5 = "(5) ** Ambush           \n";
				s5 = QSTR(64186, "(5) ** Ambush           \n");
				// else
				// s5 = "(5) -- Ambush           \n";
			}
			else
			{
				s5 = QSTR(64187, "(5) -- Ambush           \n");
				// if(self.current_way.b_aiflags & AI_SNIPER)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
			{
				// s6 = "(6) ** Snipe            \n";
				s6 = QSTR(64188, "(6) ** Snipe            \n");
				// else
				// s6 = "(6) -- Snipe            \n";
			}
			else
			{
				s6 = QSTR(64189, "(6) -- Snipe            \n");
				// if(self.current_way.b_aiflags & AI_TRACE_TEST)
			}
			if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
			{
				// s7 = "(7) ** Trace Test       \n\n(9) >>AI Flag Management \n\[\0\] >>Main Menu          \n";
				s7 = QSTR(64190, "(7) ** Trace Test       \n\n(9) >>AI Flag Management \n... >>Ma...");
				// else
				// s7 = "(7) -- Trace Test       \n\n(9) >>AI Flag Management \n\[\0\] >>Main Menu          \n";
			}
			else
			{
				s7 = QSTR(64191, "(7) -- Trace Test       \n\n(9) >>AI Flag Management \n... >>Ma...");
				// else if(self.b_menu == MENU_BOTS)
			}
		}
		else if (E(G->self)->b_menu == G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// s1 = "|-- Bot Management --|\n(1) Add a Test Bot       \n(2) Order Test Bot here  \n(3) Remove Test Bot      \n(4) Stop Test Bot        \n(5) Teleport Bot here 
			s1 = QSTR(64192, "|-- Bot Management --|\n(1) Add a Test Bot       \n(2) Order T...");
			// else if(self.b_menu == MENU_WAYLIST)
		}
		else if (E(G->self)->b_menu == G->AID_PLASMA_)
		{
			// s1 = "|-- Waylist Management --|\n(1) Delete ALL Waypoints \n(2) Dump Waypoints       \n(3) Check For Errors     \n(4) Save Waypoints       \n";
			s1 = QSTR(64193, "|-- Waylist Management --|\n(1) Delete ALL Waypoints \n(2) Dum...");
			// if(waypoint_mode == WM_EDITOR_DYNAMIC)
			if (G->waypoint_mode == G->AID_LAVA_NAILS_)
			{
				// s2 = "(5) ** Dynamic Mode     \n(6) ** Dynamic Link     \n";
				s2 = QSTR(64194, "(5) ** Dynamic Mode     \n(6) ** Dynamic Link     \n");
				// else if(waypoint_mode == WM_EDITOR_DYNLINK)
			}
			else if (G->waypoint_mode == G->QVR_HS_RIGHT_HIP_HOLSTER_)
			{
				// s2 = "(5) -- Dynamic Mode     \n(6) ** Dynamic Link     \n";
				s2 = QSTR(64195, "(5) -- Dynamic Mode     \n(6) ** Dynamic Link     \n");
				// else
				// s2 = "(5) -- Dynamic Mode     \n(6) -- Dynamic Link     \n";
			}
			else
			{
				s2 = QSTR(64196, "(5) -- Dynamic Mode     \n(6) -- Dynamic Link     \n");
				// if(dump_mode == 0)
			}
			switch (qcpp_case(G->dump_mode))
			{
			case 0:
				// s3 = "(7) ** WAY output       \n(8) -- QC output        \n(9) -- BSP ents output  \n\[\0\] Main Menu            \n";
				s3 = QSTR(64197, "(7) ** WAY output       \n(8) -- QC output        \n(9) -- BSP...");
				// else if(dump_mode == 1)
				break;
			case 1:
				// s3 = "(7) -- WAY output       \n(8) ** QC output        \n(9) -- BSP ents output  \n\[\0\] Main Menu            \n";
				s3 = QSTR(64198, "(7) -- WAY output       \n(8) ** QC output        \n(9) -- BSP...");
				// else if(dump_mode == 2)
				break;
			case 2:
				// s3 = "(7) -- WAY output       \n(8) -- QC output        \n(9) ** BSP ents output  \n\[\0\] Main Menu            \n";
				s3 = QSTR(64199, "(7) -- WAY output       \n(8) -- QC output        \n(9) ** BSP...");
				break;
			}
			// else if(self.b_menu == 8)
		}
		else if (E(G->self)->b_menu == 8.0f)
		{
			// s1 = "|-- Link Ways --|\n\nSelect another way and push 1\nor press 2 to cancel";
			s1 = QSTR(64200, "|-- Link Ways --|\n\nSelect another way and push 1\nor press 2 ...");
			// else if(self.b_menu == 9)
		}
		else if (E(G->self)->b_menu == 9.0f)
		{
			// s1 = "|-- Telelink Ways --|\n\nSelect another way and push 1\nor press 2 to cancel";
			s1 = QSTR(64201, "|-- Telelink Ways --|\n\nSelect another way and push 1\nor pres...");
			// else if(self.b_menu == 10)
		}
		else if (E(G->self)->b_menu == 10.0f)
		{
			// s1 = "|-- Delete Link --|\n\nSelect another way and push 1\nor press 2 to cancel";
			s1 = QSTR(64202, "|-- Delete Link --|\n\nSelect another way and push 1\nor press ...");
			// else if(self.b_menu == 11)
		}
		else if (E(G->self)->b_menu == 11.0f)
		{
			// s1 = "|-- Create Link X2 --|\n\nSelect another way and push 1\nor press 2 to cancel";
			s1 = QSTR(64203, "|-- Create Link X2 --|\n\nSelect another way and push 1\nor pre...");
			// else if(self.b_menu == 12)
		}
		else if (E(G->self)->b_menu == 12.0f)
		{
			// s1 = "|-- Delete Link X2 --|\n\nSelect another way and push 1\nor press 2 to cancel";
			s1 = QSTR(64204, "|-- Delete Link X2 --|\n\nSelect another way and push 1\nor pre...");
			// else if(self.b_menu == 13)
		}
		else if (E(G->self)->b_menu == 13.0f)
		{
			// s1 = "|-- Delete ALL Ways --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel";
			s1 = QSTR(64205, "|-- Delete ALL Ways --|\n\nAre you sure? Push 1 to go\nthrough ...");
			// else if(self.b_menu == 14)
		}
		else if (E(G->self)->b_menu == 14.0f)
		{
			// s1 = "|-- Teleport to Way # --|\n\nEnter way number and press\nimpulse 104 to warp\n\nWaypoint #";
			s1 = QSTR(64206, "|-- Teleport to Way # --|\n\nEnter way number and press\nimpuls...");
			// s2 = ftos(self.b_menu_value);
			s2 = QBUILTINI(qb::ftos, E(G->self)->b_menu_value);
			// else if(self.b_menu == 15)
		}
		else if (E(G->self)->b_menu == 15.0f)
		{
			// s1 = "|-- Delete Waypoint --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel";
			s1 = QSTR(64207, "|-- Delete Waypoint --|\n\nAre you sure? Push 1 to go\nthrough ...");
			// else if(self.b_menu == 16)
		}
		else if (E(G->self)->b_menu == 16.0f)
		{
			// s1 = "|-- Unlink Waypoint --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel";
			s1 = QSTR(64208, "|-- Unlink Waypoint --|\n\nAre you sure? Push 1 to go\nthrough ...");
			// else if(self.b_menu == 17)
		}
		else if (E(G->self)->b_menu == 17.0f)
		{
			// s1 = "|-- Save Waypoints --|\n\nSave Waypoints requires\nFRIK_FILE support from\nwww.quakesrc.org to be present\n in the engine code.\n Push 1 to return to prev
			s1 = QSTR(64209, "|-- Save Waypoints --|\n\nSave Waypoints requires\nFRIK_FILE su...");
		}
		// frik_big_centerprint(self, s1, s2, s3, s4, s5, s6, s7);
		QBUILTIN(qb::frik_big_centerprint, G->self, s1, s2, s3, s4, s5, s6, s7);
		// self.b_menu_time = time + 1.25;
		QSETF(G->self, fld::b_menu_time, 438807, G->time + 1.25f);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1039
void bot_way_edit ()
{
	QCPP_ENTERF(9623, 3);
	float f, t0;
	int t;
	// if(self.b_menu_value)
	if (E(G->self)->b_menu_value != 0.0f)
	{
		// if(self.b_menu == 14)
		if (E(G->self)->b_menu == 14.0f)
		{
			// t = WaypointForNum(self.b_menu_value);
			t = qc::WaypointForNum(E(G->self)->b_menu_value);
			// if(t)
			if (t)
			{
				// setorigin(self, t.origin - self.view_ofs);
				QBUILTIN(qb::setorigin, G->self, E(t)->origin - E(G->self)->view_ofs);
				// else
				// sprint(self, "No waypoint with that number\n");
			}
			else
			{
				qc::sprint(G->self, QSTR(64210, "No waypoint with that number\n"));
				// self.b_menu = MENU_MAIN;
			}
			QSETF(G->self, fld::b_menu, 438830, G->TRUE_);
			// self.b_menu_time = time;
			QSETF(G->self, fld::b_menu_time, 438832, G->time);
		}
		// self.b_menu_value = 0;
		QSETF(G->self, fld::b_menu_value, 438834, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(waypoint_mode < WM_EDITOR)
	if (G->waypoint_mode < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.b_menu = MENU_MAIN;
		QSETF(G->self, fld::b_menu, 438839, G->TRUE_);
		// waypoint_mode = WM_EDITOR;
		G->waypoint_mode = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// self.b_menu_time = 0;
		QSETF(G->self, fld::b_menu_time, 438842, 0.0f);
		// cvar_set("saved2", "0");
		QBUILTIN(qb::cvar_set, QSTR(51100, "saved2"), QSTR(53525, "0"));
		// WriteByte(MSG_ALL, 8);
		qc::WriteByte(G->VR_ATT_DAGGER_, 8.0f);
		// WriteByte(MSG_ALL, 1);
		qc::WriteByte(G->VR_ATT_DAGGER_, 1.0f);
		// WriteString(MSG_ALL, "MAKE SURE THE FOLLOWING LINE CONTAINS -CONDEBUG BEFORE PROCEEDING\n");
		qc::WriteString(G->VR_ATT_DAGGER_, QSTR(64211, "MAKE SURE THE FOLLOWING LINE CONTAINS -CONDEBUG BEFORE PROCE..."));
		// localcmd("cmdline\n");
		QBUILTIN(qb::localcmd, QSTR(64212, "cmdline\n"));
		// t = way_head;
		t = G->way_head;
		// while (t)
		for (;;)
		{
			QCPP_LOOP(1);
			if (!t) break;
			// setmodel(t, "progs/s_bubble.spr"); // show the waypoints
			QBUILTIN(qb::setmodel, t, QSTR(56742, "progs/s_bubble.spr"));
			// t = t._next;
			t = E(t)->_next;
		}
		// }
		// if(self.current_way)
		if (!E(G->self)->current_way) goto s438906;
		// setmodel(self.current_way, "progs/s_light.spr");
		QBUILTIN(qb::setmodel, QF(E(G->self)->current_way), QSTR(56718, "progs/s_light.spr"));
		// };
		QCPP_LEAVE(); return;
	}
	// saved2 = cvar_hget(cvarh_saved2);
	G->saved2 = qbi::cvar_hget(G->cvarh_saved2);
	// if(saved2 != 0)
	if (G->saved2 != 0.0f)
	{
		// f = self.b_menu;
		f = E(G->self)->b_menu;
		// self.b_menu = floor(saved2/16);
		F(OFS_RETURN) = qbi::floor(G->saved2 / 16.0f);
		QSETF(G->self, fld::b_menu, 438879, F(OFS_RETURN));
		// self.impulse = saved2 & 15;
		QSETF(G->self, fld::impulse, 438882, (float)((int)G->saved2 & (int)15.0f));
		// bot_menu_display();
		qc::bot_menu_display();
		// if(self.b_menu == floor(saved2/16))
		t0 = E(G->self)->b_menu;
		t0 = t0 == qbi::floor(G->saved2 / 16.0f);
		if (QI(t0))
		{
			// self.b_menu = f;
			QSETF(G->self, fld::b_menu, 438890, f);
		}
		// cvar_set("saved2", "0");
		QBUILTIN(qb::cvar_set, QSTR(51100, "saved2"), QSTR(53525, "0"));
		// return;
		QCPP_LEAVE(); return;
	}
	// self.b_menu = 0;
	QSETF(G->self, fld::b_menu, 438896, 0.0f);
	// waypoint_mode = WM_LOADED;
	G->waypoint_mode = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// t = way_head;
	t = G->way_head;
	// while (t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// setmodel(t, string_null); // hide the waypoints
		QBUILTIN(qb::setmodel, t, G->string_null);
		// t = t._next;
		t = E(t)->_next;
	}
	// }
	// };
s438906:
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1119
void PrintWaypoint ()
{
	QCPP_ENTERF(9624, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float needcolon;
	int t, h, t0;
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// t = way_head;
		t = G->way_head;
		// else
		// t = self.enemy._next;
	}
	else
	{
		t = E(E(G->self)->enemy)->_next;
		// if(bytecounter >= 8000)
	}
	if (G->bytecounter >= 8000.0f)
	{
		// bprint("exec maps/");
		QBUILTIN(qb::bprint, QSTR(64004, "exec maps/"));
		// bprint(mapname);
		QBUILTIN(qb::bprint, G->mapname);
		// bprint(".wa");
		QBUILTIN(qb::bprint, QSTR(64213, ".wa"));
		// h = ftos(filecount);
		h = QBUILTINI(qb::ftos, G->filecount);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
		// filecount = filecount + 1;
		G->filecount = G->filecount + 1.0f;
		// bprint("\n// **** break here ****\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
		QBUILTIN(qb::bprint, QSTR(64214, "\n// **** break here ****\n"));
		// bytecounter = 26;
		G->bytecounter = 26.0f;
	}
	// if(t == world)
	if (t == G->world)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// fixer = world;
		G->fixer = G->world;
		// bprint("saved4 3\n// end waypoint dump\n");
		QBUILTIN(qb::bprint, QSTR(64215, "saved4 3\n// end waypoint dump\n"));
		// bytecounter = bytecounter + 27;
		G->bytecounter = G->bytecounter + 27.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// t.origin_x = rint(t.origin_x);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.x);
	QSETF(t, fld::origin_x, 438942, F(OFS_RETURN));
	// t.origin_y = rint(t.origin_y);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.y);
	QSETF(t, fld::origin_y, 438946, F(OFS_RETURN));
	// t.origin_z = rint(t.origin_z);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.z);
	QSETF(t, fld::origin_z, 438950, F(OFS_RETURN));
	// float needcolon = FALSE;
	needcolon = 0.0f;
	// if((t.origin_x != saved1) || (t.count == 1))
	t0 = QI(E(t)->origin.x != G->saved1);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// bprint("saved1 ");
		QBUILTIN(qb::bprint, QSTR(64216, "saved1 "));
		// h = ftos(t.origin_x);
		h = QBUILTINI(qb::ftos, E(t)->origin.x);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
		// saved1 = t.origin_x;
		G->saved1 = E(t)->origin.x;
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// needcolon = TRUE;
		needcolon = G->TRUE_;
	}
	// if((t.origin_y != saved2) || (t.count == 1))
	t0 = QI(E(t)->origin.y != G->saved2);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			QBUILTIN(qb::bprint, QSTR(64217, "; "));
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
		QBUILTIN(qb::bprint, QSTR(64218, "saved2 "));
		// h = ftos(t.origin_y);
		h = QBUILTINI(qb::ftos, E(t)->origin.y);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// saved2 = t.origin_y;
		G->saved2 = E(t)->origin.y;
	}
	// if((t.origin_z != saved3) || (t.count == 1))
	t0 = QI(E(t)->origin.z != G->saved3);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			QBUILTIN(qb::bprint, QSTR(64217, "; "));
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
		QBUILTIN(qb::bprint, QSTR(64219, "saved3 "));
		// h = ftos(t.origin_z);
		h = QBUILTINI(qb::ftos, E(t)->origin.z);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// saved3 = t.origin_z;
		G->saved3 = E(t)->origin.z;
	}
	// if(needcolon)    // 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		// bytecounter = bytecounter + 1;
		G->bytecounter = G->bytecounter + 1.0f;
		// bprint("\n");
		QBUILTIN(qb::bprint, QSTR(53510, "\n"));
		// needcolon = FALSE;
		needcolon = G->cVR_OffHand;
	}
	// if((scratch1 != t.target1.count) || t.count == 1)
	t0 = QI(G->scratch1 != E(E(t)->target1)->count);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// needcolon = TRUE;
		needcolon = G->TRUE_;
		// bprint("scratch1 ");
		QBUILTIN(qb::bprint, QSTR(64220, "scratch1 "));
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target1.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target1)->count);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
		// scratch1 = t.target1.count;
		G->scratch1 = E(E(t)->target1)->count;
	}
	// if((scratch2 != t.target2.count) || t.count == 1)
	t0 = QI(G->scratch2 != E(E(t)->target2)->count);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			QBUILTIN(qb::bprint, QSTR(64217, "; "));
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
		QBUILTIN(qb::bprint, QSTR(64221, "scratch2 "));
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target2.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target2)->count);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
		// scratch2 = t.target2.count;
		G->scratch2 = E(E(t)->target2)->count;
	}
	// if((scratch3 != t.target3.count) || t.count == 1)
	t0 = QI(G->scratch3 != E(E(t)->target3)->count);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			QBUILTIN(qb::bprint, QSTR(64217, "; "));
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
		QBUILTIN(qb::bprint, QSTR(64222, "scratch3 "));
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target3.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target3)->count);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
		// scratch3 = t.target3.count;
		G->scratch3 = E(E(t)->target3)->count;
	}
	// if((scratch4 != t.target4.count) || t.count == 1)
	t0 = QI(G->scratch4 != E(E(t)->target4)->count);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// bprint("; ");
			QBUILTIN(qb::bprint, QSTR(64217, "; "));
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
		QBUILTIN(qb::bprint, QSTR(64223, "scratch4 "));
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target4.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target4)->count);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
		// scratch4 = t.target4.count;
		G->scratch4 = E(E(t)->target4)->count;
	}
	// if(needcolon)    // 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		// bprint("\n");
		QBUILTIN(qb::bprint, QSTR(53510, "\n"));
		// needcolon = FALSE;
		needcolon = G->cVR_OffHand;
	}
	// bprint("saved4 ");
	QBUILTIN(qb::bprint, QSTR(64224, "saved4 "));
	// bytecounter = bytecounter + 19;
	G->bytecounter = G->bytecounter + 19.0f;
	// if(t.count != 1)
	if (E(t)->count != 1.0f)
	{
		// h = ftos(t.b_aiflags * 4 + 2);
		h = QBUILTINI(qb::ftos, (E(t)->b_aiflags * 4.0f) + 2.0f);
		// else
		// h = ftos(t.b_aiflags * 4 + 1);
	}
	else
	{
		h = QBUILTINI(qb::ftos, (E(t)->b_aiflags * 4.0f) + 1.0f);
		// bprint(h);
	}
	QBUILTIN(qb::bprint, h);
	// bprint ("; wait\n");
	QBUILTIN(qb::bprint, QSTR(64225, "; wait\n"));
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 439147, G->time + 0.00999999978f);
	// self.enemy = t;
	QSETI(G->self, fld::enemy, 439149, t);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1272
void DumpWaypoints ()
{
	QCPP_ENTERF(9625, 4);
	// bytecounter = 50;
	G->bytecounter = 50.0f;
	// filecount = 1;
	G->filecount = 1.0f;
	// bprint("// ");
	QBUILTIN(qb::bprint, QSTR(64226, "// "));
	// bprint(world.message);
	QBUILTIN(qb::bprint, QF(E(G->world)->message));
	// bprint(" - maps/");    // 2001-09-10 FrikBot support by FrikaC/Maddes
	QBUILTIN(qb::bprint, QSTR(64227, " - maps/"));
	// bprint(mapname);
	QBUILTIN(qb::bprint, G->mapname);
	// bprint(".way\n");
	QBUILTIN(qb::bprint, QSTR(64005, ".way\n"));
	// bprint("// Ways by ");
	QBUILTIN(qb::bprint, QSTR(64228, "// Ways by "));
	// bprint(self.netname);
	QBUILTIN(qb::bprint, QF(E(G->self)->netname));
	// bprint("\n");
	QBUILTIN(qb::bprint, QSTR(53510, "\n"));
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = QBUILTINI(qb::spawn);
		// fixer.nextthink = time + 0.01;
		QSETF(G->fixer, fld::nextthink, 439174, G->time + 0.00999999978f);
		// fixer.think = PrintWaypoint;
		QSETI(G->fixer, fld::think, 439176, G->PrintWaypoint);
		// fixer.enemy = world;
		QSETI(G->fixer, fld::enemy, 439178, G->world);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1294
void PrintQCWaypoint ()
{
	QCPP_ENTERF(9626, 3);
	int t, h;
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// t = way_head;
		t = G->way_head;
		// else
		// t = self.enemy._next;
	}
	else
	{
		t = E(E(G->self)->enemy)->_next;
		// if(t == world)
	}
	if (t == G->world)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// fixer = world;
		G->fixer = G->world;
		// bprint("};\n// End dump\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
		QBUILTIN(qb::bprint, QSTR(64229, "};\n// End dump\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint("    make_way(");
	QBUILTIN(qb::bprint, QSTR(64230, "    make_way("));
	// t.origin_x = rint(t.origin_x);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.x);
	QSETF(t, fld::origin_x, 439200, F(OFS_RETURN));
	// t.origin_y = rint(t.origin_y);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.y);
	QSETF(t, fld::origin_y, 439204, F(OFS_RETURN));
	// t.origin_z = rint(t.origin_z);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.z);
	QSETF(t, fld::origin_z, 439208, F(OFS_RETURN));
	// h = vtos(t.origin);
	h = QBUILTINI(qb::vtos, E(t)->origin);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// bprint(", '");
	QBUILTIN(qb::bprint, QSTR(64231, ", '"));
	// h = ftos(t.target1.count);
	h = QBUILTINI(qb::ftos, E(E(t)->target1)->count);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// bprint(" ");
	QBUILTIN(qb::bprint, QSTR(53739, " "));
	// h = ftos(t.target2.count);
	h = QBUILTINI(qb::ftos, E(E(t)->target2)->count);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// bprint(" ");
	QBUILTIN(qb::bprint, QSTR(53739, " "));
	// h = ftos(t.target3.count);
	h = QBUILTINI(qb::ftos, E(E(t)->target3)->count);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// bprint("', ");
	QBUILTIN(qb::bprint, QSTR(64232, "', "));
	// h = ftos(t.target4.count);
	h = QBUILTINI(qb::ftos, E(E(t)->target4)->count);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// bprint(", ");
	QBUILTIN(qb::bprint, QSTR(54021, ", "));
	// h = ftos(t.b_aiflags);
	h = QBUILTINI(qb::ftos, E(t)->b_aiflags);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// bprint(");\n");
	QBUILTIN(qb::bprint, QSTR(64233, ");\n"));
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 439257, G->time + 0.00999999978f);
	// self.enemy = t;
	QSETI(G->self, fld::enemy, 439259, t);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1340
void QCDumpWaypoints ()
{
	QCPP_ENTERF(9627, 2);
	// bprint("/* QC Waypoint Dump - src/frikbot/map_");
	QBUILTIN(qb::bprint, QSTR(64234, "/* QC Waypoint Dump - src/frikbot/map_"));
	// bprint(mapname);
	QBUILTIN(qb::bprint, G->mapname);
	// bprint(".qc\nFor instructions please read the\nreadme.html that comes with FrikBot ./\n\nvoid(vector org, vector bit1, float bit4, float flargs) make_way;\n");
	QBUILTIN(qb::bprint, QSTR(64235, ".qc\nFor instructions please read the\nreadme.html that comes ..."));
	// bprint("// Ways by ");
	QBUILTIN(qb::bprint, QSTR(64228, "// Ways by "));
	// bprint(self.netname);
	QBUILTIN(qb::bprint, QF(E(G->self)->netname));
	// bprint("\n\n");
	QBUILTIN(qb::bprint, QSTR(55727, "\n\n"));
	// bprint("void() map_");
	QBUILTIN(qb::bprint, QSTR(64236, "void() map_"));
	// bprint(mapname);
	QBUILTIN(qb::bprint, G->mapname);
	// bprint(" =\n{\n");
	QBUILTIN(qb::bprint, QSTR(64237, " =\n{\n"));
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = QBUILTINI(qb::spawn);
		// fixer.nextthink = time + 0.01;
		QSETF(G->fixer, fld::nextthink, 439284, G->time + 0.00999999978f);
		// fixer.think = PrintQCWaypoint;
		QSETI(G->fixer, fld::think, 439286, G->PrintQCWaypoint);
		// fixer.enemy = world;
		QSETI(G->fixer, fld::enemy, 439288, G->world);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1363
void PrintBSPWaypoint ()
{
	QCPP_ENTERF(9628, 3);
	int t, h;
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// t = way_head;
		t = G->way_head;
		// else
		// t = self.enemy._next;
	}
	else
	{
		t = E(E(G->self)->enemy)->_next;
		// if(t == world)
	}
	if (t == G->world)
	{
		// bprint("// End dump\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
		QBUILTIN(qb::bprint, QSTR(64238, "// End dump\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// fixer = world;
		G->fixer = G->world;
		// return;
		QCPP_LEAVE(); return;
	}
	// bprint("{\n\"classname\" \"waypoint\"\n\"origin\" \"");
	QBUILTIN(qb::bprint, QSTR(64239, "{\n\"classname\" \"waypoint\"\n\"origin\" \""));
	// t.origin_x = rint(t.origin_x);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.x);
	QSETF(t, fld::origin_x, 439310, F(OFS_RETURN));
	// t.origin_y = rint(t.origin_y);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.y);
	QSETF(t, fld::origin_y, 439314, F(OFS_RETURN));
	// t.origin_z = rint(t.origin_z);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.z);
	QSETF(t, fld::origin_z, 439318, F(OFS_RETURN));
	// h = ftos(t.origin_x);
	h = QBUILTINI(qb::ftos, E(t)->origin.x);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// bprint(" ");
	QBUILTIN(qb::bprint, QSTR(53739, " "));
	// h = ftos(t.origin_y);
	h = QBUILTINI(qb::ftos, E(t)->origin.y);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// bprint(" ");
	QBUILTIN(qb::bprint, QSTR(53739, " "));
	// h = ftos(t.origin_z);
	h = QBUILTINI(qb::ftos, E(t)->origin.z);
	// bprint(h);
	QBUILTIN(qb::bprint, h);
	// if(t.target1.count)
	if (E(E(t)->target1)->count != 0.0f)
	{
		// bprint("\"\n\"b_pants\" \"");
		QBUILTIN(qb::bprint, QSTR(64240, "\"\n\"b_pants\" \""));
		// h = ftos(t.target1.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target1)->count);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
	}
	// if(t.target2.count)
	if (E(E(t)->target2)->count != 0.0f)
	{
		// bprint("\"\n\"b_skill\" \"");
		QBUILTIN(qb::bprint, QSTR(64241, "\"\n\"b_skill\" \""));
		// h = ftos(t.target2.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target2)->count);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
	}
	// if(t.target3.count)
	if (E(E(t)->target3)->count != 0.0f)
	{
		// bprint("\"\n\"b_shirt\" \"");
		QBUILTIN(qb::bprint, QSTR(64242, "\"\n\"b_shirt\" \""));
		// h = ftos(t.target3.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target3)->count);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
	}
	// if(t.target4.count)
	if (E(E(t)->target4)->count != 0.0f)
	{
		// bprint("\"\n\"b_frags\" \"");
		QBUILTIN(qb::bprint, QSTR(64243, "\"\n\"b_frags\" \""));
		// h = ftos(t.target4.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target4)->count);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
	}
	// if(t.b_aiflags)
	if (E(t)->b_aiflags != 0.0f)
	{
		// bprint("\"\n\"b_aiflags\" \"");
		QBUILTIN(qb::bprint, QSTR(64244, "\"\n\"b_aiflags\" \""));
		// h = ftos(t.b_aiflags);
		h = QBUILTINI(qb::ftos, E(t)->b_aiflags);
		// bprint(h);
		QBUILTIN(qb::bprint, h);
	}
	// bprint("\"\n}\n");
	QBUILTIN(qb::bprint, QSTR(64245, "\"\n}\n"));
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 439400, G->time + 0.00999999978f);
	// self.enemy = t;
	QSETI(G->self, fld::enemy, 439402, t);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1430
void BSPDumpWaypoints ()
{
	QCPP_ENTERF(9629, 2);
	// bprint("/* BSP entities Dump - maps/");
	QBUILTIN(qb::bprint, QSTR(64246, "/* BSP entities Dump - maps/"));
	// bprint(mapname);
	QBUILTIN(qb::bprint, G->mapname);
	// bprint(".ent\nFor instructions please read the\nreadme.html that comes with FrikBot ./\n\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
	QBUILTIN(qb::bprint, QSTR(64247, ".ent\nFor instructions please read the\nreadme.html that comes..."));
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = QBUILTINI(qb::spawn);
		// fixer.nextthink = time + 0.01;
		QSETF(G->fixer, fld::nextthink, 439415, G->time + 0.00999999978f);
		// fixer.think = PrintBSPWaypoint;
		QSETI(G->fixer, fld::think, 439417, G->PrintBSPWaypoint);
		// fixer.enemy = world;
		QSETI(G->fixer, fld::enemy, 439419, G->world);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1456
void SaveWaypoint ()
{
	QCPP_ENTERF(9637, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float needcolon;
	int t, h, j, k, l, t0;
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// t = way_head;
		t = G->way_head;
		// else
		// t = self.enemy._next;
	}
	else
	{
		t = E(E(G->self)->enemy)->_next;
		// if(bytecounter >= 8000)
	}
	if (G->bytecounter >= 8000.0f)
	{
		// h = "maps/";
		h = QSTR(64248, "maps/");
		// j = ftos(filecount);
		j = QBUILTINI(qb::ftos, G->filecount);
		// k = h = zone(strcat("maps/", mapname));
		QBUILTIN(qb::zone, QBUILTINF(qb::strcat, QSTR(64248, "maps/"), G->mapname));
		h = I(OFS_RETURN);
		k = I(OFS_RETURN);
		// l = h = zone(strcat(h, ".wa"));
		QBUILTIN(qb::zone, QBUILTINF(qb::strcat, h, QSTR(64213, ".wa")));
		h = I(OFS_RETURN);
		l = I(OFS_RETURN);
		// unzone(k);
		QBUILTIN(qb::unzone, k);
		// h = zone(strcat(h, j));
		h = QBUILTINI(qb::zone, QBUILTINF(qb::strcat, h, j));
		// unzone(l);
		QBUILTIN(qb::unzone, l);
		// write(file, "exec ");
		QBUILTIN(qb::write, G->file, QSTR(64249, "exec "));
		// write(file, h);
		QBUILTIN(qb::write, G->file, h);
		// write(file, "\n");
		QBUILTIN(qb::write, G->file, QSTR(53510, "\n"));
		// filecount = filecount + 1;
		G->filecount = G->filecount + 1.0f;
		// close(file);
		QBUILTIN(qb::close, G->file);
		// file = open(h, 2);
		G->file = QBUILTINF(qb::open, h, 2.0f);
		// unzone(h);
		QBUILTIN(qb::unzone, h);
		// if(file == -1)
		if (G->file == -1.0f)
		{
			// remove(self);
			QBUILTIN(qb::remove, G->self);
			// fixer = world;
			G->fixer = G->world;
			// bprint("Error: failed to save file\n");
			QBUILTIN(qb::bprint, QSTR(64250, "Error: failed to save file\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// bytecounter = 0;
		G->bytecounter = 0.0f;
	}
	// if(t == world)
	if (t == G->world)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// fixer = world;
		G->fixer = G->world;
		// write(file, "saved4 3\n");
		QBUILTIN(qb::write, G->file, QSTR(64251, "saved4 3\n"));
		// close(file);
		QBUILTIN(qb::close, G->file);
		// bprint("waypoints saved.\n");
		QBUILTIN(qb::bprint, QSTR(64252, "waypoints saved.\n"));
		// bytecounter = bytecounter + 27;
		G->bytecounter = G->bytecounter + 27.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// t.origin_x = rint(t.origin_x);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.x);
	QSETF(t, fld::origin_x, 439502, F(OFS_RETURN));
	// t.origin_y = rint(t.origin_y);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.y);
	QSETF(t, fld::origin_y, 439506, F(OFS_RETURN));
	// t.origin_z = rint(t.origin_z);
	F(OFS_RETURN) = qbi::rint(E(t)->origin.z);
	QSETF(t, fld::origin_z, 439510, F(OFS_RETURN));
	// float needcolon = FALSE;
	needcolon = 0.0f;
	// if((t.origin_x != saved1) || (t.count == 1))
	t0 = QI(E(t)->origin.x != G->saved1);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// write(file, "saved1 ");
		QBUILTIN(qb::write, G->file, QSTR(64216, "saved1 "));
		// h = ftos(t.origin_x);
		h = QBUILTINI(qb::ftos, E(t)->origin.x);
		// write(file, h);
		QBUILTIN(qb::write, G->file, h);
		// saved1 = t.origin_x;
		G->saved1 = E(t)->origin.x;
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// needcolon = TRUE;
		needcolon = G->TRUE_;
	}
	// if((t.origin_y != saved2) || (t.count == 1))
	t0 = QI(E(t)->origin.y != G->saved2);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			QBUILTIN(qb::write, G->file, QSTR(64217, "; "));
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
		QBUILTIN(qb::write, G->file, QSTR(64218, "saved2 "));
		// h = ftos(t.origin_y);
		h = QBUILTINI(qb::ftos, E(t)->origin.y);
		// write(file, h);
		QBUILTIN(qb::write, G->file, h);
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// saved2 = t.origin_y;
		G->saved2 = E(t)->origin.y;
	}
	// if((t.origin_z != saved3) || (t.count == 1))
	t0 = QI(E(t)->origin.z != G->saved3);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			QBUILTIN(qb::write, G->file, QSTR(64217, "; "));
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
		QBUILTIN(qb::write, G->file, QSTR(64219, "saved3 "));
		// h = ftos(t.origin_z);
		h = QBUILTINI(qb::ftos, E(t)->origin.z);
		// write(file, h);
		QBUILTIN(qb::write, G->file, h);
		// bytecounter = bytecounter + 12;
		G->bytecounter = G->bytecounter + 12.0f;
		// saved3 = t.origin_z;
		G->saved3 = E(t)->origin.z;
	}
	// if(needcolon)    // 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		// bytecounter = bytecounter + 1;
		G->bytecounter = G->bytecounter + 1.0f;
		// write(file, "\n");
		QBUILTIN(qb::write, G->file, QSTR(53510, "\n"));
		// needcolon = FALSE;
		needcolon = G->cVR_OffHand;
	}
	// if((scratch1 != t.target1.count) || t.count == 1)
	t0 = QI(G->scratch1 != E(E(t)->target1)->count);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// needcolon = TRUE;
		needcolon = G->TRUE_;
		// write(file, "scratch1 ");
		QBUILTIN(qb::write, G->file, QSTR(64220, "scratch1 "));
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target1.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target1)->count);
		// write(file, h);
		QBUILTIN(qb::write, G->file, h);
		// scratch1 = t.target1.count;
		G->scratch1 = E(E(t)->target1)->count;
	}
	// if((scratch2 != t.target2.count) || t.count == 1)
	t0 = QI(G->scratch2 != E(E(t)->target2)->count);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			QBUILTIN(qb::write, G->file, QSTR(64217, "; "));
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
		QBUILTIN(qb::write, G->file, QSTR(64221, "scratch2 "));
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target2.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target2)->count);
		// write(file, h);
		QBUILTIN(qb::write, G->file, h);
		// scratch2 = t.target2.count;
		G->scratch2 = E(E(t)->target2)->count;
	}
	// if((scratch3 != t.target3.count) || t.count == 1)
	t0 = QI(G->scratch3 != E(E(t)->target3)->count);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			QBUILTIN(qb::write, G->file, QSTR(64217, "; "));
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
		QBUILTIN(qb::write, G->file, QSTR(64222, "scratch3 "));
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target3.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target3)->count);
		// write(file, h);
		QBUILTIN(qb::write, G->file, h);
		// scratch3 = t.target3.count;
		G->scratch3 = E(E(t)->target3)->count;
	}
	// if((scratch4 != t.target4.count) || t.count == 1)
	t0 = QI(G->scratch4 != E(E(t)->target4)->count);
	if (!t0)
	{
		t1 = E(t)->count == 1.0f;
	}
	if (QF(t0) || t1)
	{
		// if(needcolon)
		if (needcolon != 0.0f)
		{
			// write(file, "; ");
			QBUILTIN(qb::write, G->file, QSTR(64217, "; "));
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
		QBUILTIN(qb::write, G->file, QSTR(64223, "scratch4 "));
		// bytecounter = bytecounter + 14;
		G->bytecounter = G->bytecounter + 14.0f;
		// h = ftos(t.target4.count);
		h = QBUILTINI(qb::ftos, E(E(t)->target4)->count);
		// write(file, h);
		QBUILTIN(qb::write, G->file, h);
		// scratch4 = t.target4.count;
		G->scratch4 = E(E(t)->target4)->count;
	}
	// if(needcolon)    // 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		// write(file, "\n");
		QBUILTIN(qb::write, G->file, QSTR(53510, "\n"));
		// needcolon = FALSE;
		needcolon = G->cVR_OffHand;
	}
	// write(file, "saved4 ");
	QBUILTIN(qb::write, G->file, QSTR(64224, "saved4 "));
	// bytecounter = bytecounter + 19;
	G->bytecounter = G->bytecounter + 19.0f;
	// if(t.count != 1)
	if (E(t)->count != 1.0f)
	{
		// h = ftos(t.b_aiflags * 4 + 2);
		h = QBUILTINI(qb::ftos, (E(t)->b_aiflags * 4.0f) + 2.0f);
		// else
		// h = ftos(t.b_aiflags * 4 + 1);
	}
	else
	{
		h = QBUILTINI(qb::ftos, (E(t)->b_aiflags * 4.0f) + 1.0f);
		// write(file, h);
	}
	QBUILTIN(qb::write, G->file, h);
	// write(file, "; wait\n");
	QBUILTIN(qb::write, G->file, QSTR(64225, "; wait\n"));
	// self.nextthink = time + 0.01;
	QSETF(G->self, fld::nextthink, 439731, G->time + 0.00999999978f);
	// self.enemy = t;
	QSETI(G->self, fld::enemy, 439733, t);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_ed.qc:1625
void SaveWays ()
{
	QCPP_ENTERF(9638, 5);
	int h, f;
	// bytecounter = 50;
	G->bytecounter = 50.0f;
	// filecount = 1;
	G->filecount = 1.0f;
	// h = strcat("maps/", mapname);
	h = QBUILTINI(qb::strcat, QSTR(64248, "maps/"), G->mapname);
	// f = h = zone(h);
	QBUILTIN(qb::zone, h);
	h = I(OFS_RETURN);
	f = I(OFS_RETURN);
	// h = strcat(h, ".way");
	h = QBUILTINI(qb::strcat, h, QSTR(64253, ".way"));
	// unzone(f);
	QBUILTIN(qb::unzone, f);
	// file = open(h, 2);
	G->file = QBUILTINF(qb::open, h, 2.0f);
	// if(file == -1)
	if (G->file == -1.0f)
	{
		// bprint("Error: failed to open file\n");
		QBUILTIN(qb::bprint, QSTR(64254, "Error: failed to open file\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = QBUILTINI(qb::spawn);
		// fixer.nextthink = time + 0.01;
		QSETF(G->fixer, fld::nextthink, 439765, G->time + 0.00999999978f);
		// fixer.think = SaveWaypoint;
		QSETI(G->fixer, fld::think, 439767, G->SaveWaypoint);
		// fixer.enemy = world;
		QSETI(G->fixer, fld::enemy, 439769, G->world);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void bot_menu_display ()
{
	float *const qg = qcvm->globals;
	qc::bot_menu_display ();
	QCPP_DONEG();
}
void bot_way_edit ()
{
	float *const qg = qcvm->globals;
	qc::bot_way_edit ();
	QCPP_DONEG();
}
void PrintWaypoint ()
{
	float *const qg = qcvm->globals;
	qc::PrintWaypoint ();
	QCPP_DONEG();
}
void DumpWaypoints ()
{
	float *const qg = qcvm->globals;
	qc::DumpWaypoints ();
	QCPP_DONEG();
}
void PrintQCWaypoint ()
{
	float *const qg = qcvm->globals;
	qc::PrintQCWaypoint ();
	QCPP_DONEG();
}
void QCDumpWaypoints ()
{
	float *const qg = qcvm->globals;
	qc::QCDumpWaypoints ();
	QCPP_DONEG();
}
void PrintBSPWaypoint ()
{
	float *const qg = qcvm->globals;
	qc::PrintBSPWaypoint ();
	QCPP_DONEG();
}
void BSPDumpWaypoints ()
{
	float *const qg = qcvm->globals;
	qc::BSPDumpWaypoints ();
	QCPP_DONEG();
}
void SaveWaypoint ()
{
	float *const qg = qcvm->globals;
	qc::SaveWaypoint ();
	QCPP_DONEG();
}
void SaveWays ()
{
	float *const qg = qcvm->globals;
	qc::SaveWays ();
	QCPP_DONEG();
}
} // namespace qct
