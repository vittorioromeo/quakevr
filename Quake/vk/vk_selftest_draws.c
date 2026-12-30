// Quake/vk/vk_selftest_draws.c -- `-vkselftest draws`: passes, states, vertices, textures and dispatches against pictures that the CPU
// computes. Most of it is one random pass after another, drawn by the core and by the small renderer below; the rest has a part each.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_pack.h"
#include "qvk_programs.h"
#include <math.h>

#if VK_DEVELOPER
#define W		 24
#define H		 20
#define TARGETS	 3
#define PASSES	 500
#define DRAWS	 14
#define SPEEDS	 10000
#define PIXELS	 (W * H)

typedef qvk_block_test_rect rect_t; // all of the rectangles' programs have it

typedef struct {
	double	c[TARGETS][4], e[TARGETS][4]; // value and what it may be off
	double	z;
	uint8_t stencil;
} pixel_t;

typedef struct { // a pass on the CPU
	pixel_t	   p[2][PIXELS];
	int		   views, targets, samples;
	bool	   depth, stencil, readonly;
	qvk_format format;
	qvk_rect   area, viewport;
	int		   stencildefault;
	double	   unit; // a step of the polygon offset: of 16 bits it shows, of the others only the order matters
} model_t;

typedef struct { // a draw as both of them get it
	qvk_state  s;
	rect_t	   b;
	int		   x0, y0, x1, y1, shift; // pixels
	int		   cut[3];
	bool	   turned; // its corners go round the other way
	qvk_rect   scissor;
	uint8_t	   stencilref;
	qvk_zrange zrange;
	int		   offset;
	double	   z;
	int		   reads; // -1: a colour; else test_tile's READS
} test_t;

static uint64_t	  seed;
static bool		  quiet, maps; // a replay: the comparisons say nothing; they draw the pixels that differ
static model_t	  model, before;
static uint32_t	  pictures, drawn, middles; // middles: reads in the middle of a pass
static uint32_t	  effect[8][32]; // pixels that a draw with this value of a state changed
static qvk_view	  noview;
static qvk_format depthformats[] = {QVK_FMT_NONE, QVK_D32F_S8, QVK_D24_S8, QVK_D16, QVK_D32F};
enum { E_BLEND, E_Z, E_STENCIL, E_CULL, E_TOPOLOGY, E_FLAG, E_PLANE, E_RANGE };

static uint32_t Random (void)
{
	seed ^= seed << 13;
	seed ^= seed >> 7;
	seed ^= seed << 17;
	return (uint32_t) (seed >> 16);
}

static uint32_t Below (uint32_t n) { return Random () % n; }
static int		Between (int a, int b) { return a + (int) Below ((uint32_t) (b - a + 1)); }
static float	Unit (void) { return (float) Below (256) / 255.f; }

