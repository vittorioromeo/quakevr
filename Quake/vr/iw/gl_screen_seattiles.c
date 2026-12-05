// QVR: splitscreen phase 7: each seat's tile of the window (SCR_SeatRect).
// Moved as it was out of gl_screen.c, which includes this file at the same place (one translation unit: the
// same statics, no behaviour change). Not compiled on its own (Quake/vr/iw/README.md; IRONWAIL_DIFF.md).

/*
==================
SCR_SeatRect and the tiles -- QVR

Splitscreen phase 7 (docs/vr-port/SPLITSCREEN.md section 15): in flatscreen play (no headset) each seat in play is drawn
in its tile of the window, laid out by scr_splitlayout (its default from the window's aspect: his answer, 2026-11-21).
While seats are drawn in tiles, each seat's pass makes its tile the window (SCR_SeatPassBegin: glx, gly, glwidth,
glheight, vid's sizes): the view, the refdef, the status bar and the crosshair are laid out in it by the code that lays
them out in the window. One seat: the whole window, the frame drawn as it always was.
==================
*/
static vrect_t scr_window; // seat-shared: the window this frame (GL_BeginRendering's; the tiles' parent while a seat's pass shrinks glwidth)

void SCR_SeatWindow (vrect_t *out)
{
	out->x = 0;
	out->y = 0;
	out->width = scr_window.width > 0 ? scr_window.width : glwidth;
	out->height = scr_window.height > 0 ? scr_window.height : glheight;
}

int SCR_SeatsDrawn (void)
{
	if (VR_HeadsetUp ()) // (a headset's view is seat 0's: a VR host with flat seats is phase 14's)
		return 1;
	return q_max (1, CL_SeatsInPlay ());
}

int SCR_SplitLayout (void)
{
	return SCR_SplitLayoutFor (SCR_SeatsDrawn ());
}

int SCR_SplitLayoutFor (int n)
{
	vrect_t win;
	int layout = (int) scr_splitlayout.value;
	if (layout >= 1 && layout <= 4)
		return layout;
	SCR_SeatWindow (&win);
	if (win.width >= 2 * win.height) // an ultrawide: side by side, always
		return 1;
	return n <= 2 ? 2 : n == 3 ? 3 : 4;
}

// Tile i of n in a w x h window, layout 1-4 (SCR_SplitLayout's).
static void SCR_LayoutTile (int layout, int n, int i, int w, int h, vrect_t *out)
{
	int cols = 1, rows = 1, col = 0, row = 0;
	if (layout == 3 && n >= 3) // one wide on top, the others side by side below
	{
		if (i == 0)
		{
			out->x = 0;
			out->y = 0;
			out->width = w;
			out->height = h / 2;
			return;
		}
		out->x = (i - 1) * w / (n - 1);
		out->width = i * w / (n - 1) - out->x;
		out->y = h / 2;
		out->height = h - h / 2;
		return;
	}
	if (layout == 1)
	{
		cols = n;
		col = i;
	}
	else if (layout == 4 && n > 2)
	{
		cols = 2;
		rows = 2;
		col = i % 2;
		row = i / 2;
	}
	else if (layout == 4)
	{
		cols = n;
		col = i;
	}
	else // 2, and 3 with two seats: stacked
	{
		rows = n;
		row = i;
	}
	out->x = col * w / cols;
	out->width = (col + 1) * w / cols - out->x;
	out->y = row * h / rows;
	out->height = (row + 1) * h / rows - out->y;
}

// QVR (splitmenu3): tile i of n seats as `layout` would lay them out (0: Auto's for this window), whatever
// scr_splitlayout is (the join screen's pictures of each layout)
void SCR_LayoutTileAs (int layout, int n, int i, int w, int h, vrect_t *out)
{
	vrect_t win;
	out->x = 0;
	out->y = 0;
	out->width = w;
	out->height = h;
	if (n <= 1)
		return;
	if (layout < 1 || layout > 4)
	{
		SCR_SeatWindow (&win);
		layout = win.width >= 2 * win.height ? 1 : n <= 2 ? 2 : n == 3 ? 3 : 4; // (SCR_SplitLayoutFor's Auto)
	}
	SCR_LayoutTile (layout, n, i, w, h, out);
}

