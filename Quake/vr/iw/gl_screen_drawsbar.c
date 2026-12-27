// QVR: the HUD drawn apart from the headset and per seat (SCR_DrawSbar).
// Moved as it was out of gl_screen.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
SCR_DrawSbar

QVR: the HUD (Sbar_Draw). With VR it is never in the headset, whatever hudstyle is (the wrist
gadget is the HUD there): it goes to the window only, under the 2D layer (SCR_DrawWindowHud,
from VR_End2D). With vr_hud_mode 0 the canvas gets a classic status bar, for a hand.
==================
*/
static void SCR_DrawSbar (void)
{
	int where = VR_SbarInCanvas ();
	if (where == 2)
	{
		hudstyle_t style = hudstyle;
		hudstyle = HUD_CLASSIC;
		Sbar_Draw ();
		hudstyle = style;
	}
	else if (where == 1)
		Sbar_Draw ();
}

static void SCR_DrawWindowHud (void)
{
	Draw_Set2D ();
	Sbar_Draw ();
	Draw_Flush ();
}

/*
==================
SCR_DrawSeats -- QVR

Splitscreen phase 7: each seat in play drawn in its tile, as that seat (its client world, view, hands, HUD): its view
(the flat render, the refdef laid out in the tile), then its HUD (the crosshair, the hit marks, its centre print, its
status bar, its intermission's). The shared 2D (console, menus, notices) is drawn after, over the whole window. A seat
joining (not signed on yet) shows its tile dark with a line.
==================
*/
static void SCR_DrawSeatHud (seathud_t *hud)
{
	if (cl.intermission == 1 && Key_SeatDest () == key_game) // (phase 9: the seat's own menu or the game)
		Sbar_IntermissionOverlay ();
	else if (cl.intermission == 2 && Key_SeatDest () == key_game)
	{
		Sbar_FinaleOverlay ();
		SCR_CheckDrawCenterString (hud);
	}
	else
	{
		VR_FlatHitDraw ();
		VR_CoopMarkersDraw (); // the other players' markers over its view (vr/vr_coopmarkers.cpp)
		VR_FallenCamDraw (); // a co-op arena's fallen player: whose view it is, the keys (vr/vr_fallencam.cpp)
		VR_PermanentLabelsDraw (); // the toolgun's permanent entities' labels (vr/vr_permanent.cpp)
		SCR_DrawCrosshair ();
		SCR_CheckDrawCenterString (hud);
		SCR_DrawSbar ();
		VR_FlatSeatPanels (); // the seat's toolgun panel and holster menu, in its tile (one seat: VR_End2D's)
	}
}

// splitprof: each seat's pass a profiler view of its own (vr_profile_report's "views" line: seat 1, seat 2, ... and
// what is shared), its HUD and its sights' colour scopes of their own.
static const char *const scr_seatscopes[MAX_SPLITSEATS] = {"seat 1", "seat 2", "seat 3", "seat 4"};

