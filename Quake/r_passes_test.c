// Quake/r_passes_test.c -- the passes of r_passes.c proven while hardly anybody draws into them (developer builds).
//   vr_allpasses    made-up views: one, two and four samples, one eye and two, the chain and the direct path, with and without what
//                   an effect may ask for. A triangle in every pass, each at a place of its own, read back; which hooks would draw, in
//                   order; the frustum's arithmetic. `vr_allpasses off`, `on`: -vkallpasses' stand-ins alone. `vr_allpasses gates`:
//                   from now on each eye sees a gate, whose view is its own at half the size
//   -vkallpasses    that at the first view, and from then on every pass exists in every view of the game too: what nobody wants yet, a
//                   stand-in makes, and each pass draws its triangle. r_passlist 1 prints them, vr_dump has the images
// Misc/quakevr/vulkan/allpasses.py runs both under the validation layer and compares the list with DESIGN.md, 3.
#include "q_defs.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "qvk_programs.h"
#include "r_passes_local.h"

#ifndef QVR_RELEASE

extern cvar_t vid_fsaamode;
bool vk_pipelines_patient (bool on); // vk/vk_core.h, which needs Vulkan's headers: a pipeline that is missing is waited for

// A mark: a triangle in the lower left of its cell, one of four by four over the pass's area. The scene's passes have the cells 0
// to 7 by their number, then:
enum { CELL_OIT = R_MARK_OIT, CELL_WASH, CELL_POST, CELL_DISTANCES, CELL_HALFSUN, CELL_HALFPARTICLES, CELL_UNDER, CELL_BLOOM, CELLS };
#define EYE_SHIFT 0.25f // of the second eye's marks, half a cell
#define ALL_BETWEEN ((1u << R_IN_COUNT) - 1)
#define BLOOM_PASSES 6

