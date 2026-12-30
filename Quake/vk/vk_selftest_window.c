// Quake/vk/vk_selftest_window.c -- "window": a picture with a number in each corner, drawn into a runtime's image as the loading panel
// is, and into the window's image, which is presented: what lies in the screen's image is read back, its first row the top. Then a
// hidden window of the test's own is resized, minimised, its modes and its surface change, in every order. Where there is no window (a
// headset's shell) the first part runs alone. The same picture in the game: vk_window_corners (vk_window.c).
#include "../q_stdinc.h"
#include "vk_pacer.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "qvk_programs.h"
#include <math.h>
#if defined(SDL_FRAMEWORK) || defined(NO_SDL_CONFIG)
#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#else
#include "SDL.h"
#include "SDL_vulkan.h"
#endif

#if VK_DEVELOPER
#define CW VK_CORNERS_WIDTH
#define CH VK_CORNERS_HEIGHT

static const uint8_t   digits[4][5] = {{2, 6, 2, 2, 7}, {7, 1, 7, 4, 7}, {7, 1, 7, 1, 7}, {5, 5, 7, 1, 1}}; // 1 to 4, three bits a row, from the top
static const qvk_state whole = {.program = QVK_PICTURE, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE};
static SDL_Window	  *mine;
static bool			   seen; // -vkseen: the window is shown (on a desktop of the test's own: Misc/quakevr/vulkan/window_check.py) and really minimised
static uint32_t		   seed;
static int			   waswidth, washeight, late; // the window's size a frame ago; frames shown in that size

static uint32_t Random (uint32_t below)
{
	seed = seed * 1664525u + 1013904223u;
	return (seed >> 8) % below;
}

// 1 bottom left, 2 bottom right, 3 top left, 4 top right; every pixel round them has a colour of its own. The first row is the bottom.
void vk_window_corners (byte *rows)
{
	int x, y, k;
	for (y = 0; y < CH; y++)
		for (x = 0; x < CW; x++)
		{
			byte *p = rows + (y * CW + x) * 4;
			p[0] = (byte) (x * 3);
			p[1] = (byte) (y * 4);
			p[2] = 90;
			p[3] = 255;
		}
	for (k = 0; k < 4; k++)
		for (y = 0; y < 15; y++)
			for (x = 0; x < 9; x++)
				if (digits[k][y / 3] >> (2 - x / 3) & 1)
					memset (rows + (((k & 2 ? CH - 3 : 17) - y) * CW + (k & 1 ? CW - 12 : 3) + x) * 4, 255, 4);
}

static void DrawCorners (qvk_stream s, qvk_image from, qvk_image to, bool flipped)
{
	const qvk_pass	  p = {.name = "test: corners", .color = {{.image = to, .load = QVK_DISCARD}}, .flipped = flipped};
	const qvk_view	  view = {0};
	qvk_block_picture block = {.Place = {0.f, 0.f, 1.f, 1.f}, .Part = {0.f, 0.f, 1.f, 1.f}, .Tint = {1.f, 1.f, 1.f, 1.f}};
	qvk_cmd			 *c = qvk_pass_begin (s, &p, 1);
	block.Picture_ = qvk_sample (from, QVK_NEAREST);
	qvk_set_view (c, &view);
	qvk_draw (c, &(qvk_draw_desc) {.state = &whole, .block = &block, .blocksize = sizeof (block), .count = 6});
	qvk_pass_end (c);
}

// How many pixels of a w x h picture aren't the corners', scaled to it. Between two texels either is right.
static int Wrong (const byte *got, int w, int h, bool topfirst, const byte *corners)
{
	int x, y, k, wrong = 0;
	for (y = 0; y < h; y++)
	{
		const int up = topfirst ? h - 1 - y : y;
		if ((2 * up + 1) * CH % (2 * h) == 0)
			continue;
		for (x = 0; x < w; x++)
		{
			const byte *is = got + ((size_t) y * w + x) * 4, *was = corners + ((2 * up + 1) * CH / (2 * h) * CW + (2 * x + 1) * CW / (2 * w)) * 4;
			if ((2 * x + 1) * CW % (2 * w) == 0)
				continue;
			for (k = 0; k < 3; k++)
				if (is[k] != was[k])
				{
					wrong++;
					break;
				}
		}
	}
	return wrong;
}