void SCR_LayoutTileOf (int n, int i, int w, int h, vrect_t *out)
{
	out->x = 0;
	out->y = 0;
	out->width = w;
	out->height = h;
	if (n > 1)
		SCR_LayoutTile (SCR_SplitLayoutFor (n), n, i, w, h, out);
}

void SCR_SeatRect (int seat, vrect_t *out)
{
	vrect_t win;
	int n = SCR_SeatsDrawn (), i = 0, s;
	SCR_SeatWindow (&win);
	*out = win;
	if (n <= 1 || seat < 0 || seat >= MAX_SPLITSEATS || !CL_SeatPlays (seat))
		return;
	for (s = 0; s < seat; s++) // (its place among the seats in play: seat 3 is the second tile when seat 2 is out)
		i += CL_SeatPlays (s) ? 1 : 0;
	SCR_LayoutTile (SCR_SplitLayout (), n, i, win.width, win.height, out);
}

// A seat's pass: its tile made the window, and back.
typedef struct
{
	int		glx, gly, glwidth, glheight;
	int		width, height, guiwidth, guiheight;
} scrwindow_t;

// split11: the window's vid sizes while a seat's pass has made its tile the window (null outside a pass). The scene
// targets keep the window's size: a view rendered into their corner is warped into its tile from there, so the warp's
// texture scale is the view's part of the targets (SCR_SceneTargetSize), not of the tile; a damage or burn flash, water
// or the blood (needwarpscale) drew the whole target squashed into the tile, its stale rest in the other part.
static const scrwindow_t *scr_passwindow; // seat-shared: set only inside SCR_DrawSeats' pass, never across frames

void SCR_SceneTargetSize (int *w, int *h)
{
	*w = scr_passwindow ? scr_passwindow->width : vid.width;
	*h = scr_passwindow ? scr_passwindow->height : vid.height;
}

static void SCR_SeatPassBegin (const vrect_t *tile, scrwindow_t *saved)
{
	scr_passwindow = saved;
	saved->glx = glx;
	saved->gly = gly;
	saved->glwidth = glwidth;
	saved->glheight = glheight;
	saved->width = vid.width;
	saved->height = vid.height;
	saved->guiwidth = vid.guiwidth;
	saved->guiheight = vid.guiheight;
	glx = saved->glx + tile->x;
	gly = saved->gly + saved->glheight - tile->y - tile->height;
	glwidth = tile->width;
	glheight = tile->height;
	vid.width = q_max (1, saved->width * tile->width / q_max (1, saved->glwidth));
	vid.height = q_max (1, saved->height * tile->height / q_max (1, saved->glheight));
	vid.guiwidth = q_max (1, saved->guiwidth * tile->width / q_max (1, saved->glwidth));
	vid.guiheight = q_max (1, saved->guiheight * tile->height / q_max (1, saved->glheight));
	vid.recalc_refdef = 1;
}

static void SCR_SeatPassEnd (const scrwindow_t *saved)
{
	scr_passwindow = NULL;
	glx = saved->glx;
	gly = saved->gly;
	glwidth = saved->glwidth;
	glheight = saved->glheight;
	vid.width = saved->width;
	vid.height = saved->height;
	vid.guiwidth = saved->guiwidth;
	vid.guiheight = saved->guiheight;
	vid.recalc_refdef = 1;
}

/*
==================
SCR_MenuWindowBegin / SCR_MenuWindowEnd -- QVR (splitmenu2)

A seat 2-4's menu is drawn in its tile (its pass makes the tile the window: VR_SeatMenuDraw). The menus' input (its
keys, its pad's cursor moving the menus' mouse, A clicking there) is laid out in that same window: the tile made the
window again while the menus take it, so their hit tests (the rows, the sliders, the corner's shortcut buttons) agree
with what the seat sees. left, top: that window's top left corner in window pixels, top down (the mouse's); the whole
window's when the menu is seat 1's (nothing swapped).
==================
*/
static scrwindow_t scr_menusaved;	// seat-shared: only between a Begin and its End, inside one call of the menus' input
static qboolean scr_menuin;			// seat-shared: (the same)

qboolean SCR_MenuWindowBegin (int *left, int *top)
{
	vrect_t tile;
	const int seat = VR_MenuSeat ();
	*left = glx;
	*top = gly;
	if (seat <= 0 || scr_passwindow || scr_menuin)
		return false;
	SCR_SeatRect (seat, &tile);
	*left = glx + tile.x;
	*top = gly + tile.y;
	SCR_SeatPassBegin (&tile, &scr_menusaved);
	scr_menuin = true;
	return true;
}

