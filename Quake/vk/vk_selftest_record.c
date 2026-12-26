// Quake/vk/vk_selftest_record.c -- `-vkselftest record`: a frame with a bit of everything goes into a file. Here the file is looked at:
// is it whole, does it have what the frame left. That it draws the same again is the replayer's to show
// (Misc/quakevr/vulkan/replay/replay.py --selftest runs this test first and then replays the file with -check).
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_record.h"
#include "qvk_programs.h"
#include <stdio.h>

#if VK_DEVELOPER
#define SIZE 96

typedef struct {
	float	 matrix[16], centre[3], radius;
	uint32_t grid[2], pad[2];
	float	 colors[4][4];
} ownblock_t; // forms/view.glsl

typedef struct {
	float viewproj[2][16], eyepos[2][4], target[4];
} eyes_t;

typedef struct {
	float	 rows[3][4];
	uint32_t skin, pad[3];
} pose_t; // forms/mesh.vert's, 64 bytes there

typedef struct {
	uint32_t color, glow;
} skin_t;

typedef struct {
	float pos[3], uv[2];
} vertex_t;

#define MARK 7u // in a buffer that a dispatch then fills

static struct {
	qvk_image  picture, stored, history, grid, mipped, tilecolor, tiledepth, scene, samples, resolved, runtime, behind, depth, late;
	qvk_buffer values, results, cube, indices;
	uint32_t   random;
} t;

static uint32_t Random (void) { return (t.random = t.random * 1664525u + 1013904223u) >> 8; }
static float	Unit (void) { return (float) (Random () % 1000) / 1000.f; }

static qvk_image Image (const char *name, qvk_format f, qvk_kind kind, int count, int levels, int samples, uint32_t use)
{
	const qvk_image_desc d = {
		.name = name, .format = f, .kind = kind, .width = SIZE, .height = SIZE, .depth = count, .layers = count, .levels = levels, .samples = samples, .use = use};
	return qvk_image_create (&d);
}

static void Paint (qvk_image i, int level, int layer) // RGBA8: other blots each time
{
	uint32_t  rows[SIZE * SIZE];
	const int size = SIZE >> level;
	int		  k;
	for (k = 0; k < size * size; k++)
		rows[k] = ((uint32_t) (k % size) * 255u / (uint32_t) size) | (uint32_t) (k / size) * 255u / (uint32_t) size << 8 | (Random () & 0xFF) << 16 | 0xFF000000u;
	qvk_image_write (i, level, layer, (qvk_rect) {0, 0, size, size}, rows, 0);
}

static const uint16_t faces[36] = {0, 1, 2, 2, 1, 3, 4, 6, 5, 5, 6, 7, 0, 4, 1, 1, 4, 5, 2, 3, 6, 6, 3, 7, 0, 2, 4, 4, 2, 6, 1, 5, 3, 3, 5, 7};