static void InARuntimesImage (qvk_image from, const byte *corners)
{
	const qvk_image_desc d = {.name = "the runtime's", .format = QVK_RGBA8, .width = CW * 2, .height = CH * 3, .use = QVK_DRAWN | QVK_COPIED};
	const float			 grey[4] = {0.2f, 0.2f, 0.2f, 1.f};
	const qvk_rect		 all = {0, 0, CW * 2, CH * 3};
	qvk_image			 behind = qvk_image_create (&d), wrapped;
	byte				*got = (byte *) malloc (CW * 2 * CH * 3 * 4);
	if (!got)
		Sys_Error ("vk: out of memory");
	qvk_image_clear (behind, grey);
	qvk_frame_end ();
	wrapped = qvk_image_wrap (vk_image (behind)->image, &d, vk_image (behind)->format, vk_image (behind)->home);
	DrawCorners (QVK_EYES, from, wrapped, true);
	vk_check (qvk_read (wrapped, 0, 0, all, QVK_RGBA8, got) && !Wrong (got, all.w, all.h, false, corners), "a runtime's image, read: not the corners in bottom-up order");
	vk_check (qvk_read (behind, 0, 0, all, QVK_RGBA8, got) && !Wrong (got, all.w, all.h, true, corners), "a runtime's image: its first row isn't the picture's top");
	qvk_image_unwrap (&wrapped);
	qvk_image_destroy (&behind);
	free (got);
	qvk_frame_end ();
}

// `draw` puts a whole picture into what it is given: a runtime's image of its size. How many pixels are wrong when the image is read as
// bottom-up order, and when what lies there is read from its first row, the top; and how many are if it stood on its head (else the picture
// proves nothing). rows: the picture, RGBA, the bottom first.
static int Differ (const byte *a, const byte *b, int w, int h, bool turned)
{
	int x, y, wrong = 0;
	for (y = 0; y < h; y++)
		for (x = 0; x < w; x++)
			wrong += memcmp (a + ((size_t) y * w + x) * 4, b + ((size_t) (turned ? h - 1 - y : y) * w + x) * 4, 3) != 0;
	return wrong;
}

void vk_window_runtimes (void (*draw) (qvk_image to), const byte *rows, int w, int h, int wrong[3])
{
	const qvk_image_desc d = {.name = "the runtime's", .format = QVK_RGBA8, .width = w, .height = h, .use = QVK_DRAWN | QVK_COPIED};
	const float			 grey[4] = {0.2f, 0.2f, 0.2f, 1.f};
	const qvk_rect		 all = {0, 0, w, h};
	qvk_image			 behind = qvk_image_create (&d), wrapped;
	byte				*got = (byte *) malloc ((size_t) w * h * 4);
	if (!got)
		Sys_Error ("vk: out of memory");
	qvk_image_clear (behind, grey);
	qvk_frame_end ();
	wrapped = qvk_image_wrap (vk_image (behind)->image, &d, vk_image (behind)->format, vk_image (behind)->home);
	draw (wrapped);
	wrong[0] = qvk_read (wrapped, 0, 0, all, QVK_RGBA8, got) ? Differ (got, rows, w, h, false) : w * h;
	wrong[1] = qvk_read (behind, 0, 0, all, QVK_RGBA8, got) ? Differ (got, rows, w, h, true) : w * h;
	wrong[2] = Differ (rows, rows, w, h, true);
	qvk_image_unwrap (&wrapped);
	qvk_image_destroy (&behind);
	free (got);
	qvk_frame_end ();
}

typedef struct {
	int	 width, height;			// the window's
	int	 imagewidth, imageheight; // what the core was told of
	int	 vsync;
	bool hdr, minimised;
} step_t;

