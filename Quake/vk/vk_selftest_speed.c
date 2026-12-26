// Quake/vk/vk_selftest_speed.c -- `-vkselftest speed`: what each kind of the core's small calls costs the CPU, alone. For each kind two
// figures: the calls themselves on the calling thread, and all of it, the frame's end and the driver's own threads with it.
// Beside them a yardstick, a loop of plain work: the same call costs the same share of it whatever the PC does meanwhile.
// Misc/quakevr/vulkan/core_speed.py runs this and compares with what is kept. `-speedonly <kind>`: that one for 5 s first, for a profiler.
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <sched.h>
#include <time.h>
#endif
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "qvk_programs.h"

#if VK_DEVELOPER || defined(QVK_SPEED)
#define ROUNDS	 24
#define WRITES	 400  // small ones a round
#define DRAWS	 4000 // a round
#define SIDE	 1024 // of the image that is written
#define PART	 16	  // a small write's side
#define BUFFERS	 4
#define BYTES	 256 // a small write's into a buffer
#define FRAMES	 16	 // a round of a kind with one call a frame: one alone is too near the clock's own steps
#define TEXTURES 24	 // made and written with their levels, a round

typedef struct {
	const char *name;
	int			calls; // a round
	void (*run) (int kind, int round);
} speed_t;

static qvk_image  atlas, large, color, depth;
static qvk_buffer buffers[BUFFERS], big;
static byte		 *rows;
static uint32_t	  sum; // the yardstick's, so it isn't left out

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Clocks, in seconds.

static double ProcessCpu (void) // of all threads
{
#if defined(_WIN32)
	ULONG64 cycles = 0;
	QueryProcessCycleTime (GetCurrentProcess (), &cycles); // (GetProcessTimes counts in 1/64 s)
	return (double) cycles;
#else
	struct timespec t;
	clock_gettime (CLOCK_PROCESS_CPUTIME_ID, &t);
	return (double) t.tv_sec + (double) t.tv_nsec * 1e-9;
#endif
}

static double ThreadCpu (void)
{
#if defined(_WIN32)
	ULONG64 cycles = 0;
	QueryThreadCycleTime (GetCurrentThread (), &cycles);
	return (double) cycles;
#else
	struct timespec t;
	clock_gettime (CLOCK_THREAD_CPUTIME_ID, &t);
	return (double) t.tv_sec + (double) t.tv_nsec * 1e-9;
#endif
}

static uint32_t Work (uint32_t n) // plain work: about 1 ns a step
{
	uint32_t h = 2166136261u, k;
	for (k = 0; k < n; k++)
		h = (h ^ (k & 0xFF)) * 16777619u;
	return h;
}

#define YARD 200000 // steps

// Plain work, timed: a headset's clock follows the load, so each figure has one right before it.
static double Yard (void)
{
	const double start = ThreadCpu ();
	sum += Work (YARD);
	return ThreadCpu () - start;
}

static void FastCores (void)
{
#if defined(__linux__)
	long	  most = 0, clocks[64] = {0};
	int		  k;
	cpu_set_t set;
	CPU_ZERO (&set);
	for (k = 0; k < 64; k++)
	{
		char  path[80];
		FILE *f;
		q_snprintf (path, sizeof (path), "/sys/devices/system/cpu/cpu%d/cpufreq/cpuinfo_max_freq", k);
		f = fopen (path, "r");
		if (f && fscanf (f, "%ld", &clocks[k]) != 1)
			clocks[k] = 0;
		if (f)
			fclose (f);
		most = q_max (most, clocks[k]);
	}
	for (k = 0; k < 64; k++)
		if (clocks[k] == most)
			CPU_SET (k, &set);
	if (most) // (a virtual machine doesn't say)
		sched_setaffinity (0, sizeof (set), &set);
#endif
}

