// Quake/r_passes.c -- the scene's passes: which of them a view has, in what order, what they load and store, and which hook draws
// in which (r_passes.h; docs/vr-port/vulkan/DESIGN.md, 3). Nobody else opens a pass of the scene.
//
// A view's passes come out of one walk through its draws (Walk): the scene's pass opens when a draw needs it and closes when a
// copy or another pass must come between, so consecutive draws are one pass whatever they are. The walk runs twice: first to
// count the scene's passes, for the first one clears and the last one resolves, then to record them.
#include "q_defs.h"
#include <string.h>
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "vr/vr_api_render.h"
#include "vr/vr_profile.h"
#include "qvk_programs.h"
#include "r_passes_local.h"

extern cvar_t vid_fsaamode;

const r_passtest_t *r_passtest;
float				r_clearvalue[4];

#define NOT_IN_PLAY (r_passtest && r_passtest->bare)

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The frustum.

static float Dot (const float *a, const float *b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; }

// An eye out of its matrix: the axes it looks along, and how far it sees to each side at distance 1. Any projection: off its
// middle, jittered, with a slanted near plane (that is in the depth's row alone).
typedef struct
{
	float axes[3][3]; // forward, right, up
	float lo[2], hi[2]; // left and right, down and up
} eyecone_t;

static void EyeCone (const float m[16], eyecone_t *out)
{
	int a, i;
	for (i = 0; i < 3; i++)
		out->axes[0][i] = m[i * 4 + 3];
	VectorNormalize (out->axes[0]);
	for (a = 0; a < 2; a++)
	{
		float *side = out->axes[1 + a], middle, scale;
		for (i = 0; i < 3; i++)
			side[i] = m[i * 4 + a];
		middle = Dot (side, out->axes[0]);
		for (i = 0; i < 3; i++)
			side[i] -= middle * out->axes[0][i];
		scale = VectorNormalize (side);
		out->lo[a] = (-1.f - middle) / scale;
		out->hi[a] = (1.f - middle) / scale;
	}
}

static void FrustumPlane (float out[4], const float *a, float sa, const float *b, float sb, const float *apex)
{
	int i;
	for (i = 0; i < 3; i++)
		out[i] = sa * a[i] + sb * b[i];
	VectorNormalize (out);
	out[3] = Dot (out, apex);
}