// One seat's pass in `tile` (SCR_DrawSeats' tiles; mixedseats' desk seat in the whole window), that seat current;
// `was`: the seat current before (its blend is already done); `turn`: its reflections drawn this frame (VR_FlatRenderView).
static void SCR_DrawSeatPass (int s, int was, const vrect_t *tile_in, int turn)
{
	VR_ProfileBeginGPU (scr_seatscopes[s]);
	{
		vrect_t tile = *tile_in;
		scrwindow_t saved;
		seatview_t *sv;
		CL_SeatSet (s);
		sv = V_SeatView ();
		SCR_SeatPassBegin (&tile, &saved);
		SCR_CalcRefdef ();
		r_refdef.scale = VR_FlatViewDivisor (); // QVR (flatscale): 1 / vr_flat_render_scale (vr/vr_upscale.cpp)
		if (cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel)
		{
			if (s != was)
				V_UpdateBlend (); // (the caller's seat's is done)
			VR_VisorSeatPanels (); // its visor's panels (drawn over its view; rendered at its last HUD's)
			VR_ProfileBeginGPU ("sight colours");
			VR_SightsApply (); // (splitopts: its iron sights' colour)
			VR_ProfileEnd ();
			VR_WindowViewBegin ();
			VR_FlatRenderView (s, turn);
			VR_WaterSeatDrawn (s); // (uwseat: its view's underwater warp, for the post-process over its tile)
			VR_WindowViewEnd ();
			VR_FlatFeetSeatDrawn (s); // (flatfeet: its bodies as just posed, for vr_flat_feet_test)
			VectorCopy (r_refdef.vieworg, sv->drawnorg);
			VectorCopy (vright, sv->drawnright); // (its sound listener's)
			VR_ProfileBeginGPU ("seat hud");
			Draw_Set2D ();
			VR_WaterUiMaskBegin (1); // QVR: flat under water: this tile's HUD and menu keep their coverage (unwarped)
			SCR_DrawSeatHud (SCR_SeatHud ());
			if (s == CL_SeatDesk () && VR_SeatOwnKeyDest () && scr_conseat == s && scr_con_current) // (mixedseats phase 3: the desk player's console, in his view)
			{
				SCR_DrawConsole ();
				scr_deskconsoledraws++;
			}
			VR_SeatMenuDraw (); // (phase 9, splitopts: the menu in its seat's tile, or the pause's note)
			VR_WaterUiMaskEnd (); // QVR
			VR_ProfileEnd ();
		}
		else
		{
			const char *line = va ("seat %d: joining", s + 1);
			Draw_Set2D ();
			Draw_SetCanvas (CANVAS_DEFAULT); // (splitfix: on black, not the tile's last picture)
			Draw_Fill (0, 0, vid.width, vid.height, 0, 1.f);
			Draw_SetCanvas (CANVAS_MENU);
			Draw_String (160 - 4 * (int) strlen (line), 96, line);
		}
		if (scr_seatmarkers.value)
			SCR_DrawSeatMarker (s);
		Draw_EndWindow (); // (flushed; the next seat's view comes)
		if (scr_seatmarkers.value >= 2 || VR_SeatHueProbeOn ())
			SCR_SeatProbe (sv);
		sv->drawnrect = tile;
		sv->drawnframes++;
		SCR_SeatPassEnd (&saved);
		qvk_submit (QVK_WINDOW); // (the next seat writes again into what this one's draws read: its atlas, its light grid, the targets)
	}
	VR_ProfileEnd ();
}

// splitfix: the grid's fourth tile with three seats (scr_splitlayout 4): no seat draws it, so it showed whatever the
// window's target last held there (his "glitched looking view"). Black, and how a fourth player joins.
int scr_gaptiles; // seat-shared: the frames that drew it (vr_split_hotplug_test)

static void SCR_DrawGapTile (void)
{
	vrect_t win, tile;
	scrwindow_t saved;
	const char *line = "Press A or Start on a controller to join";
	if (SCR_SeatsDrawn () != 3 || SCR_SplitLayout () != 4)
		return;
	SCR_SeatWindow (&win);
	SCR_LayoutTileOf (4, 3, win.width, win.height, &tile);
	SCR_SeatPassBegin (&tile, &saved);
	Draw_Set2D ();
	Draw_SetCanvas (CANVAS_DEFAULT);
	Draw_Fill (0, 0, vid.width, vid.height, 0, 1.f);
	if (VR_HostsWorld () && VR_HostCapacity () > 3)
	{
		Draw_SetCanvas (CANVAS_MENU);
		Draw_String (160 - 4 * (int) strlen (line), 96, line);
	}
	Draw_EndWindow ();
	SCR_SeatPassEnd (&saved);
	scr_gaptiles++;
}

static void SCR_DrawSeats (void)
{
	int was = CL_SeatIndex (), s, n = 0;
	for (s = 0; s < MAX_SPLITSEATS; s++)
	{
		vrect_t tile;
		if (!CL_SeatPlays (s))
			continue;
		SCR_SeatRect (s, &tile);
		SCR_DrawSeatPass (s, was, &tile, host_framecount % SCR_SeatsDrawn () == n++);
	}
	SCR_DrawGapTile ();
	CL_SeatSet (was);
}

/*
==================
SCR_DrawDeskSeat -- QVR (mixedseats; docs/vr-port/SPLITSCREEN.md section 44)

With a headset up and the desk seat in play: its own flat view and HUD in the whole window, as a splitscreen seat's
pass, after the eyes (VR_RenderView has given the headset its images: the window's view never delays them). The window
shows it in place of the mirror or the spectator camera (vr_window.cpp's View::Desk).
==================
*/
static void SCR_DrawDeskSeat (void)
{
	int was = CL_SeatIndex ();
	vrect_t win;
	SCR_SeatWindow (&win);
	VR_ProfileBeginGPU ("desk view");
	SCR_DrawSeatPass (CL_SeatDesk (), was, &win, 1);
	VR_ProfileEnd ();
	CL_SeatSet (was);
	V_UpdateBlend (); // (the headset seat's again, for its 2D)
}

int SCR_ViewsDrawn (void)
{
	return SCR_SeatsDrawn () + (CL_SeatDesk () > 0 ? 1 : 0);
}