static void Make (void)
{
	const float black[4] = {0};
	vertex_t	v[8];
	float		values[SIZE][4];
	int			k;
	memset (&t, 0, sizeof (t));
	t.random = 12345;
	t.picture = Image ("a picture", QVK_RGBA8, QVK_2D, 1, 1, 1, 0);
	t.stored = Image ("stored", QVK_RGBA16F, QVK_2D, 1, 1, 1, QVK_STORED);
	t.history = Image ("history", QVK_R32F, QVK_2D, 1, 1, 1, QVK_STORED);
	t.grid = Image ("a grid", QVK_R32UI, QVK_3D, 4, 1, 1, QVK_STORED);
	t.mipped = Image ("mipped", QVK_RGBA8, QVK_2D_ARRAY, 2, -1, 1, 0);
	t.tilecolor = Image ("the tile's colour", QVK_RGBA16F, QVK_2D_ARRAY, 2, 1, 1, QVK_DRAWN | QVK_TILE | QVK_TILE_READ);
	t.tiledepth = Image ("the tile's depth", QVK_D32F_S8, QVK_2D_ARRAY, 2, 1, 1, QVK_DRAWN | QVK_TILE | QVK_TILE_READ);
	t.scene = Image ("both eyes", QVK_RGBA16F, QVK_2D_ARRAY, 2, 1, 1, QVK_DRAWN);
	t.samples = Image ("four samples", QVK_RGBA8, QVK_2D, 1, 1, 4, QVK_DRAWN);
	t.resolved = Image ("resolved", QVK_RGBA8, QVK_2D, 1, 1, 1, QVK_DRAWN);
	t.depth = Image ("kept depth", QVK_D24_S8, QVK_2D, 1, 1, 1, QVK_DRAWN);
	t.late = Image ("written between two submits", QVK_RGBA8, QVK_2D, 1, 1, 1, 0);
	t.behind = Image ("behind the runtime's", QVK_RGBA8, QVK_2D, 1, 1, 1, QVK_DRAWN | QVK_COPIED);
	t.runtime = qvk_image_wrap (vk_image (t.behind)->image, qvk_image_info (t.behind), vk_image (t.behind)->format, vk_image (t.behind)->home);
	Paint (t.picture, 0, 0);
	qvk_image_clear (t.history, black);
	qvk_image_clear (t.grid, black);
	qvk_image_clear (t.stored, black);
	qvk_image_clear (t.mipped, black);
	for (k = 0; k < SIZE; k++)
	{
		values[k][0] = Unit ();
		values[k][1] = values[k][2] = 0.f;
		values[k][3] = 1.f;
	}
	t.values = qvk_buffer_create ("values", sizeof (values), values);
	t.results = qvk_buffer_create ("results", 4 + SIZE * 4, NULL);
	for (k = 0; k < 8; k++)
		v[k] = (vertex_t) {{k & 1 ? 0.5f : -0.5f, k & 2 ? 0.5f : -0.5f, k & 4 ? 0.5f : -0.5f}, {(float) (k & 1), (float) (k >> 1 & 1)}};
	t.cube = qvk_buffer_create ("a cube", sizeof (v), v);
	t.indices = qvk_buffer_create ("a cube's indices", sizeof (faces), faces);
}