// Right, left, bottom, top. Of two eyes: the first eye's axes; each side as wide as the widest eye's corner ray along it; the
// apex on the forward axis through the point between the eyes, moved back until both eyes are inside. So it holds both frusta
// whole and never culls what an eye sees. False: there is none (an eye's corner is at or behind the side of the other's view).
bool R_ViewFrustum (r_view_t *v)
{
	eyecone_t	 eye[2];
	const float *forward = eye[0].axes[0], *right = eye[0].axes[1], *up = eye[0].axes[2];
	float		 lo[2] = {1e9f, 1e9f}, hi[2] = {-1e9f, -1e9f}, back = 0.f, apex[3];
	int			 e, i, a, corner;

	for (e = 0; e < v->eyes; e++)
		EyeCone (v->viewproj[e], &eye[e]);
	memcpy (v->axes, eye[0].axes, sizeof (v->axes));
	for (i = 0; i < 3; i++)
		v->middle[i] = v->eyes == 2 ? 0.5f * (v->origin[0][i] + v->origin[1][i]) : v->origin[0][i];
	if (v->eyes != 2)
	{
		FrustumPlane (v->frustum[0], forward, eye[0].hi[0], right, -1.f, v->origin[0]);
		FrustumPlane (v->frustum[1], right, 1.f, forward, -eye[0].lo[0], v->origin[0]);
		FrustumPlane (v->frustum[2], up, 1.f, forward, -eye[0].lo[1], v->origin[0]);
		FrustumPlane (v->frustum[3], forward, eye[0].hi[1], up, -1.f, v->origin[0]);
		return true;
	}

	for (e = 0; e < 2; e++)
	{
		for (corner = 0; corner < 4; corner++)
		{
			const float x = corner & 1 ? eye[e].hi[0] : eye[e].lo[0], y = corner & 2 ? eye[e].hi[1] : eye[e].lo[1];
			float		ray[3], ahead;
			for (i = 0; i < 3; i++)
				ray[i] = eye[e].axes[0][i] + x * eye[e].axes[1][i] + y * eye[e].axes[2][i];
			ahead = Dot (ray, forward);
			if (ahead <= 1e-3f)
				return false;
			for (a = 0; a < 2; a++)
			{
				const float at = Dot (ray, eye[0].axes[1 + a]) / ahead;
				lo[a] = q_min (lo[a], at);
				hi[a] = q_max (hi[a], at);
			}
		}
	}
	if (lo[0] >= -1e-3f || hi[0] <= 1e-3f || lo[1] >= -1e-3f || hi[1] <= 1e-3f)
		return false;
	for (e = 0; e < 2; e++)
	{
		float off[3];
		VectorSubtract (v->origin[e], v->middle, off);
		for (a = 0; a < 2; a++)
		{
			const float aside = Dot (off, eye[0].axes[1 + a]);
			back = q_max (back, (aside > 0.f ? aside / hi[a] : aside / lo[a]) - Dot (off, forward));
		}
	}
	back += 0.05f; // (a margin, in units)
	VectorMA (v->middle, -back, forward, apex);
	FrustumPlane (v->frustum[0], forward, hi[0], right, -1.f, apex);
	FrustumPlane (v->frustum[1], right, 1.f, forward, -lo[0], apex);
	FrustumPlane (v->frustum[2], up, 1.f, forward, -lo[1], apex);
	FrustumPlane (v->frustum[3], forward, hi[1], up, -1.f, apex);
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The targets. A camera's own ones live as long as it does (r_targets_t). The side targets are nobody's: views of one shape
// that are drawn one after the other share them, and what no view used for some seconds goes (R_TrimTargets).

qvk_format R_DepthFormat (void) { return qvk_device ()->tiler ? QVK_D24_S8 : QVK_D32F_S8; }

static void Ensure (qvk_image *i, const char *name, qvk_format format, int width, int height, int layers, int samples, uint32_t use)
{
	const qvk_image_desc d = {.name = name, .format = format, .kind = QVK_2D_ARRAY, .width = width, .height = height, .layers = layers, .samples = samples, .use = QVK_DRAWN | use};
	qvk_image_ensure (i, &d);
}

static void Without (qvk_image *i)
{
	if (i->id)
		qvk_image_destroy (i);
}

void R_FreeTargets (r_targets_t *t)
{
	Without (&t->scene);
	Without (&t->zbuffer);
	Without (&t->resolved);
	Without (&t->depth1x);
	Without (&t->motion);
}

void R_ViewTargets (r_view_t *v, r_targets_t *t, int width, int height, qvk_format color, uint32_t flags)
{
	const bool motion = (flags & R_TARGET_MOTION) != 0 && !v->direct;

	if (v->samples > 1 && qvk_device ()->tiler)
		VR_WarmSamples (v->samples);

	if (v->direct)
	{
		const qvk_image_desc *out = qvk_image_info (v->output);
		const bool			  own = v->samples > 1 || (v->finish && (flags & R_TARGET_TILE));
		// Both live in the tile alone. The scene's has the output's layers, for it is drawn from v->layer on as well.
		if (own)
			Ensure (&t->scene, "scene colors", v->samples > 1 ? out->format : color, width, height, q_max (out->layers, 1), v->samples,
					QVK_TILE | (v->samples > 1 ? 0 : QVK_TILE_READ));
		else
			Without (&t->scene);
		Ensure (&t->zbuffer, "scene depth/stencil", R_DepthFormat (), width, height, v->eyes, v->samples, QVK_TILE | (v->samples > 1 ? 0 : QVK_TILE_READ));
		v->scene = own ? t->scene : v->output;
		v->composite = v->output;
	}
	else
	{
		Ensure (&t->scene, "scene colors", color, width, height, v->eyes, v->samples, QVK_COPIED);
		Ensure (&t->zbuffer, "scene depth/stencil", R_DepthFormat (), width, height, v->eyes, v->samples, 0);
		v->scene = v->composite = t->scene;
		if (v->samples > 1)
		{
			Ensure (&t->resolved, "resolved scene colors", color, width, height, v->eyes, 1, QVK_COPIED);
			v->composite = t->resolved;
		}
	}
	v->zbuffer = t->zbuffer;
	if (v->direct || v->samples <= 1)
		Without (&t->resolved);
	// The temporal passes read the depth of one sample: the buffer itself without MSAA.
	if (motion && v->samples > 1)
		Ensure (&t->depth1x, "resolved depth/stencil", R_DepthFormat (), width, height, v->eyes, 1, 0);
	else
		Without (&t->depth1x);
	v->depth1x = v->direct ? (qvk_image) {0} : v->samples > 1 ? t->depth1x : t->zbuffer;
	if (motion)
		Ensure (&t->motion, "taa motion", (flags & R_TARGET_HALF_MOTION) ? QVK_RGBA16F : QVK_RGBA32F, width, height, v->eyes, 1, 0);
	else
		Without (&t->motion);
	v->motion = motion ? t->motion : (qvk_image) {0};
}

static void EyesBlock (r_view_t *v, int width, int height)
{
	qvk_data_QvrEyes	  eyes = {.QvrTarget = {(float) width, (float) height, 1.f / (float) q_max (width, 1), 1.f / (float) q_max (height, 1)}};
	int					  e;
	memcpy (eyes.QvrViewProj, v->viewproj, sizeof (eyes.QvrViewProj));
	for (e = 0; e < 2; e++)
		VectorCopy (v->origin[e], eyes.QvrEyePos[e]);
	v->set.block[QVK_VB_EYES] = qvk_upload (&eyes, sizeof (eyes));
}

void R_EyesBlock (r_view_t *v, qvk_image target)
{
	const qvk_image_desc *d = qvk_image_info (target);
	EyesBlock (v, d->width, d->height);
}

// For passes into a part of a flipped image, an eye smaller than the headset's: the part lies at the image's first row, so with
// its own height QVR_FRAGCOORD counts from its lower left corner, as in an image of ours.
void R_EyesBlockFlipped (r_view_t *v, qvk_image target, const qvk_rect *part)
{
	if (part && part->h)
		EyesBlock (v, part->w, part->h);
	else
		R_EyesBlock (v, target);
}

enum { SIDE_ACCUM, SIDE_REVEAL, SIDE_OPAQUE, SIDE_DISTANCES, SIDE_HALFSUN, SIDE_HALFPARTICLES, SIDE_MOTION /* of several samples */, SIDE_COUNT };

typedef struct
{
	int		  width, height, layers, samples;
	uint64_t  used, imageused[SIDE_COUNT];
	qvk_image image[SIDE_COUNT];
} sides_t;
static sides_t sides[8]; // the window's, the eyes', the gates' and cameras' shapes

static void FreeSides (sides_t *s)
{
	int i;
	for (i = 0; i < SIDE_COUNT; i++)
		Without (&s->image[i]);
	memset (s, 0, sizeof (*s));
}

void R_FreeSideTargets (void)
{
	int i;
	for (i = 0; i < (int) countof (sides); i++)
		FreeSides (&sides[i]);
}

// Each image by itself: an effect goes off while views of its shape are still drawn.
void R_TrimSideTargets (void)
{
	const uint64_t now = qvk_frame_number ();
	int			   i, k;
	for (i = 0; i < (int) countof (sides); i++)
	{
		if (sides[i].width && sides[i].used + R_IDLE_FRAMES < now)
			FreeSides (&sides[i]);
		for (k = 0; k < SIDE_COUNT; k++)
			if (sides[i].imageused[k] + R_IDLE_FRAMES < now)
				Without (&sides[i].image[k]);
	}
}

static sides_t *SidesOf (const r_view_t *v)
{
	const qvk_image_desc *d = qvk_image_info (v->scene);
	const uint64_t		  now = qvk_frame_number ();
	sides_t				 *found = NULL, *oldest = sides;
	int					  i;
	for (i = 0; i < (int) countof (sides); i++)
	{
		sides_t *s = &sides[i];
		if (s->width == d->width && s->height == d->height && s->layers == v->eyes && s->samples == v->samples)
			found = s;
		if (s->used < oldest->used)
			oldest = s;
	}
	if (!found)
	{
		found = oldest;
		FreeSides (found);
		found->width = d->width;
		found->height = d->height;
		found->layers = v->eyes;
		found->samples = v->samples;
	}
	found->used = now;
	return found;
}

static qvk_image Side (sides_t *s, int which, const char *name, qvk_format format, int divisor, int samples, uint32_t use)
{
	s->imageused[which] = s->used;
	Ensure (&s->image[which], name, format, (s->width + divisor - 1) / divisor, (s->height + divisor - 1) / divisor, s->layers, samples, use);
	return s->image[which];
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The walk.

// Hooks with a gather are called when it said so, the others always.
enum
{
#define H(name) HAS_##name,
	R_HOOKS_GATHER (H)
#undef H
	HAS_GATHERS,
	HAS_VR_HiddenArea = HAS_GATHERS, HAS_VR_PortalMask, HAS_R_AliasNear, HAS_R_WorldPrepass, HAS_VR_SceneOpaque, HAS_R_WaterOpaque, HAS_R_WaterTranslucent, HAS_R_AliasTranslucent,
	HAS_R_ParticlesTranslucent, HAS_VR_SceneEffects, HAS_VR_SceneTranslucent, HAS_VR_ArenaXray, HAS_R_ViewModel, HAS_R_DebugLines, HAS_VR_Finish, HAS_COUNT
};

typedef struct
{
	r_view_t *v;
	bool	  has[HAS_COUNT];
	uint32_t  want, real; // bits of r_between_t: what comes between, and what of it is a hook's work and not the test's
	bool	  foam, late, oit, wash, motion1x, sampleScene;
	qvk_image motionms;
	// the walk's own
	bool	 counting, open, depthread; // depthread: the scene's next pass reads its depth and doesn't write it
	int		 passes, total;
	bool	 reactive;
	qvk_cmd *c;
} walk_t;

static float SampleShading (const r_view_t *v) { return v->samples > 1 && VR_SampleShading () ? CLAMP (0.f, vid_fsaamode.value, 1.f) : 0.f; }

static void Mark (qvk_cmd *c, const r_view_t *v, int number, int tile_reads)
{
	if (c && r_passtest)
		r_passtest->mark (c, v, number, tile_reads);
}

// V1 and V5, in as many pieces as the view needs.
static void Scene (walk_t *w, const char *name)
{
	const r_view_t *v = w->v;
	const bool		tiler = qvk_device ()->tiler, first = !w->passes;
	bool			last;
	if (w->open)
		return;
	w->open = true;
	w->passes++;
	if (w->counting)
		return;
	last = w->passes == w->total;
	{
		const float	   black[4] = {0.f, 0.f, 0.f, 0.f}; // (through a gate: what lies open at its sill, less than a pixel, is dark)
		const qvk_load load = first ? QVK_CLEAR : QVK_LOAD;
		const float   *clear = v->kind == R_VIEW_PORTAL ? black : r_clearvalue;
		qvk_pass	   p = {.name = name,
							.color = {{.image = v->scene, .load = load, .clear = {clear[0], clear[1], clear[2], clear[3]}}},
							.depth = {.image = v->zbuffer, .load = load}, // reversed: 0 is far
							.depth_readonly = w->depthread,
							.views = (uint8_t) v->eyes, .area = v->area, .rate = v->rate, .sample_shading = SampleShading (v)};
		if (v->motion.id)
			p.color[1] = (qvk_target) {.image = w->motionms.id ? w->motionms : v->motion, .load = load};
		if (last && v->samples > 1)
		{
			p.color[0].resolve = v->composite;
			if (v->motion.id)
				p.color[1].resolve = v->motion;
			p.depth.resolve = v->depth1x;
		}
		if (last && tiler) // what nobody reads any more need not leave the tile
		{
			p.color[0].store = p.color[1].store = v->samples > 1 ? QVK_DROP : QVK_STORE;
			// Gate pictures sample the still's depth after this pass even without motion vectors.
			p.depth.store = (v->motion.id || v->kind == R_VIEW_STILL) && v->samples == 1 ? QVK_STORE : QVK_DROP;
		}
		w->c = R_BeginPass (v->stream, &p, 1, v);
	}
	if (!w->c)
		return;
	qvk_set_view (w->c, &v->set);
	if (w->reactive)
		qvk_stencil_default (w->c, QVK_ST_MARK_REACTIVE);
}

static void Break (walk_t *w)
{
	if (w->open && !w->counting)
	{
		Mark (w->c, w->v, w->passes - 1, 0);
		R_EndPass (w->c);
	}
	w->open = false;
	w->c = NULL;
}

// The scene's pass ends for a copy or a pass of its own.
static void Between (walk_t *w, r_between_t what)
{
	r_view_t *v = w->v;
	if (!(w->want >> what & 1))
		return;
	Break (w);
	if (w->counting)
		return;
	if (!(w->real >> what & 1))
		r_passtest->between (v, what);
	else
		switch (what)
		{
	case R_IN_DISTANCES: VR_WaterDistances_Between (v); break;
	case R_IN_OPAQUE: VR_WaterOpaqueCopy_Between (v); break;
	case R_IN_HALFSUN: VR_SunVolume_Between (v); break;
	case R_IN_HALFPARTICLES: VR_ParticlesHalf_Between (v); break;
	case R_IN_HAZE: VR_Haze_Between (v); break;
	case R_IN_TRAILS: VR_BulletTrails_Between (v); break;
	case R_IN_UNDER: VR_ParticlesUnder_Between (v); break;
	default: break;
		}
	// (The view names them once they are written: the passes before it bind every image of the view too.)
	if (what == R_IN_DISTANCES)
		v->set.image[QVK_VI_DISTANCES] = qvk_sample (v->distances, QVK_NEAREST);
	else if (what == R_IN_OPAQUE)
		v->set.image[QVK_VI_OPAQUE_SCENE] = qvk_sample (v->opaque, QVK_LINEAR);
}

static void Distances (walk_t *w) // V2, beside the one that wants_distances is for
{
	const uint32_t want = w->want;
	w->want |= 1u << R_IN_DISTANCES;
	Between (w, R_IN_DISTANCES);
	w->want = want;
}

// V3 and V5u: what is made of the distances and the depth alone, after the last time that these change.
static void OfDistances (walk_t *w)
{
	Between (w, R_IN_HALFSUN);
	Between (w, R_IN_HALFPARTICLES);
	Between (w, R_IN_UNDER);
}

static void Reactive (walk_t *w, bool on)
{
	if (!w->v->motion.id || w->reactive == on)
		return;
	w->reactive = on;
	if (w->c)
		qvk_stencil_default (w->c, (uint8_t) (on ? QVK_ST_MARK_REACTIVE : QVK_ST_OFF));
}

// The profiler's names of the scene's draws: the suite's and the measurements' (vr_profile.cpp's phases, vr_profile_systems.cpp).
// A hook that isn't here has scopes of its own, or none.
static const char *const hookscopes[HAS_COUNT] = {
	[HAS_R_World] = "world+brush", [HAS_R_AliasNear] = "near models", [HAS_R_Alias] = "alias", [HAS_R_Sprites] = "sprite models", [HAS_R_Particles] = "particles", [HAS_R_Sky] = "sky",
	[HAS_R_WaterOpaque] = "water", [HAS_R_WaterTranslucent] = "water", [HAS_R_AliasTranslucent] = "alias", [HAS_R_ParticlesTranslucent] = "particles",
	[HAS_VR_Haze] = "heat haze", [HAS_R_ViewModel] = "view model"};
// Where vr_debug_lrz_probe draws: after this hook (6 was between two of what R_Alias draws; 1 is before the first).
static const uint8_t hookprobes[HAS_COUNT] = {
	[HAS_VR_HiddenArea] = 2, [HAS_R_World] = 7, [HAS_VR_SceneOpaque] = 3, [HAS_R_Sky] = 4, [HAS_R_DebugLines] = 5};

#include "vr/iw/r_passes_modelcount.c" // vr_model_fragments

static bool DrawBegins (qvk_cmd *c, int hook)
{
	const bool counted = (hook == HAS_R_Alias || hook == HAS_R_AliasNear) && modelcount.left > 0;
	if (hookscopes[hook])
		VR_ProfileBeginGPU (hookscopes[hook]);
	if (counted)
		ModelCountBegin (c);
	return counted;
}

static void DrawEnds (qvk_cmd *c, int hook, bool counted)
{
	if (counted)
		ModelCountEnd (c);
	if (hookscopes[hook])
		VR_ProfileEnd ();
	if (hookprobes[hook])
		VR_LrzProbe (hookprobes[hook]);
}

// (Of a made-up view the test only hears whose turn it is.)
#define DRAW_IF(name, wanted)                                  \
	if (w->c && NOT_IN_PLAY)                                   \
		r_passtest->turn (#name);                              \
	else if (w->c && (wanted))                                 \
	{                                                          \
		const bool counted = DrawBegins (w->c, HAS_##name);    \
		name##_Draw (w->c, w->v);                              \
		DrawEnds (w->c, HAS_##name, counted);                  \
	}
#define DRAW(name) DRAW_IF (name, w->has[HAS_##name])

// The half-size particles find their edges by the depth, which can't be read where it is written (of several samples not at all).
static void DepthRead (walk_t *w, bool on)
{
	if (w->depthread == on || (on && (!(w->want >> R_IN_HALFPARTICLES & 1) || w->v->samples > 1)))
		return;
	Break (w);
	w->depthread = on;
}

// What an effect asks for before it draws.
static void BeforeEffect (walk_t *w, int effect)
{
	switch (effect)
	{
	case HAS_VR_Haze:
		Between (w, R_IN_HAZE);
		Reactive (w, true);
		break;
	case HAS_VR_BulletTrails:
		Between (w, R_IN_TRAILS);
		break;
	case HAS_VR_SunVolume:
		if (w->late)
		{
			Distances (w);
			OfDistances (w);
		}
		DepthRead (w, true);
		break;
	case HAS_VR_ArenaXray:
		DepthRead (w, false);
		break;
	case HAS_R_ViewModel:
		Reactive (w, false);
		break;
	default:
		break;
	}
	Scene (w, w->depthread ? "effects (depth read)" : "effects");
}

static const qvk_state resolvestates[2] = {
	{.program = QVK_OIT_RESOLVE_AT (0), .vertex = QVK_V_NONE, .blend = QVK_BLEND_ALPHA, .cull = QVK_CULL_NONE, .stencil = QVK_ST_ON_OIT},
	{.program = QVK_OIT_RESOLVE_AT (1), .vertex = QVK_V_NONE, .blend = QVK_BLEND_ALPHA, .cull = QVK_CULL_NONE, .stencil = QVK_ST_ON_OIT},
};

static void OitResolve (walk_t *w)
{
	const r_view_t		 *v = w->v;
	const bool			  ms = v->samples > 1;
	qvk_block_oit_resolve b = {0};
	if (!w->c)
		return;
	*(ms ? &b.TexAccumSamples_ : &b.TexAccum_) = qvk_sample (v->accum, QVK_NEAREST);
	*(ms ? &b.TexRevealSamples_ : &b.TexReveal_) = qvk_sample (v->reveal, QVK_NEAREST);
	qvk_draw (w->c, &(qvk_draw_desc) {.state = &resolvestates[ms], .block = &b, .blocksize = sizeof (b), .count = 3});
}

static void Translucent (walk_t *w)
{
	const r_view_t *v = w->v;
	Break (w);
	if (w->counting)
		return;
	{
		const qvk_pass p = {.name = "oit",
							.color = {{.image = v->accum, .load = QVK_CLEAR}, {.image = v->reveal, .load = QVK_CLEAR, .clear = {1, 1, 1, 1}}},
							.depth = {.image = v->zbuffer, .load = QVK_LOAD},
							.depth_readonly = !v->wants_solid_ghost, .views = (uint8_t) v->eyes, .area = v->area, .rate = v->rate, .sample_shading = SampleShading (v)};
		VR_ProfileBeginGPU ("translucent");
		w->c = R_BeginPass (v->stream, &p, 1, v);
	}
	if (w->c)
	{
		if (w->sampleScene)
		{
			// Only OIT reads the scene here. The next scene pass writes it again.
			qvk_view view = v->set;
			view.image[QVK_VI_OPAQUE_SCENE] = qvk_sample (v->scene, QVK_LINEAR);
			qvk_set_view (w->c, &view);
		}
		else
			qvk_set_view (w->c, &v->set);
		R_HOOKS_OIT (DRAW)
		Mark (w->c, v, R_MARK_OIT, 0);
		R_EndPass (w->c);
		w->c = NULL;
	}
	VR_ProfileEnd ();
}

// The same draws into a pass that is open, blended.
static void Blended (walk_t *w)
{
	VR_ProfileBeginGPU ("translucent");
	R_HOOKS_OIT (DRAW)
	VR_ProfileEnd ();
}

static void Walk (walk_t *w, bool counting)
{
	w->counting = counting;
	w->open = w->reactive = w->depthread = false;
	w->passes = 0;
	w->c = NULL;

	Scene (w, "opaque");
	if (w->c && !NOT_IN_PLAY)
		VR_LrzProbe (1);
	R_HOOKS_OPAQUE (DRAW)
	R_HOOKS_SKY (DRAW)
	if (w->foam) // (V1a: the distances without the liquids, which are about to draw)
		Distances (w);
	Scene (w, "opaque liquids");
	R_HOOKS_LIQUID (DRAW)
	Between (w, R_IN_DISTANCES);
	if (!w->sampleScene)
		Between (w, R_IN_OPAQUE);
	if (!w->late)
		OfDistances (w);
	if (w->oit)
		Translucent (w);
	Scene (w, "effects");
	if (w->oit)
		OitResolve (w);
	else if (w->c)
		Blended (w);
#define H(name) BeforeEffect (w, HAS_##name); DRAW (name)
	R_HOOKS_EFFECTS (H)
#undef H
	Break (w);
	w->total = w->passes;
}

static void NextStep (walk_t *w, const qvk_pass *chain)
{
	Mark (w->c, w->v, w->passes, chain[w->passes].tile_reads);
	w->passes++;
	qvk_pass_next (w->c);
	qvk_set_view (w->c, &w->v->set);
}

// The direct path keeps the scene in one render pass. The sun needs read-only depth.
// Tracked hands hide the classic weapon, so only a visible view model needs a
// writable step after the sun. The optional finish reads the preceding colour.
static void Direct (walk_t *w)
{
	r_view_t  *v = w->v;
	const bool ms = v->samples > 1, own = v->scene.id != v->output.id, volume = w->has[HAS_VR_SunVolume] && !ms, finish = v->finish && !ms;
	const bool weapon = volume && (NOT_IN_PLAY || R_IsViewModelVisible ());
	qvk_pass   chain[4] = {
		  {.name = "direct", .color = {{.image = v->scene, .layer = v->layer, .load = QVK_CLEAR, .clear = {r_clearvalue[0], r_clearvalue[1], r_clearvalue[2], r_clearvalue[3]}}},
		   .depth = {.image = v->zbuffer, .load = QVK_CLEAR, .store = QVK_DROP}, .views = (uint8_t) v->eyes, .flipped = true, .area = v->area, .rate = v->rate, .sample_shading = SampleShading (v)}};
	int steps = 1;

	if (ms)
	{
		chain[0].color[0].store = QVK_DROP;
		chain[0].color[0].resolve = v->output;
		chain[0].color[0].resolvelayer = v->layer;
	}
	else if (own)
		chain[0].color[0].store = QVK_DROP;
	if (volume)
	{
		chain[steps] = chain[0];
		chain[steps].name = "direct: volume";
		chain[steps].color[0].load = chain[steps].depth.load = QVK_LOAD;
		chain[steps].depth_readonly = true;
		chain[steps++].tile_reads = 0x80;
		if (weapon)
		{
			chain[steps] = chain[0];
			chain[steps].name = "direct: view model";
			chain[steps].color[0].load = chain[steps].depth.load = QVK_LOAD;
			steps++;
		}
	}
	if (finish)
	{
		chain[steps] = (qvk_pass) {.name = "direct: finish", .color = {{.image = v->output, .layer = v->layer, .load = own ? QVK_DISCARD : QVK_LOAD}}, .tile_reads = 0x01, .views = (uint8_t) v->eyes,
								   .flipped = true, .area = v->area, .rate = v->rate};
		steps++;
	}
	w->c = R_BeginPass (v->stream, chain, steps, v);
	if (!w->c)
		return;
	qvk_set_view (w->c, &v->set);
	w->passes = 0;
	R_HOOKS_OPAQUE (DRAW)
	R_HOOKS_LIQUID (DRAW)
	R_HOOKS_SKY (DRAW)
	Blended (w);
	DRAW (VR_SceneEffects)
	if (volume)
	{
		NextStep (w, chain);
		DRAW (VR_SunVolume)
	}
	DRAW (VR_SceneTranslucent)
	DRAW (VR_ArenaXray)
	if (weapon)
		NextStep (w, chain);
	DRAW (R_ViewModel)
	DRAW (R_DebugLines)
	if (finish)
	{
		NextStep (w, chain);
		DRAW_IF (VR_Finish, true)
	}
	R_HOOKS_FINISH (DRAW)
	if (NOT_IN_PLAY)
		r_passtest->turn ("VR_Ui");
	else
		VR_UiDraw (w->c, v);
	Mark (w->c, v, w->passes, chain[w->passes].tile_reads);
	R_EndPass (w->c);
	w->c = NULL;
}

static void Wash (walk_t *w)
{
	const r_view_t *v = w->v;
	const qvk_pass	p = {.name = "wash", .color = {{.image = v->composite, .load = QVK_LOAD}}, .views = (uint8_t) v->eyes, .area = v->area};
	w->c = R_BeginPass (v->stream, &p, 1, v);
	if (!w->c)
		return;
	qvk_set_view (w->c, &v->set);
	R_HOOKS_FINISH (DRAW)
	Mark (w->c, v, R_MARK_WASH, 0);
	R_EndPass (w->c);
	w->c = NULL;
}

static void DrawView (r_view_t *v)
{
	walk_t	 w = {.v = v};
	sides_t *s;
	int		 i;

	if (v->direct)
		R_EyesBlockFlipped (v, v->scene, &v->area);
	else
		R_EyesBlock (v, v->scene);
	if (!NOT_IN_PLAY)
	{
		R_ViewUploads (v, false);
#define H(name) w.has[HAS_##name] = name##_Gather (v);
		R_HOOKS_GATHER (H)
#undef H
		for (i = HAS_GATHERS; i < HAS_COUNT; i++)
			w.has[i] = true;
		w.has[HAS_R_AliasNear] = w.has[HAS_R_Alias];
		R_ViewUploads (v, true);
	}
	if (v->direct)
	{
		if (r_passtest && r_passtest->bare)
			w.has[HAS_VR_SunVolume] = r_passtest->want >> R_IN_HALFSUN & 1;
		v->oit = v->wants_distances = v->wants_opaque = v->wants_late_distances = v->wants_foam = v->wants_halfparticles = v->wants_under = v->wants_solid_ghost = false;
		Direct (&w);
		return;
	}

	w.want = (uint32_t) v->wants_distances << R_IN_DISTANCES | (uint32_t) v->wants_opaque << R_IN_OPAQUE | (uint32_t) w.has[HAS_VR_SunVolume] << R_IN_HALFSUN |
			 (uint32_t) v->wants_halfparticles << R_IN_HALFPARTICLES | (uint32_t) w.has[HAS_VR_Haze] << R_IN_HAZE | (uint32_t) w.has[HAS_VR_BulletTrails] << R_IN_TRAILS |
			 (uint32_t) v->wants_under << R_IN_UNDER;
	w.foam = v->wants_foam;
	w.late = v->wants_late_distances;
	w.real = w.want | (uint32_t) (w.foam || w.late) << R_IN_DISTANCES;
	w.oit = v->oit;
	w.wash = w.has[HAS_VR_Wash];
	if (r_passtest)
	{
		w.want |= r_passtest->want;
		w.foam |= r_passtest->foam;
		w.late |= r_passtest->late;
		w.oit |= r_passtest->oit;
		w.wash |= r_passtest->wash;
		if (v->samples > 1) // (reverse order, never with MSAA)
			w.want &= ~(1u << R_IN_UNDER);
	}

	s = SidesOf (v);
	// Single-sample refraction can read the scene while OIT writes accum and reveal.
	w.sampleScene = v->wants_opaque && v->oit && v->samples == 1 && !r_passtest;
	if (w.oit)
	{
		v->accum = Side (s, SIDE_ACCUM, "oit accum", QVK_RGBA16F, 1, v->samples, 0);
		v->reveal = Side (s, SIDE_REVEAL, "oit revealage", QVK_R8, 1, v->samples, 0);
	}
	if (w.foam || w.late || w.want >> R_IN_DISTANCES & 1)
		v->distances = Side (s, SIDE_DISTANCES, "vr scene distances", QVK_R32F, 2, 1, 0);
	if (!w.sampleScene && (w.want >> R_IN_OPAQUE & 1))
		v->opaque = Side (s, SIDE_OPAQUE, "vr opaque scene", qvk_image_info (v->scene)->format, 1, 1, QVK_COPIED);
	if (w.want >> R_IN_HALFSUN & 1)
		v->halfsun = Side (s, SIDE_HALFSUN, "vr sun volume half", QVK_RGBA16F, 2, 1, 0);
	if ((w.want & ~w.real) >> R_IN_HALFPARTICLES & 1) // (the test's: gfx::prepareParticlesHalf makes its own)
		v->halfparticles = Side (s, SIDE_HALFPARTICLES, "vr particles (half size)", QVK_RGBA16F, 2, 1, 0);
	if (v->motion.id && v->samples > 1)
		w.motionms = Side (s, SIDE_MOTION, "taa motion (samples)", qvk_image_info (v->motion)->format, 1, v->samples, 0);

	Walk (&w, true);
	Walk (&w, false);

	// V6 and V7: over the finished scene, of one sample.
	if (r_passtest && r_passtest->want >> R_IN_TEMPORAL & 1)
		r_passtest->between (v, R_IN_TEMPORAL);
	if (!NOT_IN_PLAY)
	{
		VR_TemporalResolve_Between (v);
		VR_Dlss_Between (v);
	}
	if (w.wash)
		Wash (&w);
	if (!NOT_IN_PLAY)
		VR_Bloom_Between (v);
	if (r_passtest && r_passtest->want >> R_IN_BLOOM & 1 && !v->bloom.id)
		r_passtest->between (v, R_IN_BLOOM);
}

void R_DrawView (r_view_t *v) // (its effects' own passes name no view: they are its eye's all the same)
{
	const int eyes = VR_ProfileEyes (v->kind != R_VIEW_EYE && v->kind != R_VIEW_PORTAL ? 0 : v->eyes == 2 ? 3 : 1 << (v->eye & 1));
	if (modelcount.count)
		ModelCountRead ();
	DrawView (v);
	VR_ProfileEyes (eyes);
}

void R_DrawPost (r_view_t *v, qvk_stream s, const qvk_rect *area)
{
	const bool	   eyes = s == QVK_EYES;
	const qvk_pass p = {.name = eyes ? "post and UI" : "window post", .color = {{.image = v->output, .layer = v->layer, .load = QVK_DISCARD}}, .views = (uint8_t) v->eyes, .flipped = eyes,
						.area = area ? *area : (qvk_rect) {0}};
	qvk_cmd		  *c;
	if (eyes)
		R_EyesBlockFlipped (v, v->output, area);
	else
		R_EyesBlock (v, v->output); // (of another size than the scene, maybe)
	c = R_BeginPass (s, &p, 1, v);
	if (!c)
		return;
	qvk_set_view (c, &v->set);
	if (!NOT_IN_PLAY)
	{
		VR_ProfileBeginGPU (eyes ? "postprocess" : "post-process");
		VR_PostDraw (c, v);
		VR_ProfileEnd ();
		if (eyes)
			VR_UiDraw (c, v);
	}
	else
	{
		r_passtest->turn ("VR_Post");
		if (eyes)
			r_passtest->turn ("VR_Ui");
	}
	Mark (c, v, R_MARK_POST, 0);
	R_EndPass (c);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A round: every view set up before a hook of the frame sees them, then drawn, those through a gate before who looks through it.

#define MOST_VIEWS 64

void R_DrawRound (r_view_t *views, int count)
{
	r_view_t round_views[MOST_VIEWS]; // (not static: a hook may draw a round of its own, a cube's faces)
	int		 i, n = 0;
	if (count < 0 || count > MOST_VIEWS)
		Sys_Error ("R_DrawRound: invalid view count %d", count);
	if (!count)
		return;
	for (i = 0; i < count; i++)
	{
		const int room = MOST_VIEWS - count - n;
		const int added = VR_PortalViews (&views[i], round_views + n, room);
		if (added < 0 || added > room)
			Sys_Error ("R_DrawRound: %d portal views for %d slots", added, room);
		n += added;
	}
	memcpy (round_views + n, views, (size_t) count * sizeof (*views));
#define H(name) name##_Frame (round_views, n + count);
	R_HOOKS_FRAME (H)
#undef H
	if (!NOT_IN_PLAY)
		R_ReserveWorldViews (n + count);
	for (i = 0; i < n + count; i++)
	{
		R_SetupView (&round_views[i]);
		R_DrawView (&round_views[i]);
	}
	memcpy (views, round_views + n, (size_t) count * sizeof (*views));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The list of what was really begun: r_passlist [0 or 1]. One line a step, as the table of DESIGN.md, 3 has it.

bool r_passlisting;

void R_PassListPrint (bool on) { r_passlisting = on; }

static const char *const loadnames[] = {"load", "clear", "discard"};
static const char *const streamnames[] = {"before", "views", "eyes", "window"};

static void TargetText (char *out, size_t size, const qvk_target *t, bool readonly, const char *read)
{
	const qvk_image_desc *d;
	if (!t->image.id)
		return;
	d = qvk_image_info (t->image);
	q_strlcat (out, va ("; %s %s/%s%s%s%s", d->name, loadnames[t->load], t->store == QVK_DROP ? "drop" : "store", readonly ? " readonly" : "", t->layer ? va (" layer %d", t->layer) : "", read), size);
	if (t->resolve.id)
		q_strlcat (out, va (" > %s%s", qvk_image_info (t->resolve)->name, t->resolvelayer ? va (" layer %d", t->resolvelayer) : ""), size);
}

void R_PassSeen (qvk_stream s, const qvk_pass *chain, int count)
{
	int i, t;
	if (!r_passlisting)
		return;
	for (i = 0; i < count; i++)
	{
		const qvk_pass *p = &chain[i];
		char			text[512] = "";
		int				samples = 1;
		for (t = 0; t < 4; t++)
		{
			if (p->color[t].image.id)
				samples = q_max (qvk_image_info (p->color[t].image)->samples, 1);
			TargetText (text, sizeof (text), &p->color[t], false, p->tile_reads >> t & 1 ? " tile" : "");
		}
		TargetText (text, sizeof (text), &p->depth, p->depth_readonly, p->tile_reads & 0x80 ? " tile" : "");
		Con_SafePrintf ("PASS %s %d/%d \"%s\" views %d samples %d%s%s%s%s\n", streamnames[s], i + 1, count, p->name, q_max (p->views, 1), samples, p->sample_shading > 0.f ? va (" shading %g", p->sample_shading) : "",
						p->rate.id ? " rate" : "", p->flipped ? " flipped" : "", text);
	}
}

static void PassList_f (void) { r_passlisting = Cmd_Argc () < 2 ? !r_passlisting : Q_atoi (Cmd_Argv (1)) != 0; }

void R_PassesInit (void)
{
	Cmd_AddCommand ("r_passlist", PassList_f);
	Cmd_AddCommand ("vr_model_fragments", R_ModelFragments_f);
	R_PassesTestInit ();
}