// One frame of the window as the game makes one: true when it was shown. Windows refuses a swapchain of another size at once; Mesa's
// X11 shows the frame and tells of the size after it, so there a frame may have the size that the window had a frame ago, never an older.
static bool Frame (const step_t *s, qvk_image from, const byte *corners, bool look)
{
	const qvk_window_mode	m = {.width = s->imagewidth, .height = s->imageheight, .vsync = s->vsync, .floating = s->hdr};
	const vk_window_numbers before = vk_window_count ();
	vk_window_numbers		after;
	byte				   *got;
	int						w = 0, h = 0, k;
	if (seen && !s->minimised && SDL_GetWindowFlags (mine) & SDL_WINDOW_MINIMIZED)
		SDL_RestoreWindow (mine);
	SDL_SetWindowSize (mine, s->width, s->height);
	if (seen && s->minimised)
		SDL_MinimizeWindow (mine);
	SDL_PumpEvents ();
	SDL_Vulkan_GetDrawableSize (mine, &w, &h);
	vk_window_small = s->minimised && !seen;
	vk_window_watch = look;
	qvk_window_set (&m);
	DrawCorners (QVK_WINDOW, from, qvk_window_image (), false);
	if (look && !s->hdr)
	{
		got = (byte *) malloc ((size_t) s->imagewidth * s->imageheight * 4);
		if (!got)
			Sys_Error ("vk: out of memory");
		vk_check (qvk_read (qvk_window_image (), 0, 0, (qvk_rect) {0, 0, s->imagewidth, s->imageheight}, QVK_RGBA8, got) &&
					  !Wrong (got, s->imagewidth, s->imageheight, false, corners),
				  "the window's image %dx%d: not the corners in bottom-up order", s->imagewidth, s->imageheight);
		free (got);
	}
	qvk_present ();
	qvk_frame_end ();
	after = vk_window_count ();
	if (after.shown == before.shown)
	{
		if (vk_window_ticket) // (drawn, but no longer wanted: the window went meanwhile)
			qvk_read_free (vk_window_ticket);
		vk_window_ticket = 0;
		return false;
	}
	if ((after.width != w || after.height != h) && strcmp (SDL_GetCurrentVideoDriver (), "x11") == 0 && after.width == waswidth && after.height == washeight)
		late++;
	else
		vk_check (after.width == w && after.height == h, "the window is %dx%d, its swapchain %dx%d", w, h, after.width, after.height);
	waswidth = w;
	washeight = h;
	if (vk_window_ticket)
	{
		const byte *rows = NULL;
		for (k = 0; k < 8 && !(rows = (const byte *) qvk_read_map (vk_window_ticket)); k++)
			qvk_frame_end ();
		vk_check (rows != NULL, "the screen's image never came back");
		if (rows && s->imagewidth == w && s->imageheight == h) // (else it is filtered)
		{
			k = Wrong (rows, w, h, false, corners); // (a ticket turns a runtime's rows round, as qvk_read does)
			vk_check (!k, "the screen's image %dx%d, vsync %d%s: %d pixels aren't the corners in bottom-up order", w, h, s->vsync, s->hdr ? ", a float picture" : "", k);
		}
		qvk_read_free (vk_window_ticket);
		vk_window_ticket = 0;
	}
	return true;
}

// Do not inspect the counts after each frame: that would wait for every present, hiding races
// between an outstanding job, a following acquire and replacement of the surface.
static void MirrorFrames (qvk_image from, uint32_t without)
{
	const qvk_window_mode m = {.width = 640, .height = 480};
	const vk_window_numbers before = vk_window_count ();
	unsigned queued = 0;
	vk_window_without = without;
	vk_window_watch = false;
	vk_window_mirror = true;
	qvk_window_set (&m);
	for (int i = 0; i < 80; ++i)
	{
		SDL_PumpEvents ();
		DrawCorners (QVK_WINDOW, from, qvk_window_image (), false);
		queued += qvk_present ();
		qvk_frame_end ();
		if (i == 39)
			vk_window_lose ();
		if (i % 8 == 7)
			SDL_Delay (1);
	}
	const vk_window_numbers after = vk_window_count ();
	const uint32_t shown = after.shown - before.shown, skipped = after.skipped - before.skipped;
	vk_check (shown && shown == queued && shown + skipped == 80, "mirror %u queued, %u shown, %u skipped", queued, shown, skipped);
	vk_check (after.lost == before.lost + 1, "mirror did not retire the lost surface");
	Con_SafePrintf ("window: mirror %s, %u shown, %u skipped\n", after.how ? after.how : "none", shown, skipped);
	vk_window_mirror = false;
	vk_window_without = 0;
}