static const qvk_state markwrite = {.program = QVK_TEST_RECT_AT (0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_WRITE};
static const qvk_state marktest = {.program = QVK_TEST_RECT_AT (0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_TEST};
static const qvk_state markflat = {.program = QVK_TEST_RECT_AT (0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_OFF};
static const qvk_state markoit = {
	.program = QVK_TEST_RECT_AT (1), .vertex = QVK_V_NONE, .blend = QVK_BLEND_OIT, .cull = QVK_CULL_NONE, .z = QVK_Z_TEST, .stencil = QVK_ST_MARK_OIT};
static const qvk_state markghost = {
	.program = QVK_TEST_RECT_AT (1), .vertex = QVK_V_NONE, .blend = QVK_BLEND_OIT, .cull = QVK_CULL_NONE, .z = QVK_Z_WRITE, .stencil = QVK_ST_MARK_OIT};
static const qvk_state markunder = {.program = QVK_TEST_RECT_AT (0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_TEST, .stencil = QVK_ST_UNDER_MARK};
static const qvk_state clearunder = {
	.program = QVK_TEST_RECT_AT (0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_OFF, .stencil = QVK_ST_UNDER_CLEAR, .flags = QVK_NO_COLOR};
static const qvk_state readdepth = {.program = QVK_TEST_TILE_AT (1), .vertex = QVK_V_NONE, .blend = QVK_BLEND_ADD, .cull = QVK_CULL_NONE, .z = QVK_Z_TEST};
static const qvk_state readcolor = {.program = QVK_TEST_TILE_AT (0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_OFF};

static const char *const betweennames[R_IN_COUNT] = {"distances", "opaque", "halfsun", "halfparticles", "haze", "trails", "under", "temporal", "bloom"};
static const float		 white[4] = {1.f, 1.f, 1.f, 1.f}, black[4] = {0.f, 0.f, 0.f, 1.f}, everywhere[4] = {-1.f, -1.f, 1.f, 1.f};

// The stand-ins' own images, and what the last made-up view drew.
static struct
{
	qvk_image copies[2], under, bloom[BLOOM_PASSES];
	uint32_t  marks, copied[2], opaque; // bits of cells: so far; when a copy was made
} drawn;

static struct
{
	r_passtest_t play, view;
	bool		 pending, gates;
	r_targets_t	 gate[2]; // the views of what `vr_allpasses gates` makes, an eye each
	const char	*name; // of the made-up view
	int			 views, points, wrong;
	float		*pixels;
	int			 width, height, channels;
	char		 turns[512]; // the hooks whose turn it was in this pass
	qvk_image	 rate;		 // 2x2 everywhere; 0 where the device hasn't one. A density map is read before the GPU could write it: left to the headset's own tests
} test;

static void ColorOf (int cell, float out[4])
{
	const int n = cell + 1;
	out[0] = (float) (n & 3) / 3.f;
	out[1] = (float) (n >> 2) / 3.f;
	out[2] = out[3] = 1.f;
	if (cell == CELL_OIT) // (its colour goes through a root: nought and one stay)
	{
		out[0] = 0.f;
		out[1] = 1.f;
	}
}

// (stencilref: of the reverse-order particles' states alone)
static void Rect (qvk_cmd *c, const qvk_state *s, const float at[4], float z, const float color[4], const float color1[4], int count)
{
	qvk_block_test_rect b = {.Z = {z, z}, .Shift = count == 3 ? EYE_SHIFT : 0.f};
	memcpy (b.Rect, at, sizeof (b.Rect));
	memcpy (b.Color, color, sizeof (b.Color));
	memcpy (b.Color1, color1, sizeof (b.Color1));
	qvk_draw (c, &(qvk_draw_desc) {.state = s, .block = &b, .blocksize = sizeof (b), .stencilref = 0x40, .count = (uint32_t) count});
}

static void Triangle (qvk_cmd *c, const qvk_state *s, int cell, float z, const float color[4])
{
	const float x = -1.f + 0.5f * (float) (cell & 3) + 0.025f, y = -1.f + 0.5f * (float) (cell >> 2) + 0.05f;
	const float at[4] = {x, y, x + 0.2f, y + 0.35f};
	Rect (c, s, at, z, color, white, 3);
}

static void Mark (qvk_cmd *c, const qvk_state *s, int cell)
{
	float color[4];
	ColorOf (cell, color);
	Triangle (c, s, cell, 0.5f, color);
	drawn.marks |= 1u << cell;
}

static void Turn (const char *hook)
{
	q_strlcat (test.turns, " ", sizeof (test.turns));
	q_strlcat (test.turns, hook, sizeof (test.turns));
}

// The first pass's mark writes depth. Every later pass that has the depth draws a white one behind it: seen, when the depth is lost.
static void PassMark (qvk_cmd *c, const r_view_t *v, int number, int tile_reads)
{
	const float		   half[4] = {0.5f, 0.5f, 0.5f, 1.f}, green[4] = {0.f, 0.4f, 0.f, 0.f};
	if (test.turns[0] && r_passlisting)
		Con_SafePrintf ("DRAWS%s\n", test.turns);
	test.turns[0] = 0;
	switch (number)
	{
	case R_MARK_OIT:
		Triangle (c, &markoit, 0, 0.25f, white);
		Mark (c, v->wants_solid_ghost ? &markghost : &markoit, CELL_OIT);
		return;
	case R_MARK_WASH:
		Mark (c, &markflat, CELL_WASH);
		return;
	case R_MARK_POST:
		if (r_passtest->bare)
			Rect (c, &markflat, everywhere, 0.f, black, black, 6);
		Mark (c, &markflat, CELL_POST);
		return;
	default:
		break;
	}
	if (tile_reads & 1) // the finish: all that was drawn, at half its light
	{
		if (r_passtest->bare)
			Rect (c, &readcolor, everywhere, 0.f, half, black, 6);
		Mark (c, &markflat, number);
		return;
	}
	if (number)
		Triangle (c, &marktest, 0, 0.25f, white);
	if (tile_reads & 0x80) // over the first pass's mark: its depth, as green
	{
		const float x = -1.f + 0.025f, y = -1.f + 0.05f, at[4] = {x, y, x + 0.2f, y + 0.35f};
		Rect (c, &readdepth, at, 0.75f, black, green, 3);
	}
	if (v->direct && number == 2) // the weapon after the sun must still occlude a farther fragment
	{
		Mark (c, &markwrite, number);
		Triangle (c, &marktest, number, 0.25f, white);
	}
	else
		Mark (c, number ? &marktest : &markwrite, number);
}

static void Hook (const char *name)
{
	if (r_passlisting)
		Con_SafePrintf ("HOOK %s\n", name);
}

static void Own (qvk_image *i, const char *name, qvk_format format, int width, int height, int layers)
{
	const qvk_image_desc d = {.name = name, .format = format, .kind = QVK_2D_ARRAY, .width = q_max (width, 1), .height = q_max (height, 1), .layers = layers, .use = QVK_DRAWN | QVK_COPIED};
	qvk_image_ensure (i, &d);
}

static void CopyScene (const r_view_t *v, qvk_image to)
{
	qvk_cmd *c = qvk_stream_cmd (v->stream);
	int		 e;
	for (e = 0; e < v->eyes; e++)
		qvk_copy (c, to, 0, e, v->area.x, v->area.y, v->scene, 0, e, v->area);
}

static void OnePass (const r_view_t *v, const char *name, qvk_image to, qvk_load load, const float *ground, int cell, float value)
{
	const qvk_pass p = {.name = name, .color = {{.image = to, .load = load}}, .views = (uint8_t) v->eyes};
	const float	   color[4] = {value, value, value, 1.f};
	qvk_cmd		  *c = R_BeginPass (v->stream, &p, 1, v);
	if (!c)
		return;
	qvk_set_view (c, &v->set);
	if (ground)
		Rect (c, &markflat, everywhere, 0.f, ground, ground, 6);
	Triangle (c, &markflat, cell, 0.f, color);
	R_EndPass (c);
}

static void StandIn (r_view_t *v, r_between_t what)
{
	const qvk_image_desc scene = *qvk_image_info (v->scene);
	const float			 quarter[4] = {0.25f, 0.25f, 0.25f, 0.25f};
	int					 i;
	switch (what)
	{
	case R_IN_DISTANCES:
		OnePass (v, "distances", v->distances, QVK_DISCARD, quarter, CELL_DISTANCES, 0.75f);
		break;
	case R_IN_OPAQUE:
		Hook ("opaque copy");
		CopyScene (v, v->opaque);
		drawn.opaque = drawn.marks;
		break;
	case R_IN_HALFSUN:
		OnePass (v, "sun volume", v->halfsun, QVK_CLEAR, NULL, CELL_HALFSUN, 0.75f);
		break;
	case R_IN_HALFPARTICLES:
		OnePass (v, "particles (half size)", v->halfparticles, QVK_CLEAR, NULL, CELL_HALFPARTICLES, 0.75f);
		break;
	case R_IN_HAZE:
	case R_IN_TRAILS:
		i = what == R_IN_TRAILS;
		Hook (i ? "trails copy" : "haze copy");
		Own (&drawn.copies[i], i ? "test trails scene copy" : "test haze scene copy", scene.format, scene.width, scene.height, v->eyes);
		CopyScene (v, drawn.copies[i]);
		drawn.copied[i] = drawn.marks;
		break;
	case R_IN_UNDER:
	{
		const float	   color[4] = {0.75f, 0.75f, 0.75f, 1.f};
		const qvk_pass p = {.name = "particles (reverse order)", .color = {{.image = (Own (&drawn.under, "test particles under", QVK_RGBA16F, scene.width, scene.height, v->eyes), drawn.under), .load = QVK_CLEAR}},
							.depth = {.image = v->zbuffer, .load = QVK_LOAD}, .depth_readonly = true, .views = (uint8_t) v->eyes, .area = v->area};
		qvk_cmd		  *c = R_BeginPass (v->stream, &p, 1, v);
		if (!c)
			break;
		qvk_set_view (c, &v->set);
		Triangle (c, &markunder, 0, 0.25f, white); // (hidden by the first mark's depth)
		Triangle (c, &markunder, CELL_UNDER, 0.5f, color);
		Rect (c, &clearunder, everywhere, 0.f, black, black, 6);
		R_EndPass (c);
		break;
	}
	case R_IN_TEMPORAL:
		Hook ("temporal");
		break;
	case R_IN_BLOOM:
		for (i = 0; i < BLOOM_PASSES; i++)
		{
			const int level = i < 3 ? i + 1 : BLOOM_PASSES - 1 - i;
			Own (&drawn.bloom[i], i < 3 ? "test bloom down" : "test bloom up", QVK_RG11B10F, scene.width >> level, scene.height >> level, v->eyes);
			OnePass (v, i < 3 ? "bloom down" : "bloom up", drawn.bloom[i], QVK_DISCARD, quarter, CELL_BLOOM, 0.75f);
		}
		break;
	default:
		break;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What came of it.

static void Wrong (const char *what, int eye, int cell, const float *got, const float *wanted)
{
	if (test.wrong++ < 40)
		Con_SafePrintf ("ALLPASSES WRONG %s: %s, eye %d, cell %d: %.3f %.3f %.3f instead of %.3f %.3f %.3f\n", test.name, what, eye, cell, got[0], got[1], got[2], wanted[0], wanted[1], wanted[2]);
}

static bool Read (qvk_image i, int layer, bool depth)
{
	const qvk_image_desc *d = qvk_image_info (i);
	test.width = d->width;
	test.height = d->height;
	test.channels = depth ? 1 : 4;
	test.pixels = (float *) realloc (test.pixels, (size_t) d->width * (size_t) d->height * 16);
	if (!test.pixels)
		Sys_Error ("vr_allpasses: out of memory");
	if (qvk_read (i, 0, layer, (qvk_rect) {0, 0, d->width, d->height}, depth ? QVK_R32F : QVK_RGBA32F, test.pixels))
		return true;
	test.wrong++;
	return false;
}

// The pixel at a place of the cell, given in parts of the triangle's sides.
static void At (const qvk_rect *area, bool flipped, int eye, int cell, float part, float out[3])
{
	const float x = -1.f + 0.5f * (float) (cell & 3) + 0.025f + 0.2f * part + EYE_SHIFT * (float) eye, y = -1.f + 0.5f * (float) (cell >> 2) + 0.05f + 0.35f * part;
	const int	px = area->x + (int) ((x + 1.f) * 0.5f * (float) area->w), py = area->y + (int) ((y + 1.f) * 0.5f * (float) area->h);
	const float *p = test.pixels + (size_t) test.channels * ((size_t) (flipped ? test.height - 1 - py : py) * (size_t) test.width + (size_t) px);
	int			k;
	for (k = 0; k < 3; k++)
		out[k] = p[test.channels == 1 ? 0 : k];
}

static void Expect (const char *what, const qvk_rect *area, bool flipped, int eye, int cell, float part, const float wanted[3])
{
	float got[3];
	int	  k;
	At (area, flipped, eye, cell, part, got);
	test.points++;
	for (k = 0; k < 3 && fabsf (got[k] - wanted[k]) < 0.008f; k++)
		;
	if (k < 3)
		Wrong (what, eye, cell, got, wanted);
}

// Every cell: a mark of `marks` in its colour, and beside it, as in every other cell, the ground. scale: of what a finish made darker, but for its own mark.
static void ExpectMarks (const char *what, qvk_image i, int layer, int eye, const qvk_rect *area, bool flipped, uint32_t marks, const float ground[3], int volume, int finish)
{
	int cell, k;
	if (!Read (i, layer, false))
		return;
	for (cell = 0; cell < CELLS; cell++)
	{
		const float scale = finish >= 0 && cell != finish ? 0.5f : 1.f;
		float		inside[4], beside[3];
		ColorOf (cell, inside);
		if (!cell && volume)
			inside[1] += 0.2f; // (the depth, 0.5, times 0.4)
		for (k = 0; k < 3; k++)
		{
			beside[k] = ground[k] * (finish >= 0 ? 0.5f : 1.f);
			inside[k] = marks >> cell & 1 ? inside[k] * scale : beside[k];
		}
		Expect (what, area, flipped, eye, cell, 0.25f, inside);
		Expect (va ("%s, beside", what), area, flipped, eye, cell, 0.75f, beside);
	}
}

static void ExpectOne (const char *what, qvk_image i, int layer, const qvk_rect *part, int cell, float inside, float beside, bool depth)
{
	const float	   in[3] = {inside, inside, inside}, out[3] = {beside, beside, beside};
	const qvk_rect whole = {0, 0, qvk_image_info (i)->width, qvk_image_info (i)->height};
	if (!Read (i, layer, depth))
		return;
	Expect (what, part ? part : &whole, false, layer, cell, 0.25f, in);
	Expect (va ("%s, beside", what), part ? part : &whole, false, layer, cell, 0.75f, out);
}

// The reactive mark (stencil bit 4) of the scene's passes: in the marks of the cells `reactive`, and nowhere else.
static void ExpectReactive (const r_view_t *v, int e, uint32_t reactive)
{
	const qvk_image_desc *d = qvk_image_info (v->depth1x);
	byte				 *bytes = (byte *) malloc ((size_t) d->width * (size_t) d->height);
	int					  cell, i, k;
	if (!bytes)
		Sys_Error ("vr_allpasses: out of memory");
	if (!qvk_read (v->depth1x, 0, e, (qvk_rect) {0, 0, d->width, d->height}, QVK_R8UI, bytes))
	{
		test.wrong++;
		free (bytes);
		return;
	}
	test.width = d->width;
	test.height = d->height;
	test.channels = 1;
	test.pixels = (float *) realloc (test.pixels, (size_t) d->width * (size_t) d->height * sizeof (float));
	if (!test.pixels)
		Sys_Error ("vr_allpasses: out of memory");
	for (i = 0; i < d->width * d->height; i++)
		test.pixels[i] = bytes[i] & 4 ? 1.f : 0.f;
	free (bytes);
	for (cell = 0; cell < R_MARK_OIT; cell++)
	{
		float in[3], out[3] = {0.f, 0.f, 0.f};
		for (k = 0; k < 3; k++)
			in[k] = reactive >> cell & 1 ? 1.f : 0.f;
		Expect ("the reactive mark", &v->area, false, e, cell, 0.25f, in);
		Expect ("the reactive mark, beside", &v->area, false, e, cell, 0.75f, out);
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The made-up views.

#define W 256
#define H 192

// What a view asks for beside r_passtest_t's.
typedef struct
{
	uint32_t want;
	bool	 foam, late, oit, wash, motion;
	bool	 shade, rate; // half of the samples shaded; 2x2 pixels at once
	bool	 ghost;		  // a hand that writes depth in V4
	uint32_t reactive;	  // with motion: whose marks have the reactive one. Those of the passes that end between the haze's draws and the view model's
	uint32_t reactive1;	  // with one sample: a pass more (depth read); and V5u clears the bits that it shares, after the haze when that is late
} ask_t;

static const char *Asked (const ask_t *a) { return va ("%s%s%s%s", a->motion ? " motion" : "", a->shade ? " shade" : "", a->rate && test.rate.id ? " rate" : "", a->ghost ? " ghost" : ""); }

static void Begin (r_view_t *v, r_passtest_t *t, int samples, int eyes, bool direct, const ask_t *a, const char *name)
{
	int e, k;
	*v = (r_view_t) {.kind = R_VIEW_STILL, .eyes = eyes, .samples = samples, .direct = direct, .stream = direct ? QVK_EYES : QVK_VIEWS, .width = 192, .height = 160, .area = {32, 16, 192, 160}};
	for (e = 0; e < 2; e++)
		for (k = 0; k < 4; k++)
			v->viewproj[e][k * 5] = 1.f;
	t->bare = true;
	t->between = StandIn;
	t->mark = PassMark;
	t->turn = Turn;
	if (a->rate)
		v->rate = test.rate;
	v->wants_solid_ghost = a->ghost;
	vid_fsaamode.value = a->shade ? 0.5f : 0.f;
	test.turns[0] = 0;
	memset (&drawn.marks, 0, sizeof (drawn) - offsetof (__typeof__ (drawn), marks));
	test.name = name;
	test.views++;
	r_passtest = t;
}

static void Case (int samples, int eyes, const char *kind, const r_passtest_t *t, const char *more)
{
	char names[256] = "", asked[64];
	int	 i;
	q_strlcpy (asked, more, sizeof (asked)); // (va's own memory comes round again below)
	more = asked;
	for (i = 0; i < R_IN_COUNT; i++)
		if (t->want >> i & 1)
			q_strlcat (names, va (" %s", betweennames[i]), sizeof (names));
	Con_SafePrintf ("ALLPASSES case %s samples %d eyes %d%s%s%s%s%s%s\n", kind, samples, eyes, more, t->foam ? " foam" : "", t->late ? " late" : "", t->oit ? " oit" : "", t->wash ? " wash" : "", names);
}

static void TryChain (int samples, int eyes, const ask_t *a)
{
	const uint32_t want = a->want, reactive = samples == 1 ? a->reactive1 : a->reactive;
	const bool	   foam = a->foam, late = a->late, oit = a->oit, wash = a->wash, motion = a->motion;
	r_passtest_t   t = {.want = want, .foam = foam, .late = late, .oit = oit, .wash = wash};
	r_targets_t	 targets = {0};
	r_view_t	 v;
	qvk_image	 eyesout = {0}, window = {0};
	char		 name[128];
	int			 e;

	q_snprintf (name, sizeof (name), "chain, samples %d, eyes %d, want %x%s%s%s%s%s", samples, eyes, want, foam ? " foam" : "", late ? " late" : "", oit ? " oit" : "", wash ? " wash" : "", Asked (a));
	Begin (&v, &t, samples, eyes, false, a, name);
	Case (samples, eyes, "chain", &t, Asked (a));
	Own (&eyesout, "test eyes", QVK_RGBA8, 200, 150, 2);
	R_ViewTargets (&v, &targets, W, H, QVK_RGBA8, motion ? R_TARGET_MOTION : 0);
	R_PassListPrint (true);
	R_DrawView (&v);
	v.output = eyesout;
	v.layer = eyes == 1 ? 1 : 0;
	R_DrawPost (&v, QVK_EYES, NULL);
	if (eyes == 1)
	{
		Own (&window, "test window", QVK_RGBA8, 200, 150, 1);
		v.output = window;
		v.layer = 0;
		R_DrawPost (&v, QVK_WINDOW, &(qvk_rect) {8, 12, 160, 120});
	}
	R_PassListPrint (false);

	for (e = 0; e < eyes; e++)
	{
		const uint32_t scene = drawn.marks & ~(1u << CELL_POST);
		const qvk_rect whole = {0, 0, 200, 150};
		ExpectMarks ("the scene", v.composite, e, e, &v.area, false, scene, r_clearvalue, false, -1);
		ExpectMarks ("the eyes' post pass", eyesout, eyes == 1 ? 1 : e, e, &whole, true, 1u << CELL_POST, black, false, -1);
		if (want >> R_IN_OPAQUE & 1)
			ExpectMarks ("the opaque copy", v.opaque, e, e, &v.area, false, drawn.opaque, r_clearvalue, false, -1);
		if (want >> R_IN_HAZE & 1)
			ExpectMarks ("the haze's copy", drawn.copies[0], e, e, &v.area, false, drawn.copied[0], r_clearvalue, false, -1);
		if (want >> R_IN_TRAILS & 1)
			ExpectMarks ("the trails' copy", drawn.copies[1], e, e, &v.area, false, drawn.copied[1], r_clearvalue, false, -1);
		if (foam || late || want >> R_IN_DISTANCES & 1)
			ExpectOne ("the distances", v.distances, e, NULL, CELL_DISTANCES, 0.75f, 0.25f, true);
		if (want >> R_IN_HALFSUN & 1)
			ExpectOne ("the half-size sun volume", v.halfsun, e, NULL, CELL_HALFSUN, 0.75f, 0.f, false);
		if (want >> R_IN_HALFPARTICLES & 1)
			ExpectOne ("the half-size particles", v.halfparticles, e, NULL, CELL_HALFPARTICLES, 0.75f, 0.f, false);
		if (want >> R_IN_UNDER & 1 && samples == 1)
		{
			ExpectOne ("the reverse-order particles", drawn.under, e, &v.area, CELL_UNDER, 0.75f, 0.f, false);
			ExpectOne ("the reverse-order particles, behind", drawn.under, e, &v.area, 0, 0.f, 0.f, false);
		}
		if (want >> R_IN_BLOOM & 1)
			ExpectOne ("the last bloom pass", drawn.bloom[BLOOM_PASSES - 1], e, NULL, CELL_BLOOM, 0.75f, 0.25f, false);
		if (samples == 1 && !qvk_device ()->tiler)
			ExpectOne ("the depth", v.zbuffer, e, &v.area, 0, 0.5f, 0.f, true);
		if (samples > 1 && motion)
			ExpectOne ("the resolved depth", v.depth1x, e, &v.area, 0, 0.5f, 0.f, true);
		if (motion)
		{
			ExpectOne ("the motion, cleared", v.motion, e, &v.area, 0, 0.f, 0.f, false);
			ExpectReactive (&v, e, reactive);
			if (oit)
				ExpectOne ("the depth that V4 writes", v.depth1x, e, &v.area, CELL_OIT, a->ghost ? 0.5f : 0.f, 0.f, true);
		}
		if (oit && samples == 1)
		{
			ExpectOne ("the OIT's reveal, kept behind", v.reveal, e, &v.area, 0, 1.f, 1.f, true);
			ExpectOne ("the OIT's reveal", v.reveal, e, &v.area, CELL_OIT, 0.f, 1.f, true);
		}
	}
	if (eyes == 1)
		ExpectMarks ("the window's post pass", window, 0, 0, &(qvk_rect) {8, 12, 160, 120}, false, 1u << CELL_POST, black, false, -1);
	r_passtest = NULL;
	R_FreeTargets (&targets);
	qvk_image_destroy (&eyesout);
	if (window.id)
		qvk_image_destroy (&window);
}

// Everything is asked for each time: a direct view is one pass whatever is wanted.
static void TryDirect (int samples, int eyes, bool volume, bool finish, bool tile, const ask_t *a)
{
	r_passtest_t t = {.want = ALL_BETWEEN & ~(volume ? 0u : 1u << R_IN_HALFSUN), .foam = true, .late = true, .oit = true, .wash = true};
	r_targets_t	 targets = {0};
	r_view_t	 v;
	qvk_image	 out = {0};
	char		 name[128];
	int			 e;

	q_snprintf (name, sizeof (name), "direct, samples %d, eyes %d%s%s%s%s", samples, eyes, volume ? " volume" : "", finish ? " finish" : "", tile ? " tile" : "", Asked (a));
	Begin (&v, &t, samples, eyes, true, a, name);
	Case (samples, eyes, "direct", &t, va ("%s%s%s", finish ? " finish" : "", tile ? " tile" : "", Asked (a)));
	{
		const qvk_image_desc d = {.name = "test output", .format = QVK_RGBA8, .kind = QVK_2D_ARRAY, .width = W, .height = H, .layers = 2, .use = QVK_DRAWN | QVK_COPIED | QVK_TILE_READ};
		qvk_image_ensure (&out, &d);
	}
	v.output = out;
	v.layer = eyes == 1 ? 1 : 0;
	v.finish = finish;
	R_ViewTargets (&v, &targets, W, H, QVK_RGBA8, tile ? R_TARGET_TILE : 0);
	R_PassListPrint (true);
	R_DrawView (&v);
	R_PassListPrint (false);
	for (e = 0; e < eyes; e++)
	{
		const bool several = samples > 1;
		ExpectMarks ("the output", out, v.layer + e, e, &v.area, true, drawn.marks, r_clearvalue, volume && !several, finish && !several ? (volume ? 3 : 1) : -1);
	}
	r_passtest = NULL;
	R_FreeTargets (&targets);
	qvk_image_destroy (&out);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The frustum.

typedef struct { float left, right, down, up; } fov_t; // tangents
static const fov_t fovs[4][2] = {
	{{-1.f, 1.f, -1.f, 1.f}, {-1.f, 1.f, -1.f, 1.f}},
	{{-1.38f, 0.84f, -1.43f, 0.97f}, {-0.84f, 1.38f, -1.43f, 0.97f}}, // a Quest 3's
	{{-1.1f, 0.7f, -1.f, 1.2f}, {-0.75f, 1.2f, -1.1f, 1.15f}},
	{{-0.4f, 1.9f, -0.5f, 0.6f}, {-1.9f, 0.4f, -0.6f, 0.5f}}};
static const float aheads[5] = {0.5f, 4.f, 64.f, 1000.f, 16000.f};

static void Projection (const fov_t *f, float m[16]) // R_FrustumMatrix, with a middle of its own
{
	const float w = f->right - f->left, h = f->up - f->down, n = 0.5f, z = 16384.f;
	memset (m, 0, 16 * sizeof (float));
	m[0 * 4 + 0] = -(f->right + f->left) / w;
	m[0 * 4 + 1] = -(f->up + f->down) / h;
	m[0 * 4 + 2] = -n / (z - n);
	m[0 * 4 + 3] = 1.f;
	m[1 * 4 + 0] = -2.f / w;
	m[2 * 4 + 1] = 2.f / h;
	m[3 * 4 + 2] = z * n / (z - n);
}

static void Point (const vec3_t origin, vec3_t axes[3], float ahead, float right, float up, vec3_t out)
{
	int i;
	for (i = 0; i < 3; i++)
		out[i] = origin[i] + ahead * (axes[0][i] + right * axes[1][i] + up * axes[2][i]);
}

static float Inside (const r_view_t *v, const vec3_t p) // the least distance to a plane
{
	float least = 1e9f;
	int	  k;
	for (k = 0; k < 4; k++)
		least = q_min (least, DotProduct (v->frustum[k], p) - v->frustum[k][3]);
	return least;
}

static void EyeMatrix (vec3_t origin, vec3_t axes[3], const fov_t *f, float out[16])
{
	float view[16] = {0};
	int	  i, a;
	for (a = 0; a < 3; a++)
	{
		const float sign = a == 1 ? -1.f : 1.f;
		for (i = 0; i < 3; i++)
			view[i * 4 + a] = sign * axes[a][i];
		view[3 * 4 + a] = -sign * DotProduct (axes[a], origin);
	}
	view[15] = 1.f;
	Projection (f, out);
	MatrixMultiply (out, view, 0);
}

static void TryFrustum (int *points, int *wrong)
{
	int				   pose, f, e, corner, d, k;
	for (pose = 0; pose < 12; pose++)
		for (f = 0; f < 4; f++)
		{
			const vec3_t head = {(float) (pose * 173 % 4001 - 2000), (float) (pose * 911 % 3001 - 1500), (float) (pose * 77 % 800 - 400)};
			r_view_t	 v = {.eyes = 2}, one;
			vec3_t		 axes[2][3], p;
			for (e = 0; e < 2; e++)
			{
				const float side = e ? 1.f : -1.f, cant = side * -5.f * (float) (pose % 3); // canted displays, a rolled head
				vec3_t		angles = {(float) (pose * 37 % 160 - 80), (float) (pose * 61 % 360) + cant, (float) (pose * 23 % 60 - 30)};
				AngleVectors (angles, axes[e][0], axes[e][1], axes[e][2]);
				VectorMA (head, side * (1.f + 0.4f * (float) (pose % 5)), axes[0][1], v.origin[e]);
				VectorMA (v.origin[e], side * 0.3f * (float) (pose % 2), axes[0][0], v.origin[e]);
				EyeMatrix (v.origin[e], axes[e], &fovs[f][e], v.viewproj[e]);
			}
			if (!R_ViewFrustum (&v))
			{
				(*wrong)++;
				Con_SafePrintf ("ALLPASSES WRONG frustum: pose %d, fov %d: none was found\n", pose, f);
				continue;
			}
			for (e = 0; e < 2; e++)
				for (corner = 0; corner < 4; corner++)
					for (d = 0; d < 5; d++)
					{
						const fov_t *o = &fovs[f][e];
						Point (v.origin[e], axes[e], aheads[d], corner & 1 ? o->right : o->left, corner & 2 ? o->up : o->down, p);
						(*points)++;
						if (Inside (&v, p) < -1e-5f * aheads[d] - 1e-3f)
						{
							(*wrong)++;
							Con_SafePrintf ("ALLPASSES WRONG frustum: pose %d, fov %d, eye %d, corner %d, %.1f ahead: %.4f outside\n", pose, f, e, corner, aheads[d], -Inside (&v, p));
						}
					}
			// It isn't simply everything: what is well beside the widest eye is out.
			for (k = 0; k < 4; k++)
			{
				const float wide[4][2] = {{6.f, 0.f}, {-6.f, 0.f}, {0.f, 5.f}, {0.f, -5.f}};
				Point (v.middle, v.axes, 1000.f, wide[k][0], wide[k][1], p);
				(*points)++;
				if (Inside (&v, p) >= 0.f)
				{
					(*wrong)++;
					Con_SafePrintf ("ALLPASSES WRONG frustum: pose %d, fov %d: a point well outside on side %d is in it\n", pose, f, k);
				}
			}
			// One eye: its corners lie on two planes each, and inside of the others.
			for (e = 0; e < 2; e++)
			{
				one = (r_view_t) {.eyes = 1};
				VectorCopy (v.origin[e], one.origin[0]);
				memcpy (one.viewproj[0], v.viewproj[e], sizeof (one.viewproj[0]));
				if (!R_ViewFrustum (&one))
					(*wrong)++;
				for (corner = 0; corner < 4; corner++)
				{
					const fov_t *o = &fovs[f][e];
					int			 on = 0;
					Point (v.origin[e], axes[e], 100.f, corner & 1 ? o->right : o->left, corner & 2 ? o->up : o->down, p);
					for (k = 0; k < 4; k++)
						on += fabsf (DotProduct (one.frustum[k], p) - one.frustum[k][3]) < 0.02f;
					(*points)++;
					if (on != 2 || Inside (&one, p) < -0.02f)
					{
						(*wrong)++;
						Con_SafePrintf ("ALLPASSES WRONG frustum: pose %d, fov %d, eye %d alone, corner %d: on %d planes\n", pose, f, e, corner, on);
					}
				}
			}
		}
	{ // Two eyes that look away from each other have none.
		r_view_t v = {.eyes = 2};
		vec3_t	 axes[3];
		for (e = 0; e < 2; e++)
		{
			vec3_t angles = {0.f, e ? 170.f : 0.f, 0.f};
			AngleVectors (angles, axes[0], axes[1], axes[2]);
			EyeMatrix (v.origin[e], axes, &fovs[0][0], v.viewproj[e]);
		}
		(*points)++;
		if (R_ViewFrustum (&v))
		{
			(*wrong)++;
			Con_SafePrintf ("ALLPASSES WRONG frustum: one was found for eyes that look away from each other\n");
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static void Run (void)
{
	const qvk_caps *caps = qvk_device ();
	// (Of the marks between: 1 is the effects' up to the haze or the liquids', then one a split.)
	const ask_t asks[8] = {
		{.shade = true},
		{.oit = true, .rate = true},
		{.foam = true},
		{.want = 1u << R_IN_DISTANCES | 1u << R_IN_HALFSUN, .foam = true, .shade = true},
		{.want = 1u << R_IN_HAZE, .oit = true, .motion = true, .ghost = true},
		{.want = ALL_BETWEEN & ~(1u << R_IN_BLOOM), .oit = true, .wash = true, .motion = true, .shade = true, .reactive = 1u << 2, .reactive1 = 1u << 2 | 1u << 3 | 1u << 4},
		{.want = ALL_BETWEEN, .foam = true, .late = true, .oit = true, .wash = true, .rate = true},
		{.want = ALL_BETWEEN, .foam = true, .late = true, .oit = true, .wash = true, .motion = true, .reactive = 1u << 3 | 1u << 4, .reactive1 = 1u << 5}};
	const float		mode = vid_fsaamode.value;
	int				samples, eyes, k, frustumpoints = 0, frustumwrong = 0;
	const r_passtest_t *was = r_passtest;

	test.views = test.points = test.wrong = 0;
	if (!R_TestPostInputs () || !R_TestClusterSelection () || !R_TestAliasOIT ())
	{
		Con_SafePrintf ("ALLPASSES WRONG per-view post, cluster or alias OIT inputs\n");
		test.wrong++;
	}
	if (caps->foveation && !caps->tiler)
	{
		const qvk_image_desc d = {.name = "test rate", .format = QVK_R8UI, .width = 16, .height = 16, .use = QVK_DRAWN | QVK_RATE};
		byte				 texels[16 * 16];
		memset (texels, 5, sizeof (texels)); // 2x2
		test.rate = qvk_image_create (&d);
		qvk_image_write (test.rate, 0, 0, (qvk_rect) {0, 0, 16, 16}, texels, 16);
	}
	vk_pipelines_patient (true);
	for (samples = 1; samples <= 4; samples *= 2)
	{
		if (samples > caps->max_samples)
		{
			Con_SafePrintf ("ALLPASSES samples %d: this device hasn't\n", samples);
			continue;
		}
		for (eyes = 1; eyes <= 2; eyes++)
		{
			if (eyes > 1 && !caps->multiview)
			{
				Con_SafePrintf ("ALLPASSES eyes 2: this device can't\n");
				continue;
			}
			for (k = 0; k < (int) countof (asks); k++)
				TryChain (samples, eyes, &asks[k]);
			for (k = 0; k < 6; k++) // (the tile form is there for the finish alone)
				TryDirect (samples, eyes, k & 1, k >= 2, k >= 4, &(ask_t) {.shade = k == 0 || k == 3, .rate = k == 1 || k == 2 || k == 5});
		}
	}
	vk_pipelines_patient (test.play.mark != NULL);
	R_FreeSideTargets ();
	if (test.rate.id)
		qvk_image_destroy (&test.rate);
	vid_fsaamode.value = mode;
	r_passtest = was;
	TryFrustum (&frustumpoints, &frustumwrong);
	Con_SafePrintf ("ALLPASSES %s: %d views, %d points, %d wrong; frustum: %d points, %d wrong\n", test.wrong || frustumwrong ? "FAILED" : "OK", test.views, test.points, test.wrong, frustumpoints, frustumwrong);
}

void R_PassesTestFrame (void)
{
	if (!test.pending)
		return;
	test.pending = false;
	Run ();
}

// VR_PortalViews asks first (vr/vr_portals_view.cpp).
int R_PassesTestGates (const r_view_t *of, r_view_t *out, int max)
{
	int				   i;
	if (!test.gates || of->kind != R_VIEW_EYE || max < of->eyes)
		return 0;
	for (i = 0; i < of->eyes; i++)
	{
		r_view_t *v = &out[i];
		const int e = of->eyes == 2 ? i : of->eye;
		*v = (r_view_t) {.kind = R_VIEW_PORTAL, .eyes = 1, .eye = e, .samples = of->samples, .width = of->width / 2, .height = of->height / 2, .stream = QVK_VIEWS};
		v->area = (qvk_rect) {0, 0, v->width, v->height};
		memcpy (v->viewproj[0], of->viewproj[i], sizeof (v->viewproj[0]));
		memcpy (v->origin[0], of->origin[i], sizeof (v->origin[0]));
		memcpy (v->middle, of->middle, sizeof (v->middle));
		memcpy (v->axes, of->axes, sizeof (v->axes));
		R_ViewFrustum (v);
		R_ViewTargets (v, &test.gate[e], v->width, v->height, QVK_RGBA8, 0);
	}
	return of->eyes;
}

static void AllPasses_f (void)
{
	if (Cmd_Argc () > 1 && !strcmp (Cmd_Argv (1), "gates"))
		test.gates = !test.gates;
	else if (Cmd_Argc () > 1 && !strcmp (Cmd_Argv (1), "off"))
		r_passtest = NULL;
	else if (Cmd_Argc () > 1)
		r_passtest = test.play.mark ? &test.play : NULL;
	else
		test.pending = true;
}

void R_PassesTestInit (void)
{
	Cmd_AddCommand ("vr_allpasses", AllPasses_f);
	if (!COM_CheckParm ("-vkallpasses"))
		return;
	test.pending = true;
	test.play = (r_passtest_t) {.want = ALL_BETWEEN, .foam = true, .late = true, .oit = true, .wash = true, .between = StandIn, .mark = PassMark};
	r_passtest = &test.play;
	vk_pipelines_patient (true);
}

#else

void R_PassesTestInit (void) {}
void R_PassesTestFrame (void) {}
int R_PassesTestGates (const r_view_t *of, r_view_t *out, int max) { (void) of, (void) out, (void) max; return 0; }

#endif