void SCR_MenuWindowEnd (qboolean began)
{
	if (!began)
		return;
	SCR_SeatPassEnd (&scr_menusaved);
	scr_menuin = false;
}

// The markers' colours: seat 1 red, 2 green, 3 blue, 4 yellow (vr_seat_render_test checks them).
static const float scr_seatcolors[MAX_SPLITSEATS][3] = {{1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}, {1.f, 1.f, 0.f}};
static const int scr_markerat = 20; // the marker's middle, in the tile's canvas units from its top left (its read-back)

static void SCR_DrawSeatMarker (int seat)
{
	GL_SetCanvas (CANVAS_DEFAULT);
	Draw_FillEx (scr_markerat - 12, scr_markerat - 12, 24, 24, scr_seatcolors[seat], 1.f);
	Draw_String (scr_markerat + 18, scr_markerat - 4, va ("seat %d", seat + 1));
}

// scr_seatmarkers 2 (vr_seat_render_test), in the seat's pass (its tile the window) once its view, HUD and marker are
// drawn, before the shared 2D: its marker's pixel and a checksum of its middle read back (a test's stall, never else).
static void SCR_SeatProbe (seatview_t *sv)
{
	byte block[32 * 32 * 3];
	unsigned hash = 2166136261u;
	int i;
	glPixelStorei (GL_PACK_ALIGNMENT, 1);
	glReadPixels (glx + scr_markerat * glwidth / q_max (1, vid.guiwidth),
		gly + glheight - 1 - scr_markerat * glheight / q_max (1, vid.guiheight), 1, 1, GL_RGB, GL_UNSIGNED_BYTE, sv->probe);
	glReadPixels (glx + glwidth / 2 - 16, gly + glheight / 2 - 16, 32, 32, GL_RGB, GL_UNSIGNED_BYTE, block);
	glPixelStorei (GL_PACK_ALIGNMENT, 4);
	for (i = 0; i < (int) sizeof (block); i++)
		hash = (hash ^ block[i]) * 16777619u;
	sv->probesum = hash;
	// split11: the view's picture in SEAT_PROBEGRID^2 blocks, its mean luminance each (the view's upper part: 5% to 65% of
	// its height, 5% to 95% of its width, clear of the status bar), for vr_seat_render_test's flash checks.
	{
		const vrect_t *v = &r_refdef.vrect;
		int x0 = glx + v->x + v->width / 20, w = v->width * 9 / 10;
		int top = v->y + v->height / 20, h = v->height * 3 / 5;
		int y0 = gly + glheight - top - h, bx, by, x, y;
		byte *px;
		if (w < SEAT_PROBEGRID || h < SEAT_PROBEGRID)
			return;
		px = (byte *) malloc ((size_t) w * h * 3);
		if (!px)
			return;
		glPixelStorei (GL_PACK_ALIGNMENT, 1);
		glReadPixels (x0, y0, w, h, GL_RGB, GL_UNSIGNED_BYTE, px);
		glPixelStorei (GL_PACK_ALIGNMENT, 4);
		VR_SeatHueProbe (px, w, h); // (splitopts: vr_seat_opts_test's per-seat hue count)
		for (by = 0; by < SEAT_PROBEGRID; by++)
			for (bx = 0; bx < SEAT_PROBEGRID; bx++)
			{
				double sum = 0.0;
				int n = 0;
				for (y = by * h / SEAT_PROBEGRID; y < (by + 1) * h / SEAT_PROBEGRID; y++)
					for (x = bx * w / SEAT_PROBEGRID; x < (bx + 1) * w / SEAT_PROBEGRID; x++)
					{
						const byte *p = px + ((size_t) y * w + x) * 3;
						sum += 0.299 * p[0] + 0.587 * p[1] + 0.114 * p[2];
						n++;
					}
				// (rows read bottom up: the grid's first row the top)
				sv->probegrid[(SEAT_PROBEGRID - 1 - by) * SEAT_PROBEGRID + bx] = (byte) (n ? sum / n + 0.5 : 0);
			}
		free (px);
	}
}

