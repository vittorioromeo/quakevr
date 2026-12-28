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
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// frikbot/bot_ed.qc:182
void bot_menu_display ()
{
	QCPP_FN (bot_menu_display);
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
						qc::sprint (G->self, QS ("Unable to link them\n"));
					}
					break;
				case 5:
					t = qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs).ofs ();
					if (!QI (qc::LinkWays (Ent (QI (E (G->self)->current_way.bits ())), Ent (t))))
					{
						qc::sprint (G->self, QS ("Unable to link old to new\n"));
					}
					qc::LinkWays (Ent (t), Ent (QI (E (G->self)->current_way.bits ())));
					break;
				case 6:
					t = qc::make_waypoint (E (G->self)->origin + E (G->self)->view_ofs).ofs ();
					if (!QI (qc::TeleLinkWays (Ent (QI (E (G->self)->current_way.bits ())), Ent (t))))
					{
						qc::sprint (G->self, QS ("Unable to link them\n"));
					}
					break;
				case 7:
					if (E (G->self)->current_way)
					{
						qc::sprint (G->self, QS ("\nwaypoint info for waypoint #"));
						h = bi::ftos (E (E (G->self)->current_way)->count).id ();
						qc::sprint (G->self, Str (h));
						qc::sprint (G->self, QS ("\nAI Flag value: "));
						h = bi::ftos (E (E (G->self)->current_way)->b_aiflags).id ();
						qc::sprint (G->self, Str (h));
						if (E (E (G->self)->current_way)->target1)
						{
							h = bi::ftos (E (E (E (G->self)->current_way)->target1)->count).id ();
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TELELINK_1) != 0.0f)
							{
								qc::sprint (G->self, QS ("\nTelelink1 to:"));
							}
							else
							{
								qc::sprint (G->self, QS ("\nLink1 to:"));
							}
							qc::sprint (G->self, Str (h));
						}
						if (E (E (G->self)->current_way)->target2)
						{
							h = bi::ftos (E (E (E (G->self)->current_way)->target2)->count).id ();
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TELELINK_2) != 0.0f)
							{
								qc::sprint (G->self, QS ("\nTelelink2 to:"));
							}
							else
							{
								qc::sprint (G->self, QS ("\nLink2 to:"));
							}
							qc::sprint (G->self, Str (h));
						}
						if (E (E (G->self)->current_way)->target3)
						{
							h = bi::ftos (E (E (E (G->self)->current_way)->target3)->count).id ();
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TELELINK_3) != 0.0f)
							{
								qc::sprint (G->self, QS ("\nTelelink3 to:"));
							}
							else
							{
								qc::sprint (G->self, QS ("\nLink3 to:"));
							}
							qc::sprint (G->self, Str (h));
						}
						if (E (E (G->self)->current_way)->target4)
						{
							h = bi::ftos (E (E (E (G->self)->current_way)->target4)->count).id ();
							if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TELELINK_4) != 0.0f)
							{
								qc::sprint (G->self, QS ("\nTelelink4 to:"));
							}
							else
							{
								qc::sprint (G->self, QS ("\nLink4 to:"));
							}
							qc::sprint (G->self, Str (h));
						}
						qc::sprint (G->self, QS ("\n\n"));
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
						qc::sprint (G->self, QS ("select a waypoint first\n"));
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
						qc::sprint (G->self, QS ("Waypoint #"));
						h = bi::ftos (E (t)->count).id ();
						qc::sprint (G->self, Str (h));
						qc::sprint (G->self, QS (" has no outbound links\n"));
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
						qc::sprint (G->self, QS ("Waypoint #"));
						h = bi::ftos (E (t)->count).id ();
						qc::sprint (G->self, Str (h));
						// sprint(self, " links to itself (.?)\n");
						qc::sprint (G->self, QS (" links to itself (?\?)\n"));
					}
					t = E (t)->_next.ofs ();
				}
				qc::sprint (G->self, QS ("Error check complete\n"));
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
								qc::sprint (G->self, QS ("Unable to link them\n"));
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
								qc::sprint (G->self, QS ("Unable to link them\n"));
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
								qc::sprint (G->self, QS ("Unable to link 1 to 2\n"));
							}
							if (!QI (qc::LinkWays (Ent (QI (E (G->self)->current_way.bits ())),
							                       Ent (QI (E (G->self)->last_way.bits ())))))
							{
								qc::sprint (G->self, QS ("Unable to link 2 to 1\n"));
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
		int s1 = QS ("").id ();
		int s2 = QS ("").id ();
		int s3 = QS ("").id ();
		int s4 = QS ("").id ();
		int s5 = QS ("").id ();
		int s6 = QS ("").id ();
		int s7 = QS ("").id ();
		if (E (G->self)->b_menu == qk::MENU_MAIN)
		{
			// s1 = "|-- Main Menu --|\n(1) >>Waypoint Management\n(2) >>Link Management    \n(3) >>AI Flag Management \n(4) >>Bot Management     \n(5) >>Waylist Management \n
			s1 = QS ("|-- Main Menu --|\n(1) >>Waypoint Management\n(2) >>Link Management    \n(3) >>AI Flag Management \n(4) >>Bot Management     \n(5) >>Waylist Management \n")
			         .id ();
			if (E (G->self)->movetype == qk::MOVETYPE_NOCLIP)
			{
				s2 = QS ("(6) ** Noclip           \n").id ();
			}
			else
			{
				s2 = QS ("(6) -- Noclip           \n").id ();
			}
			if ((float)((int)E (G->self)->flags & (int)qk::FL_GODMODE) != 0.0f)
			{
				s3 = QS ("(7) ** Godmode          \n").id ();
			}
			else
			{
				s3 = QS ("(7) -- Godmode          \n").id ();
			}
			if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_HOLD_SELECT) != 0.0f)
			{
				s4 = QS ("(8) ** Hold Select      \n").id ();
			}
			else
			{
				s4 = QS ("(8) -- Hold Select      \n").id ();
			}
			s5 = QS ("(9) Teleport to Way #    \n\020\022\021 Close Menu           \n").id ();
		}
		else if (E (G->self)->b_menu == qk::MENU_WAYPOINTS)
		{
			// s1 = "|-- Waypoint Management --|\n(1) Move Waypoint        \n(2) Delete Waypoint      \n(3) Make Waypoint        \n(4) Make Way + Link      \n(5) Make Way + Li
			s1 = QS ("|-- Waypoint Management --|\n(1) Move Waypoint        \n(2) Delete Waypoint      \n(3) Make Waypoint        \n(4) Make Way + Link      \n(5) Make Way + Link X2   \n(6) Make Way + Telelink  \n(7) Show waypoint info   \n(8) >>Link Management    \n(9) >>AI Flag Management \n\020\022\021 >>Main Menu          \n")
			         .id ();
		}
		else if (E (G->self)->b_menu == qk::MENU_LINKS)
		{
			// s1 = "|-- Link Management --|\n(1) Unlink Waypoint      \n(2) Create Link          \n(3) Create Telelink      \n(4) Delete Link          \n(5) Create Link X2
			s1 = QS ("|-- Link Management --|\n(1) Unlink Waypoint      \n(2) Create Link          \n(3) Create Telelink      \n(4) Delete Link          \n(5) Create Link X2       \n(6) Delete Link X2       \n(7) >Make Waypoint       \n(8) >>Waypoint Management\n(9) >>AI Flag Management \n\020\022\021 >>Main Menu          \n")
			         .id ();
		}
		else if (E (G->self)->b_menu == qk::MENU_FLAGS)
		{
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DOORFLAG) != 0.0f)
			{
				s1 = QS ("|-- AI Flag Management --|\n(1) ** Door Flag        \n").id ();
			}
			else
			{
				s1 = QS ("|-- AI Flag Management --|\n(1) -- Door Flag        \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_PRECISION) != 0.0f)
			{
				s2 = QS ("(2) ** Precision        \n").id ();
			}
			else
			{
				s2 = QS ("(2) -- Precision        \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SURFACE) != 0.0f)
			{
				s3 = QS ("(3) ** Surface for air  \n").id ();
			}
			else
			{
				s3 = QS ("(3) -- Surface for air  \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_BLIND) != 0.0f)
			{
				s4 = QS ("(4) ** Blind mode       \n").id ();
			}
			else
			{
				s4 = QS ("(4) -- Blind mode       \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_JUMP) != 0.0f)
			{
				s5 = QS ("(5) ** Jump             \n").id ();
			}
			else
			{
				s5 = QS ("(5) -- Jump             \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DIRECTIONAL) != 0.0f)
			{
				s6 = QS ("(6) ** Directional      \n").id ();
			}
			else
			{
				s6 = QS ("(6) -- Directional      \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SUPER_JUMP) != 0.0f)
			{
				s7 = QS ("(7) ** Super Jump       \n\n(9) >>AI Flags page 2    \n\020\022\021 >>Main Menu          \n").id ();
			}
			else
			{
				s7 = QS ("(7) -- Super Jump       \n\n(9) >>AI Flags page 2    \n\020\022\021 >>Main Menu          \n").id ();
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_FLAGS2)
		{
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DIFFICULT) != 0.0f)
			{
				s1 = QS ("|-- AI Flags pg. 2--|\n(1) ** Difficult        \n").id ();
			}
			else
			{
				s1 = QS ("|-- AI Flags pg. 2--|\n(1) -- Difficult        \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_PLAT_BOTTOM) != 0.0f)
			{
				s2 = QS ("(2) ** Wait for plat    \n").id ();
			}
			else
			{
				s2 = QS ("(2) -- Wait for plat    \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_RIDE_TRAIN) != 0.0f)
			{
				s3 = QS ("(3) ** Ride train       \n").id ();
			}
			else
			{
				s3 = QS ("(3) -- Ride train       \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_DOOR_NO_OPEN) != 0.0f)
			{
				s4 = QS ("(4) ** Door flag no open\n").id ();
			}
			else
			{
				s4 = QS ("(4) -- Door flag no open\n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_AMBUSH) != 0.0f)
			{
				s5 = QS ("(5) ** Ambush           \n").id ();
			}
			else
			{
				s5 = QS ("(5) -- Ambush           \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_SNIPER) != 0.0f)
			{
				s6 = QS ("(6) ** Snipe            \n").id ();
			}
			else
			{
				s6 = QS ("(6) -- Snipe            \n").id ();
			}
			if ((float)((int)E (E (G->self)->current_way)->b_aiflags & (int)qk::AI_TRACE_TEST) != 0.0f)
			{
				s7 = QS ("(7) ** Trace Test       \n\n(9) >>AI Flag Management \n\020\022\021 >>Main Menu          \n").id ();
			}
			else
			{
				s7 = QS ("(7) -- Trace Test       \n\n(9) >>AI Flag Management \n\020\022\021 >>Main Menu          \n").id ();
			}
		}
		else if (E (G->self)->b_menu == qk::MENU_BOTS)
		{
			// s1 = "|-- Bot Management --|\n(1) Add a Test Bot       \n(2) Order Test Bot here  \n(3) Remove Test Bot      \n(4) Stop Test Bot        \n(5) Teleport Bot here
			s1 = QS ("|-- Bot Management --|\n(1) Add a Test Bot       \n(2) Order Test Bot here  \n(3) Remove Test Bot      \n(4) Stop Test Bot        \n(5) Teleport Bot here    \n(6) Teleport to Way #    \n\n\n\n\020\022\021 >>Main Menu          \n")
			         .id ();
		}
		else if (E (G->self)->b_menu == qk::MENU_WAYLIST)
		{
			s1 = QS ("|-- Waylist Management --|\n(1) Delete ALL Waypoints \n(2) Dump Waypoints       \n(3) Check For Errors     \n(4) Save Waypoints       \n")
			         .id ();
			if (G->waypoint_mode == qk::WM_EDITOR_DYNAMIC)
			{
				s2 = QS ("(5) ** Dynamic Mode     \n(6) ** Dynamic Link     \n").id ();
			}
			else if (G->waypoint_mode == qk::WM_EDITOR_DYNLINK)
			{
				s2 = QS ("(5) -- Dynamic Mode     \n(6) ** Dynamic Link     \n").id ();
			}
			else
			{
				s2 = QS ("(5) -- Dynamic Mode     \n(6) -- Dynamic Link     \n").id ();
			}
			switch (qcpp_case (G->dump_mode))
			{
				case 0:
					s3 = QS ("(7) ** WAY output       \n(8) -- QC output        \n(9) -- BSP ents output  \n\020\022\021 Main Menu            \n")
					         .id ();
					break;
				case 1:
					s3 = QS ("(7) -- WAY output       \n(8) ** QC output        \n(9) -- BSP ents output  \n\020\022\021 Main Menu            \n")
					         .id ();
					break;
				case 2:
					s3 = QS ("(7) -- WAY output       \n(8) -- QC output        \n(9) ** BSP ents output  \n\020\022\021 Main Menu            \n")
					         .id ();
					break;
			}
		}
		else
		{
			switch (qcpp_case (E (G->self)->b_menu))
			{
				case 8:
					s1 = QS ("|-- Link Ways --|\n\nSelect another way and push 1\nor press 2 to cancel").id ();
					break;
				case 9:
					s1 = QS ("|-- Telelink Ways --|\n\nSelect another way and push 1\nor press 2 to cancel").id ();
					break;
				case 10:
					s1 = QS ("|-- Delete Link --|\n\nSelect another way and push 1\nor press 2 to cancel").id ();
					break;
				case 11:
					s1 = QS ("|-- Create Link X2 --|\n\nSelect another way and push 1\nor press 2 to cancel").id ();
					break;
				case 12:
					s1 = QS ("|-- Delete Link X2 --|\n\nSelect another way and push 1\nor press 2 to cancel").id ();
					break;
				case 13:
					s1 = QS ("|-- Delete ALL Ways --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel").id ();
					break;
				case 14:
					s1 = QS ("|-- Teleport to Way # --|\n\nEnter way number and press\nimpulse 104 to warp\n\nWaypoint #")
					         .id ();
					s2 = bi::ftos (E (G->self)->b_menu_value).id ();
					break;
				case 15:
					s1 = QS ("|-- Delete Waypoint --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel").id ();
					break;
				case 16:
					s1 = QS ("|-- Unlink Waypoint --|\n\nAre you sure? Push 1 to go\nthrough with it, 2 to cancel").id ();
					break;
				case 17:
					// s1 = "|-- Save Waypoints --|\n\nSave Waypoints requires\nFRIK_FILE support from\nwww.quakesrc.org to be present\n in the engine code.\n Push 1 to return to prev
					s1 = QS ("|-- Save Waypoints --|\n\nSave Waypoints requires\nFRIK_FILE support from\nwww.quakesrc.org to be present\n in the engine code.\n Push 1 to return to previous menu.")
					         .id ();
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
	QCPP_FN (bot_way_edit);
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
				qc::sprint (G->self, QS ("No waypoint with that number\n"));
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
		bi::cvar_set (QS ("saved2"), QS ("0"));
		qc::WriteByte (to::everyone (), 8.0f);
		qc::WriteByte (to::everyone (), 1.0f);
		qc::WriteString (to::everyone (), QS ("MAKE SURE THE FOLLOWING LINE CONTAINS -CONDEBUG BEFORE PROCEEDING\n"));
		bi::localcmd (QS ("cmdline\n"));
		t = G->way_head.ofs ();
		while (frame.turn () && t)
		{
			// show the waypoints
			bi::setmodel (Ent (t), QS ("progs/s_bubble.spr"));
			t = E (t)->_next.ofs ();
		}
		if (!E (G->self)->current_way)
		{
			return;
		}
		bi::setmodel (E (G->self)->current_way, QS ("progs/s_light.spr"));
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
		bi::cvar_set (QS ("saved2"), QS ("0"));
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
	QCPP_FN (PrintWaypoint);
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
		bi::bprint (QS ("exec maps/"));
		bi::bprint (G->mapname);
		bi::bprint (QS (".wa"));
		h = bi::ftos (G->filecount).id ();
		bi::bprint (Str (h));
		G->filecount = G->filecount + 1.0f;
		// 2001-09-10 FrikBot support by FrikaC/Maddes
		bi::bprint (QS ("\n// **** break here ****\n"));
		G->bytecounter = 26.0f;
	}
	if (t == G->world.ofs ())
	{
		bi::remove (self);
		G->fixer = G->world;
		bi::bprint (QS ("saved4 3\n// end waypoint dump\n"));
		G->bytecounter = G->bytecounter + 27.0f;
		return;
	}
	QSETF (t, fld::origin_x, 438942, qbi::rint (E (t)->origin.x));
	QSETF (t, fld::origin_y, 438946, qbi::rint (E (t)->origin.y));
	QSETF (t, fld::origin_z, 438950, qbi::rint (E (t)->origin.z));
	float needcolon = 0.0f;
	if ((E (t)->origin.x != G->saved1) || (E (t)->count == 1.0f))
	{
		bi::bprint (QS ("saved1 "));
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
			bi::bprint (QS ("; "));
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (QS ("saved2 "));
		h = bi::ftos (E (t)->origin.y).id ();
		bi::bprint (Str (h));
		G->bytecounter = G->bytecounter + 12.0f;
		G->saved2 = E (t)->origin.y;
	}
	if ((E (t)->origin.z != G->saved3) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (QS ("; "));
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (QS ("saved3 "));
		h = bi::ftos (E (t)->origin.z).id ();
		bi::bprint (Str (h));
		G->bytecounter = G->bytecounter + 12.0f;
		G->saved3 = E (t)->origin.z;
	}
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		G->bytecounter = G->bytecounter + 1.0f;
		bi::bprint (QS ("\n"));
		needcolon = 0.0f;
	}
	if ((G->scratch1 != E (E (t)->target1)->count) || (E (t)->count == 1.0f))
	{
		needcolon = 1.0f;
		bi::bprint (QS ("scratch1 "));
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target1)->count).id ();
		bi::bprint (Str (h));
		G->scratch1 = E (E (t)->target1)->count;
	}
	if ((G->scratch2 != E (E (t)->target2)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (QS ("; "));
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (QS ("scratch2 "));
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target2)->count).id ();
		bi::bprint (Str (h));
		G->scratch2 = E (E (t)->target2)->count;
	}
	if ((G->scratch3 != E (E (t)->target3)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (QS ("; "));
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (QS ("scratch3 "));
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target3)->count).id ();
		bi::bprint (Str (h));
		G->scratch3 = E (E (t)->target3)->count;
	}
	if ((G->scratch4 != E (E (t)->target4)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::bprint (QS ("; "));
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::bprint (QS ("scratch4 "));
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target4)->count).id ();
		bi::bprint (Str (h));
		G->scratch4 = E (E (t)->target4)->count;
	}
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		bi::bprint (QS ("\n"));
		needcolon = 0.0f;
	}
	bi::bprint (QS ("saved4 "));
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
	bi::bprint (QS ("; wait\n"));
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::enemy, Ent (t));
}

// frikbot/bot_ed.qc:1272
void DumpWaypoints (Ent self)
{
	QCPP_FN (DumpWaypoints);
	G->bytecounter = 50.0f;
	G->filecount = 1.0f;
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	game::bprint (QS ("// "),
	              E (G->world)->message,
	              QS (" - maps/"),
	              G->mapname,
	              QS (".way\n"),
	              QS ("// Ways by "),
	              self->netname,
	              QS ("\n"));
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
	QCPP_FN (PrintQCWaypoint);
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
		bi::bprint (QS ("};\n// End dump\n"));
		return;
	}
	bi::bprint (QS ("    make_way("));
	QSETF (t, fld::origin_x, 439200, qbi::rint (E (t)->origin.x));
	QSETF (t, fld::origin_y, 439204, qbi::rint (E (t)->origin.y));
	QSETF (t, fld::origin_z, 439208, qbi::rint (E (t)->origin.z));
	int h = bi::vtos (E (t)->origin).id ();
	game::bprint (Str (h), QS (", '"));
	h = bi::ftos (E (E (t)->target1)->count).id ();
	game::bprint (Str (h), QS (" "));
	h = bi::ftos (E (E (t)->target2)->count).id ();
	game::bprint (Str (h), QS (" "));
	h = bi::ftos (E (E (t)->target3)->count).id ();
	game::bprint (Str (h), QS ("', "));
	h = bi::ftos (E (E (t)->target4)->count).id ();
	game::bprint (Str (h), QS (", "));
	h = bi::ftos (E (t)->b_aiflags).id ();
	game::bprint (Str (h), QS (");\n"));
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::enemy, Ent (t));
}

// frikbot/bot_ed.qc:1340
void QCDumpWaypoints (Ent self)
{
	QCPP_FN (QCDumpWaypoints);
	// bprint(".qc\nFor instructions please read the\nreadme.html that comes with FrikBot ./\n\nvoid(vector org, vector bit1, float bit4, float flargs) make_way;\n");
	game::bprint (QS ("/* QC Waypoint Dump - src/frikbot/map_"),
	              G->mapname,
	              QS (".qc\nFor instructions please read the\nreadme.html that comes with FrikBot */\n\nvoid(vector org, vector bit1, float bit4, float flargs) make_way;\n"),
	              QS ("// Ways by "),
	              self->netname,
	              QS ("\n\n"),
	              QS ("void() map_"),
	              G->mapname,
	              QS (" =\n{\n"));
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
	QCPP_FN (PrintBSPWaypoint);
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
		bi::bprint (QS ("// End dump\n"));
		bi::remove (self);
		G->fixer = G->world;
		return;
	}
	bi::bprint (QS ("{\n\"classname\" \"waypoint\"\n\"origin\" \""));
	QSETF (t, fld::origin_x, 439310, qbi::rint (E (t)->origin.x));
	QSETF (t, fld::origin_y, 439314, qbi::rint (E (t)->origin.y));
	QSETF (t, fld::origin_z, 439318, qbi::rint (E (t)->origin.z));
	int h = bi::ftos (E (t)->origin.x).id ();
	game::bprint (Str (h), QS (" "));
	h = bi::ftos (E (t)->origin.y).id ();
	game::bprint (Str (h), QS (" "));
	h = bi::ftos (E (t)->origin.z).id ();
	bi::bprint (Str (h));
	if (E (E (t)->target1)->count != 0.0f)
	{
		bi::bprint (QS ("\"\n\"b_pants\" \""));
		h = bi::ftos (E (E (t)->target1)->count).id ();
		bi::bprint (Str (h));
	}
	if (E (E (t)->target2)->count != 0.0f)
	{
		bi::bprint (QS ("\"\n\"b_skill\" \""));
		h = bi::ftos (E (E (t)->target2)->count).id ();
		bi::bprint (Str (h));
	}
	if (E (E (t)->target3)->count != 0.0f)
	{
		bi::bprint (QS ("\"\n\"b_shirt\" \""));
		h = bi::ftos (E (E (t)->target3)->count).id ();
		bi::bprint (Str (h));
	}
	if (E (E (t)->target4)->count != 0.0f)
	{
		bi::bprint (QS ("\"\n\"b_frags\" \""));
		h = bi::ftos (E (E (t)->target4)->count).id ();
		bi::bprint (Str (h));
	}
	if (E (t)->b_aiflags != 0.0f)
	{
		bi::bprint (QS ("\"\n\"b_aiflags\" \""));
		h = bi::ftos (E (t)->b_aiflags).id ();
		bi::bprint (Str (h));
	}
	bi::bprint (QS ("\"\n}\n"));
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::enemy, Ent (t));
}

// frikbot/bot_ed.qc:1430
void BSPDumpWaypoints ()
{
	QCPP_FN (BSPDumpWaypoints);
	// bprint(".ent\nFor instructions please read the\nreadme.html that comes with FrikBot ./\n\n");    // 2001-09-10 FrikBot support by FrikaC/Maddes
	game::bprint (QS ("/* BSP entities Dump - maps/"),
	              G->mapname,
	              QS (".ent\nFor instructions please read the\nreadme.html that comes with FrikBot */\n\n"));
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
	QCPP_FN (SaveWaypoint);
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
		h = QS ("maps/").id ();
		int j = bi::ftos (G->filecount).id ();
		h = bi::zone (bi::strcat (QS ("maps/"), G->mapname).bits ()).id ();
		int k = I (OFS_RETURN);
		h = bi::zone (bi::strcat (Str (h), QS (".wa")).bits ()).id ();
		int l = I (OFS_RETURN);
		bi::unzone (k);
		h = bi::zone (bi::strcat (Str (h), Str (j)).bits ()).id ();
		bi::unzone (l);
		bi::write (G->file, QS ("exec ").id ());
		bi::write (G->file, h);
		bi::write (G->file, QS ("\n").id ());
		G->filecount = G->filecount + 1.0f;
		bi::close (G->file);
		G->file = bi::open (Str (h), 2.0f);
		bi::unzone (h);
		if (G->file == -1.0f)
		{
			bi::remove (self);
			G->fixer = G->world;
			bi::bprint (QS ("Error: failed to save file\n"));
			return;
		}
		G->bytecounter = 0.0f;
	}
	if (t == G->world.ofs ())
	{
		bi::remove (self);
		G->fixer = G->world;
		bi::write (G->file, QS ("saved4 3\n").id ());
		bi::close (G->file);
		bi::bprint (QS ("waypoints saved.\n"));
		G->bytecounter = G->bytecounter + 27.0f;
		return;
	}
	QSETF (t, fld::origin_x, 439502, qbi::rint (E (t)->origin.x));
	QSETF (t, fld::origin_y, 439506, qbi::rint (E (t)->origin.y));
	QSETF (t, fld::origin_z, 439510, qbi::rint (E (t)->origin.z));
	float needcolon = 0.0f;
	if ((E (t)->origin.x != G->saved1) || (E (t)->count == 1.0f))
	{
		bi::write (G->file, QS ("saved1 ").id ());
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
			bi::write (G->file, QS ("; ").id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, QS ("saved2 ").id ());
		h = bi::ftos (E (t)->origin.y).id ();
		bi::write (G->file, h);
		G->bytecounter = G->bytecounter + 12.0f;
		G->saved2 = E (t)->origin.y;
	}
	if ((E (t)->origin.z != G->saved3) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, QS ("; ").id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, QS ("saved3 ").id ());
		h = bi::ftos (E (t)->origin.z).id ();
		bi::write (G->file, h);
		G->bytecounter = G->bytecounter + 12.0f;
		G->saved3 = E (t)->origin.z;
	}
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		G->bytecounter = G->bytecounter + 1.0f;
		bi::write (G->file, QS ("\n").id ());
		needcolon = 0.0f;
	}
	if ((G->scratch1 != E (E (t)->target1)->count) || (E (t)->count == 1.0f))
	{
		needcolon = 1.0f;
		bi::write (G->file, QS ("scratch1 ").id ());
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target1)->count).id ();
		bi::write (G->file, h);
		G->scratch1 = E (E (t)->target1)->count;
	}
	if ((G->scratch2 != E (E (t)->target2)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, QS ("; ").id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, QS ("scratch2 ").id ());
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target2)->count).id ();
		bi::write (G->file, h);
		G->scratch2 = E (E (t)->target2)->count;
	}
	if ((G->scratch3 != E (E (t)->target3)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, QS ("; ").id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, QS ("scratch3 ").id ());
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target3)->count).id ();
		bi::write (G->file, h);
		G->scratch3 = E (E (t)->target3)->count;
	}
	if ((G->scratch4 != E (E (t)->target4)->count) || (E (t)->count == 1.0f))
	{
		if (needcolon != 0.0f)
		{
			bi::write (G->file, QS ("; ").id ());
			G->bytecounter = G->bytecounter + 2.0f;
		}
		else
		{
			needcolon = 1.0f;
		}
		bi::write (G->file, QS ("scratch4 ").id ());
		G->bytecounter = G->bytecounter + 14.0f;
		h = bi::ftos (E (E (t)->target4)->count).id ();
		bi::write (G->file, h);
		G->scratch4 = E (E (t)->target4)->count;
	}
	// 2001-09-10 FrikBot support by FrikaC/Maddes
	if (needcolon != 0.0f)
	{
		bi::write (G->file, QS ("\n").id ());
		needcolon = 0.0f;
	}
	bi::write (G->file, QS ("saved4 ").id ());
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
	bi::write (G->file, QS ("; wait\n").id ());
	self.set (&qfields::nextthink, G->time + 0.00999999978f);
	self.set (&qfields::enemy, Ent (t));
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