static void InAWindow (qvk_image from, const byte *corners)
{
	const uint32_t without[] = {0, 1u << VK_PRESENT_MODE_IMMEDIATE_KHR, 1u << VK_PRESENT_MODE_IMMEDIATE_KHR | 1u << VK_PRESENT_MODE_MAILBOX_KHR};
	step_t	 s = {.width = 640, .height = 480, .imagewidth = 640, .imageheight = 480};
	int		 k, shown = 0, minimised = 0, lost = 0;
	uint32_t live;
	for (k = 0; k < 3; k++)
	{
		s.vsync = k < 2 ? k : -1;
		vk_check (Frame (&s, from, corners, true), "the hidden window shows no frame (vsync %d)", s.vsync);
		Con_SafePrintf ("window: vsync %d is %s\n", s.vsync, vk_window_count ().how);
	}
	live = vk_window_count ().chains;
	qvk_window_suspend ();
	qvk_window_suspend (); // a headset may stay up for many frames
	vk_check (Frame (&s, from, corners, true), "no picture on return to the window");
	vk_check (vk_window_count ().chains == live + 1, "suspending the window did not retire the old swapchain");
	for (k = 1; k < 3; k++) // vsync 0 where the driver has no IMMEDIATE, then no MAILBOX either
	{
		int i, frames = 0;
		vk_window_without = without[k];
		s.vsync = 0;
		for (i = 0; i < 30; i++)
			frames += Frame (&s, from, corners, i % 10 == 0);
		Con_SafePrintf ("window: vsync 0 without %s is %s: %d frames of 30 shown\n", k == 1 ? "IMMEDIATE" : "IMMEDIATE and MAILBOX", vk_window_count ().how, frames);
		vk_check (frames == 30, "%d frames of 30 shown", frames);
		s.vsync = 1; // (a mode is chosen when the swapchain is made)
		Frame (&s, from, corners, false);
	}
	MirrorFrames (from, without[2]); // last frame had vsync on, so this must choose FIFO for an unpaced mirror
	s.vsync = 1;
	Frame (&s, from, corners, false);
	MirrorFrames (from, 0);
	s.vsync = 0;
	Frame (&s, from, corners, false);
	qvk_wait_idle ();
	live = vk_window_count ().chains;
	for (k = 0; k < 10; k++)
		Frame (&s, from, corners, false);
	vk_check (vk_window_count ().chains <= live + 1, "%u swapchains for ten frames that change nothing", vk_window_count ().chains - live); // (one: no longer watched)
	for (k = 0; k < 150; k++)
	{
		const uint32_t what = Random (8);
		bool		   was;
		if (what < 3)
		{ // resized: the game hears of it at once, or a frame later
			s.width = 64 + (int) Random (1200);
			s.height = 48 + (int) Random (700);
		}
		if (what != 2)
		{
			s.imagewidth = s.width;
			s.imageheight = s.height;
		}
		if (what == 3)
		{
			s.vsync = (int) Random (3) - 1;
			vk_window_without = without[Random (3)];
		}
		if (what == 4)
			s.hdr = !s.hdr;
		if (what == 5)
		{
			vk_window_lose ();
			lost++;
		}
		s.minimised = what == 6;
		was = Frame (&s, from, corners, Random (4) == 0);
		if (s.minimised && seen && strcmp (SDL_GetCurrentVideoDriver (), "x11") == 0 && !(SDL_GetWindowFlags (mine) & SDL_WINDOW_MINIMIZED))
			s.minimised = false; // (no window manager, none that minimises)
		vk_check (!s.minimised || !was, "a minimised window showed a frame");
		shown += was;
		minimised += s.minimised;
	}
	vk_window_without = 0;
	s.minimised = s.hdr = false;
	s.vsync = 0;
	s.imagewidth = s.width;
	s.imageheight = s.height;
	vk_check (Frame (&s, from, corners, true) || Frame (&s, from, corners, true), "after all of it the window shows nothing");
	vk_check (shown + minimised >= 140, "%d of 150 frames shown, %d were minimised", shown, minimised);
	Con_SafePrintf ("window: 150 frames, %d shown, %d minimised, the surface lost %d times, %u swapchains, %d frames in the size before\n", shown, minimised, lost, vk_window_count ().chains, late);
	vk_window_watch = vk_window_small = false;
}