static double SecondsOf (void) // of a unit of the two clocks above
{
#if defined(_WIN32)
	double best = 0.0;
	int	   k;
	for (k = 0; k < 8; k++)
	{ // (the most cycles a second: a round that lost its core has fewer)
		const double wall = Sys_DoubleTime (), cpu = ThreadCpu ();
		sum += Work (2000000);
		best = q_max (best, (ThreadCpu () - cpu) / (Sys_DoubleTime () - wall));
	}
	return 1.0 / best;
#else
	return 1.0;
#endif
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The kinds. Each round has its own content, so nothing is left out as already there.

static void Nothing (int kind, int round) { (void) kind, (void) round; }

static void SmallImages (int kind, int round) // side by side with a row between: none can be joined
{
	int k;
	(void) kind;
	for (k = 0; k < WRITES; k++)
	{
		const qvk_rect r = {k % 40 * (PART + 1), k / 40 * (PART + 1) + (round & 1), PART, PART};
		qvk_image_write (atlas, 0, 0, r, rows + k * 4, 128);
	}
}

static void OneImage (int kind, int round) // a frame with one small write: what opening the uploads costs
{
	(void) kind;
	qvk_image_write (atlas, 0, 0, (qvk_rect) {round % 40 * 20, 900, PART, PART}, rows, 128);
}

static void LargeImages (int kind, int round)
{
	int k;
	(void) kind;
	for (k = 0; k < 4; k++)
		qvk_image_write (large, 0, k, (qvk_rect) {0, 0, SIDE, SIDE}, rows + round * 4, 0);
}

static void Levels (int kind, int round) // a map's textures: made, each level written, and gone
{
	int k, l;
	(void) kind, (void) round;
	for (k = 0; k < TEXTURES; k++)
	{
		const qvk_image_desc d = {.name = "speed texture", .format = QVK_RGBA8, .width = 64, .height = 64, .levels = -1};
		qvk_image			 i = qvk_image_create (&d);
		for (l = 0; l < 7; l++)
			qvk_image_write (i, l, 0, (qvk_rect) {0, 0, 64 >> l, 64 >> l}, rows, 0);
		qvk_image_destroy (&i);
	}
}

static void SmallBuffers (int kind, int round)
{
	int k;
	(void) kind;
	for (k = 0; k < WRITES; k++)
		qvk_buffer_write (buffers[k % BUFFERS], (uint32_t) (k / BUFFERS) * BYTES * 2 + (uint32_t) (round & 1) * BYTES, rows + k * 4, BYTES);
}

static void LargeBuffers (int kind, int round)
{
	int k;
	(void) kind;
	for (k = 0; k < 4; k++)
		qvk_buffer_write (big, (uint32_t) k << 20, rows + round * 4, 1 << 20);
}

enum { D_SAME, D_BLOCK, D_PROGRAM, D_BIG, D_VERTICES };

static void Draws (int kind, int round)
{
	static const qvk_view	noview;
	const qvk_pass			p = {.name = "test: speed", .color = {{.image = color, .load = QVK_CLEAR}}, .depth = {.image = depth, .load = QVK_CLEAR}};
	qvk_block_test_rect		b = {.Rect = {-1.f, -1.f, -0.99f, -0.99f}};
	qvk_block_vr_triangles	t = {.Tex_ = 0};
	const qvk_state			s[3] = {{.program = QVK_TEST_RECT, .cull = QVK_CULL_NONE, .z = QVK_Z_TEST},
									{.program = QVK_TEST_RECT, .cull = QVK_CULL_NONE, .z = QVK_Z_WRITE, .flags = QVK_DEPTH_CLAMP},
									{.program = QVK_VR_TRIANGLES, .vertex = QVK_V_GFX, .cull = QVK_CULL_NONE, .z = QVK_Z_TEST, .blend = QVK_BLEND_ALPHA}};
	const qvk_range			still = qvk_upload (rows, 240);
	qvk_draw_desc			d = {.state = &s[0], .block = &b, .blocksize = sizeof (b), .count = 3};
	qvk_cmd				   *c = qvk_pass_begin (QVK_VIEWS, &p, 1);
	int						k;
	(void) round;
	if (kind >= D_BIG)
		d = (qvk_draw_desc) {.state = &s[2], .block = &t, .blocksize = sizeof (t), .count = 6, .vertices = {still}};
	qvk_set_view (c, &noview);
	for (k = 0; k < DRAWS; k++)
	{
		if (kind == D_BLOCK)
			b.Color[0] = (float) k;
		if (kind == D_PROGRAM)
			d.state = &s[k & 1];
		if (kind >= D_BIG)
			t.Params[0] = (float) k;
		if (kind == D_VERTICES)
			d.vertices[0] = qvk_upload (rows, 240);
		qvk_draw (c, &d);
	}
	qvk_pass_end (c);
}

#define SAME(name, kind)				  \
	static void name (int k, int round)	  \
	{									  \
		(void) k;						  \
		Draws (kind, round);			  \
	}
SAME (DrawsSame, D_SAME)
SAME (DrawsBlock, D_BLOCK)
SAME (DrawsProgram, D_PROGRAM)
SAME (DrawsBig, D_BIG)
SAME (DrawsVertices, D_VERTICES)
#undef SAME

static const speed_t kinds[] = {
	{"empty_frame", 1, Nothing},
	{"image_write_small", WRITES, SmallImages},
	{"image_write_one_a_frame", 1, OneImage},
	{"image_write_4mb", 4, LargeImages},
	{"texture_of_7_levels", TEXTURES, Levels},
	{"buffer_write_small", WRITES, SmallBuffers},
	{"buffer_write_1mb", 4, LargeBuffers},
	{"draw_same", DRAWS, DrawsSame},
	{"draw_new_block", DRAWS, DrawsBlock},
	{"draw_new_program", DRAWS, DrawsProgram},
	{"draw_big_block", DRAWS, DrawsBig},
	{"draw_big_block_and_vertices", DRAWS, DrawsVertices},
};

static qvk_image Image (const char *name, qvk_format f, int size, int layers, uint32_t use)
{
	const qvk_image_desc d = {.name = name, .format = f, .kind = layers > 1 ? QVK_2D_ARRAY : QVK_2D, .width = size, .height = size, .layers = layers, .use = use};
	return qvk_image_create (&d);
}

static int Up (const void *a, const void *b)
{
	const double x = *(const double *) a, y = *(const double *) b;
	return (x > y) - (x < y);
}

void vk_selftest_speed (void)
{
	const double unit = SecondsOf ();
	double		 calls[countof (kinds)][ROUNDS], all[countof (kinds)][ROUNDS], yards[countof (kinds)][ROUNDS], quickest = 1e30;
	int			 round, k, p = COM_CheckParm ("-speedonly");
	FastCores ();
	rows = (byte *) malloc (SIDE * SIDE * 4 + 4096);
	if (!rows)
		Sys_Error ("vk_selftest_speed: out of memory");
	for (k = 0; k < SIDE * SIDE * 4 + 4096; k++)
		rows[k] = (byte) (k * 7 + (k >> 9));
	atlas = Image ("speed atlas", QVK_RGBA8, SIDE, 1, 0);
	large = Image ("speed large", QVK_RGBA8, SIDE, 4, 0);
	color = Image ("speed colour", QVK_RGBA8, 256, 1, QVK_DRAWN);
	depth = Image ("speed depth", QVK_D32F_S8, 256, 1, QVK_DRAWN);
	for (k = 0; k < BUFFERS; k++)
		buffers[k] = qvk_buffer_create ("speed buffer", WRITES / BUFFERS * BYTES * 2, NULL);
	big = qvk_buffer_create ("speed big buffer", 4 << 20, NULL);

	for (k = 0; p && p + 1 < com_argc && k < (int) countof (kinds); k++)
		if (!strcmp (kinds[k].name, com_argv[p + 1]))
		{
			const double end = Sys_DoubleTime () + 5;
			for (round = 0; Sys_DoubleTime () < end; round++)
			{
				kinds[k].run (k, round % 40);
				qvk_frame_end ();
			}
		}

	for (round = -4; round < ROUNDS; round++) // (the first ones make the pipelines, the staging memory, the ring's chunks)
	{
		for (k = 0; k < (int) countof (kinds); k++)
		{
			const int frames = kinds[k].calls == 1 ? FRAMES : 1;
			double	  one = 0, whole = 0, yard = 0;
			int		  f;
			for (f = 0; f < frames; f++)
			{
				double thread, process;
				qvk_wait_idle (); // (no figure has the wait for the GPU in it)
				if (!f)
					yard = Yard ();
				process = ProcessCpu ();
				thread = ThreadCpu ();
				kinds[k].run (k, (round + 4) * frames + f);
				one += ThreadCpu () - thread;
				qvk_frame_end ();
				whole += ProcessCpu () - process;
			}
			if (round < 0)
				continue;
			yards[k][round] = yard;
			quickest = q_min (quickest, yard);
			calls[k][round] = one * unit / frames;
			all[k][round] = whole * unit / frames;
		}
	}
	for (k = 0; k < (int) countof (kinds); k++)
		for (round = 0; round < ROUNDS; round++)
		{ // as at the yardstick's best
			calls[k][round] *= quickest / yards[k][round];
			all[k][round] *= quickest / yards[k][round];
		}
	Con_SafePrintf ("speed: yardstick %.0f us; ns a call: the calls alone, the lower quarter and middle of %d rounds; with the frame's end, all threads%s\n", quickest * unit * 1e6, ROUNDS,
					vk_validating ? "; under validation: no figures of the core's" : vk_checking ? "; with the checker" : "");
	for (k = 0; k < (int) countof (kinds); k++)
	{
		const double n = 1e9 / kinds[k].calls;
		qsort (calls[k], ROUNDS, sizeof (calls[k][0]), Up);
		qsort (all[k], ROUNDS, sizeof (all[k][0]), Up);
		Con_SafePrintf ("SPEED %-28s %9.0f %9.0f   %9.0f %9.0f\n", kinds[k].name, calls[k][ROUNDS / 4] * n, calls[k][ROUNDS / 2] * n, all[k][ROUNDS / 4] * n, all[k][ROUNDS / 2] * n);
		vk_check (calls[k][0] >= 0 && all[k][0] > 0, "no time was measured for %s", kinds[k].name);
	}
	Con_SafePrintf ("speed: (%x)\n", sum);

	qvk_image_destroy (&atlas);
	qvk_image_destroy (&large);
	qvk_image_destroy (&color);
	qvk_image_destroy (&depth);
	for (k = 0; k < BUFFERS; k++)
		qvk_buffer_destroy (&buffers[k]);
	qvk_buffer_destroy (&big);
	free (rows);
	rows = NULL;
}
#endif