static qvk_image Target (const char *name, qvk_format f, int w, int h, int layers, int samples, uint32_t use)
{
	const qvk_image_desc d = {.name = name, .format = f, .kind = layers > 1 ? QVK_2D_ARRAY : QVK_2D, .width = w, .height = h, .layers = layers, .samples = samples, .use = QVK_DRAWN | use};
	return qvk_image_create (&d);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The CPU's side: what GL and qvk.h say that a state does, written without a look at the core's tables.

static bool DepthPasses (int z, double mine, double there, double e)
{
	switch (z)
	{
	case QVK_Z_TEST:
	case QVK_Z_WRITE:
		return mine > there - e;
	case QVK_Z_BEHIND:
		return mine < there - e;
	case QVK_Z_NEARER:
		return mine > there + e;
	case QVK_Z_EQUAL:
		return fabs (mine - there) < e;
	default:
		return true;
	}
}

static bool StencilPasses (int st, int there, int reference)
{
	switch (st)
	{
	case QVK_ST_ON_SKY:
		return (there & 1) != 0;
	case QVK_ST_ON_OIT:
		return (there & 2) != 0;
	case QVK_ST_ONCE:
		return !(there & 0x80);
	case QVK_ST_UNDER_SKIP:
	case QVK_ST_UNDER_MARK:
		return (there & 0x7C) != (reference & 0x7C);
	case QVK_ST_WASH:
		return !there;
	default:
		return true;
	}
}

static int StencilAfter (int st, int there, int reference)
{
	switch (st)
	{
	case QVK_ST_MARK_SKY:
		return there | 1;
	case QVK_ST_MARK_OIT:
		return there | 2;
	case QVK_ST_MARK_REACTIVE:
		return there | 4;
	case QVK_ST_ONCE:
		return there | 0x80;
	case QVK_ST_ONCE_CLEAR:
		return there & ~0x80;
	case QVK_ST_UNDER_MARK:
		return (there & ~0x7C) | (reference & 0x7C);
	case QVK_ST_UNDER_CLEAR:
		return there & ~0x7C;
	case QVK_ST_WASH:
		return there + 1;
	default:
		return there;
	}
}

// One target's blending; e: how far the value there may be off, and then the result.
static void Blend (int blend, int target, bool half, const double s[4], double d[4], double e[4])
{
	double out[4], off[4];
	int	   k;
	for (k = 0; k < 4; k++)
	{
		const double S = s[k], D = d[k], sa = s[3], da = d[3];
		double		 v = S, dD = 0, dA = 0; // the result, and how it goes with D and with the alpha there
		if (blend == QVK_BLEND_OIT && target < 2)
		{
			v = target ? D * (1 - S) : S + D;
			dD = target ? 1 - S : 1;
		}
		else if (!target)
			switch (blend)
			{
			case QVK_BLEND_ALPHA:
				v = S * sa + D * (1 - sa), dD = 1 - sa;
				break;
			case QVK_BLEND_CANVAS:
				v = S * (k == 3 ? 1 : sa) + D * (1 - sa), dD = 1 - sa;
				break;
			case QVK_BLEND_PREMUL:
				v = S + D * (1 - sa), dD = 1 - sa;
				break;
			case QVK_BLEND_ADD:
				v = S + D, dD = 1;
				break;
			case QVK_BLEND_ALPHA_ADD:
				v = S * sa + D, dD = 1;
				break;
			case QVK_BLEND_MUL:
				v = D * S, dD = S;
				break;
			case QVK_BLEND_MOD:
				v = S * D + D * (1 - sa), dD = S + 1 - sa;
				break;
			case QVK_BLEND_MOD2X:
				v = 2 * S * D, dD = 2 * S;
				break;
			case QVK_BLEND_UNDER:
				v = S * (1 - da) + D, dD = 1, dA = -S;
				break;
			case QVK_BLEND_REVSUB:
				v = D - S, dD = 1;
				break;
			case QVK_BLEND_MIN:
				v = S < D ? S : D, dD = 1;
				break;
			case QVK_BLEND_MAX:
				v = S > D ? S : D, dD = 1;
				break;
			default:
				break;
			}
		out[k] = v;
		off[k] = fabs (dD) * e[k] + fabs (dA) * e[3];
		if (half) // (the source is rounded to the target's 16 bits before 1 - it is taken)
			off[k] += (fabs (D) * q_max (fabs (S), fabs (sa)) + fabs (S * sa)) / 1000;
	}
	memcpy (d, out, sizeof (out));
	memcpy (e, off, sizeof (off));
}

static void Stored (qvk_format f, double v[4], double e[4]) // what a format makes of it
{
	int k;
	for (k = 0; k < 4; k++)
		if (f == QVK_RGBA8)
		{
			v[k] = CLAMP (0.0, v[k], 1.0);
			e[k] += 1.6 / 255; // (lavapipe blends in 8 bits, each product rounded)
		}
		else
			e[k] += fabs (v[k]) / 1000 + 1e-6;
}

static qvk_format FormatOf (const model_t *m, int target) { return target ? QVK_RGBA16F : m->format; }

static bool Inside (qvk_rect r, int x, int y) { return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h; }

static void DrawModel (model_t *m, const test_t *t)
{
	const qvk_state *s = &t->s;
	const int		 st = !m->stencil ? QVK_ST_OFF : s->stencil ? s->stencil : m->stencildefault;
	const bool		 clockwise = t->turned; // seen with y up: GL's front
	const int		 lift = t->offset + s->offset;
	const double	 nearest = t->zrange == QVK_RANGE_FULL ? 0 : t->zrange == QVK_RANGE_VIEWMODEL ? 0.7 : 1;
	double			 z = t->z;
	int				 v, x, y, k, i;
	uint32_t		 changed = 0;
	if (s->topology != QVK_LINES && ((s->cull == QVK_CULL_BACK && !clockwise) || (s->cull == QVK_CULL_FRONT && clockwise)))
		return;
	if (!(s->flags & QVK_DEPTH_CLAMP) && (z < 0 || z > 1))
		return;
	z = nearest + CLAMP (0.0, z, 1.0) * (1 - nearest) - lift * m->unit;
	if (m->samples > 1 && s->flags & QVK_COVERAGE && t->b.Color[3] < 0.5f) // no sample at all
		return;
	for (v = 0; v < m->views; v++)
		for (y = t->y0; y < t->y1; y++)
			for (x = t->x0 + v * t->shift; x < t->x1 + v * t->shift; x++)
			{
				pixel_t *p;
				double	 out[TARGETS][4];
				bool	 any = false;
				if (!Inside (m->area, x, y) || !Inside (m->viewport, x, y) || (t->scissor.w && !Inside (t->scissor, x, y)))
					continue;
				if ((s->planes & 1 && x - v * t->shift < t->cut[0]) || (s->planes & 2 && y < t->cut[1]) || (s->planes & 4 && x - v * t->shift >= t->cut[2]))
					continue;
				p = &m->p[v][y * W + x];
				if (!StencilPasses (st, p->stencil, t->stencilref) || (m->depth && !DepthPasses (s->z, z, p->z, m->unit / 4)))
					continue;
				for (k = 0; k < 4; k++)
				{
					out[0][k] = t->b.Color[k] + v * t->b.Second[k];
					out[1][k] = t->b.Color1[k];
					out[2][k] = t->b.Color2[k];
					if (t->reads >= 0)
						out[0][k] = (t->reads != 1 ? before.p[v][y * W + x].c[0][k] * t->b.Color[k] : 0) + (t->reads != 0 ? before.p[v][y * W + x].z * t->b.Color1[k] : 0);
				}
				if (vk_caps.alpha_to_one && m->samples > 1 && s->flags & QVK_COVERAGE)
					out[0][3] = out[1][3] = out[2][3] = 1;
				i = StencilAfter (st, p->stencil, t->stencilref);
				any |= i != p->stencil;
				p->stencil = (uint8_t) i;
				if (m->depth && !m->readonly && (s->z == QVK_Z_WRITE || s->z == QVK_Z_ALWAYS_WRITE))
				{
					any |= p->z != z;
					p->z = z;
				}
				if (s->flags & QVK_NO_COLOR)
				{
					changed += any;
					continue;
				}
				for (i = 0; i < m->targets; i++)
				{
					double d[4], e[4];
					if (i && !(s->flags & QVK_MOTION) && !(i == 1 && s->blend == QVK_BLEND_OIT))
						continue;
					if (FormatOf (m, i) == QVK_RGBA8)
						for (k = 0; k < 4; k++)
							out[i][k] = CLAMP (0.0, out[i][k], 1.0);
					memcpy (d, p->c[i], sizeof (d));
					memcpy (e, p->e[i], sizeof (e));
					Blend (s->blend, i, FormatOf (m, i) == QVK_RGBA16F, out[i], d, e);
					if (t->reads >= 0)
						for (k = 0; k < 4; k++)
							e[k] += 2 * (before.p[v][y * W + x].e[0][k] + 1e-5); // (its source isn't exact either; no blend takes it more than twice)
					Stored (FormatOf (m, i), d, e);
					for (k = 0; k < 4; k++)
						if (i || !(s->flags & (QVK_ONLY_RGB | QVK_ONLY_A)) || s->flags & QVK_ONLY_R << k)
						{
							any |= fabs (p->c[i][k] - d[k]) > 0.01;
							p->c[i][k] = d[k];
							p->e[i][k] = e[k];
						}
				}
				changed += any;
			}
	effect[E_BLEND][s->blend] += changed;
	effect[E_Z][s->z] += m->depth ? changed : 0;
	effect[E_STENCIL][st] += changed;
	effect[E_CULL][s->cull] += changed;
	effect[E_TOPOLOGY][s->topology] += changed;
	effect[E_RANGE][t->zrange] += changed;
	for (k = 0; k < 11; k++)
		if (s->flags >> k & 1)
			effect[E_FLAG][k] += changed;
	for (k = 0; k < 3; k++)
		if (s->planes >> k & 1)
			effect[E_PLANE][k] += changed;
}

static void ClearModel (model_t *m, int target, qvk_rect r, const float v[4])
{
	int k, x, y, i;
	for (k = 0; k < m->views; k++)
		for (y = 0; y < H; y++)
			for (x = 0; x < W; x++)
			{
				pixel_t *p = &m->p[k][y * W + x];
				if (!Inside (r, x, y) || !Inside (m->area, x, y))
					continue;
				if (target < TARGETS)
				{
					for (i = 0; i < 4; i++)
						p->c[target][i] = v[i], p->e[target][i] = 0;
					Stored (FormatOf (m, target), p->c[target], p->e[target]);
				}
				else
				{
					if (!m->readonly)
						p->z = v[0];
					p->stencil = (uint8_t) v[1];
				}
			}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The same draw for the core.

static void DrawIt (qvk_cmd *c, const model_t *m, test_t *t)
{
	const qvk_rect *v = &m->viewport;
	qvk_draw_desc	d = {.state = &t->s, .block = &t->b, .blocksize = sizeof (t->b), .count = 6, .scissor = t->scissor, .stencilref = t->stencilref, .zrange = t->zrange, .offset = (float) t->offset};
	const float		x0 = (float) (t->x0 - v->x) / v->w * 2 - 1, x1 = (float) (t->x1 - v->x) / v->w * 2 - 1;
	const float		y0 = (float) (t->y0 - v->y) / v->h * 2 - 1, y1 = (float) (t->y1 - v->y) / v->h * 2 - 1;
	t->b.Rect[0] = t->turned ? x1 : x0;
	t->b.Rect[1] = y0;
	t->b.Rect[2] = t->turned ? x0 : x1;
	t->b.Rect[3] = y1;
	t->b.Z[0] = t->b.Z[1] = (float) t->z;
	t->b.Shift = (float) t->shift / v->w * 2;
	t->b.Cut[0] = (float) (t->cut[0] - v->x) / v->w * 2 - 1;
	t->b.Cut[1] = (float) (t->cut[1] - v->y) / v->h * 2 - 1;
	t->b.Cut[2] = (float) (t->cut[2] - v->x) / v->w * 2 - 1;
	if (t->s.topology == QVK_TRIANGLE_STRIP)
	{
		t->b.Which |= 1;
		d.count = 4;
	}
	else if (t->s.topology == QVK_LINES)
	{ // a row of pixels, from one's middle to that of the one behind the last, which it doesn't draw. With several samples it is a rectangle
		const float x = m->samples > 1 ? 0.f : 1.f / v->w, y = 1.f / v->h;
		t->b.Which |= 2;
		t->b.Rect[0] = x0 + x;
		t->b.Rect[2] = x1 + x;
		t->b.Rect[1] = t->b.Rect[3] = y0 + y;
		d.count = 2;
	}
	qvk_draw (c, &d);
	drawn++;
}

static void SomeColor (float c[4])
{
	int k;
	for (k = 0; k < 4; k++)
		c[k] = Unit ();
}

static qvk_rect SomeRect (void)
{
	qvk_rect r;
	r.x = Between (0, W - 4);
	r.y = Between (0, H - 4);
	r.w = Between (4, W - r.x);
	r.h = Between (4, H - r.y);
	return r;
}

static test_t SomeDraw (const model_t *m, uint32_t n)
{
	static const uint16_t flags[] = {QVK_WIRE * 0, QVK_DEPTH_CLAMP, QVK_COVERAGE, QVK_NOT_PER_SAMPLE, QVK_MOTION, QVK_NO_COLOR, QVK_ONLY_R, QVK_ONLY_G, QVK_ONLY_B, QVK_ONLY_A, QVK_ONLY_RGB, QVK_FULL_RATE};
	test_t				  t;
	int					  k;
	memset (&t, 0, sizeof (t));
	t.reads = -1;
	t.s.program = QVK_TEST_RECT_AT (m->targets > 1);
	t.s.blend = (uint8_t) (n % (QVK_BLEND_OIT + 1));
	if (t.s.blend == QVK_BLEND_OIT && m->targets < 2)
		t.s.blend = QVK_BLEND_NONE;
	t.s.cull = (uint8_t) Below (3);
	t.s.z = (uint8_t) Below (QVK_Z_EQUAL + 1);
	t.s.stencil = (uint8_t) (Below (3) ? Below (QVK_ST_WASH + 1) : 0);
	t.s.topology = (uint8_t) (Below (6) ? Below (2) : QVK_LINES);
	t.s.flags = Below (2) ? flags[Below (countof (flags))] : 0;
	if (!Below (4))
		t.s.flags |= flags[Below (countof (flags))];
	t.s.planes = (uint8_t) (Below (3) ? 0 : Below (8));
	t.s.offset = (int8_t) (Below (3) ? 0 : Between (-3, 1));
	t.x0 = Between (0, W - 5);
	t.x1 = Between (t.x0 + 3, W);
	t.y0 = Between (0, H - 5);
	t.y1 = Between (t.y0 + 3, H);
	if (Below (2)) // most of it, so that draws meet
	{
		t.x0 = Between (0, 3);
		t.x1 = W - Between (0, 3);
		t.y0 = Between (0, 3);
		t.y1 = H - Between (0, 3);
	}
	if (t.s.topology == QVK_LINES)
	{
		t.y1 = t.y0 + 1;
		t.s.planes = 0; // (whether the pixel that a plane cuts a line in counts is the driver's)
	}
	t.shift = m->views > 1 ? Between (-2, 2) : 0;
	for (k = 0; k < 3; k++)
		t.cut[k] = Between (2, k == 1 ? H - 2 : W - 2);
	t.turned = Below (2);
	if (Below (3)) // what is culled shows nothing
		t.turned = t.s.cull == QVK_CULL_BACK || (t.s.cull == QVK_CULL_NONE && t.turned);
	if (t.s.topology == QVK_LINES)
		t.turned = false;
	if (!Below (3))
		t.scissor = SomeRect ();
	t.stencilref = (uint8_t) (Below (4) << 2);
	t.zrange = Below (3) ? QVK_RANGE_FULL : (qvk_zrange) Below (3);
	t.offset = Below (4) ? 0 : Between (-4, 4);
	t.z = Below (12) ? Between (0, 7) / 8.0 + 0.0625 : Below (2) ? 1.25 : -0.25;
	if (t.s.planes) // (a cut triangle's depth isn't to the last bit another one's)
		t.z += (1 + Below (60)) / 1024.0;
	if (t.z < 0 || t.z > 1 || t.zrange == QVK_RANGE_NEAR || t.s.topology == QVK_LINES) // at the range's end an offset is cut off or not, as the driver likes; lines have none
		t.s.offset = 0, t.offset = 0;
	SomeColor (t.b.Color);
	SomeColor (t.b.Color1);
	SomeColor (t.b.Color2);
	if (t.s.flags & QVK_COVERAGE)
		t.b.Color[3] = (float) Below (2);
	for (k = 0; k < 4 && m->views > 1 && t.b.Color[3] > 0.5f; k++)
		t.b.Second[k] = k < 3 ? Unit () - t.b.Color[k] : 0;
	return t;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Comparing.

// A picture's rows in letters: which pixels differ.
static void Map (const bool *bad)
{
	int x, y;
	for (y = 0; maps && y < H; y++)
	{
		char row[W + 1];
		for (x = 0; x < W; x++)
			row[x] = bad[y * W + x] ? 'X' : '.';
		row[W] = 0;
		Con_SafePrintf ("    %s\n", row);
	}
}

static bool CompareColor (qvk_image i, int target, const model_t *m, int layer, bool flipped, const char *what)
{
	static float got[PIXELS * 4];
	int			 x, y, k;
	const int	 v = layer;
	bool		 bad[PIXELS] = {false}, any = false;
	if (!qvk_read (i, 0, layer, (qvk_rect) {0, 0, W, H}, QVK_RGBA32F, got))
	{
		vk_check (false, "%s: can't be read", what);
		return false;
	}
	for (y = 0; y < H; y++)
		for (x = 0; x < W; x++)
		{
			const pixel_t *p = &m->p[v][(flipped ? H - 1 - y : y) * W + x];
			for (k = 0; k < 4; k++)
				if (!(fabs (got[(y * W + x) * 4 + k] - p->c[target][k]) <= p->e[target][k] + 1e-4))
				{
					bad[y * W + x] = true;
					if (!quiet && !any)
						vk_check (false, "%s: target %d, view %d, pixel %d %d, channel %d is %f, not %f (+- %f)", what, target, v, x, y, k, got[(y * W + x) * 4 + k], p->c[target][k], p->e[target][k]);
					any = true;
				}
		}
	if (any)
	{
		Map (bad);
		return false;
	}
	if (!quiet)
		vk_check (true, "%s", what);
	pictures++;
	return true;
}

static bool CompareDepth (qvk_image i, const model_t *m, int layer, bool flipped, const char *what)
{
	static float   got[PIXELS];
	static uint8_t bits[PIXELS];
	const double   e = qvk_image_info (i)->format == QVK_D16 ? 1.6e-4 /* (a unit is up to two steps of its 16 bits) */ : 3e-5;
	int			   k;
	if (!qvk_read (i, 0, layer, (qvk_rect) {0, 0, W, H}, QVK_R32F, got) || (m->stencil && !qvk_read (i, 0, layer, (qvk_rect) {0, 0, W, H}, QVK_R8UI, bits)))
	{
		vk_check (false, "%s: its depth can't be read", what);
		return false;
	}
	for (k = 0; k < PIXELS; k++)
	{
		const pixel_t *p = &m->p[layer][(flipped ? H - 1 - k / W : k / W) * W + k % W];
		if (fabs (got[k] - p->z) > e)
		{
			if (!quiet)
				vk_check (false, "%s: view %d, pixel %d %d has the depth %f, not %f", what, layer, k % W, k / W, got[k], p->z);
			return false;
		}
		if (m->stencil && bits[k] != p->stencil)
		{
			if (!quiet)
				vk_check (false, "%s: view %d, pixel %d %d has the stencil %02x, not %02x", what, layer, k % W, k / W, bits[k], p->stencil);
			return false;
		}
	}
	if (!quiet)
		vk_check (true, "%s", what);
	pictures++;
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Random passes.

static bool RandomPass (int n, int draws, test_t *last) // false: a picture differs; last: its last draw
{
	int	 k, v;
	bool good = true;
	{
		model_t		   *m = &model;
		qvk_pass		p = {0};
		qvk_image		color[TARGETS] = {{0}}, resolved[TARGETS] = {{0}}, depth = {0}, depthresolved = {0};
		const qvk_format z = depthformats[n % countof (depthformats)];
		char			name[80];
		qvk_cmd		   *c;
		memset (m, 0, sizeof (*m));
		m->views = 1 + (int) Below (2);
		m->targets = Below (2) ? 1 : TARGETS;
		m->samples = Below (3) ? 1 : 4;
		m->format = Below (2) ? QVK_RGBA8 : QVK_RGBA16F;
		m->depth = z != QVK_FMT_NONE;
		m->stencil = z == QVK_D32F_S8 || z == QVK_D24_S8;
		m->unit = z == QVK_D16 ? 1 / 65536.0 : 1e-6;
		p.flipped = Below (2);
		p.views = (uint8_t) m->views;
		p.sample_shading = m->samples > 1 && Below (2) ? 0.25f * (1 << Below (3)) : 0;
		m->area = (qvk_rect) {0, 0, W, H};
		q_snprintf (name, sizeof (name), "pass %d (%d views, %d targets, %s, depth %d, x%d%s)", n, m->views, m->targets, m->format == QVK_RGBA8 ? "8 bits" : "16 bits", z, m->samples,
					p.flipped ? ", flipped" : "");
		p.name = name;
		for (k = 0; k < m->targets; k++)
		{
			float start[4];
			SomeColor (start);
			color[k] = Target ("test colour", FormatOf (m, k), W, H, m->views, m->samples, 0);
			if (m->samples > 1)
				resolved[k] = Target ("test resolve", FormatOf (m, k), W, H, m->views, 1, 0);
			ClearModel (m, k, m->area, start);
			p.color[k] = (qvk_target) {.image = color[k], .resolve = resolved[k], .load = m->samples == 1 && Below (2) ? QVK_LOAD : QVK_CLEAR};
			if (p.color[k].load == QVK_LOAD)
				qvk_image_clear (color[k], start);
			else
				memcpy (p.color[k].clear, start, sizeof (start));
		}
		if (z)
		{
			const float start[4] = {0.5f, 0};
			depth = Target ("test depth", z, W, H, m->views, m->samples, 0);
			if (m->samples > 1)
				depthresolved = Target ("test depth resolve", z, W, H, m->views, 1, 0);
			ClearModel (m, 4, m->area, start);
			p.depth = (qvk_target) {.image = depth, .resolve = depthresolved, .load = QVK_CLEAR, .clear = {0.5f}};
			if (m->samples == 1 && !Below (4))
			{
				p.depth.load = QVK_LOAD;
				qvk_image_clear (depth, start);
				m->readonly = p.depth_readonly = Below (2);
			}
		}
		if (!Below (3) && m->samples == 1)
		{ // a part of the target: what is around it stays
			bool loads = true;
			for (k = 0; k < m->targets; k++)
				loads &= p.color[k].load == QVK_LOAD;
			if (loads && (!z || p.depth.load == QVK_LOAD))
				m->area = p.area = SomeRect ();
		}
		m->viewport = m->area;
		c = qvk_pass_begin (QVK_VIEWS, &p, 1);
		if (!c)
		{
			vk_check (false, "%s doesn't begin", name);
			return true;
		}
		qvk_set_view (c, &noview);
		for (k = 0; k < draws; k++)
		{
			const uint32_t what = Below (40);
			test_t		   t = SomeDraw (m, (uint32_t) (n * DRAWS + k));
			if (what == 0)
			{
				const int	   target = Below (2) && z ? 4 : (int) Below ((uint32_t) m->targets);
				const qvk_rect r = SomeRect ();
				float		   value[4];
				SomeColor (value);
				if (target == 4)
				{
					value[0] = 0.25f;
					value[1] = (float) Below (256);
				}
				qvk_clear_rect (c, target, r, value);
				ClearModel (m, target, r, value);
			}
			else if (what == 1)
			{
				m->viewport = SomeRect ();
				qvk_viewports (c, &m->viewport, 1);
			}
			else if (what == 2)
			{
				m->stencildefault = Below (2) ? QVK_ST_MARK_REACTIVE : QVK_ST_OFF;
				qvk_stencil_default (c, (uint8_t) m->stencildefault);
			}
			else if (what == 3 && m->samples == 1)
			{ // a read in the middle; the pass goes on behind it
				good &= CompareColor (color[0], 0, m, m->views - 1, p.flipped, va ("%s, a read in the middle", name));
				middles++;
			}
			DrawModel (m, &t);
			DrawIt (c, m, &t);
			*last = t;
		}
		qvk_pass_end (c);
		for (v = 0; v < m->views; v++)
		{
			for (k = 0; k < m->targets; k++)
				good &= CompareColor (m->samples > 1 ? resolved[k] : color[k], k, m, v, p.flipped, name);
			if (z)
				good &= CompareDepth (m->samples > 1 ? depthresolved : depth, m, v, p.flipped, name);
		}
		for (k = 0; k < TARGETS; k++)
		{
			qvk_image_destroy (&color[k]);
			qvk_image_destroy (&resolved[k]);
		}
		qvk_image_destroy (&depth);
		qvk_image_destroy (&depthresolved);
		if (n % 4 == 3)
			qvk_frame_end ();
	}
	return good;
}

static void Tell (const char *what, int k, const test_t *t)
{
	const qvk_state *s = &t->s;
	Con_SafePrintf ("  %s draw %d: blend %d, cull %d, z %d, stencil %d, topology %d, flags %03x, planes %d, offset %d; at %d %d to %d %d, view + %d, z %g + %d in range %d, scissor %d %d %d %d, reference %02x, %s, cut %d %d %d, colour %g %g %g %g\n",
					what, k, s->blend, s->cull, s->z, s->stencil, s->topology, s->flags, s->planes, s->offset, t->x0, t->y0, t->x1, t->y1, t->shift, t->z, t->offset, t->zrange, t->scissor.x, t->scissor.y, t->scissor.w,
					t->scissor.h, t->stencilref, t->turned ? "turned" : "not turned", t->cut[0], t->cut[1], t->cut[2], t->b.Color[0], t->b.Color[1], t->b.Color[2], t->b.Color[3]);
}

static void States (void)
{
	int			   n, k, i, told = 0;
	const uint32_t drew = drawn;
	for (n = 0; n < PASSES; n++)
	{
		const uint64_t start = seed;
		uint64_t	   behind;
		test_t		   last;
		if (RandomPass (n, DRAWS, &last) || told++ >= 6)
			continue;
		// The same again with fewer draws, until it is right: that names the first one that isn't.
		behind = seed;
		quiet = true;
		for (k = 1; k <= DRAWS; k++)
		{
			seed = start;
			if (RandomPass (n, k, &last))
				continue;
			quiet = false; // (once more, with its words)
			maps = true;
			seed = start;
			RandomPass (n, k, &last);
			break;
		}
		quiet = maps = false;
		Tell ("the first that differs:", k, &last);
		seed = behind;
	}
	{ // every value must have shown
		static const int counts[8] = {QVK_BLEND_OIT + 1, QVK_Z_EQUAL + 1, QVK_ST_WASH + 1, 3, 3, 11, 3, 3};
		for (k = 0; k < 8; k++)
			for (i = 0; i < counts[k]; i++)
				vk_check (effect[k][i] > 100 || (k == E_FLAG && !i /* QVK_WIRE has its own part */), "state %d, value %d changed only %u pixels: the test is too weak", k, i, effect[k][i]);
	}
	Con_SafePrintf ("draws: %d random passes, %u draws, %u pictures alike, %u reads in the middle of a pass\n", n, drawn - drew, pictures, middles);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Chains.

static void Chains (int count)
{
	int			   n, k, v, tiles = 0;
	const uint32_t apart = vk_validation_apart_count ();
	for (n = 0; n < count; n++)
	{
		const bool		 tile = n & 1, stencil = n >> 1 & 1, itself = n >> 4 & 1; // targets without memory; step 2 writes the stencil; step 3 draws into what it reads
		const int		 views = 1 + (n >> 2 & 1);
		const qvk_format z = stencil || !(n & 32) ? (n & 8 ? QVK_D24_S8 : QVK_D32F_S8) : QVK_D16;
		const uint32_t	 use = QVK_TILE_READ | (tile ? QVK_TILE : 0);
		qvk_image		 scene = Target ("test scene", QVK_RGBA16F, W, H, views, 1, QVK_TILE_READ | (tile && !itself ? QVK_TILE : 0)), depth = Target ("test chain depth", z, W, H, views, 1, use);
		qvk_image		 last = Target ("test finish", QVK_RGBA8, W, H, views, 1, 0);
		const qvk_target colour = {.image = scene, .load = QVK_CLEAR, .store = tile && !itself ? QVK_DROP : QVK_STORE, .clear = {0.25f, 0.5f, 0.75f, 1}};
		const qvk_target deep = {.image = depth, .load = QVK_CLEAR, .store = tile ? QVK_DROP : QVK_STORE, .clear = {0.125f}};
		const bool		 flipped = n >> 3 & 1;
		char			 name[64];
		q_snprintf (name, sizeof (name), "chain %d", n);
		{
			qvk_pass p[3] = {
				{.name = name, .color = {colour}, .depth = deep, .views = (uint8_t) views, .flipped = flipped},
				{.name = "test: step 2", .color = {colour}, .depth = deep, .depth_readonly = true, .tile_reads = 0x80, .views = (uint8_t) views, .flipped = flipped},
				{.name = "test: step 3", .color = {{.image = itself ? scene : last, .load = QVK_DISCARD}}, .tile_reads = 0x81, .views = (uint8_t) views, .flipped = flipped},
			};
			static model_t m, end;
			qvk_cmd		  *c;
			test_t		   t;
			p[1].color[0].load = p[1].depth.load = QVK_LOAD;
			if (itself)
				p[2].color[0].load = QVK_LOAD;
			memset (&m, 0, sizeof (m));
			m.views = views;
			m.targets = m.samples = 1;
			m.format = QVK_RGBA16F;
			m.depth = true;
			m.stencil = z != QVK_D16;
			m.unit = z == QVK_D16 ? 1 / 65536.0 : 1e-6;
			m.area = m.viewport = (qvk_rect) {0, 0, W, H};
			ClearModel (&m, 0, m.area, colour.clear);
			ClearModel (&m, 4, m.area, deep.clear);
			for (v = 0; v < views; v++)
				for (k = 0; k < PIXELS; k++)
					m.p[v][k].stencil = 0;
			c = qvk_pass_begin (n & 4 && !flipped ? QVK_EYES : QVK_VIEWS, p, 3); // (flipped in EYES is the direct path: the checker wants its draws in an order)
			if (!c)
			{
				vk_check (false, "%s doesn't begin", name);
				return;
			}
			k = vk_pass_tiles (c);
			if (k >= 0)
			{
				tiles++;
				vk_check (k == 1, "%s: the driver makes %d hardware passes of its three steps", name, k);
			}
			qvk_set_view (c, &noview);
			for (k = 0; k < 6; k++)
			{
				t = SomeDraw (&m, Below (13));
				DrawModel (&m, &t);
				DrawIt (c, &m, &t);
			}

			qvk_pass_next (c);
			qvk_set_view (c, &noview);
			m.readonly = true;
			for (k = 0; k < 6; k++)
			{
				before = m; // (its depth is what counts: nobody writes that any more)
				t = SomeDraw (&m, Below (13));
				t.s.program = QVK_TEST_TILE_AT (1);
				t.reads = 1;
				t.s.stencil = stencil ? (k & 1 ? QVK_ST_ONCE : QVK_ST_WASH) : QVK_ST_OFF;
				t.s.z = (uint8_t) (k & 1 ? QVK_Z_TEST : t.s.z);
				t.s.flags &= ~(QVK_COVERAGE | QVK_NO_COLOR);
				memset (t.b.Second, 0, sizeof (t.b.Second));
				DrawModel (&m, &t);
				DrawIt (c, &m, &t);
			}

			qvk_pass_next (c);
			qvk_set_view (c, &noview);
			before = m;
			end = m;
			end.depth = end.stencil = end.readonly = false;
			end.format = itself ? QVK_RGBA16F : QVK_RGBA8;
			memset (&t, 0, sizeof (t));
			t.reads = 2;
			t.s = (qvk_state) {.program = QVK_TEST_TILE_AT (2), .cull = QVK_CULL_NONE, .z = QVK_Z_OFF};
			t.x1 = W;
			t.y1 = H;
			SomeColor (t.b.Color);
			SomeColor (t.b.Color1);
			DrawModel (&end, &t);
			DrawIt (c, &end, &t);
			qvk_pass_end (c);
			for (v = 0; v < views; v++)
			{
				CompareColor (itself ? scene : last, 0, &end, v, flipped, name);
				if (!tile)
				{
					if (!itself)
						CompareColor (scene, 0, &m, v, flipped, va ("%s, its scene", name));
					CompareDepth (depth, &m, v, flipped, va ("%s, its depth", name));
				}
			}
		}
		qvk_image_destroy (&scene);
		qvk_image_destroy (&depth);
		qvk_image_destroy (&last);
		if (n % 8 == 7)
			qvk_frame_end ();
	}
	if (count < 48)
		return;
	vk_check (!vk_has ("VK_QCOM_tile_properties") || tiles, "no chain said how many hardware passes it is");
	Con_SafePrintf ("draws: %d chains of three steps, %s; %u messages of the layer about a stencil written beside the depth's reading\n", n,
					tiles ? "each one hardware pass" : "this driver doesn't say how many hardware passes", vk_validation_apart_count () - apart);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// One picture in floats, for the parts below.

static float got32[64 * 64 * 4];

static qvk_cmd *Floats (qvk_image *i, int w, int h, const char *name, bool flipped)
{
	const float clear[4] = {-2, -2, -2, -2};
	qvk_pass	p = {.name = name, .flipped = flipped};
	*i = Target ("test floats", QVK_RGBA32F, w, h, 1, 1, 0);
	p.color[0] = (qvk_target) {.image = *i, .load = QVK_CLEAR};
	memcpy (p.color[0].clear, clear, sizeof (clear));
	return qvk_pass_begin (QVK_VIEWS, &p, 1);
}

static void TakeFloats (qvk_cmd *c, qvk_image *i, int w, int h)
{
	qvk_pass_end (c);
	vk_check (qvk_read (*i, 0, 0, (qvk_rect) {0, 0, w, h}, QVK_RGBA32F, got32), "a picture in floats can't be read");
	qvk_image_destroy (i);
}

static bool Near4 (const float *a, const double *b, double e)
{
	int k;
	for (k = 0; k < 4; k++)
		if (!(fabs (a[k] - b[k]) <= e + fabs (b[k]) * 1e-6))
			return false;
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Vertex layouts: each attribute of the last vertex of each triangle.

static const struct {
	const char *name, *text;
	int			stride[2];
} layouts[] = {
#define V(name, stride0, stride1, attributes) {#name, attributes, {stride0, stride1}},
#include "qvk_vertex.inc"
#undef V
};

static void Attribute (const byte *at, char kind, int n, double out[4])
{
	int k;
	memset (out, 0, 4 * sizeof (out[0]));
	if (kind == 'z')
	{
		out[3] = 1;
		return;
	}
	for (k = 0; k < n; k++)
	{
		float	 f;
		uint32_t u;
		uint16_t h;
		if (kind == 'f')
			memcpy (&f, at + k * 4, 4), out[k] = f;
		else if (kind == 'u')
			memcpy (&u, at + k * 4, 4), out[k] = (double) (float) u;
		else if (kind == 'h')
			memcpy (&h, at + k * 2, 2), out[k] = h;
		else if (kind == 'n')
			out[k] = at[k] / 255.0;
		else if (kind == 's')
			out[k] = q_max ((int8_t) at[k] / 127.0, -1.0);
		else
			out[k] = at[k];
	}
}

static void Layouts (void)
{
	int l, k, i, checked = 0, form;
	for (l = 0; l < QVK_V_COUNT; l++)
		for (form = 0; form < 3; form++) // plain, by 16 and by 32 bit indices
		{
			enum { TRIANGLES = 2, INSTANCES = 3, VERTICES = 64 };
			const char *p = layouts[l].text;
			const bool	instances = strchr (p, '*') != NULL;
			float		data[2][VERTICES * 20];
			uint16_t	short_[VERTICES];
			uint32_t	long_[VERTICES];
			qvk_range	r[2] = {{{0}, 0, 0}}, indices = {{0}, 0, 0};
			qvk_image	image;
			qvk_cmd	   *c;
			int			second = 0, buffer = 0;
			struct {
				int	 at, buffer, ofs, n;
				char kind;
				bool instanced;
			} a[16];
			int numa = 0;
			for (k = 0; k < 2; k++)
			{
				for (i = 0; i < VERTICES * 20; i++)
					data[k][i] = (float) Below (2000) / 16.f - 60.f;
				if (layouts[l].stride[k])
					r[k] = qvk_upload (data[k], VERTICES * layouts[l].stride[k]);
			}
			for (k = 0; k < VERTICES; k++)
				long_[k] = short_[k] = (uint16_t) Below (20);
			if (form)
				indices = form == 1 ? qvk_upload (short_, sizeof (short_)) : qvk_upload (long_, sizeof (long_));
			while (*p)
			{
				int at, ofs = 0, used = 0;
				char kind;
				if (*p == '|' || *p == '*' || *p == ' ')
				{
					if (*p == '|')
						buffer = 1;
					if (*p == '*')
						second = 1;
					p++;
					continue;
				}
				if (sscanf (p, "%d:%c%n", &at, &kind, &used) != 2)
					break;
				p += used;
				a[numa].n = *p >= '0' && *p <= '9' ? *p++ - '0' : 4;
				if (*p == '@' && sscanf (p, "@%d%n", &ofs, &used) == 1)
					p += used;
				a[numa].at = at;
				a[numa].kind = kind;
				a[numa].ofs = ofs;
				a[numa++].buffer = buffer;
			}
			for (k = 0; k < numa; k++)
				a[k].instanced = second && a[k].buffer == 1;
			c = Floats (&image, 8, 8, layouts[l].name, false);
			qvk_set_view (c, &noview);
			for (k = 0; k < 8; k++)
			{
				const qvk_state				s = {.program = QVK_TEST_LAYOUT_AT (l), .vertex = (uint8_t) l, .cull = QVK_CULL_NONE};
				const qvk_block_test_layout b = {{2 / 8.f, 2 / 8.f}, (uint32_t) k, TRIANGLES};
				qvk_draw_desc				d = {.state = &s, .block = &b, .blocksize = sizeof (b), .vertices = {r[0], r[1]}, .count = TRIANGLES * 3, .instances = instances ? INSTANCES : 1, .firstinstance = instances ? 5 : 0};
				if (form)
				{ // a base that the index and the first one are added to: the shader's gl_VertexIndex has it too, so the triangles are told by it: one each
					int t;
					d.indices = indices;
					d.indexbytes = (uint8_t) (form == 1 ? 2 : 4);
					for (t = 0; t < 1; t++)
						;
				}
				if (!form)
					qvk_draw (c, &d);
				else
				{ // three indices in a row by hand: the picture's column comes of gl_VertexIndex
					uint32_t  three[3 + 7] = {99, 99, 99, 99, 0, 1, 2, 3, 4, 5};
					uint16_t  three16[10];
					int		  t;
					for (t = 0; t < 10; t++)
						three16[t] = (uint16_t) three[t];
					d.indices = form == 1 ? qvk_upload (three16, sizeof (three16)) : qvk_upload (three, sizeof (three));
					d.first = 4;
					d.base = 0;
					qvk_draw (c, &d);
				}
			}
			TakeFloats (c, &image, 8, 8);
			for (k = 0; k < numa; k++)
				for (i = 0; i < TRIANGLES * (instances ? INSTANCES : 1); i++)
				{
					const int	 element = a[k].instanced ? 5 + i / TRIANGLES : i % TRIANGLES * 3 + 2;
					const float *g = &got32[(a[k].at * 8 + i) * 4];
					double		 want[4];
					Attribute ((const byte *) data[a[k].buffer] + element * layouts[l].stride[a[k].buffer] + a[k].ofs, a[k].kind, a[k].n, want);
					vk_check (Near4 (g, want, 1e-5), "vertex layout %s, attribute %d, triangle %d: %f %f %f %f, not %f %f %f %f", layouts[l].name, a[k].at, i, g[0], g[1], g[2], g[3], want[0],
							  want[1], want[2], want[3]);
					checked++;
				}
		}
	qvk_frame_end ();
	Con_SafePrintf ("draws: %d vertex layouts, %d attributes compared, without and with both kinds of indices\n", (int) QVK_V_COUNT, checked);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Textures.

typedef struct {
	int	  w, h, d, levels;
	float texel[3][4 * 8 * 8 * 4][4]; // levels
} source_t;

static double Wrapped (int i, int n, int s, bool *border)
{
	if (s & QVK_REPEAT)
		return ((i % n) + n) % n;
	if (s & QVK_BORDER0 && (i < 0 || i >= n))
		*border = true;
	return CLAMP (0, i, n - 1);
}

static void Texel (const source_t *t, int level, int x, int y, int z, int s, double out[4])
{
	const int w = q_max (t->w >> level, 1), h = q_max (t->h >> level, 1), d = q_max (t->d >> level, 1);
	bool	  border = false;
	int		  k;
	x = (int) Wrapped (x, w, s, &border);
	y = (int) Wrapped (y, h, s, &border);
	z = t->d > 1 ? (int) Wrapped (z, d, s, &border) : 0;
	for (k = 0; k < 4; k++)
		out[k] = border ? 0 : t->texel[level][(z * h + y) * w + x][k];
}

// false: too near to a texel's edge to say which one a sampler takes.
static bool SampleLevel (const source_t *t, int level, double u, double v, double w, int s, double out[4])
{
	const double x = u * q_max (t->w >> level, 1), y = v * q_max (t->h >> level, 1), z = t->d > 1 ? w * q_max (t->d >> level, 1) : 0.5;
	double		 c[4];
	int			 i, k;
	memset (out, 0, 4 * sizeof (out[0]));
	if (!(s & QVK_LINEAR))
	{
		const double e = 0.02;
		if (fabs (x - floor (x + 0.5)) < e || fabs (y - floor (y + 0.5)) < e || (t->d > 1 && fabs (z - floor (z + 0.5)) < e))
			return false;
		Texel (t, level, (int) floor (x), (int) floor (y), (int) floor (z), s, out);
		return true;
	}
	for (i = 0; i < 8; i++)
	{
		const double fx = x - 0.5 - floor (x - 0.5), fy = y - 0.5 - floor (y - 0.5), fz = t->d > 1 ? z - 0.5 - floor (z - 0.5) : 0;
		const double weight = (i & 1 ? fx : 1 - fx) * (i & 2 ? fy : 1 - fy) * (i & 4 ? fz : 1 - fz);
		Texel (t, level, (int) floor (x - 0.5) + (i & 1), (int) floor (y - 0.5) + (i >> 1 & 1), (int) floor (z - 0.5) + (i >> 2 & 1), s, c);
		for (k = 0; k < 4; k++)
			out[k] += c[k] * weight;
	}
	return true;
}

static bool Sample (const source_t *t, double u, double v, double w, double lod, int s, double out[4])
{
	const double l = CLAMP (0.0, lod, t->levels - 1.0);
	double		 b[4];
	int			 k;
	if (!(s & (QVK_MIP_NEAREST | QVK_MIP_LINEAR)))
		return SampleLevel (t, 0, u, v, w, s, out);
	if (s & QVK_MIP_NEAREST)
		return SampleLevel (t, (int) floor (l + 0.5), u, v, w, s, out);
	if (!SampleLevel (t, (int) l, u, v, w, s, out) || !SampleLevel (t, q_min ((int) l + 1, t->levels - 1), u, v, w, s, b))
		return false;
	for (k = 0; k < 4; k++)
		out[k] += (b[k] - out[k]) * (l - floor (l));
	return true;
}

static qvk_image MakeSource (source_t *t, qvk_kind kind, int w, int h, int d, int levels, qvk_format f)
{
	const qvk_image_desc desc = {.name = "test texture", .format = f, .kind = kind, .width = w, .height = h, .depth = kind == QVK_3D ? d : 1, .layers = kind == QVK_2D_ARRAY ? d : 1, .levels = levels, .use = QVK_DRAWN};
	const qvk_image		 image = qvk_image_create (&desc);
	const bool			 bytes_ = f != QVK_RGBA16F && f != QVK_RGBA32F;
	int					 l, k, i;
	t->w = w;
	t->h = h;
	t->d = d;
	t->levels = levels;
	for (l = 0; l < levels; l++)
	{
		const int lw = q_max (w >> l, 1), lh = q_max (h >> l, 1), ld = kind == QVK_3D ? q_max (d >> l, 1) : d;
		for (i = 0; i < lw * lh * ld; i++)
			for (k = 0; k < 4; k++)
				t->texel[l][i][k] = (float) Below (256) / (bytes_ ? 255.f : 64.f);
		for (i = 0; i < ld; i++)
		{
			byte  bytes[8 * 8 * 4];
			const float *from = t->texel[l][i * lw * lh];
			if (bytes_)
				for (k = 0; k < lw * lh * 4; k++)
					bytes[k] = (byte) (from[k] * 255.f + 0.5f);
			qvk_image_write (image, l, i, (qvk_rect) {0, 0, lw, lh}, bytes_ ? (const void *) bytes : from, lw * (bytes_ ? 4 : 16));
		}
	}
	return image;
}

static const qvk_state samples_s = {.program = QVK_TEST_SAMPLE, .cull = QVK_CULL_NONE};

static void DrawSample (const qvk_block_test_sample *b, const char *what)
{
	const qvk_draw_desc d = {.state = &samples_s, .block = b, .blocksize = sizeof (*b), .count = 3};
	qvk_image			i;
	qvk_cmd			   *c = Floats (&i, 16, 16, what, false);
	qvk_set_view (c, &noview);
	qvk_draw (c, &d);
	TakeFloats (c, &i, 16, 16);
}

static void Textures (void)
{
	static source_t flat, layers, volume;
	static const int filters[] = {0, QVK_LINEAR, QVK_MIP_NEAREST, QVK_LINEAR | QVK_MIP_NEAREST, QVK_MIP_LINEAR, QVK_LINEAR | QVK_MIP_LINEAR};
	static const int wraps[] = {0, QVK_REPEAT, QVK_BORDER0};
	static const float lods[] = {0, 0.375f, 1.25f, 2, 6};
	const qvk_image	 a = MakeSource (&flat, QVK_2D, 8, 4, 1, 3, QVK_RGBA8), b = MakeSource (&layers, QVK_2D_ARRAY, 4, 8, 3, 3, QVK_RGBA8), v = MakeSource (&volume, QVK_3D, 4, 4, 4, 3, QVK_RGBA8);
	int				 f, w, l, k, kind, x, y, checked = 0, unsure = 0;
	for (f = 0; f < (int) countof (filters); f++)
		for (w = 0; w < (int) countof (wraps); w++)
			for (l = 0; l < (int) countof (lods); l++)
				for (kind = 0; kind < 4; kind++)
				{
					const qvk_sampler	  s = (qvk_sampler) (filters[f] | wraps[w]);
					qvk_block_test_sample q = {.At = {-0.713f, -0.617f, 0, 0}, .Step = {0.1521f, 0.1373f}, .Lod = lods[l]};
					const int			  layer = (int) Below (3);
					bool				  good = true;
					static const uint32_t whiches[] = {0, 1, 3, 10};
					if (kind && l > 2)
						continue;
					q.Which = whiches[kind];
					q.At[2] = kind == 1 ? (float) layer : 0.4417f;
					q.Flat_ = qvk_sample (a, s);
					q.Layers_ = qvk_sample (b, s);
					q.Volume_ = qvk_sample (v, s);
					q.Mixed_[0] = qvk_sample (a, s);
					q.Mixed_[1] = qvk_sample (a, (qvk_sampler) (s ^ QVK_LINEAR));
					DrawSample (&q, "test: samplers");
					for (y = 0; y < 16; y++)
						for (x = 0; x < 16; x++)
						{
							const double pu = q.At[0] + (x + 0.5) * q.Step[0], pv = q.At[1] + (y + 0.5) * q.Step[1];
							double		 want[4];
							bool		 sure;
							if (kind == 1)
							{
								static source_t one;
								int				m;
								one = layers;
								one.d = 1;
								for (m = 0; m < 3; m++)
									memmove (one.texel[m], one.texel[m][layer * q_max (4 >> m, 1) * q_max (8 >> m, 1)], sizeof (one.texel[m][0]) * q_max (4 >> m, 1) * q_max (8 >> m, 1));
								sure = Sample (&one, pu, pv, 0, lods[l], s, want);
							}
							else if (kind == 2)
								sure = Sample (&volume, pu, pv, q.At[2], lods[l], s, want);
							else
								sure = Sample (&flat, pu, pv, 0, lods[l], kind == 3 && x & 1 ? s ^ QVK_LINEAR : s, want);
							unsure += !sure;
							if (sure && good && !Near4 (&got32[(y * 16 + x) * 4], want, 0.02))
							{
								const float *g = &got32[(y * 16 + x) * 4];
								good = false;
								vk_check (false, "sampler %x of kind %d, lod %g, pixel %d %d: %f %f %f %f, not %f %f %f %f", s, kind, lods[l], x, y, g[0], g[1], g[2], g[3], want[0], want[1], want[2],
										  want[3]);
							}
						}
					vk_check (good, "sampler %x of kind %d, lod %g", s, kind, lods[l]);
					checked++;
				}
	qvk_frame_end ();

	{ // the kinds whose texels are fetched, a cube, a comparison; and each of them empty
		const qvk_image_desc cubedesc = {.name = "test cube", .format = QVK_RGBA8, .kind = QVK_CUBE, .width = 4, .height = 4, .use = QVK_DRAWN};
		const qvk_image_desc wholedesc = {.name = "test counts", .format = QVK_R32UI, .width = 16, .height = 16}, signdesc = {.name = "test signs", .format = QVK_RGBA16I, .width = 16, .height = 16};
		const qvk_image_desc lookdesc = {.name = "test look-up", .format = QVK_RG32UI, .kind = QVK_3D, .width = 16, .height = 16, .depth = 2};
		qvk_image			 cube = qvk_image_create (&cubedesc), counts = qvk_image_create (&wholedesc), signs = qvk_image_create (&signdesc), look = qvk_image_create (&lookdesc);
		qvk_image			 many = Target ("test samples", QVK_RGBA16F, 16, 16, 1, 4, 0), manylayers = Target ("test sample layers", QVK_RGBA16F, 16, 16, 2, 4, 0);
		qvk_image			 depth = Target ("test shadow", QVK_D32F_S8, 16, 16, 1, 1, 0);
		uint32_t			 u[16 * 16], u2[2][16 * 16 * 2];
		int16_t				 i16[16 * 16 * 4];
		const float			 dirs[6][3] = {{1, 0.1f, 0.2f}, {-1, 0.1f, 0.2f}, {0.1f, 1, 0.2f}, {0.1f, -1, 0.2f}, {0.1f, 0.2f, 1}, {0.1f, 0.2f, -1}};
		for (k = 0; k < 256; k++)
		{
			u[k] = Below (1 << 20);
			u2[0][k * 2] = u2[1][k * 2] = Below (1 << 20);
			u2[0][k * 2 + 1] = Below (1 << 20);
			u2[1][k * 2 + 1] = Below (1 << 20);
			for (l = 0; l < 4; l++)
				i16[k * 4 + l] = (int16_t) Random ();
		}
		qvk_image_write (counts, 0, 0, (qvk_rect) {0, 0, 16, 16}, u, 64);
		qvk_image_write (signs, 0, 0, (qvk_rect) {0, 0, 16, 16}, i16, 128);
		qvk_image_write (look, 0, 0, (qvk_rect) {0, 0, 16, 16}, u2[0], 128);
		qvk_image_write (look, 0, 1, (qvk_rect) {0, 0, 16, 16}, u2[1], 128);
		for (k = 0; k < 6; k++)
		{
			byte face[64];
			memset (face, 20 + k * 30, sizeof (face));
			qvk_image_write (cube, 0, k, (qvk_rect) {0, 0, 4, 4}, face, 16);
		}
		for (k = 0; k < 3; k++)
		{ // several samples are written by a pass alone
			qvk_pass p = {.name = "test: samples to fetch", .color = {{.image = k ? manylayers : many, .layer = k == 2, .load = QVK_CLEAR, .clear = {k + 0.5f, 0.25f, 0.125f, 1}}}};
			qvk_pass_end (qvk_pass_begin (QVK_VIEWS, &p, 1));
		}
		{
			qvk_pass	p = {.name = "test: a shadow map", .depth = {.image = depth, .load = QVK_CLEAR, .clear = {0.25f}}};
			const float value[4] = {0.75f, 7};
			qvk_cmd	   *c = qvk_pass_begin (QVK_VIEWS, &p, 1);
			qvk_clear_rect (c, 4, (qvk_rect) {4, 0, 8, 16}, value);
			qvk_pass_end (c);
		}
		for (kind = 0; kind < 18; kind++)
			for (f = 0; f < 2; f++) // [1]: nothing in the field
			{
				qvk_block_test_sample q = {.At = {0, 0, 0, 0}, .Step = {1 / 16.f, 1 / 16.f}, .Which = (uint32_t) q_min (kind, 10)};
				const qvk_view_of	  stencil = {.aspect = QVK_ASPECT_STENCIL};
				const char			 *names[] = {"2D", "2D array", "cube", "3D", "samples", "sample layers", "uint 2D", "int 2D", "uint 3D", "shadow", "mixed"};
				bool				  good = true;
				if (f && kind > 10)
					continue;
				if (!f && (kind < 2 || kind == 3 || kind == 10))
					continue; // (above)
				if (kind == 2 || kind > 11) // each face
					q.Which = 2, l = kind == 2 ? 0 : kind - 12, memcpy (q.At, dirs[l], sizeof (dirs[l]));
				if (kind == 11) // a stencil as a texture
					q.Which = 6;
				if (kind == 5)
					q.At[2] = 1, q.At[3] = 3;
				if (kind == 8)
					q.At[2] = 1;
				if (kind == 9)
					q.At[2] = 0.5f;
				if (!f)
				{
					q.Cube_ = qvk_sample (cube, QVK_LINEAR);
					q.Counts_ = kind == 11 ? qvk_sample_part (depth, QVK_NEAREST, &stencil) : qvk_sample (counts, QVK_NEAREST);
					q.Signed_ = qvk_sample (signs, QVK_NEAREST);
					q.Lookup_ = qvk_sample (look, QVK_NEAREST);
					q.Samples_ = qvk_sample (many, QVK_NEAREST);
					q.SampleLayers_ = qvk_sample (manylayers, QVK_NEAREST);
					q.Shadows_ = qvk_sample (depth, QVK_SHADOW);
				}
				DrawSample (&q, f ? "test: an empty field" : "test: a kind of texture");
				for (y = 0; y < 16 && good; y++)
					for (x = 0; x < 16 && good; x++)
					{
						double		 want[4] = {0, 0, 0, 1};
						const float *g = &got32[(y * 16 + x) * 4];
						const int	 at = y * 16 + x;
						if (f && kind == 9)
							want[0] = want[1] = want[2] = 1;
						else if (f && kind >= 4 && kind <= 8 && (x || y || (int) q.At[2] || (int) q.At[3]))
							continue; // (texelFetch outside of the dummy: anything)
						else if (!f)
							switch (q.Which)
							{
							case 2:
								want[0] = want[1] = want[2] = want[3] = (20 + l * 30) / 255.0;
								break;
							case 4:
							case 5:
								want[0] = kind == 4 ? 0.5 : 2.5, want[1] = 0.25, want[2] = 0.125;
								break;
							case 6:
								want[0] = kind == 11 ? (x >= 4 && x < 12 ? 7 : 0) : u[at];
								break;
							case 7:
								for (k = 0; k < 4; k++)
									want[k] = i16[at * 4 + k];
								break;
							case 8:
								want[0] = u2[1][at * 2], want[1] = u2[1][at * 2 + 1];
								break;
							case 9: // lit where the reference isn't farther than what is there: greater or equal
								want[0] = want[1] = want[2] = want[3] = x >= 4 && x < 12 ? 0 : 1;
								break;
							}
						good = Near4 (g, want, 1e-3);
						if (!good)
							vk_check (false, "%s%s, pixel %d %d: %f %f %f %f, not %f %f %f %f", f ? "an empty field, " : "a texture, ", kind > 11 ? "cube's face" : kind == 11 ? "stencil" : names[kind], x, y, g[0],
									  g[1], g[2], g[3], want[0], want[1], want[2], want[3]);
					}
				vk_check (good, "kind %d", kind);
				checked++;
			}
		qvk_image_destroy (&cube);
		qvk_image_destroy (&counts);
		qvk_image_destroy (&signs);
		qvk_image_destroy (&look);
		qvk_image_destroy (&many);
		qvk_image_destroy (&manylayers);
		qvk_image_destroy (&depth);
		qvk_frame_end ();
	}

	{ // what BY_MODE means changes between frames that draw with it, a level alone, another reading of the format
		const qvk_view_of level = {.level = 1, .levels = 1}, plain = {.as = QVK_RGBA8};
		static source_t	  coded;
		const qvk_image	  srgb = MakeSource (&coded, QVK_2D, 8, 4, 1, 1, QVK_RGBA8_SRGB);
		double			  want[4];
		bool			  good = true;
		for (k = 0; k < 12; k++)
		{
			qvk_block_test_sample q = {.At = {-0.713f, -0.617f, 0, 0}, .Step = {0.1521f, 0.1373f}};
			const int			  linear = k & 1;
			qvk_sampler_settings (linear ? 5 : 0, k % 3 ? 8.f : 1.f, 0, 0);
			qvk_frame_end ();
			q.Flat_ = k < 8 ? qvk_sample (a, QVK_REPEAT | QVK_BY_MODE | QVK_MIP_LINEAR) : k < 10 ? qvk_sample_part (a, QVK_REPEAT, &level) : k == 10 ? qvk_sample (srgb, QVK_REPEAT) : qvk_sample_part (srgb, QVK_REPEAT, &plain);
			DrawSample (&q, "test: samplers that change");
			for (y = 0; y < 16 && good; y++)
				for (x = 0; x < 16 && good; x++)
				{
					const double pu = q.At[0] + (x + 0.5) * q.Step[0], pv = q.At[1] + (y + 0.5) * q.Step[1];
					if (!SampleLevel (k < 10 ? &flat : &coded, k >= 8 && k < 10, pu, pv, 0, QVK_REPEAT | (k < 8 && linear ? QVK_LINEAR : 0), want))
						continue;
					for (l = 0; l < 3 && k == 10; l++)
						want[l] = want[l] <= 0.04045 ? want[l] / 12.92 : pow ((want[l] + 0.055) / 1.055, 2.4);
					good = Near4 (&got32[(y * 16 + x) * 4], want, 0.02);
				}
			vk_check (good, "samplers that change with the settings, or a part of an image: step %d is wrong", k);
			checked++;
		}
		for (k = 0; k < 8; k++)
		{ // the bias of the world's textures and that of a canvas: of the samplers that ask for them, and added up
			const int			  s = QVK_REPEAT | QVK_LINEAR | QVK_MIP_LINEAR;
			const float			  world = k & 4 ? -0.5f : 0.75f, canvas = 0.5f;
			const double		  lod = 0.625 + (k & 1 ? world : 0) + (k & 2 ? canvas : 0);
			qvk_block_test_sample q = {.At = {-0.713f, -0.617f, 0, 0}, .Step = {0.1521f, 0.1373f}, .Lod = 0.625f};
			qvk_sampler_settings (5, 1.f, world, canvas);
			qvk_frame_end ();
			q.Flat_ = qvk_sample (a, (qvk_sampler) (s | (k & 1 ? QVK_TUNED : 0) | (k & 2 ? QVK_CANVAS_BIAS : 0)));
			DrawSample (&q, "test: samplers with a bias");
			for (good = true, y = 0; y < 16 && good; y++)
				for (x = 0; x < 16 && good; x++)
					if (Sample (&flat, q.At[0] + (x + 0.5) * q.Step[0], q.At[1] + (y + 0.5) * q.Step[1], 0, lod, s, want))
						good = Near4 (&got32[(y * 16 + x) * 4], want, 0.02);
			vk_check (good, "a sampler's bias: step %d isn't what level %g gives", k, lod);
			checked++;
		}
		qvk_sampler_settings (5, 1.f, 0, 0);
		{
			qvk_image i = srgb;
			qvk_image_destroy (&i);
		}
	}
	{
		qvk_image i[3] = {a, b, v};
		for (k = 0; k < 3; k++)
			qvk_image_destroy (&i[k]);
	}
	qvk_frame_end ();
	Con_SafePrintf ("draws: %d pictures of textures; %d pixels at a texel's edge left out\n", checked, unsure);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The view: blocks, buffers and images, full and empty; the same set found again; offsets alone.

static void Views (void)
{
	const vk_view_image_kind *kinds = vk_view_image_kinds ();
	qvk_image				  images[QVK_VIEW_IMAGES];
	qvk_view				  v;
	int						  k, round, checked = 0;
	float					  data[8][16 * 4], storage[7][4];
	for (k = 0; k < QVK_VIEW_IMAGES; k++)
	{
		const bool			 shadow = kinds[k].flags & VK_FIELD_SHADOW;
		const qvk_image_desc d = {.name = "test view image",
								  .format = shadow ? QVK_D32F : kinds[k].number == VK_NUMBER_INT ? QVK_RGBA16I : kinds[k].number == VK_NUMBER_UINT ? QVK_RG32UI : QVK_RGBA16F,
								  .kind = (qvk_kind) kinds[k].kind,
								  .width = 4,
								  .height = 4,
								  .depth = kinds[k].kind == QVK_3D ? 2 : 1,
								  .layers = kinds[k].kind == QVK_2D_ARRAY ? 2 : 1,
								  .use = QVK_DRAWN};
		const float			 value[4] = {shadow ? 0.25f : (float) (k + 1), (float) k, 3, 4};
		images[k] = qvk_image_create (&d);
		qvk_image_clear (images[k], value);
	}
	for (round = 0; round < 6; round++) // 0, 1: everything there, other offsets; 2: nothing; 3 and on: every second thing
	{
		const qvk_state			  s = {.program = QVK_TEST_VIEW, .cull = QVK_CULL_NONE};
		const qvk_block_test_view b = {{0.5f, 0.5f, 0.5f, 1}};
		const qvk_draw_desc		  d = {.state = &s, .block = &b, .blocksize = sizeof (b), .count = 3};
		qvk_image				  i;
		qvk_cmd					 *c;
		memset (&v, 0, sizeof (v));
		for (k = 0; k < 8; k++)
		{
			int e;
			for (e = 0; e < 64; e++)
				data[k][e] = (float) Below (1000);
			if (round < 2 || (round > 2 && (k + round) & 1))
				v.block[k] = qvk_upload (data[k], k == 5 ? sizeof (data[k]) : (uint32_t) (k + 1) * 16);
		}
		if (v.block[5].size)
			v.block[5] = qvk_upload (NULL, 176);
		if (v.block[5].size)
		{ // QvrEyes: two matrices, two places, the target
			float eyes[44];
			for (k = 0; k < 44; k++)
				eyes[k] = (float) Below (1000);
			memcpy (qvk_ptr (v.block[5]), eyes, sizeof (eyes));
			memcpy (data[5], eyes, sizeof (eyes));
		}
		for (k = 0; k < 7; k++)
		{
			int e;
			for (e = 0; e < 4; e++)
				storage[k][e] = (float) Below (1000);
			if (round < 2 || (round > 2 && (k + round) & 1))
				v.storage[k] = qvk_upload (storage[k], 16);
		}
		for (k = 0; k < QVK_VIEW_IMAGES; k++)
			if (round < 2 || (round > 2 && (k + round) & 1))
				v.image[k] = qvk_sample (images[k], kinds[k].flags & VK_FIELD_SHADOW ? QVK_SHADOW : QVK_NEAREST);
		c = Floats (&i, 40, 1, "test: the view", false);
		if (!round)
		{
			// One buffer and offset, two sizes. OWN must not expose the rest of the buffer (a later
			// allocation can be writable storage, as with moss and the models' motion slots).
			qvk_view other = v;
			VkDescriptorSet full;
			other.block[QVK_VB_OWN] = qvk_upload (data[2], sizeof (data[2]));
			qvk_set_view (c, &other);
			full = vk_states[c->stream].viewset;
			other.block[QVK_VB_OWN].size = v.block[QVK_VB_OWN].size;
			qvk_set_view (c, &other);
			vk_check (full != vk_states[c->stream].viewset, "view block ignores the range of its upload");
		}
		if (round & 1) // another view before it, so that this one is changed within a pass
		{
			qvk_view other = v;
			other.block[0] = other.block[1];
			other.image[4] = 0;
			qvk_set_view (c, &other);
			qvk_draw (c, &d);
		}
		qvk_set_view (c, &v);
		qvk_draw (c, &d);
		TakeFloats (c, &i, 40, 1);
		for (k = 0; k < 39; k++)
		{
			double want[4] = {0, 0, 0, 0};
			int	   e;
			if (k < 8 && v.block[k].size)
				for (e = 0; e < 4; e++)
					want[e] = k == 5 ? data[5][32 + e] : data[k][k * 4 + e];
			else if (k >= 8 && k < 15 && v.storage[k - 8].size)
				for (e = 0; e < 4; e++)
					want[e] = storage[k - 8][e];
			else if (k == 15 && v.block[5].size)
				for (e = 0; e < 4; e++)
					want[e] = data[5][12 + e];
			else if (k >= 16)
			{
				const int n = k - 16;
				want[3] = 1;
				if (kinds[n].flags & VK_FIELD_SHADOW)
					want[0] = want[1] = want[2] = 1;
				else if (v.image[n])
				{
					want[0] = n + 1;
					want[1] = n;
					want[2] = kinds[n].number == VK_NUMBER_UINT ? 0 : 3;
					want[3] = kinds[n].number == VK_NUMBER_UINT ? 1 : 4;
				}
			}
			vk_check (Near4 (&got32[k * 4], want, 1e-3), "round %d: the view's part %d is %f %f %f %f, not %f %f %f %f", round, k, got32[k * 4], got32[k * 4 + 1], got32[k * 4 + 2], got32[k * 4 + 3], want[0],
					  want[1], want[2], want[3]);
			checked++;
		}
	}
	for (k = 0; k < QVK_VIEW_IMAGES; k++)
		qvk_image_destroy (&images[k]);
	qvk_frame_end ();
	Con_SafePrintf ("draws: %d parts of a view compared, full and empty\n", checked);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Single things that the random passes don't reach.

static test_t Whole (uint16_t program, int w, int h)
{
	test_t t;
	memset (&t, 0, sizeof (t));
	t.s = (qvk_state) {.program = program, .cull = QVK_CULL_NONE};
	t.reads = -1;
	t.b.Rect[0] = t.b.Rect[1] = -1;
	t.b.Rect[2] = t.b.Rect[3] = 1;
	t.x1 = w;
	t.y1 = h;
	return t;
}

static void DrawWhole (qvk_cmd *c, const test_t *t, const qvk_bind *binds, uint32_t numbinds)
{
	const qvk_draw_desc d = {.state = &t->s, .block = &t->b, .blocksize = sizeof (t->b), .count = 6, .storage = binds, .numstorage = numbinds};
	qvk_draw (c, &d);
}

static uint32_t CountShadings (int samples, float share, uint16_t flags, qvk_image rate, int size, bool flipped)
{
	qvk_buffer	   counts;
	const uint32_t zero[4] = {0};
	uint32_t	   n[4] = {0};
	qvk_image	   i = Target ("test shadings", QVK_RGBA8, size, size, 1, samples, 0);
	const qvk_pass p = {.name = "test: shadings", .color = {{.image = i, .load = QVK_CLEAR}}, .sample_shading = share, .rate = rate, .flipped = flipped};
	qvk_cmd		  *c;
	test_t		   t = Whole (QVK_TEST_COUNT, size, size);
	qvk_bind	   b = {3};
	counts = qvk_buffer_create ("test counts", sizeof (zero), zero);
	b.r = qvk_all (counts);
	t.s.flags = flags;
	t.b.Which = 2 << 8;
	c = qvk_pass_begin (QVK_VIEWS, &p, 1);
	qvk_set_view (c, &noview);
	DrawWhole (c, &t, &b, 1);
	qvk_pass_end (c);
	qvk_read_buffer (qvk_all (counts), n);
	vk_check (!n[0] && !n[1] && !n[3], "a fragment shader counted at another place");
	qvk_buffer_destroy (&counts);
	qvk_image_destroy (&i);
	return n[2];
}

static void Shadings (void)
{
	const qvk_image none = {0};
	const int		most = vk_caps.max_samples;
	uint32_t		n;
	int				s;
	n = CountShadings (1, 0, 0, none, 64, false);
	vk_check (n == 4096, "64x64 pixels are shaded %u times", n);
	for (s = 2; s <= most; s *= 2)
	{
		if (!vk_format_fits (vk_format (QVK_RGBA8), VK_IMAGE_TYPE_2D, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT, 0, s))
			continue;
		n = CountShadings (s, 0, 0, none, 64, false);
		// A pixel that two triangles share is shaded by each of them.
		vk_check (n >= 4096 && n <= 4096 + 128, "x%d without sample shading: %u shadings", s, n);
		n = CountShadings (s, 0.5f, 0, none, 64, false);
		vk_check (n >= 4096u * s / 2 && n <= 4096u * s + 128, "x%d with half of the samples shaded: %u shadings", s, n);
		n = CountShadings (s, 1, 0, none, 64, false);
		vk_check (n >= 4096u * s && n <= 4096u * s + 128, "x%d with every sample shaded: %u shadings", s, n);
		n = CountShadings (s, 1, QVK_NOT_PER_SAMPLE, none, 64, false);
		vk_check (n >= 4096 && n <= 4096 + 128, "x%d with QVK_NOT_PER_SAMPLE: %u shadings", s, n);
	}
	if (vk_caps.foveation)
	{
		const bool			 map = vk_has (VK_EXT_FRAGMENT_DENSITY_MAP_EXTENSION_NAME);
		// 512 pixels need 64 shading-rate texels on Adreno (8x8), 32 on a 16x16 device.
		const int w = map ? 32 : 1 + 511 / vk_caps.rate_width;
		const int h = map ? 32 : 1 + 511 / vk_caps.rate_height;
		const int pitch = w * (map ? 2 : 1);
		const qvk_image_desc d = {.name = "test foveation", .format = map ? QVK_RG8 : QVK_R8UI, .width = w, .height = h, .use = QVK_DRAWN | QVK_RATE};
		qvk_image rate = qvk_image_create (&d);
		byte *bytes = (byte *) malloc ((size_t) pitch * h);
		if (!bytes)
			Sys_Error ("test foveation: out of memory");
		memset (bytes, map ? 64 : 5 /* 2x2 */, (size_t) pitch * h);
		qvk_image_write (rate, 0, 0, (qvk_rect) {0, 0, w, h}, bytes, pitch);
		free (bytes);
		CountShadings (1, 0, 0, none, 64, false); // the frame that fills it: a density map is read when a pass begins to be recorded
		n = CountShadings (1, 0, 0, rate, 512, false);
		vk_check (n > 1000 && n <= 512 * 512 / 4 + 4096, "512x512 at %s: %u shadings", map ? "a quarter of the density" : "the rate 2x2", n);
		Con_SafePrintf ("draws: foveation by a %s: %u shadings for 262144 pixels", map ? "density map" : "shading rate image", n);
		n = CountShadings (1, 0, 0, rate, 512, true);
		vk_check (n > 1000 && n <= 512 * 512 / 4 + 4096, "512x512 flipped: %u shadings", n);
		n = CountShadings (1, 0, QVK_FULL_RATE, rate, 512, false);
		if (!map)
			vk_check (n == 512 * 512, "512x512 with QVK_FULL_RATE: %u shadings", n);
		Con_SafePrintf (", with QVK_FULL_RATE %u\n", n);
		qvk_image_destroy (&rate);
	}
	else
		Con_SafePrintf ("draws: no foveation on this device\n");
	qvk_frame_end ();
}

// Scissors and clears across the picture's edges and wholly beyond them.
static void Edges (void)
{
	static const qvk_rect r[] = {{0, 20, 4, 4}, {-10, -10, 4, 4}, {20, 0, 4, 4}, {0, 14, 4, 8}, {0, -40, 16, 4}, {12, -2, 9, 4}, {-3, 5, 5, 2}, {16, 16, 1, 1}};
	int					  n, k, x, y;
	for (n = 0; n < 4; n++)
	{
		const bool flipped = n & 1, clears = n & 2;
		bool	   good = true;
		qvk_image  i;
		qvk_cmd	  *c = Floats (&i, 16, 16, "test: beyond the edges", flipped);
		test_t	   t = Whole (QVK_TEST_RECT, 16, 16);
		qvk_set_view (c, &noview);
		for (k = 0; k < (int) countof (r); k++)
		{
			const qvk_draw_desc d = {.state = &t.s, .block = &t.b, .blocksize = sizeof (t.b), .count = 6, .scissor = r[k]};
			t.b.Color[0] = (float) (k + 1);
			if (clears)
				qvk_clear_rect (c, 0, r[k], t.b.Color);
			else
				qvk_draw (c, &d);
		}
		TakeFloats (c, &i, 16, 16);
		for (y = 0; y < 16; y++)
			for (x = 0; x < 16; x++)
			{
				float want = -2;
				for (k = 0; k < (int) countof (r); k++)
					want = Inside (r[k], x, y) ? (float) (k + 1) : want;
				good &= got32[((flipped ? 15 - y : y) * 16 + x) * 4] == want;
			}
		vk_check (good, "%s beyond the picture's edges, %sflipped", clears ? "clears" : "scissors", flipped ? "" : "not ");
	}
}

// Slices of a volume, one a pass and two in one: a pass that clears its own leaves the others alone.
static void Slices (void)
{
	const qvk_image_desc desc = {.name = "test volume", .format = QVK_RGBA16F, .kind = QVK_3D, .width = 16, .height = 16, .depth = 4, .levels = 2, .use = QVK_DRAWN};
	qvk_image			 i = qvk_image_create (&desc);
	float				 want[4] = {1, 2, 3, 4};
	int					 k, round;
	for (round = 0; round < 3; round++)
	{
		if (!round)
			for (k = 0; k < 4; k++)
			{
				const qvk_pass p = {.name = "test: a slice", .color = {{.image = i, .layer = k, .load = QVK_CLEAR, .clear = {want[k]}}}};
				qvk_pass_end (qvk_pass_begin (QVK_VIEWS, &p, 1));
			}
		else
		{ // (round 2: one of them is kept and drawn into, one cleared)
			const qvk_pass p = {.name = "test: two slices", .color = {{.image = i, .layer = 3, .load = round == 2 ? QVK_LOAD : QVK_CLEAR, .clear = {10}}, {.image = i, .layer = 1, .load = QVK_CLEAR, .clear = {(float) round * 20}}}};
			const float	   value[4] = {50};
			qvk_cmd		  *c = qvk_pass_begin (QVK_VIEWS, &p, 1);
			if (round == 2)
				qvk_clear_rect (c, 0, (qvk_rect) {8, 0, 8, 16}, value);
			qvk_pass_end (c);
			want[1] = (float) round * 20;
			want[3] = 10;
		}
		for (k = 0; k < 4; k++)
		{
			qvk_read (i, 0, k, (qvk_rect) {0, 0, 16, 16}, QVK_RGBA32F, got32);
			vk_check (got32[0] == want[k] && got32[255 * 4] == (round == 2 && k == 3 ? 50 : want[k]), "slices of a volume, round %d: slice %d has %g and %g, not %g", round, k, got32[0], got32[255 * 4], want[k]);
		}
	}
	qvk_image_destroy (&i);
}

// The settings word changes between two draws of one state in one pass.
static void Settings (void)
{
	static const uint32_t words[] = {0, 0x2, 0xA, 0x8, 0x8, 0};
	qvk_image			  i;
	qvk_cmd				 *c = Floats (&i, 6, 1, "test: settings", false);
	const test_t		  t = Whole (QVK_TEST_SETTINGS, 6, 1);
	int					  k;
	qvk_set_view (c, &noview);
	for (k = 0; k < 6; k++)
	{
		const qvk_draw_desc d = {.state = &t.s, .block = &t.b, .blocksize = sizeof (t.b), .count = 6, .scissor = {k, 0, 1, 1}};
		qvk_constants (words[k]);
		qvk_draw (c, &d);
	}
	qvk_constants (0);
	TakeFloats (c, &i, 6, 1);
	for (k = 0; k < 6; k++)
		vk_check (got32[k * 4] == (words[k] & 2 ? 1 : 0) && got32[k * 4 + 1] == (words[k] & 8 ? 1 : 0), "the settings word %x: a draw had %g %g of it", words[k], got32[k * 4], got32[k * 4 + 1]);
}

static void Wires (void)
{
	int k, x, y, flipped;
	for (flipped = 0; flipped < 2; flipped++)
	{ // where a pixel is
		qvk_image i;
		qvk_cmd	 *c = Floats (&i, 16, 16, "test: places", flipped);
		test_t	  t = Whole (QVK_TEST_COORDS, 16, 16);
		qvk_view  v = {0};
		float	  eyes[44] = {0};
		bool	  good = true;
		eyes[40] = eyes[41] = 16;
		eyes[42] = eyes[43] = 1 / 16.f;
		v.block[QVK_VB_EYES] = qvk_upload (eyes, sizeof (eyes));
		qvk_set_view (c, &v);
		DrawWhole (c, &t, NULL, 0);
		TakeFloats (c, &i, 16, 16);
		for (y = 0; y < 16; y++)
			for (x = 0; x < 16; x++)
			{ // (what is read are our image's rows: a flipped pass has its first at the top)
				const double want[4] = {x + 0.5, (flipped ? 15 - y : y) + 0.5, 1, 0};
				good &= Near4 (&got32[(y * 16 + x) * 4], want, 1e-3);
			}
		vk_check (good, "QVR_FRAGCOORD or QVR_DFDY is wrong in a pass that is %sflipped", flipped ? "" : "not ");
	}
	{ // wires: edges, nothing inside
		qvk_image i;
		qvk_cmd	 *c = Floats (&i, 32, 32, "test: wires", false);
		test_t	  t = Whole (QVK_TEST_RECT, 32, 32);
		int		  inside = 0, edge = 0;
		t.s.flags = QVK_WIRE;
		t.b.Rect[0] = t.b.Rect[1] = -0.75f - 1 / 32.f;
		t.b.Rect[2] = t.b.Rect[3] = 0.75f - 1 / 32.f;
		t.b.Color[0] = 1;
		qvk_set_view (c, &noview);
		DrawWhole (c, &t, NULL, 0);
		TakeFloats (c, &i, 32, 32);
		for (y = 0; y < 32; y++)
			for (x = 0; x < 32; x++)
				if (got32[(y * 32 + x) * 4] == 1)
				{
					const int a = 32 - 1 - x; // the diagonal goes from the right bottom to the left top
					if (abs (x - 4) <= 1 || abs (y - 4) <= 1 || abs (x - 28) <= 1 || abs (y - 28) <= 1 || abs (y - a) <= 1)
						edge++;
					else
						inside++;
				}
		vk_check (edge > 80 && !inside, "a wire rectangle has %d pixels at its edges, %d elsewhere", edge, inside);
	}
	{ // slopes: the offset goes with the slope of the depth, 1/64 a pixel here
		qvk_image	   i = Target ("test colour", QVK_RGBA8, 32, 32, 1, 1, 0), z = Target ("test slope", QVK_D32F, 32, 32, 1, 1, 0);
		const qvk_pass p = {.name = "test: slopes", .color = {{.image = i, .load = QVK_CLEAR}}, .depth = {.image = z, .load = QVK_CLEAR}};
		static float   got[2][32 * 32];
		bool		   good = true;
		for (k = 0; k < 2; k++)
		{
			test_t		  t = Whole (QVK_TEST_RECT, 32, 32);
			qvk_draw_desc d = {.state = &t.s, .block = &t.b, .blocksize = sizeof (t.b), .count = 6, .slope = k ? -2.f : 0.f}; // GL's: two slopes to the front
			qvk_cmd		 *c = qvk_pass_begin (QVK_VIEWS, &p, 1);
			t.s.z = QVK_Z_ALWAYS_WRITE;
			t.b.Z[0] = 0.25f;
			t.b.Z[1] = 0.75f;
			qvk_set_view (c, &noview);
			qvk_draw (c, &d);
			qvk_pass_end (c);
			qvk_read (z, 0, 0, (qvk_rect) {0, 0, 32, 32}, QVK_R32F, got[k]);
		}
		for (k = 0; k < 32 * 32; k++)
			good &= fabs (got[0][k] - (0.25 + (k % 32 + 0.5) / 64)) < 1e-4 && fabs (got[1][k] - got[0][k] - 2.0 / 64) < 1e-4;
		vk_check (good, "a slope's offset: %f became %f", got[0][33], got[1][33]);
		qvk_image_destroy (&i);
		qvk_image_destroy (&z);
	}
	if (vk_caps.viewport_index)
	{ // 16 viewports in one draw
		qvk_image i;
		qvk_cmd	 *c = Floats (&i, 32, 32, "test: many viewports", false);
		qvk_rect  r[16];
		test_t	  t = Whole (QVK_TEST_MANY, 32, 32);
		bool	  good = true;
		for (k = 0; k < 16; k++)
			r[k] = (qvk_rect) {k % 4 * 8 + 1, k / 4 * 8 + 1, 6, 6 - k % 5};
		t.b.Color[0] = 1;
		qvk_viewports (c, r, 16);
		qvk_set_view (c, &noview);
		{
			const qvk_draw_desc d = {.state = &t.s, .block = &t.b, .blocksize = sizeof (t.b), .count = 6, .instances = 15, .firstinstance = 1};
			qvk_draw (c, &d);
		}
		TakeFloats (c, &i, 32, 32);
		for (y = 0; y < 32; y++)
			for (x = 0; x < 32; x++)
			{
				const int n = y / 8 * 4 + x / 8;
				good &= got32[(y * 32 + x) * 4] == (n && Inside (r[n], x, y) ? 1 : -2);
			}
		vk_check (good, "a draw into 15 of 16 viewports");
	}
	Edges ();
	Slices ();
	Settings ();
	qvk_frame_end ();
	Con_SafePrintf ("draws: places, wires, slopes, edges, a volume's slices, the settings word%s\n", vk_caps.viewport_index ? ", 16 viewports" : "");
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Buffers of a draw, big blocks, what shaders write.

static void Words (qvk_cmd *c, qvk_range from, qvk_range to, uint32_t count, uint32_t times, uint32_t plus, bool apart)
{
	const qvk_block_test_words b = {count, times, plus};
	const qvk_bind			   binds[2] = {{0, from}, {1, to}};
	const qvk_dispatch_desc	   d = {.program = QVK_TEST_WORDS, .block = &b, .blocksize = sizeof (b), .storage = binds, .numstorage = 2, .x = (count + 15) / 16, .y = 1, .z = 1, .apart = apart};
	qvk_dispatch (c, &d);
}

static void Buffers (void)
{
	int k, e;
	{ // three buffers, every fourth draw without one: it reads zeros
		float		first[64][4], second[64][4], third[64][4];
		qvk_image	i;
		qvk_cmd	   *c;
		qvk_buffer	buffer;
		qvk_range	r;
		for (k = 0; k < 64; k++)
			for (e = 0; e < 4; e++)
				first[k][e] = (float) Below (100), second[k][e] = (float) Below (100), third[k][e] = (float) Below (100);
		buffer = qvk_buffer_create ("test first", sizeof (first), first);
		r = qvk_upload (third, sizeof (third));
		c = Floats (&i, 64, 1, "test: storage", false);
		qvk_set_view (c, &noview);
		for (k = 0; k < 64; k++)
		{
			test_t		   t = Whole (QVK_TEST_STORAGE, 64, 1);
			const qvk_bind b[3] = {{15, r}, {0, qvk_all (buffer)}, {4, k & 3 ? qvk_upload (second, sizeof (second)) : (qvk_range) {0}}}; // (the checker refuses one that isn't named)
			qvk_draw_desc  d = {.state = &t.s, .block = &t.b, .blocksize = sizeof (t.b), .count = 6, .scissor = {k, 0, 1, 1}, .storage = b, .numstorage = 3};
			t.b.Which = (uint32_t) (k & 3 ? k : k & 15) << 8; // (the empty buffer has 256 bytes)
			t.b.Color[0] = (float) k;
			qvk_draw (c, &d);
		}
		qvk_pass_end (c);
		qvk_submit (QVK_VIEWS);
		// Simulate the next seat immediately reusing the first seat's fragment input.
		// The draw must see the old data, even when both seats submit in the same frame.
		c = qvk_stream_cmd (QVK_BEFORE);
		const qvk_bind write = {1, qvk_all (buffer)};
		const qvk_dispatch_desc reuse = {.program = QVK_TEST_WORDS, .storage = &write, .numstorage = 1};
		vk_check (vk_dispatch_waits (c, &reuse) & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, "a compute overwrite must wait for submitted fragment reads");
		vk_check (vk_dispatch_waits (c, &reuse) & VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT, "a compute overwrite must wait for earlier read-only dispatches");
		Words (c, r, write.r, sizeof (third) / sizeof (uint32_t), 1, 0, false);
		vk_check (!vk_dispatch_waits (c, &reuse), "repeated dispatch with no new readers");
		vk_check (qvk_read (i, 0, 0, (qvk_rect) {0, 0, 64, 1}, QVK_RGBA32F, got32), "read the first seat after the overwrite");
		qvk_image_destroy (&i);
		for (k = 0; k < 64; k++)
		{
			const int at = k & 3 ? k : k & 15;
			double	  want[4];
			for (e = 0; e < 4; e++)
				want[e] = (e ? 0 : k) + first[at][e] + (k & 3 ? 2 * second[at][e] : 0) + 4 * third[at][e];
			vk_check (Near4 (&got32[k * 4], want, 1e-3), "a draw's buffers, draw %d: %f, not %f", k, got32[k * 4], want[0]);
		}
		qvk_buffer_destroy (&buffer);
	}
	{ // two blocks over 1 KiB in one pass, both with unset array fields
		qvk_block_test_big	 b = {0};
		const qvk_state		 s = {.program = QVK_TEST_BIG, .cull = QVK_CULL_NONE};
		const qvk_draw_desc	 d = {.state = &s, .block = &b, .blocksize = sizeof (b), .count = 3, .scissor = {0, 0, 32, 1}};
		const qvk_draw_desc	 d2 = {.state = &s, .block = &b, .blocksize = sizeof (b), .count = 3, .scissor = {0, 1, 32, 1}};
		const qvk_image_desc one = {.name = "test texel", .format = QVK_RGBA32F, .width = 1, .height = 1};
		qvk_image			 i, texel = qvk_image_create (&one);
		const float			 value[4] = {100, 200, 300, 400};
		qvk_cmd				*c;
		float				 want[2][16][4];
		bool				 good = true;
		qvk_image_write (texel, 0, 0, (qvk_rect) {0, 0, 1, 1}, value, 16);
		c = Floats (&i, 32, 2, "test: big blocks", false);
		qvk_set_view (c, &noview);
		for (k = 0; k < 2; k++)
		{
			for (e = 0; e < 64; e++)
				want[k][e / 4][e % 4] = b.Values[e / 4][e % 4] = (float) Below (1000);
			b.Which = (uint32_t) k + 5;
			b.Source_ = qvk_sample (texel, QVK_NEAREST);
			qvk_draw (c, k ? &d2 : &d);
		}
		TakeFloats (c, &i, 32, 2);
		for (k = 0; k < 64; k++)
		{
			double v[4];
			for (e = 0; e < 4; e++)
				v[e] = k % 32 < 16 ? want[k / 32][k % 32][e] : value[e] + 5 + k / 32;
			good &= Near4 (&got32[k * 4], v, 1e-3);
		}
		vk_check (good, "a block of 264 bytes");
		qvk_image_destroy (&texel);
	}
	{ // a vertex shader writes, the next dispatch reads it, a third one reads that; and again
		qvk_buffer	  written = qvk_buffer_create ("test written", 256 * 4, NULL), sum = qvk_buffer_create ("test sum", 256 * 4, NULL);
		qvk_image	  i = Target ("test colour", QVK_RGBA8, 8, 8, 1, 1, 0);
		uint32_t	  got[256];
		bool		  good = true;
		int			  round;
		for (round = 0; round < 8; round++)
		{
			const qvk_pass		p = {.name = "test: a vertex shader writes", .color = {{.image = i, .load = QVK_CLEAR}}};
			test_t				t = Whole (QVK_TEST_WRITE, 8, 8);
			const qvk_bind		b = {1, qvk_all (written)};
			const qvk_draw_desc d = {.state = &t.s, .block = &t.b, .blocksize = sizeof (t.b), .count = 256, .storage = &b, .numstorage = 1};
			qvk_cmd			   *c = qvk_pass_begin (QVK_BEFORE, &p, 1);
			qvk_range			between = qvk_gpu_space (256 * 4);
			t.s.topology = QVK_TRIANGLE_STRIP;
			t.b.Which = (uint32_t) (round * 1000) << 8;
			qvk_set_view (c, &noview);
			qvk_draw (c, &d);
			qvk_pass_end (c);
			c = qvk_stream_cmd (QVK_BEFORE);
			Words (c, qvk_all (written), between, 256, 3, 1, false);
			Words (c, between, qvk_all (sum), 256, 2, 5, false);
			if (round & 1)
				qvk_frame_end ();
		}
		qvk_read_buffer (qvk_all (sum), got);
		for (k = 0; k < 256; k++)
			good &= got[k] == ((uint32_t) k * 7 + 7000) * 6 + 7;
		vk_check (good, "written by a vertex shader, read by two dispatches: %u at 1, not %u", got[1], 7007u * 6 + 7);
		qvk_buffer_destroy (&written);
		qvk_buffer_destroy (&sum);
		qvk_image_destroy (&i);
	}
	{ // dispatches make vertices, indices and the numbers of a multi-draw; a draw takes all three in the same stream
		enum { MESHES = 4 };
		float		   mesh[MESHES * 6][4];
		uint32_t	   index[MESHES * 6 + 2], args[MESHES][5], zero = 0;
		qvk_range	   v, x, a;
		qvk_image	   i;
		qvk_cmd		  *c = qvk_stream_cmd (QVK_VIEWS);
		const qvk_state s = {.program = QVK_TEST_LAYOUT_AT (QVK_V_VEC4), .vertex = QVK_V_VEC4, .cull = QVK_CULL_NONE};
		qvk_block_test_layout b = {{2 / 8.f, 2 / 8.f}, 0, 1};
		int			   round;
		for (k = 0; k < MESHES * 6; k++)
			for (e = 0; e < 4; e++)
				mesh[k][e] = (float) (Below (100) + 1);
		for (k = 0; k < MESHES * 6 + 2; k++)
			index[k] = (uint32_t) q_max (k - 2, 0);
		for (k = 0; k < MESHES; k++)
		{ // count, instances, first, base, first instance: triangle k of the picture
			const uint32_t one[5] = {3, 1, 2 + (uint32_t) k * 3, k == 3 ? 3 : 0, (uint32_t) k};
			memcpy (args[k], one, sizeof (one));
		}
		(void) zero;
		v = qvk_gpu_space (sizeof (mesh));
		x = qvk_gpu_space (sizeof (index));
		a = qvk_gpu_space (sizeof (args));
		Words (c, qvk_upload (mesh, sizeof (mesh)), v, MESHES * 24, 1, 0, false);
		Words (c, qvk_upload (index, sizeof (index)), x, MESHES * 6 + 2, 1, 0, true);
		Words (c, qvk_upload (args, sizeof (args)), a, MESHES * 5, 1, 0, true);
		for (round = 0; round < 2; round++)
		{
			qvk_draw_desc d = {.state = &s, .block = &b, .blocksize = sizeof (b), .vertices = {v}, .indices = x, .indexbytes = 4, .indirect = a, .numindirect = MESHES};
			c = Floats (&i, 8, 8, "test: a multi-draw", false);
			qvk_set_view (c, &noview);
			if (round)
			{ // the same without indices: count, instances, first, first instance
				uint32_t flat[MESHES][4];
				for (k = 0; k < MESHES; k++)
				{
					flat[k][0] = 3, flat[k][1] = 1, flat[k][2] = (uint32_t) k * 3, flat[k][3] = 0;
				}
				d.indices.size = 0;
				d.indirect = qvk_upload (flat, sizeof (flat));
			}
			qvk_draw (c, &d);
			TakeFloats (c, &i, 8, 8);
			for (k = 0; k < MESHES + 1; k++)
			{ // the last one of the first round has its base: it lands a triangle further
				double	  want[4];
				const int t = round ? k : k == 4 ? 4 : k;
				if ((round && k == 4) || (!round && k == 3))
				{
					vk_check (got32[k * 4] == -2, "a multi-draw, round %d: triangle %d is there", round, k);
					continue;
				}
				for (e = 0; e < 4; e++)
					want[e] = mesh[t * 3 + 2][e];
				vk_check (Near4 (&got32[k * 4], want, 1e-3), "a multi-draw out of dispatches, round %d: triangle %d has %f, not %f", round, k, got32[k * 4], want[0]);
			}
		}
	}
	{ // a draw reads vertices, indices and its numbers, a dispatch then writes them anew for the next draw: it waits for the first
		float				  mesh[2][3][4];
		const uint32_t		  index[3] = {0, 1, 2}, args[5] = {3, 1, 0, 0, 0};
		const qvk_state		  s = {.program = QVK_TEST_LAYOUT_AT (QVK_V_VEC4), .vertex = QVK_V_VEC4, .cull = QVK_CULL_NONE};
		qvk_block_test_layout b = {{2 / 8.f, 2 / 8.f}, 0, 1};
		qvk_buffer			  v = qvk_buffer_create ("test vertices", sizeof (mesh[0]), NULL), x = qvk_buffer_create ("test indices", sizeof (index), NULL), a = qvk_buffer_create ("test numbers", sizeof (args), NULL);
		qvk_draw_desc		  d = {.state = &s, .block = &b, .blocksize = sizeof (b), .vertices = {qvk_all (v)}, .indices = qvk_all (x), .indexbytes = 4, .indirect = qvk_all (a), .numindirect = 1};
		const VkPipelineStageFlags2 all = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT | VK_PIPELINE_STAGE_2_VERTEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT;
		const qvk_dispatch_desc	 any = {.program = QVK_TEST_WORDS};
		qvk_image			  i[2];
		int					  round;
		for (round = 0; round < 2; round++)
		{
			qvk_cmd *c = qvk_stream_cmd (QVK_VIEWS);
			qvk_pass p = {.name = "test: vertices of a dispatch"};
			for (k = 0; k < 12; k++)
				mesh[round][k / 4][k % 4] = (float) (Below (100) + 1);
			vk_check (!round || (vk_dispatch_waits (c, &any) & all) == all, "a dispatch behind a pass doesn't wait for its vertices");
			Words (c, qvk_upload (mesh[round], sizeof (mesh[round])), qvk_all (v), 12, 1, 0, false);
			vk_check (!vk_dispatch_waits (c, &any), "a second dispatch waits for the vertices again");
			Words (c, qvk_upload (index, sizeof (index)), qvk_all (x), 3, 1, 0, true);
			Words (c, qvk_upload (args, sizeof (args)), qvk_all (a), 5, 1, 0, true);
			i[round] = Target ("test floats", QVK_RGBA32F, 8, 8, 1, 1, 0);
			p.color[0] = (qvk_target) {.image = i[round], .load = QVK_CLEAR};
			c = qvk_pass_begin (QVK_VIEWS, &p, 1);
			qvk_set_view (c, &noview);
			qvk_draw (c, &d);
			qvk_pass_end (c);
		}
		for (round = 0; round < 2; round++)
		{
			double want[4];
			for (e = 0; e < 4; e++)
				want[e] = mesh[round][2][e];
			qvk_read (i[round], 0, 0, (qvk_rect) {0, 0, 8, 8}, QVK_RGBA32F, got32);
			vk_check (Near4 (got32, want, 1e-3), "vertices written behind a draw that reads them, picture %d: %f, not %f", round, got32[0], want[0]);
			qvk_image_destroy (&i[round]);
		}
		{ // the same behind a target that has no way home, whose barrier would hide a missing one from the layer
			const qvk_draw_desc plain = {.state = &s, .block = &b, .blocksize = sizeof (b), .vertices = {qvk_all (v)}, .count = 3};
			qvk_image tile = Target ("test tile", QVK_RGBA8, 8, 8, 1, 1, QVK_TILE);
			qvk_pass  p = {.name = "test: vertices, nothing kept", .color = {{.image = tile, .load = QVK_CLEAR, .store = QVK_DROP}}};
			qvk_cmd	 *c = qvk_pass_begin (QVK_VIEWS, &p, 1);
			qvk_set_view (c, &noview);
			qvk_draw (c, &d);
			qvk_draw (c, &plain); // (the layer doesn't look what an indirect one reads)
			qvk_pass_end (c);
			Words (qvk_stream_cmd (QVK_VIEWS), qvk_upload (mesh[0], sizeof (mesh[0])), qvk_all (v), 12, 1, 0, false);
			qvk_image_destroy (&tile);
		}
		qvk_buffer_destroy (&v);
		qvk_buffer_destroy (&x);
		qvk_buffer_destroy (&a);
	}
	{ // a dispatch of no groups does nothing
		const uint32_t			   ones[16] = {1, 1, 1, 1}, zeros[16] = {0};
		uint32_t				   got[16];
		qvk_buffer				   from = qvk_buffer_create ("test ones", sizeof (ones), ones), to = qvk_buffer_create ("test zeros", sizeof (zeros), zeros);
		const qvk_block_test_words b = {16, 7, 3};
		const qvk_bind			   binds[2] = {{0, qvk_all (from)}, {1, qvk_all (to)}};
		for (k = 0; k < 3; k++)
		{
			const qvk_dispatch_desc d = {.program = QVK_TEST_WORDS, .block = &b, .blocksize = sizeof (b), .storage = binds, .numstorage = 2, .x = k != 0, .y = k != 1, .z = k != 2};
			qvk_dispatch (qvk_stream_cmd (QVK_VIEWS), &d);
			qvk_read_buffer (qvk_all (to), got);
			vk_check (!got[0], "a dispatch of 0 groups wrote %u", got[0]);
		}
		qvk_buffer_destroy (&from);
		qvk_buffer_destroy (&to);
	}
	{ // images as storage: one read, a level of another written, which a pass then samples
		const qvk_image_desc fromdesc = {.name = "test from", .format = QVK_RGBA16F, .width = 16, .height = 16, .use = QVK_STORED};
		const qvk_image_desc todesc = {.name = "test to", .format = QVK_RGBA16F, .width = 32, .height = 32, .levels = 2, .use = QVK_STORED | QVK_DRAWN};
		qvk_image			 from = qvk_image_create (&fromdesc), to = qvk_image_create (&todesc), more = qvk_image_create (&fromdesc);
		const float			 start[4] = {1, 2, 3, 4}, black[4] = {0}, added[4] = {50, 60, 70, 80};
		int					 round;
		qvk_image_clear (from, start);
		qvk_image_clear (to, black);
		qvk_image_clear (more, added);
		for (round = 0; round < 5; round++)
		{
			const qvk_view_of			  level = {.level = 1, .levels = 1};
			const qvk_block_test_image	  b = {{2, 3, 4, (float) round}, qvk_sample (more, QVK_NEAREST)};
			const qvk_bind_image		  images[2] = {{0, from, 0}, {1, to, 1}};
			const qvk_dispatch_desc		  d = {.program = QVK_TEST_IMAGE, .block = &b, .blocksize = sizeof (b), .images = images, .numimages = 2, .x = 2, .y = 2, .z = 1};
			const qvk_block_test_sample	  q = {.At = {0, 0, 0, 0}, .Step = {1 / 16.f, 1 / 16.f}, .Flat_ = qvk_sample_part (to, QVK_NEAREST, &level)};
			const double				  want[4] = {2 + 10 + 50, 6 + 10 + 60, 12 + 10 + 70, 4 * round + 10 + 80};
			float						  eyes[44] = {0};
			qvk_view					  v = {0};
			qvk_cmd						 *c = qvk_stream_cmd (QVK_VIEWS);
			eyes[32] = 10;
			if (round == 4) // (its index was kept: whoever samples through it isn't known)
				for (k = 0; k < 6; k++)
					qvk_frame_end ();
			v.block[QVK_VB_EYES] = qvk_upload (eyes, sizeof (eyes));
			vk_check (vk_dispatch_waits (c, &d) & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT, "a dispatch that writes an image doesn't wait for its readers, round %d", round);
			vk_image (to)->desc.use |= QVK_IN_TURNS;
			vk_check (!(vk_dispatch_waits (c, &d) & VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT), "a dispatch waits for the readers of an image that takes turns, round %d", round);
			vk_image (to)->desc.use &= ~(uint32_t) QVK_IN_TURNS;
			qvk_set_view (c, &v);
			qvk_dispatch (c, &d);
			DrawSample (&q, "test: a stored image");
			vk_check (Near4 (&got32[0], want, 1e-2) && Near4 (&got32[255 * 4], want, 1e-2), "a stored image, round %d: %f %f %f %f, not %f %f %f %f", round, got32[0], got32[1], got32[2], got32[3], want[0],
					  want[1], want[2], want[3]);
		}
		qvk_image_destroy (&from);
		qvk_image_destroy (&more);
		qvk_image_destroy (&to);
	}
	qvk_frame_end ();
	Con_SafePrintf ("draws: buffers of a draw, big blocks, dispatches behind vertex shaders and before multi-draws, stored images\n");
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Pipelines: the warm list, the file, a missing one.

static bool Red (const qvk_state *s) // draws with it into a small picture; true: something came
{
	qvk_image i;
	qvk_cmd	 *c = Floats (&i, 4, 4, "test: pipelines", false);
	test_t	  t = Whole (s->program, 4, 4);
	t.s = *s;
	t.b.Color[0] = t.b.Color[3] = 1;
	t.b.Cut[0] = t.b.Cut[1] = -2;
	t.b.Cut[2] = 2;
	qvk_set_view (c, &noview);
	DrawWhole (c, &t, NULL, 0);
	TakeFloats (c, &i, 4, 4);
	return got32[0] == 1;
}

static bool WaitForThem (void)
{
	const double end = Sys_DoubleTime () + 60;
	while (qvk_pipelines_left () && Sys_DoubleTime () < end)
		;
	return !qvk_pipelines_left ();
}

static void Same (void) // some passes and chains, each time the same ones
{
	test_t last;
	int	   n;
	seed = 12345;
	for (n = 0; n < 24; n++)
		RandomPass (n, DRAWS, &last);
	Chains (16);
	qvk_frame_end ();
}

// What a run records is what a later one's warm list needs: nothing is missed then.
static char *RoundTrip (void) // the list; free it
{
	const char	  *path = "vkselftest_pipelines.txt", *mine[] = {"test", "-vkselftest", "-vkrecordpipelines", path};
	const uint64_t kept = seed;
	uint32_t	   missed;
	char		  *text;
	long		   size;
	FILE		  *f;
	com_argv = (void *) mine;
	com_argc = 4;
	fclose (Sys_fopen (path, "wb"));
	qvk_wait_idle ();
	vk_pipelines_close ();
	vk_pipelines_open ();
	vk_pipelines_patient (true);
	Same ();
	qvk_wait_idle ();
	vk_pipelines_close ();
	com_argc = 2;
	vk_pipelines_open ();
	f = Sys_fopen (path, "rb");
	fseek (f, 0, SEEK_END);
	size = ftell (f);
	fseek (f, 0, SEEK_SET);
	text = (char *) calloc (1, (size_t) size + 1);
	size = (long) fread (text, 1, (size_t) size, f);
	fclose (f);
	vk_pipelines_patient (false);
	missed = vk_pipelines_missed ();
	qvk_pipelines_warm (text, NULL, 0);
	vk_check (WaitForThem (), "the recorded pipelines aren't done after a minute");
	Same ();
	vk_check (size > 0 && vk_pipelines_missed () == missed, "%u pipelines missed that an earlier run had recorded (%ld bytes)", vk_pipelines_missed () - missed, size);
	vk_pipelines_patient (true);
	seed = kept;
	return text;
}

// The game's own list (selftest.py --warm): its programs with this device's layouts and passes.
static void GameList (const char *path)
{
	const double start = Sys_DoubleTime ();
	double		 end;
	FILE		*f = Sys_fopen (path, "rb");
	char		*text;
	int			 all;
	vk_check (f != NULL, "%s isn't there", path);
	if (!f)
		return;
	text = (char *) calloc (1, 1 << 20);
	vk_check (fread (text, 1, (1 << 20) - 1, f) > 0, "%s is empty", path);
	fclose (f);
	qvk_pipelines_warm (text, NULL, 0);
	all = qvk_pipelines_left ();
	for (end = start + 240; qvk_pipelines_left () && Sys_DoubleTime () < end;)
		;
	vk_check (all && !qvk_pipelines_left (), "%d of the game's %d pipelines aren't made", qvk_pipelines_left (), all);
	Con_SafePrintf ("draws: %d pipelines of the game's list in %.1f s\n", all, Sys_DoubleTime () - start);
	free (text);
}

// A long warm list, and somebody asks in play for one that it hasn't, then for its last one: they are made next, not at the end.
// The file is written as the list gets done.
static void LongList (const char *recorded)
{
	static const char *const blends[] = {"NONE", "ALPHA", "ADD"}, *const samples[] = {"x1", "x4"};
	static const char *const formats[] = {"RGBA8", "RGBA16F", "RGBA32F"}, *const planes[] = {"-", "0", "1", "0+1", "2", "0+2", "0+1+2"};
	const char	   *path = "vkselftest_long.bin", *mine[] = {"test", "-vkselftest", "-vkcache", path};
	const char	   *end = "play test_rect[TARGETS=0] - 1+2 NONE|RGBA|DEPTH_CLAMP|NONE|TRIANGLES scene:RGBA32F/-/x1/v1\n";
	const qvk_state asked = {.program = QVK_TEST_RECT, .cull = QVK_CULL_NONE, .flags = QVK_DEPTH_CLAMP, .planes = 6};
	const size_t	room = strlen (recorded) + 65536;
	char		   *text = (char *) malloc (room);
	int				round, a, b, s, p, d;
	com_argv = (void *) mine;
	com_argc = 4;
	for (round = 0; round < 2; round++)
	{
		int		 all, left;
		double	 start, seconds;
		uint32_t saves, unchanged;
		fclose (Sys_fopen (path, "wb"));
		qvk_wait_idle ();
		vk_pipelines_close ();
		vk_pipelines_open ();
		vk_pipelines_patient (false);
		q_strlcpy (text, recorded, room);
		for (a = 0; a < 3; a++)
			for (b = 0; b < 3; b++)
				for (s = 0; s < 2; s++)
					for (p = 0; p < 7; p++)
						for (d = 0; d < 2; d++)
							q_strlcat (text, va ("play test_rect[TARGETS=0] - %s %s|RGBA|-|NONE|TRIANGLES scene:%s/%s/%s/v1%s\n", planes[p], blends[a], formats[b], d ? "D32FS8" : "-", samples[s], a == 1 && !p ? " first" : ""), room);
		if (round)
			q_strlcat (text, end, room);
		start = Sys_DoubleTime ();
		qvk_pipelines_warm (text, NULL, 0);
		all = qvk_pipelines_left ();
		vk_check (Red (&asked), "the first draw of a %s pipeline was dropped", round ? "queued" : "missing");
		left = qvk_pipelines_left ();
		Con_SafePrintf ("draws: a state %s: drawn after %.0f ms on the first frame, %d of %d pipelines still to be made\n",
						round ? "that ends the warm list" : "that isn't in the list", (Sys_DoubleTime () - start) * 1000, left, all);
		vk_check (all < 32 || left > all / 3, "a pipeline needed now was made behind %d others", all - left);
		vk_check (WaitForThem (), "a long warm list isn't done after a minute");
		// Require a real write and repeated checks during warmup. A fixed-size cache needs only the first write.
		saves = vk_pipelines_saves (&seconds, &unchanged);
		vk_check (saves > 0 && saves + unchanged > 1, "%u writes and %u unchanged cache checks for %d pipelines", saves, unchanged, all);
		Con_SafePrintf ("draws: %d pipelines in %.0f ms, %u cache writes in %.0f ms, %u checks at the same size\n",
		                all, (Sys_DoubleTime () - start) * 1000, saves, seconds * 1000, unchanged);
	}
	vk_pipelines_patient (true);
	free (text);
}

static void Pipelines (void)
{
	static const char list[] = "# a comment\n"
							   "test   test_rect[TARGETS=0]  0x1  -  ADD|RGBA|-|NONE|TRIANGLES  scene:RGBA32F/-/x1/v1\n"
							   "test   test_rect[TARGETS=0]  -  0+2  ALPHA|RGB|DEPTH_CLAMP|NONE|TRIANGLES  scene:RGBA32F/-/x1/v1   # planes\r\n"
							   "test   test_tile[READS=2]  -  -  NONE|RGBA|-|NONE|TRIANGLES  scene:RGBA16F/D32FS8/x1>RGBA16F/D32FS8/x1/r80>RGBA8/-/x1/r81/v2/step2\n"
							   "test   test_words  -  -  -  dispatch\n"
							   "other  test_rect[TARGETS=1]  -  -  NONE|RGBA|-|NONE|TRIANGLES  scene:RGBA8/-/x1/v1\n"
							   "test   no_such_program  -  -  NONE|RGBA|-|NONE|TRIANGLES  window\n"
							   "test   test_rect[TARGETS=0]  -  -  NONE|RGBA|-|NONE|POINTS  scene:RGBA8/-/x1/v1\n";
	const qvk_state warm = {.program = QVK_TEST_RECT, .blend = QVK_BLEND_ALPHA, .cull = QVK_CULL_NONE, .flags = QVK_DEPTH_CLAMP | QVK_ONLY_RGB, .planes = 0};
	qvk_state		cold = {.program = QVK_TEST_RECT, .cull = QVK_CULL_NONE, .flags = QVK_DEPTH_CLAMP, .planes = 6};
	uint32_t		missed;
	int				k;
	const char	  **argv = (const char **) com_argv, *mine[4] = {"test", "-vkselftest", "-vkcache", "vkselftest_pipelines.bin"};
	const int		argc = com_argc, game = COM_CheckParm ("-vkwarmlist");

	if (COM_CheckParm ("-vkpack")) // the pack that is there already, taken anew: nothing in it is another one, so no pipeline goes
		vk_check (vk_pipelines_reload (com_argv[COM_CheckParm ("-vkpack") + 1]) && Red (&warm), "the shader pack can't be taken anew");
	vk_pipelines_patient (false);
	missed = vk_pipelines_missed ();
	qvk_pipelines_warm (list, "test", 0);
	vk_check (WaitForThem (), "the warm list's pipelines aren't done after a minute");
	{ // what the list made is there at once
		qvk_image  i;
		qvk_cmd	  *c = Floats (&i, 4, 4, "test: warm", false);
		test_t	   t = Whole (QVK_TEST_RECT, 4, 4);
		t.s.flags = warm.flags;
		t.s.blend = warm.blend;
		t.s.planes = 5;
		t.b.Color[0] = t.b.Color[3] = 1;
		t.b.Cut[0] = -2;
		t.b.Cut[2] = 2;
		qvk_set_view (c, &noview);
		DrawWhole (c, &t, NULL, 0);
		TakeFloats (c, &i, 4, 4);
		vk_check (got32[0] == 1, "a pipeline of the warm list isn't there");
		{
			qvk_buffer a = qvk_buffer_create ("test words", 64, NULL), b = qvk_buffer_create ("test words", 64, NULL);
			Words (qvk_stream_cmd (QVK_VIEWS), qvk_all (a), qvk_all (b), 16, 1, 0, false);
			qvk_buffer_destroy (&a);
			qvk_buffer_destroy (&b);
		}
	}
	vk_check (vk_pipelines_missed () == missed, "%u pipelines missed that the warm list has", vk_pipelines_missed () - missed);

	{ // A missing one is counted once and drawn even the first time.
		const bool first = Red (&cold);
		vk_check (first && vk_pipelines_missed () == missed + 1, "a missing pipeline: drawn %d, %u counted", first, vk_pipelines_missed () - missed);
		vk_check (WaitForThem (), "a missing pipeline isn't there after a minute");
		vk_check (Red (&cold), "a missing pipeline doesn't draw once it is made");
		vk_check (vk_pipelines_missed () == missed + 1, "a missing pipeline is counted again");
	}
	// The settings word: a program that doesn't ask for it needs no other pipeline.
	qvk_constants (0x2);
	vk_check (Red (&cold) && vk_pipelines_missed () == missed + 1, "another settings word made another pipeline of a program that doesn't read it");
	qvk_constants (0);

	{
		char *text = RoundTrip ();
		LongList (text);
		free (text);
		if (game)
			GameList (argv[game + 1]);
	}

	// The file: made, taken back, refused when a byte is another one, and when it is cut short.
	com_argv = (void *) mine;
	com_argc = 4;
	for (k = 0; k < 4; k++)
	{
		FILE *f;
		long  size;
		qvk_wait_idle ();
		vk_pipelines_close ();
		if (!k) // (what an earlier run left)
			fclose (Sys_fopen (mine[3], "wb"));
		if (k == 2 || k == 3)
		{
			byte *data;
			f = Sys_fopen (mine[3], "rb");
			vk_check (f != NULL, "no pipelines' file was written");
			if (!f)
				break;
			fseek (f, 0, SEEK_END);
			size = ftell (f);
			fseek (f, 0, SEEK_SET);
			data = (byte *) calloc (1, (size_t) size + 1);
			size = (long) fread (data, 1, (size_t) size, f);
			fclose (f);
			data[size - 1] ^= 1;
			f = Sys_fopen (mine[3], "wb");
			fwrite (data, 1, (size_t) (k == 2 ? size : size / 2), f);
			fclose (f);
			free (data);
		}
		vk_pipelines_open ();
		vk_pipelines_patient (true);
		vk_check (vk_pipelines_cached () == (k == 1), "the pipelines' file, start %d: %s", k + 1, vk_pipelines_cached () ? "taken" : "not taken");
		vk_check (Red (&warm), "a pipeline after start %d", k + 1);
	}
	com_argv = (void *) argv;
	com_argc = argc;
	qvk_wait_idle ();
	vk_pipelines_close ();
	vk_pipelines_open ();
	vk_pipelines_patient (true);
	qvk_frame_end ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Faults on purpose, and what an error's jump leaves open.

static void Fault (const char *part)
{
	vk_check (strstr (vk_errortext, part) != NULL, "a fault wasn't reported as \"%s\" but as: %s", part, vk_errortext);
	vk_errortext[0] = 0;
}

static void Faults (void)
{
	const uint32_t	  counted = vk_errors;
	qvk_image		  i = Target ("test colour", QVK_RGBA8, 8, 8, 1, 1, 0), tile = Target ("test tile", QVK_RGBA8, 8, 8, 1, 1, QVK_TILE_READ);
	const qvk_pass	  p = {.name = "test: faults", .color = {{.image = i, .load = QVK_CLEAR}}};
	test_t			  t = Whole (QVK_TEST_RECT, 8, 8);
	qvk_draw_desc	  d = {.state = &t.s, .block = &t.b, .blocksize = sizeof (t.b), .count = 6};
	qvk_dispatch_desc w = {.program = QVK_TEST_WORDS};
	qvk_cmd			 *c;
	int				  k;
	vk_errors_expected = true;
	c = qvk_stream_cmd (QVK_VIEWS);
	qvk_draw (c, &d);
	Fault ("no pass is open");
	qvk_dispatch (c, &w);
	Fault ("a block of 0 bytes, the program's has 12");
	c = qvk_pass_begin (QVK_VIEWS, &p, 1);
	qvk_draw (c, &d);
	Fault ("qvk_set_view must come first");
	qvk_set_view (c, &noview);
	d.state = NULL;
	qvk_draw (c, &d);
	Fault ("it has no state");
	d.state = &t.s;
	d.blocksize = 16;
	qvk_draw (c, &d);
	Fault ("a block of 16 bytes, the program's has 112");
	d.blocksize = sizeof (t.b);
	t.s.program = 0;
	qvk_draw (c, &d);
	Fault ("no program");
	t.s.program = QVK_TEST_WORDS;
	qvk_draw (c, &d);
	Fault ("it is a compute program");
	t.s.program = QVK_TEST_LAYOUT_AT (QVK_V_GUI);
	t.s.vertex = QVK_V_SHADOW;
	qvk_draw (c, &d);
	Fault ("attribute 1, which the layout SHADOW hasn't");
	t.s.vertex = QVK_V_NONE;
	t.s.program = QVK_TEST_TILE_AT (0);
	qvk_draw (c, &d);
	Fault ("reads the tile, and this step has no tile_reads");
	if (!vk_caps.viewport_index)
	{
		t.s.program = QVK_TEST_MANY;
		qvk_draw (c, &d);
		Fault (vk_programs (NULL)[QVK_TEST_MANY].stages ? "it writes gl_ViewportIndex" : "only pc");
	}
	qvk_dispatch (c, &w);
	Fault ("qvk_dispatch in pass \"test: faults\"");
	vk_check (!qvk_pass_begin (QVK_VIEWS, &p, 1), "a second pass begins in a stream that has one open");
	Fault ("its stream has \"test: faults\" open");
	qvk_pass_next (c);
	Fault ("no step after its 1");
	qvk_pass_end (c);
	qvk_pass_end (c);
	Fault ("ended twice");
	{
		const qvk_pass chain[2] = {{.name = "test: chain", .color = {{.image = i, .load = QVK_CLEAR}}}, {.name = "test: chain, 2", .color = {{.image = i, .load = QVK_LOAD}}, .tile_reads = 1}};
		vk_check (!qvk_pass_begin (QVK_VIEWS, chain, 2), "a chain that reads an image without QVK_TILE_READ begins");
		Fault ("wasn't made with QVK_TILE_READ");
	}
	if (vk_caps.rate_image)
	{
		const qvk_image_desc desc = {.name = "test short grid", .format = QVK_R8UI, .width = 1, .height = 1, .use = QVK_RATE};
		qvk_image rate = qvk_image_create (&desc);
		qvk_image wide = Target ("test wide target", QVK_RGBA8, vk_caps.rate_width + 1, vk_caps.rate_height, 1, 1, 0);
		const qvk_pass shortgrid = {.name = "test: grid", .color = {{.image = wide, .load = QVK_CLEAR}}, .area = {0, 0, 1, 1}, .rate = rate};
		vk_check (!qvk_pass_begin (QVK_VIEWS, &shortgrid, 1), "pass began with a short rate image");
		Fault ("does not cover");
		qvk_image_destroy (&rate);
		qvk_image_destroy (&wide);
	}
	c = qvk_pass_begin (QVK_VIEWS, &(qvk_pass) {.name = "test: nothing"}, 1);
	vk_check (!c, "a pass without targets begins");
	Fault ("no target");
	{ // what is drawn into it goes nowhere, and nothing more is said
		const uint32_t	 so_far = vk_errors;
		const float		 value[4] = {1};
		qvk_set_view (c, &noview);
		qvk_viewports (c, &(qvk_rect) {0, 0, 4, 4}, 1);
		qvk_stencil_default (c, QVK_ST_OFF);
		qvk_clear_rect (c, 0, (qvk_rect) {0, 0, 4, 4}, value);
		qvk_draw (c, &d);
		qvk_pass_next (c);
		qvk_pass_end (c);
		vk_check (vk_errors == so_far, "a refused pass that is drawn into: %s", vk_errortext);
	}
	{ // a storage image that is missing, one that nobody may store to; and the same dispatch without a fault
		const qvk_image_desc	   desc = {.name = "test stored", .format = QVK_RGBA16F, .width = 16, .height = 16, .use = QVK_STORED};
		qvk_image				   stored = qvk_image_create (&desc);
		const qvk_block_test_image b = {{1, 1, 1, 1}, qvk_sample (tile, QVK_NEAREST)};
		qvk_bind_image			   images[2] = {{0, stored, 0}, {1, i, 0}};
		qvk_dispatch_desc		   e = {.program = QVK_TEST_IMAGE, .block = &b, .blocksize = sizeof (b), .images = images, .numimages = 1, .x = 1, .y = 1, .z = 1};
		uint32_t				   so_far;
		qvk_image				   other = qvk_image_create (&desc);
		c = qvk_stream_cmd (QVK_VIEWS);
		qvk_set_view (c, &noview);
		qvk_dispatch (c, &e);
		Fault ("a storage image that it uses is missing");
		e.numimages = 2;
		qvk_dispatch (c, &e);
		Fault ("wasn't made with QVK_STORED");
		images[1].image = other;
		so_far = vk_errors;
		qvk_dispatch (c, &e);
		vk_check (vk_errors == so_far, "a dispatch after two that were refused: %s", vk_errortext);
		qvk_image_destroy (&stored);
		qvk_image_destroy (&other);
	}
	vk_errors_expected = false;
	k = (int) (vk_errors - counted);
	vk_errors = counted; // (they were asked for)

	// Three streams with a pass open, one of them in its first of two steps, and an error jumps out.
	{
		const qvk_pass chain[2] = {{.name = "test: left open", .color = {{.image = tile, .load = QVK_CLEAR}}}, {.name = "test: left open, 2", .color = {{.image = tile, .load = QVK_LOAD}}}};
		int			   round;
		for (round = 0; round < 3; round++)
		{
			qvk_pass_begin (QVK_BEFORE, &p, 1);
			c = qvk_pass_begin (QVK_VIEWS, chain, 2);
			if (round == 1)
				qvk_pass_next (c);
			qvk_label_begin (c, "left open");
			qvk_pass_begin (QVK_WINDOW, &(qvk_pass) {.name = "test: window", .color = {{.image = tile, .load = QVK_CLEAR}}}, 1);
			qvk_passes_abort ();
			qvk_passes_abort (); // (nothing is open: nothing happens)
			qvk_frame_end ();
		}
		c = qvk_pass_begin (QVK_VIEWS, &p, 1);
		vk_check (c != NULL, "no pass begins after qvk_passes_abort");
		qvk_pass_end (c);
	}
	vk_check (vk_errors == counted, "qvk_passes_abort: %s", vk_errortext);
	qvk_image_destroy (&i);
	qvk_image_destroy (&tile);
	qvk_frame_end ();
	Con_SafePrintf ("draws: %d faults on purpose, each named; passes left open are ended\n", k);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What a draw costs the CPU.

static void Speed (void)
{
	static const char *const kinds[] = {"the same state, another block", "every 8th draw another program and state", "and three buffers, one of them another each draw"};
	qvk_image				 i = Target ("test colour", QVK_RGBA8, 256, 256, 1, 1, 0), z = Target ("test depth", QVK_D32F_S8, 256, 256, 1, 1, 0);
	const qvk_pass			 p = {.name = "test: speed", .color = {{.image = i, .load = QVK_CLEAR}}, .depth = {.image = z, .load = QVK_CLEAR}};
	float					 data[4] = {0};
	const qvk_buffer		 still = qvk_buffer_create ("test still", 1024, NULL);
	int						 kind, round, k;
	for (kind = 0; kind < 3; kind++)
	{
		double best = 1e9;
		for (round = 0; round < 8; round++)
		{
			const qvk_range moving = qvk_upload (NULL, 256 * 256);
			test_t			t = Whole (kind == 2 ? QVK_TEST_STORAGE : QVK_TEST_RECT, 256, 256);
			qvk_state		s[4];
			qvk_bind		b[3] = {{0, qvk_all (still)}, {4, qvk_all (still)}, {15, moving}};
			qvk_draw_desc	d = {.block = &t.b, .blocksize = sizeof (t.b), .count = 3, .storage = b, .numstorage = kind == 2 ? 3 : 0};
			double			start;
			qvk_cmd		   *c = qvk_pass_begin (QVK_VIEWS, &p, 1);
			b[2].r.size = 256;
			t.b.Rect[2] = t.b.Rect[3] = -0.99f;
			for (k = 0; k < 4; k++)
			{
				s[k] = t.s;
				s[k].z = (uint8_t) (k & 1 ? QVK_Z_TEST : QVK_Z_WRITE);
				s[k].blend = (uint8_t) (k & 2 ? QVK_BLEND_ALPHA : QVK_BLEND_NONE);
				s[k].flags = k == 3 ? QVK_DEPTH_CLAMP : 0;
			}
			qvk_set_view (c, &noview);
			for (k = 0; k < 4; k++)
			{ // (their pipelines)
				d.state = &s[k];
				qvk_draw (c, &d);
			}
			start = Sys_DoubleTime ();
			for (k = 0; k < SPEEDS; k++)
			{
				t.b.Color[0] = (float) k;
				d.state = &s[kind ? k >> 3 & 3 : 0];
				b[2].r.ofs = moving.ofs + (uint32_t) (k & 255) * 256;
				qvk_draw (c, &d);
			}
			best = q_min (best, Sys_DoubleTime () - start);
			qvk_pass_end (c);
			qvk_frame_end ();
		}
		Con_SafePrintf ("draws: %d draws, %s: %.0f ns a draw (the best of 8%s)\n", SPEEDS, kinds[kind], best * 1e9 / SPEEDS, vk_validating ? ", under validation: no figure of the core's" : "");
	}
	(void) data;
	{
		qvk_buffer b = still;
		qvk_buffer_destroy (&b);
	}
	qvk_image_destroy (&i);
	qvk_image_destroy (&z);
	qvk_frame_end ();
}

// Read both indirect commands and indices back. Include a completely
// culled group, a tile crossing two scan boundaries, and a single kept command.
static void ArrayMerge (void)
{
	enum { N = 132, ROOM = N * 8 };
	uint32_t items[N][4] = {0}, source[N][5] = {0}, input[ROOM], expected[ROOM] = {0}, got[ROOM], cmd[3][5];
	const unsigned first[] = {0, 2, N - 1, N};
	unsigned counts[3] = {0};
	for (unsigned j = 0; j < ROOM; ++j)
		input[j] = 1000 + j;
	for (unsigned g = 0; g < 3; ++g)
	{
		items[g][1] = first[g] | ((first[g+1] - first[g]) << 16);
		for (unsigned i = first[g]; i < first[g+1]; ++i)
		{
			const bool kept = i >= 99;
			const unsigned n = g == 0 ? 0 : kept ? 5 : i % 8;
			items[i][0] = i | (kept ? 0x80000000u : 0u);
			items[i][2] = first[g] * 8;
			items[i][3] = kept ? 3 : 0;
			source[i][0] = n;
			source[i][2] = 8 * i;
			for (unsigned j = 0; j < (kept ? 3 : n); ++j)
				expected[items[i][2] + counts[g]++] = input[8*i + j];
		}
	}
	qvk_buffer commands = qvk_buffer_create ("merged commands", sizeof (cmd), NULL);
	qvk_buffer output = qvk_buffer_create ("merged indices", sizeof (got), NULL);
	const qvk_range src = qvk_upload (source, sizeof (source));
	const qvk_bind b[] = {{4, src}, {5, src}, {6, qvk_all (commands)}, {7, qvk_upload (items, sizeof (items))},
		{8, qvk_upload (input, sizeof (input))}, {9, qvk_all (output)}};
	const qvk_block_world_arrays_merge block = {.IndexBase = 7};
	const qvk_dispatch_desc d = {.program = QVK_WORLD_ARRAYS_MERGE, .block = &block, .blocksize = sizeof (block),
		.storage = b, .numstorage = countof (b), .x = 3, .y = 1, .z = 1};
	qvk_dispatch (qvk_stream_cmd (QVK_VIEWS), &d);
	vk_check (qvk_read_buffer (qvk_all (commands), cmd) && qvk_read_buffer (qvk_all (output), got), "array merge readback");
	for (unsigned g = 0; g < 3; ++g)
	{
		const unsigned base = first[g] * 8;
		const uint32_t wanted[] = {counts[g], 1, 7 + base, 0, 0};
		vk_check (!memcmp (cmd[g], wanted, sizeof (wanted)), "array merge command %u", g);
		vk_check (!memcmp (got + base, expected + base, counts[g] * 4), "array merge contents %u", g);
	}
	qvk_buffer_destroy (&commands);
	qvk_buffer_destroy (&output);
}

// The mock and runtime target conventions, without an eyes block, as in spacewarp::eyePass.
static void SpaceWarpRows (void)
{
	const qvk_rect all = {0, 0, 8, 8};
	qvk_image d = qvk_image_create (&(qvk_image_desc){.name = "source depth", .kind = QVK_2D_ARRAY, .format = QVK_R32F, .width = 8, .height = 8});
	qvk_image m = qvk_image_create (&(qvk_image_desc){.name = "source motion", .kind = QVK_2D_ARRAY, .format = QVK_RGBA32F, .width = 8, .height = 8});
	qvk_image color = qvk_image_create (&(qvk_image_desc){.name = "motion output", .format = QVK_RGBA16F, .width = 8, .height = 8, .use = QVK_DRAWN | QVK_COPIED});
	qvk_image z = qvk_image_create (&(qvk_image_desc){.name = "depth output", .format = QVK_D32F, .width = 8, .height = 8, .use = QVK_DRAWN});
	float depth[64], motion[64][4] = {0}, out[64][4] = {0};
	for (int i = 0; i < 64; i++)
	{
		depth[i] = motion[i][2] = 0.5f;
		motion[i][0] = -(i / 8 + 1) / 32.f;
		motion[i][1] = 0.125f;
		motion[i][3] = 4.f;
	}
	qvk_image_write (d, 0, 0, all, depth, 0);
	qvk_image_write (m, 0, 0, all, motion, 0);
	const qvk_state state = {.program = QVK_SPACEWARP, .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE, .z = QVK_Z_ALWAYS_WRITE};
	for (int flip = 0; flip < 2; flip++)
	{
		qvk_block_spacewarp b = {.Params = {4, 0, 8, 8}, .Planes = {0.05f, flip ? -1.f : 1.f, 8, 8}, .MaxMotion = 2, .ObjectMark = 1,
			.SceneDepth_ = qvk_sample (d, QVK_NEAREST), .Motion_ = qvk_sample (m, QVK_NEAREST)};
		for (int i = 0; i < 4; i++)
			b.InvViewProj[5*i] = b.PrevViewProj[5*i] = 1;
		const qvk_pass pass = {.name = "spacewarp", .color = {{.image = color, .load = QVK_DISCARD}}, .depth = {.image = z, .load = QVK_DISCARD}, .flipped = flip, .area = all};
		qvk_cmd *c = qvk_pass_begin (QVK_VIEWS, &pass, 1);
		qvk_set_view (c, &(qvk_view){0});
		qvk_draw (c, &(qvk_draw_desc){.state = &state, .block = &b, .blocksize = sizeof (b), .count = 3});
		qvk_pass_end (c);
		vk_check (qvk_read (color, 0, 0, all, QVK_RGBA32F, out), "SpaceWarp readback");
		for (int y = 0; y < 8; y++)
			vk_check (out[8*y][0] * 16 == (flip ? 8-y : y+1) && out[8*y][1] == (flip ? .25f : -.25f), "SpaceWarp flip %d row %d", flip, y);
	}
	qvk_image_destroy (&color);
	qvk_image_destroy (&z);
	qvk_image_destroy (&d);
	qvk_image_destroy (&m);
}

// Exercise the exact NGX input shader even on machines without DLSS.
static void DenseMotion (void)
{
	const qvk_rect all = {0, 0, 4, 1};
	qvk_image z = qvk_image_create (&(qvk_image_desc){.name = "depth", .kind = QVK_2D_ARRAY, .format = QVK_R32F, .width = 4, .height = 1});
	qvk_image m = qvk_image_create (&(qvk_image_desc){.name = "vectors", .kind = QVK_2D_ARRAY, .format = QVK_RGBA32F, .width = 4, .height = 1});
	qvk_image s = qvk_image_create (&(qvk_image_desc){.name = "stencil", .format = QVK_R8UI, .width = 4, .height = 1});
	qvk_image mask = qvk_image_create (&(qvk_image_desc){.name = "mask", .format = QVK_R8, .width = 4, .height = 1, .use = QVK_STORED});
	qvk_image dense = qvk_image_create (&(qvk_image_desc){.name = "dense", .format = QVK_RG16F, .width = 4, .height = 1, .use = QVK_STORED});
	const float depth[4] = {0, .5f, .5f, .5f};
	const byte stencil[4] = {0, 2, 4, 0};
	const float motion[4][4] = {{0, 0, 0, -1}, {-.25f, .5f, .5f, 4}, {1, 1, .25f, 4}, {1, 1, .5f, 3}};
	float out[4][4] = {0};
	qvk_image_write (z, 0, 0, all, depth, 0);
	qvk_image_write (m, 0, 0, all, motion, 0);
	qvk_image_write (s, 0, 0, all, stencil, 0);
	qvk_block_taa_mask b = {.SampleInfo = {.03125f, 0, 4, 0}, .Stencil_ = qvk_sample (s, QVK_NEAREST),
		.SceneDepth_ = qvk_sample (z, QVK_NEAREST), .Motion_ = qvk_sample (m, QVK_NEAREST)};
	for (int i = 0; i < 4; i++)
		b.ToPrevious[i * 5] = 1;
	b.ToPrevious[12] = .25f;
	b.ToPrevious[13] = -.5f;
	const qvk_bind_image images[] = {{.slot = 2, .image = dense}, {.slot = 3, .image = mask}};
	const qvk_dispatch_desc dispatch = {.program = QVK_TAA_MASK, .block = &b, .blocksize = sizeof (b), .images = images, .numimages = 2, .x = 1, .y = 1, .z = 1};
	for (int cut = 0; cut < 2; cut++)
	{
		b.SampleInfo[3] = (float) cut;
		qvk_dispatch (qvk_stream_cmd (QVK_VIEWS), &dispatch);
		vk_check (qvk_read (dense, 0, 0, all, QVK_RGBA32F, out), "DLSS motion readback");
		for (int i = 0; i < 4; i++)
		{
			float x = cut ? 0 : i == 1 ? -.25f : .125f;
			vk_check (out[i][0] == x && out[i][1] == -2*x, "DLSS motion pixel %d cut %d", i, cut);
		}
	}
	qvk_image_destroy (&dense);
	qvk_image_destroy (&mask);
	qvk_image_destroy (&s);
	qvk_image_destroy (&m);
	qvk_image_destroy (&z);
}

void vk_selftest_draws (void)
{
	const int p = COM_CheckParm ("-vkseed");
	seed = (p && p + 1 < com_argc ? (uint64_t) Q_atoi (com_argv[p + 1]) : 1) * 0x9E3779B97F4A7C15ull | 1;
	pictures = drawn = 0;
	memset (effect, 0, sizeof (effect));
	Con_SafePrintf ("draws: a draw's textures are in %s, its buffers are %s\n", vk_pack_own_textures () ? "a set of their own (four sets)" : "the table", vk_on11 ? "in a set of the frame's" : "pushed");
	Layouts ();
	Textures ();
	Views ();
	Buffers ();
	Wires ();
	Shadings ();
	States ();
	Chains (48);
	ArrayMerge ();
	SpaceWarpRows ();
	DenseMotion ();
	Pipelines ();
	Faults ();
	Speed ();
}
#else
void vk_selftest_draws (void) {}
#endif