static void Destroy (void)
{
	qvk_image *const  images[] = {&t.picture, &t.stored, &t.history, &t.grid, &t.mipped, &t.tilecolor, &t.tiledepth, &t.scene, &t.samples, &t.resolved, &t.depth, &t.late};
	qvk_buffer *const buffers[] = {&t.values, &t.results, &t.cube, &t.indices};
	size_t			  k;
	qvk_image_unwrap (&t.runtime);
	qvk_image_destroy (&t.behind);
	for (k = 0; k < countof (images); k++)
		qvk_image_destroy (images[k]);
	for (k = 0; k < countof (buffers); k++)
		qvk_buffer_destroy (buffers[k]);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The frame.

static qvk_view View (void)
{
	qvk_view   v = {0};
	ownblock_t own;
	eyes_t	   eyes;
	float	   lights[64 + 4];
	int		   k, e;
	memset (&own, 0, sizeof (own));
	memset (&eyes, 0, sizeof (eyes));
	for (k = 0; k < 4; k++)
	{
		own.matrix[k * 5] = 1.f;
		own.colors[k][0] = Unit () * 0.1f;
	}
	own.radius = 100.f;
	own.grid[0] = 1;
	for (e = 0; e < 2; e++)
	{ // the two eyes a bit apart, reversed depth between 0.25 and 0.75
		eyes.viewproj[e][0] = eyes.viewproj[e][5] = 0.9f;
		eyes.viewproj[e][10] = 0.2f;
		eyes.viewproj[e][12] = e ? -0.1f : 0.1f;
		eyes.viewproj[e][14] = 0.5f;
		eyes.viewproj[e][15] = 1.f;
		eyes.eyepos[e][2] = 2.f;
		eyes.eyepos[e][0] = e ? 0.3f : -0.3f;
	}
	eyes.target[0] = eyes.target[1] = SIZE;
	eyes.target[2] = eyes.target[3] = 1.f / SIZE;
	for (k = 0; k < 64 + 4; k++)
		lights[k] = 1.f;
	v.block[QVK_VB_OWN] = qvk_upload (&own, sizeof (own));
	v.block[QVK_VB_EYES] = qvk_upload (&eyes, sizeof (eyes));
	v.storage[QVK_VS_LIGHTS] = qvk_upload (lights, sizeof (lights));
	v.image[QVK_VI_LIGHTMAP] = qvk_sample (t.picture, QVK_LINEAR);
	return v;
}

static void Cubes (qvk_cmd *c, qvk_tex color, uint32_t count)
{
	static const qvk_state solid = {.program = QVK_FORMS_MESH, .vertex = QVK_V_POS_UV, .cull = QVK_CULL_NONE, .z = QVK_Z_WRITE};
	qvk_block_forms_mesh   b = {.Scale = {0.6f, 0.6f, 0.6f}, .Exit = 1.f};
	const qvk_range		   poses = qvk_upload (NULL, count * sizeof (pose_t)), skins = qvk_upload (NULL, 2 * sizeof (skin_t)), command = qvk_upload (NULL, 20);
	pose_t				  *p = (pose_t *) qvk_ptr (poses);
	skin_t				  *s = (skin_t *) qvk_ptr (skins);
	const qvk_bind		   binds[2] = {{2, poses}, {3, skins}};
	qvk_draw_desc		   d = {.state = &solid,
								.block = &b,
								.blocksize = sizeof (b),
								.storage = binds,
								.numstorage = 2,
								.vertices = {qvk_all (t.cube)},
								.indices = qvk_all (t.indices),
								.indexbytes = 2,
								.count = 36,
								.instances = count};
	const uint32_t		   indirect[5] = {18, 1, 6, 0, 0};
	uint32_t			   k;
	int					   r;
	for (k = 0; k < count; k++)
	{
		memset (&p[k], 0, sizeof (p[k]));
		for (r = 0; r < 3; r++)
		{
			p[k].rows[r][r] = 0.5f + Unit () * 0.5f;
			p[k].rows[r][(r + 1) % 3] = Unit () * 0.4f;
			p[k].rows[r][3] = Unit () * 1.2f - 0.6f;
		}
		p[k].skin = k & 1;
	}
	s[0] = (skin_t) {color, qvk_black (QVK_2D)}; // (textures out of a buffer: the recorder must find them there)
	s[1] = (skin_t) {qvk_sample_part (t.mipped, QVK_LINEAR | QVK_MIP_LINEAR, &(qvk_view_of) {.layer = 1, .layers = 1}), qvk_sample (t.picture, QVK_LINEAR)};
	memcpy (qvk_ptr (command), indirect, sizeof (indirect));
	const uint32_t saved = vk_settings_word ();
    qvk_constants (0x1234u);
    qvk_draw (c, &d);
    qvk_constants (0x2345u);
    b.Offset[0] = 0.2f;
	d.instances = 0;
	d.indirect = command;
	d.numindirect = 1;
	qvk_draw (c, &d);
	qvk_constants (saved);
}

static void Fullscreen (qvk_cmd *c, uint16_t program, const void *block, uint32_t size)
{
	const qvk_state		s = {.program = program, .cull = QVK_CULL_NONE};
	const qvk_draw_desc d = {.state = &s, .block = block, .blocksize = size, .count = 3};
	qvk_draw (c, &d);
}

static qvk_block_forms_big Blur (qvk_tex source)
{
	qvk_block_forms_big b = {.Turn = {1, 0, 0, 0, 1, 0, 0, 0, 1}, .Steps = {0.01f, 0.02f, 0.03f}, .Source_ = source};
	int					k;
	for (k = 0; k < 16; k++)
	{
		b.Weights[k][0] = Unit () - 0.5f;
		b.Weights[k][1] = Unit () - 0.5f;
		b.Weights[k][2] = 1.f / 16.f;
	}
	return b;
}

static void Dispatch (qvk_cmd *c)
{
	qvk_block_forms_store	b = {.Size = {SIZE, SIZE}, .Source_ = qvk_sample (t.picture, QVK_NEAREST), .Blend = 0.75f};
	const qvk_bind			binds[2] = {{0, qvk_all (t.values)}, {6, qvk_all (t.results)}};
	const qvk_bind_image	images[3] = {{0, t.stored, 0}, {1, t.history, 0}, {2, t.grid, 0}};
	const qvk_dispatch_desc d = {
		.program = QVK_FORMS_STORE, .block = &b, .blocksize = sizeof (b), .storage = binds, .numstorage = 2, .images = images, .numimages = 3, .x = SIZE / 8, .y = SIZE / 8, .z = 1};
	const uint32_t saved = vk_settings_word ();
	qvk_constants (0x3456u);
	qvk_dispatch (c, &d);
	qvk_constants (saved);
}

static void BothEyes (const qvk_view *v, qvk_tex color)
{
	qvk_pass p[2] = {
		{.name = "both eyes", .color = {{.image = t.tilecolor, .load = QVK_CLEAR, .store = QVK_DROP, .clear = {0.1f, 0.2f, 0.3f, 1.f}}},
		 .depth = {.image = t.tiledepth, .load = QVK_CLEAR, .store = QVK_DROP}, .views = 2},
		{.name = "both eyes, finished", .color = {{0}, {.image = t.scene, .load = QVK_DISCARD}}, .tile_reads = 0x81, .views = 2},
	};
	qvk_cmd		  *c;
	const qvk_rect corner = {8, 8, 16, 16};
	const float	   red[4] = {1.f, 0.f, 0.f, 1.f};
	p[1].color[0] = (qvk_target) {.image = t.scene, .load = QVK_DISCARD};
	p[1].color[1] = (qvk_target) {0};
	c = qvk_pass_begin (QVK_VIEWS, p, 2);
	qvk_set_view (c, v);
	Cubes (c, color, 5);
	qvk_clear_rect (c, 0, corner, red);
	Dispatch (qvk_stream_cmd (QVK_BEFORE)); // (while the pass is open: runs before it)
	qvk_pass_next (c);
	qvk_set_view (c, v);
	Fullscreen (c, QVK_FORMS_TILE, NULL, 0);
	qvk_pass_end (c);
}

static void Frame (void)
{
	const qvk_rect		all = {0, 0, SIZE, SIZE}, half = {0, 0, SIZE / 2, SIZE / 2};
	qvk_image			brief = Image ("gone before the frame's end", QVK_RGBA8, QVK_2D, 1, 1, 1, 0);
	qvk_view			v = View (), changed;
	qvk_block_forms_big blur;
	qvk_cmd			   *c;
	qvk_pass			p;
	Paint (brief, 0, 0);
	Paint (t.late, 0, 0);

	BothEyes (&v, qvk_sample (brief, QVK_LINEAR));
	c = qvk_stream_cmd (QVK_BEFORE);
	qvk_copy (c, t.mipped, 0, 1, 0, 0, t.picture, 0, 0, all);
	qvk_scale (c, t.mipped, 0, 0, half, brief, 0, 0, all, true);
	qvk_mips (c, t.mipped, -1);

	p = (qvk_pass) {.name = "four samples", .color = {{.image = t.samples, .load = QVK_CLEAR, .store = QVK_DROP, .resolve = t.resolved}}};
	c = qvk_pass_begin (QVK_EYES, &p, 1);
	qvk_viewports (c, &(qvk_rect) {4, 4, SIZE - 8, SIZE - 20}, 1);
	qvk_set_view (c, &v);
	changed = v;
	changed.image[QVK_VI_LIGHTMAP] = qvk_sample (t.stored, QVK_LINEAR);
	Cubes (c, qvk_sample (t.picture, QVK_LINEAR), 2);
	qvk_set_view (c, &changed);
	Cubes (c, qvk_sample (t.mipped, QVK_LINEAR) & 0, 3);
	qvk_pass_end (c);
	qvk_image_destroy (&brief);

	p = (qvk_pass) {.name = "kept depth", .color = {{.image = t.runtime, .load = QVK_CLEAR}}, .depth = {.image = t.depth, .load = QVK_CLEAR}, .flipped = true};
	c = qvk_pass_begin (QVK_EYES, &p, 1);
	qvk_set_view (c, &v);
	qvk_stencil_default (c, QVK_ST_MARK_REACTIVE);
	Cubes (c, qvk_sample (t.late, QVK_LINEAR), 4);
	qvk_pass_end (c);
	qvk_submit (QVK_EYES);

	Paint (t.late, 0, 0); // (what the round before drew with had the old one)
	p = (qvk_pass) {.name = "after a submit", .color = {{.image = t.picture, .load = QVK_LOAD}}, .area = {10, 20, 50, 40}};
	(void) p;
	p.color[0].image = t.resolved;
	c = qvk_pass_begin (QVK_WINDOW, &p, 1);
	qvk_set_view (c, &v);
	blur = Blur (qvk_sample (t.late, QVK_LINEAR));
	Fullscreen (c, QVK_FORMS_BIG, &blur, sizeof (blur));
	qvk_pass_end (c);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What the file says.

static byte *Load (const char *path, size_t *size)
{
	FILE *f = fopen (path, "rb");
	byte *out;
	*size = 0;
	if (!f)
		return NULL;
	fseek (f, 0, SEEK_END);
	*size = (size_t) ftell (f);
	fseek (f, 0, SEEK_SET);
	out = (byte *) malloc (*size + 1);
	if (!out || fread (out, 1, *size, f) != *size)
		*size = 0;
	fclose (f);
	return out;
}

static qvk_image Named (const char *name)
{
	const qvk_image all[] = {t.stored, t.history, t.grid, t.mipped, t.scene, t.resolved, t.behind, t.depth};
	size_t			k;
	for (k = 0; k < countof (all); k++)
		if (!strcmp (vk_image (all[k])->name, name))
			return all[k];
	return (qvk_image) {0};
}

static void Look (const char *path)
{
	size_t		   size, at = 0;
	byte		  *data = Load (path, &size);
	uint32_t	   count[VKR_END + 1] = {0}, ops[VKR_MIPS + 1] = {0}, results = 0, late = 0, i, latenumber = 0, gone = 0, goneplaces = 0, resultsnumber = 0, wrote = 0;
	const vkr_head *h = (const vkr_head *) (data + sizeof (vkr_chunk));
	uint32_t words = 0;
	vkr_image	   images[64];
	int			   pass;
	memset (images, 0, sizeof (images));
	vk_check (size > sizeof (vkr_chunk) + sizeof (*h) && h->magic == VKR_MAGIC && h->whole && h->structs == VKR_STRUCTS && h->rounds == 2, "the file's head");
	for (pass = 0; pass < 2; pass++)
		for (at = 0; at + sizeof (vkr_chunk) <= size;)
		{
			const vkr_chunk *k = (const vkr_chunk *) (data + at);
			const byte		*p = data + at + sizeof (*k);
			at += sizeof (*k) + (size_t) k->bytes;
			vk_check (k->type && k->type <= VKR_END && at <= size, "a chunk of type %u with %u bytes", k->type, (unsigned) k->bytes);
			if (k->type > VKR_END || at > size)
				break;
			if (!pass)
			{
				count[k->type]++;
				if (k->type == VKR_IMAGE && k->index < countof (images))
				{
					memcpy (&images[k->index], p, sizeof (images[0]));
					if (!strcmp (images[k->index].name, "written between two submits"))
						latenumber = k->index;
					if (!strcmp (images[k->index].name, "gone before the frame's end"))
						gone = k->index;
				}
				if (k->type == VKR_BUFFER && !strcmp (((const vkr_buffer *) p)->name, "results"))
					resultsnumber = k->index;
				for (i = 0; k->type == VKR_CALLS && i < k->bytes; i += (uint32_t) sizeof (vkr_call) + ((const vkr_call *) (p + i))->bytes)
					{
                    const vkr_call *call = (const vkr_call *)(p + i);
                    ops[call->op]++;
                    if (call->op == VKR_DRAW && call->settings == 0x1234u)
                        words |= 1;
                    if (call->op == VKR_DRAW && call->settings == 0x2345u)
                        words |= 2;
                    if (call->op == VKR_DISPATCH && call->settings == 0x3456u)
                        words |= 4;
                }
				continue;
			}
			for (i = 0; k->type == VKR_PLACE && i < k->bytes / sizeof (vkr_place); i++)
				goneplaces += ((const vkr_place *) p)[i].image == gone;
			late += k->type == VKR_TEXELS && k->index == latenumber;
			if (k->type == VKR_RESULT_BYTES && k->index == resultsnumber)
			{
				const vkr_bytes *r = (const vkr_bytes *) p;
				uint32_t		 now[1 + SIZE];
				vk_check (r->ofs == 0 && r->size == sizeof (now) && qvk_read_buffer (qvk_all (t.results), now) && !memcmp (now, r + 1, sizeof (now)), "what the dispatch wrote");
#ifdef QVK_HAVE_VK_DRAW
				vk_check (now[0] == 1 && now[SIZE] != MARK, "the recorded frame's dispatch wrote %u and %u", now[0], now[SIZE]);
#endif
				wrote++;
			}
			if (k->type == VKR_RESULT && k->index < countof (images))
			{
				vkr_texels		 r;
				const qvk_image	 is = Named (images[k->index].ours ? images[k->index].name : "behind the runtime's");
				byte			*now;
				size_t			 bytes;
				memcpy (&r, p, sizeof (r));
				bytes = (size_t) k->bytes - sizeof (r);
				results++;
				vk_check (is.id && bytes == (size_t) r.width * r.height * vk_texel_bytes ((qvk_format) r.as), "a result of \"%s\"", images[k->index].name);
				if (!is.id || r.as >= QVK_D16)
					continue; // (D24's 8 other bits are anything)
				now = (byte *) malloc (bytes);
				qvk_read (is, r.level, r.layer, (qvk_rect) {0, 0, r.width, r.height}, (qvk_format) r.as, now);
				vk_check (!memcmp (now, p + sizeof (r), bytes), "\"%s\" level %d layer %d isn't what the frame left", images[k->index].name, r.level, r.layer);
				free (now);
			}
		}
	free (data);
	vk_check (count[VKR_HEAD] == 1 && count[VKR_END] == 1 && count[VKR_CALLS] == 2, "%u heads, %u ends, %u rounds", count[VKR_HEAD], count[VKR_END], count[VKR_CALLS]);
	vk_check (words == 7, "distinct draw and compute settings in the same frame");
	vk_check (ops[VKR_PASS] == 4 && ops[VKR_PASS_END] == 4 && ops[VKR_NEXT] == 1 && ops[VKR_VIEWPORTS] == 1 && ops[VKR_CLEAR] == 1 && ops[VKR_STENCIL] == 1 && ops[VKR_DRAW] == 10 &&
				  ops[VKR_DISPATCH] == 1 && ops[VKR_COPY] == 1 && ops[VKR_SCALE_LINEAR] == 1 && ops[VKR_MIPS] == 1 && ops[VKR_VIEW] == 6,
			  "%u passes, %u ends, %u steps, %u viewports, %u clears, %u stencils, %u views, %u draws, %u dispatches, %u copies, %u scaled, %u mips", ops[VKR_PASS], ops[VKR_PASS_END],
			  ops[VKR_NEXT], ops[VKR_VIEWPORTS], ops[VKR_CLEAR], ops[VKR_STENCIL], ops[VKR_VIEW], ops[VKR_DRAW], ops[VKR_DISPATCH], ops[VKR_COPY], ops[VKR_SCALE_LINEAR], ops[VKR_MIPS]);
	vk_check (late == 2, "the image that is written between two submits is there %u times", late);
	vk_check (gone && goneplaces == 1, "the image that only a buffer named and that was destroyed before the submit: number %u, %u places", gone, goneplaces);
	vk_check (wrote == 1, "what the dispatch wrote into \"results\" is there %u times", wrote);
	vk_check (results >= 20, "only %u pictures that the frame left", results);
	Con_SafePrintf ("record: %s: %.1f MB, %u images, %u buffers, %u programs, %u pieces of images and %u of buffers before the frame, %u pictures after it\n", path,
					(double) size / 1048576.0, count[VKR_IMAGE], count[VKR_BUFFER], count[VKR_PROGRAM], count[VKR_TEXELS], count[VKR_BYTES], results);
}

void vk_selftest_record (void)
{
#ifdef _WIN32
	const char *path = vk_caps.tiler ? "recorded_mobile.vkr" : "recorded_windows.vkr";
#elif defined(__ANDROID__)
	const char *path = "recorded_quest.vkr";
#else
	const char *path = "recorded_linux.vkr";
#endif
	uint32_t texel, marks[1 + SIZE];
	qvk_cmd *c;
	int		 k;
	qvk_view v;
	qvk_tex	 old;
	qvk_image dead;
	vk_pipelines_patient (true);
	Make ();
	for (k = 0; k < 2; k++) // (the history and the grid have something in them by then)
	{
		Frame ();
		qvk_frame_end ();
	}
	for (k = 0; k <= SIZE; k++) // (else the earlier frames' numbers would hide a dispatch that isn't replayed)
		marks[k] = MARK;
	qvk_buffer_write (t.results, 0, marks, sizeof (marks));
	vk_check (vk_record_ask (path), "vk_record_ask");
	Paint (t.late, 0, 0);
	qvk_frame_end ();
	vk_check (vk_recording, "nothing is recorded");
	Frame ();
	qvk_frame_end ();
	vk_check (!vk_recording && vk_record_good (), "the recording didn't end well");
	Look (path);

	// A buffer that still names an image which is gone for good: a read between two rounds gives its memory back.
	vk_check (vk_record_ask ("recorded_stale.vkr"), "vk_record_ask");
	qvk_frame_end ();
	dead = Image ("gone for good", QVK_RGBA8, QVK_2D, 1, 1, 1, 0);
	old = qvk_sample (dead, QVK_LINEAR);
	qvk_image_destroy (&dead);
	qvk_read (t.picture, 0, 0, (qvk_rect) {0, 0, 1, 1}, QVK_FMT_NONE, &texel);
	v = View ();
	c = qvk_pass_begin (QVK_VIEWS, &(qvk_pass) {.name = "names it still", .color = {{.image = t.resolved, .load = QVK_CLEAR}}, .depth = {.image = t.depth, .load = QVK_CLEAR}}, 1);
	qvk_set_view (c, &v);
	Cubes (c, old, 2);
	qvk_pass_end (c);
	qvk_frame_end ();
	vk_check (!vk_recording && vk_record_good (), "a frame with a stale texture in a buffer wasn't recorded");

	// A read in the middle of a pass: no frame that could be told again. It says so and goes on.
	vk_record_ask ("recorded_not.vkr");
	qvk_frame_end ();
	c = qvk_pass_begin (QVK_VIEWS, &(qvk_pass) {.name = "interrupted", .color = {{.image = t.resolved, .load = QVK_CLEAR}}}, 1);
	qvk_read (t.picture, 0, 0, (qvk_rect) {0, 0, 1, 1}, QVK_FMT_NONE, &texel);
	vk_check (!vk_recording, "a read in the middle of a pass, and the recording goes on");
	qvk_pass_end (c);
	qvk_frame_end ();
	vk_check (!vk_record_good (), "a recording that failed says that it is good");
	Destroy ();
}
#endif