void *vk_selftest_window_make (void) // before the device
{
	seen = COM_CheckParm ("-vkseen") != 0;
	if (SDL_InitSubSystem (SDL_INIT_VIDEO) == 0)
		mine = SDL_CreateWindow ("Quake VR self-test", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 640, 480,
								 (seen ? 0 : SDL_WINDOW_HIDDEN) | SDL_WINDOW_RESIZABLE | SDL_WINDOW_VULKAN);
	return mine;
}

static void CheckPacing (void)
{
	for (unsigned count = 2; count <= QVK_MAX_GENERATED + 1; ++count)
	{
		vk_pace_history h = {0};
		double now = 1.;
		const double dt = count / 360.;
		vk_pace_spacing (&h, now, 0., count);
		for (int i = 0; i < 5; ++i)
			vk_pace_spacing (&h, now += dt, 0., count);
		const double stall = vk_pace_spacing (&h, now += 3. * dt, 0., count);
		const double recovered = vk_pace_spacing (&h, now += dt / 2., 0., count);
		vk_check (fabs (stall - 1. / 360.) < 1e-9 && fabs (recovered - stall) < 1e-9, "%ux: stall and recovery", count);

		for (int i = 0; i < 5; ++i)
			vk_pace_spacing (&h, now += 0.05, 0., count);
		now += dt;
		const double first = vk_pace_spacing (&h, now, now - 0.001, count);
		vk_check (first > 0. && first <= 0.002000001, "%ux: slow stretch ends", count);
		// The next batch arrives at full speed. It should not inherit the slow
		// batch's spacing again, even though its gap from the real image is longer.
		const double lastReal = now + (count - 1) * first;
		const double next = vk_pace_spacing (&h, now += dt, lastReal, count);
		vk_check (fabs (next - 1. / 360.) < 1e-9, "%ux: no rebound after recovery", count);
		const double reset = vk_pace_spacing (&h, now += 1., 0., count);
		vk_check (fabs (reset - 1. / (60. * count)) < 1e-9, "%ux: restart after pause", count);
	}
}

void vk_selftest_window (void)
{
	CheckPacing ();
	const qvk_image_desc d = {.name = "corners", .format = QVK_RGBA8, .width = CW, .height = CH};
	const int			 p = COM_CheckParm ("-vkseed");
	const bool			 was = vk_pipelines_patient (true);
	qvk_image			 from = qvk_image_create (&d);
	byte				 corners[CW * CH * 4];
	seed = p && p + 1 < com_argc ? (uint32_t) Q_atoi (com_argv[p + 1]) : 1;
	for (unsigned minimum = 1; minimum <= 4; ++minimum)
		for (unsigned actual = minimum; actual <= minimum + 4; ++actual)
			for (unsigned requested = 0; requested <= QVK_MAX_GENERATED; ++requested)
				vk_check (qvk_pair_limit (requested, actual - minimum + 1) == q_min (requested, actual - minimum),
					"present capacity: %u of %u, minimum %u", requested, actual, minimum);
	vk_check (!qvk_pair_limit (3, 0), "unavailable swapchain");
	vk_window_corners (corners);
	qvk_image_write (from, 0, 0, (qvk_rect) {0, 0, CW, CH}, corners, 0);
	InARuntimesImage (from, corners);
	if (mine)
		InAWindow (from, corners);
	else
		Con_SafePrintf ("window: there is none here (%s): the runtime's image alone\n", SDL_GetError ());
	qvk_image_destroy (&from);
	vk_pipelines_patient (was);
}
#else
void vk_window_runtimes (void (*draw) (qvk_image to), const byte *rows, int w, int h, int wrong[3])
{
	(void) draw, (void) rows;
	wrong[0] = wrong[1] = w * h;
	wrong[2] = 0;
}
#endif
