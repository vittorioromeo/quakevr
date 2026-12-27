// Quake/vk/vk_selftest_checker.c -- `-vkselftest checker`: each of the checker's rules (vk_check.c) broken on purpose, and beside each what
// comes close and is right. The draws go to vk_check_draw alone: a wrong one shall not reach the device.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_pack.h"
#include "qvk_programs.h"

unsigned VR_DescribeCallers (char *out, int outSize, int skip, int depth); // vr_crash.cpp

#if VK_DEVELOPER
static uint32_t faults, before;
static bool		named; // this program has symbols: the messages end with the caller's line

static qvk_image picture, target, depth, dropped, layers, volume, grid, counts, shadows, stored;
static qvk_buffer data;

static void Fault (const char *want, const char *want2)
{
	if (!want)
	{
		before = vk_errors;
		vk_errors_expected = true;
		vk_errortext[0] = 0;
		return;
	}
	vk_check (vk_errors == before + 1 && strstr (vk_errortext, want) && strstr (vk_errortext, want2), "a fault (%s, %s) said %u times: %s", want, want2, vk_errors - before,
			  vk_errortext);
	vk_check (!named || strstr (vk_errortext, "vk_selftest_checker.c:"), "the caller's line isn't in: %s", vk_errortext);
	if (faults < 100)
		Con_SafePrintf ("  %2u %s\n", faults + 1, vk_errortext);
	vk_errors = before;
	vk_errors_expected = false;
	faults++;
}

#define FAULT(call, want, want2) (Fault (NULL, NULL), (void) (call), Fault (want, want2))
#define RIGHT(call)                                                                            \
	do                                                                                         \
	{                                                                                          \
		const uint32_t had = vk_errors;                                                        \
		(void) (call);                                                                         \
		vk_check (vk_errors == had, "%s is right, and the checker said: %s", #call, vk_errortext); \
	} while (0)

static qvk_image Image (const char *name, qvk_format f, qvk_kind kind, int size, int count, int levels, uint32_t use)
{
	const qvk_image_desc d = {.name = name, .format = f, .kind = kind, .width = size, .height = size, .depth = count, .layers = count, .levels = levels, .use = use};
	return qvk_image_create (&d);
}

static const float zero[4];

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A pass into `target` with `depth`, a view of zeros, and draws in it.

static const qvk_view emptyview;

static qvk_cmd *Begin (qvk_stream s, qvk_store store)
{
	const qvk_pass p = {.name = "a test's pass", .color = {{.image = target, .load = QVK_CLEAR}}, .depth = {.image = depth, .load = QVK_CLEAR, .store = store}};
	qvk_cmd		  *c = qvk_pass_begin (s, &p, 1);
	qvk_set_view (c, &emptyview);
	return c;
}

static void DrawState (qvk_cmd *c, const qvk_state *s, const void *block, uint32_t size, const qvk_bind *storage, uint32_t numstorage)
{
	const qvk_draw_desc d = {.state = s, .block = block, .blocksize = size, .storage = storage, .numstorage = numstorage, .count = 3};
	vk_check_draw (c, &d);
}

static const qvk_state fullscreen = {.program = QVK_FORMS_TEXTURES, .cull = QVK_CULL_NONE};

static void Textures (qvk_cmd *c, const qvk_block_forms_textures *b) { DrawState (c, &fullscreen, b, sizeof (*b), NULL, 0); }

static void Sampling (void)
{
	const qvk_view_of		 first = {.levels = 1, .layers = 1}, second = {.level = 1, .levels = 1}, stencil = {.aspect = QVK_ASPECT_STENCIL};
	qvk_block_forms_textures b = {0};
	qvk_image				 fresh = Image ("a new image", QVK_RGBA8, QVK_2D, 8, 1, 1, 0), mipped = Image ("one level of four", QVK_RGBA8, QVK_2D, 8, 1, 4, QVK_DRAWN);
	qvk_image				 gone = Image ("a destroyed image", QVK_RGBA8, QVK_2D, 8, 1, 1, 0);
	uint32_t				 rows[64];
	qvk_pass				 p = {.name = "drops", .color = {{.image = dropped, .load = QVK_CLEAR, .store = QVK_DROP}}, .depth = {.image = depth, .load = QVK_CLEAR}, .stencil_drop = true};
	qvk_cmd					*c;
	int						 k, pink = 0;
	memset (rows, 0x80, sizeof (rows));
	qvk_image_write (mipped, 0, 0, (qvk_rect) {0, 0, 8, 8}, rows, 0);

	c = Begin (QVK_VIEWS, QVK_STORE);
	RIGHT (Textures (c, &b)); // (all empty: the dummies)
	b.Flat_ = qvk_sample (picture, QVK_LINEAR);
	b.Layers_ = qvk_sample (layers, QVK_LINEAR);
	b.Volume_ = qvk_sample (volume, QVK_LINEAR);
	b.Counts_ = qvk_sample (counts, QVK_NEAREST);
	b.Shadows_ = qvk_sample (shadows, QVK_SHADOW | QVK_LINEAR);
	b.Steps_[2] = qvk_sample_part (layers, QVK_LINEAR, &first);
	RIGHT (Textures (c, &b));

	b.Flat_ = qvk_sample (target, QVK_LINEAR);
	FAULT (Textures (c, &b), "samples \"the target\", which is colour target 0 of its own pass", "field Flat_");
	b.Flat_ = qvk_sample (depth, QVK_NEAREST);
	FAULT (Textures (c, &b), "needs depth_readonly", "the target's depth");
	b.Flat_ = qvk_sample (fresh, QVK_LINEAR);
	FAULT (Textures (c, &b), "\"a new image\"", "which nobody ever wrote");
	b.Flat_ = qvk_sample (mipped, QVK_LINEAR);
	RIGHT (Textures (c, &b));
	b.Flat_ = qvk_sample (mipped, QVK_LINEAR | QVK_MIP_LINEAR);
	FAULT (Textures (c, &b), "\"one level of four\", whose level 1 nobody ever wrote", "qvk_mips");
	b.Flat_ = qvk_sample (gone, QVK_LINEAR);
	qvk_image_destroy (&gone);
	FAULT (Textures (c, &b), "field Flat_", "was destroyed");

	b.Flat_ = qvk_sample (layers, QVK_LINEAR);
	FAULT (Textures (c, &b), "the shader wants 2D float, \"five layers\" is 2D array float", "field Flat_");
	b.Flat_ = qvk_sample (counts, QVK_NEAREST);
	FAULT (Textures (c, &b), "the shader wants 2D float, \"whole numbers\" is 2D uint", "field Flat_");
	b.Flat_ = qvk_sample (shadows, QVK_SHADOW | QVK_LINEAR);
	FAULT (Textures (c, &b), "\"a shadow map\" is 2D float with a comparing sampler", "field Flat_");
	b.Flat_ = 0;
	b.Shadows_ = qvk_sample (shadows, QVK_LINEAR);
	FAULT (Textures (c, &b), "wants 2D float with a comparing sampler (QVK_SHADOW), \"a shadow map\" is 2D float", "field Shadows_");
	b.Shadows_ = 0;
	b.Steps_[2] = qvk_sample (volume, QVK_LINEAR);
	FAULT (Textures (c, &b), "\"a volume\" is 3D float", "field Steps_");
	b.Steps_[2] = 0;
	b.Samples_ = qvk_sample (picture, QVK_NEAREST);
	FAULT (Textures (c, &b), "wants 2D float of several samples", "field Samples_");
	b.Samples_ = 0;
	qvk_pass_end (c);

	// A level of an image into its next one is no feedback; the depth of a pass that only tests it neither.
	p = (qvk_pass) {.name = "a level", .color = {{.image = mipped, .level = 1, .load = QVK_DISCARD}}, .depth = {.image = depth, .load = QVK_LOAD}, .depth_readonly = true};
	p.depth = (qvk_target) {0};
	c = qvk_pass_begin (QVK_VIEWS, &p, 1);
	qvk_set_view (c, &emptyview);
	b.Flat_ = qvk_sample_part (mipped, QVK_LINEAR, &first);
	RIGHT (Textures (c, &b));
	b.Flat_ = qvk_sample_part (mipped, QVK_LINEAR, &second);
	FAULT (Textures (c, &b), "\"one level of four\", which is colour target 0", "\"a level\" (VIEWS, step 1 of 1)");
	qvk_pass_end (c);
	p = (qvk_pass) {.name = "reads its depth", .color = {{.image = target, .load = QVK_LOAD}}, .depth = {.image = depth, .load = QVK_LOAD}, .depth_readonly = true};
	c = qvk_pass_begin (QVK_VIEWS, &p, 1);
	qvk_set_view (c, &emptyview);
	b.Flat_ = qvk_sample (depth, QVK_NEAREST);
	RIGHT (Textures (c, &b));
	qvk_pass_end (c);

	// Dropped: pink, and an error to sample, to copy, to load.
	p = (qvk_pass) {.name = "drops", .color = {{.image = dropped, .load = QVK_CLEAR, .store = QVK_DROP}}, .depth = {.image = depth, .load = QVK_CLEAR}, .stencil_drop = true};
	c = qvk_pass_begin (QVK_VIEWS, &p, 1);
	qvk_pass_end (c);
	c = Begin (QVK_EYES, QVK_STORE);
	b.Flat_ = qvk_sample (dropped, QVK_LINEAR);
	FAULT (Textures (c, &b), "\"dropped\", whose content was dropped", "pink");
	qvk_pass_end (c);
	FAULT (qvk_copy (qvk_stream_cmd (QVK_EYES), picture, 0, 0, 0, 0, dropped, 0, 0, (qvk_rect) {0, 0, 4, 4}), "\"dropped\"", "QVK_DROP");
	p = (qvk_pass) {.name = "loads", .color = {{.image = dropped, .load = QVK_LOAD}}};
	FAULT (c = qvk_pass_begin (QVK_EYES, &p, 1), "the pass loads its colour target 0 and reads the image \"dropped\", whose content was dropped", "in the pass \"loads\" (EYES, step 1 of 1)");
	if (c && c->open)
		qvk_pass_end (c); // (stored: it has a content again)
	c = Begin (QVK_VIEWS, QVK_STORE);
	RIGHT (Textures (c, &b));
	qvk_pass_end (c);
	p = (qvk_pass) {.name = "drops", .color = {{.image = dropped, .load = QVK_CLEAR, .store = QVK_DROP}}, .depth = {.image = depth, .load = QVK_CLEAR}, .stencil_drop = true};
	c = qvk_pass_begin (QVK_WINDOW, &p, 1);
	qvk_pass_end (c);
	c = Begin (QVK_WINDOW, QVK_STORE);
	qvk_pass_end (c);
	c = qvk_pass_begin (QVK_WINDOW, &p, 1);
	qvk_pass_end (c);
	p = (qvk_pass) {.name = "after", .color = {{.image = target, .load = QVK_CLEAR}}};
	c = qvk_pass_begin (QVK_WINDOW, &p, 1);
	qvk_set_view (c, &emptyview);
	b.Flat_ = 0;
	b.Counts_ = qvk_sample_part (depth, QVK_NEAREST, &stencil);
	FAULT (Textures (c, &b), "\"the target's depth\", whose stencil was dropped", "stencil_drop");
	qvk_pass_end (c);
	qvk_read (dropped, 0, 0, (qvk_rect) {0, 0, 8, 8}, QVK_RGBA8, rows);
	for (k = 0; k < 64; k++)
		pink += rows[k] == 0xFF9933FF;
	vk_check (pink == 64, "%d of 64 texels of a dropped image are pink, the first is %08x", pink, rows[0]);
	qvk_image_destroy (&fresh);
	qvk_image_destroy (&mipped);
	qvk_frame_end ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What comes too late.

static const qvk_state mesh = {.program = QVK_FORMS_MESH, .z = QVK_Z_WRITE};

static void Mesh (qvk_cmd *c, const qvk_state *s, qvk_range poses)
{
	const qvk_block_forms_mesh b = {0};
	const qvk_bind			   storage[] = {{2, poses}, {3, {data, 0, 256}}};
	DrawState (c, s, &b, sizeof (b), storage, 2);
}

static void DispatchOf (qvk_cmd *c, qvk_range out, qvk_image display, uint32_t groups)
{
	const qvk_block_forms_store b = {.Source_ = qvk_sample (picture, QVK_NEAREST)};
	const qvk_bind				storage[] = {{0, {data, 0, 256}}, {6, out}};
	const qvk_bind_image		images[] = {{0, display, 0}, {1, stored, 0}, {2, grid, 0}};
	const qvk_dispatch_desc		d = {
			.program = QVK_FORMS_STORE, .block = &b, .blocksize = sizeof (b), .storage = storage, .numstorage = 2, .images = images, .numimages = 3, .x = groups, .y = 1, .z = 1};
	vk_check_dispatch (c, &d);
}

static void Dispatch (qvk_cmd *c, qvk_range out, qvk_image display) { DispatchOf (c, out, display, 1); }

static void Late (void)
{
	uint32_t				 rows[64] = {0};
	const qvk_range			 space = qvk_gpu_space (1024), other = qvk_gpu_space (1024);
	qvk_block_forms_textures b = {.Flat_ = qvk_sample (picture, QVK_LINEAR), .Layers_ = qvk_sample (layers, QVK_LINEAR)};
	qvk_image				 display = Image ("a display", QVK_RGBA16F, QVK_2D, 8, 1, 1, QVK_STORED);
	qvk_cmd					*c;

	RIGHT (Dispatch (qvk_stream_cmd (QVK_BEFORE), space, display));
	c = Begin (QVK_VIEWS, QVK_STORE);
	Textures (c, &b);
	Mesh (c, &mesh, (qvk_range) {data, 512, 256});
	Mesh (c, &mesh, space);
	b.Flat_ = qvk_sample (display, QVK_LINEAR);
	Textures (c, &b);

	RIGHT (Dispatch (qvk_stream_cmd (QVK_BEFORE), other, stored)); // beside what the draws read
	RIGHT (DispatchOf (qvk_stream_cmd (QVK_BEFORE), space, display, 0)); // no groups: it writes nothing
	FAULT (Dispatch (qvk_stream_cmd (QVK_BEFORE), (qvk_range) {space.buf, space.ofs + 512, 256}, stored), "the dispatch writes 256 bytes at",
		   "the pass \"a test's pass\" with forms_mesh");
	FAULT (Dispatch (qvk_stream_cmd (QVK_BEFORE), other, display), "writes the image \"a display\"", "the pass \"a test's pass\" with forms_textures reads");
	RIGHT (qvk_buffer_write (data, 1024, rows, 64));
	FAULT (qvk_buffer_write (data, 700, rows, 64), "qvk_buffer_write writes 64 bytes at 700 of the buffer \"the data\"", "qvk_upload");
	FAULT (qvk_image_write (picture, 0, 0, (qvk_rect) {0, 0, 8, 8}, rows, 0), "qvk_image_write writes the image \"a picture\"", "was recorded before");
	FAULT (qvk_image_clear (layers, zero), "qvk_image_clear writes the image \"five layers\"", "forms_textures reads");
	b.Flat_ = qvk_sample (picture, QVK_LINEAR);
	Textures (c, &b);
	FAULT (qvk_copy (qvk_stream_cmd (QVK_BEFORE), picture, 0, 0, 0, 0, target, 0, 0, (qvk_rect) {0, 0, 4, 4}), "qvk_copy writes the image \"a picture\"", "was recorded before");

	FAULT (vk_check_dispatch (c, &(qvk_dispatch_desc) {.program = QVK_FORMS_STORE}), "qvk_dispatch while its stream's pass is open", "\"a test's pass\"");
	FAULT (qvk_copy (c, picture, 0, 0, 0, 0, target, 0, 0, (qvk_rect) {0, 0, 4, 4}), "qvk_copy", "\"a test's pass\" of its stream is open");
	qvk_pass_end (c);
	qvk_submit (QVK_WINDOW); // a new round: nothing recorded reads them any more
	RIGHT (qvk_buffer_write (data, 700, rows, 64));
	RIGHT (qvk_image_write (picture, 0, 0, (qvk_rect) {0, 0, 8, 8}, rows, 0));

	c = Begin (QVK_EYES, QVK_STORE);
	qvk_pass_end (c);
	FAULT (qvk_submit (QVK_VIEWS), "qvk_submit (VIEWS)", "EYES");
	qvk_image_destroy (&display);
	qvk_frame_end ();
	FAULT (qvk_ptr (space), "a stale buffer or range", "the frame's GPU memory");
}

// An image of three that take turns (QVK_IN_TURNS): written again once the frames that read it are done, not before.
static void Turns (void)
{
	qvk_block_forms_textures b = {0};
	qvk_image				 one = Image ("one of three", QVK_RGBA16F, QVK_2D, 8, 1, 1, QVK_STORED | QVK_IN_TURNS);
	int						 k, after;
	for (after = 1; after <= VK_FRAMES; after++)
	{
		qvk_cmd *c = qvk_stream_cmd (QVK_BEFORE);
		if (after == 1)
			RIGHT (Dispatch (c, qvk_gpu_space (256), one));
		c = Begin (QVK_VIEWS, QVK_STORE);
		b.Flat_ = qvk_sample (one, QVK_LINEAR);
		Textures (c, &b);
		qvk_pass_end (c);
		for (k = 0; k < after; k++)
			qvk_frame_end ();
		c = qvk_stream_cmd (QVK_BEFORE);
		if (after < VK_FRAMES)
			FAULT (Dispatch (c, qvk_gpu_space (256), one), va ("\"one of three\", which a draw %d frames ago read", after), "QVK_IN_TURNS");
		else
			RIGHT (Dispatch (c, qvk_gpu_space (256), one));
	}
	qvk_image_destroy (&one);
	qvk_frame_end ();
}

// The same of a part of an image: another level or layer, and a place that nobody has filled yet, are nobody's business.
static void Parts (void)
{
	const qvk_view_of		 first = {.levels = 1, .layers = 1}, second = {.levels = 1, .layer = 1, .layers = 1};
	const qvk_rect			 all = {0, 0, 8, 8}, corner = {0, 0, 4, 4};
	uint32_t				 rows[64] = {0};
	qvk_image				 atlas = Image ("an atlas", QVK_RGBA8, QVK_2D_ARRAY, 8, 3, 2, QVK_DRAWN | QVK_COPIED), sheet = Image ("a sheet", QVK_RGBA8, QVK_2D, 8, 1, 1, QVK_DRAWN | QVK_COPIED);
	qvk_image				 slices = Image ("slices", QVK_RGBA8, QVK_3D, 4, 4, 1, 0);
	qvk_block_forms_textures whole = {.Layers_ = qvk_sample (atlas, QVK_LINEAR)}, one = {0}, flat = {.Flat_ = qvk_sample (sheet, QVK_LINEAR)}, deep = {.Volume_ = qvk_sample (slices, QVK_LINEAR)};
	const qvk_pass			 bake = {.name = "a late bake", .color = {{.image = atlas, .layer = 1, .load = QVK_LOAD}}};
	qvk_pass				 place = {.name = "a place", .color = {{.image = sheet, .load = QVK_LOAD}}, .area = corner};
	const qvk_pass			 over = {.name = "draws over it", .color = {{.image = sheet, .load = QVK_CLEAR}}};
	qvk_cmd					*c, *b;

	one.Steps_[0] = qvk_sample_part (atlas, QVK_LINEAR, &first);
	qvk_image_clear (atlas, zero);
	qvk_image_clear (sheet, zero);
	qvk_image_clear (slices, zero);
	qvk_image_write (atlas, 0, 0, all, rows, 0);
	qvk_image_write (atlas, 0, 1, corner, rows, 0);
	c = Begin (QVK_VIEWS, QVK_STORE);
	Textures (c, &whole);
	RIGHT (qvk_image_write (atlas, 0, 2, all, rows, 0)); // a new layer
	RIGHT (qvk_image_write (atlas, 0, 1, (qvk_rect) {4, 0, 4, 8}, rows, 0)); // a new place, beside one that is taken
	RIGHT (qvk_image_write (atlas, 0, 1, (qvk_rect) {0, 4, 4, 4}, rows, 0));
	RIGHT (qvk_image_write (atlas, 1, 0, corner, rows, 0)); // a level that the draw didn't read
	RIGHT (qvk_mips (qvk_stream_cmd (QVK_BEFORE), atlas, -1));
	FAULT (qvk_image_write (atlas, 0, 1, (qvk_rect) {3, 3, 2, 1}, rows, 0), "writes the image \"an atlas\" (level 0, layer 1, 2x1 at 3 3)", "forms_textures reads");
	Textures (c, &whole);
	FAULT (qvk_image_write (atlas, 0, 2, corner, rows, 0), "(level 0, layer 2, 4x4 at 0 0)", "forms_textures reads");
	Textures (c, &one);
	RIGHT (qvk_image_write (atlas, 0, 1, corner, rows, 0)); // a layer that the draw didn't read
	one.Steps_[0] = qvk_sample_part (atlas, QVK_LINEAR, &second);
	RIGHT (qvk_image_write (atlas, 0, 2, corner, rows, 0));
	FAULT (qvk_image_write (atlas, 0, 0, corner, rows, 0), "(level 0, layer 0, 4x4 at 0 0)", "forms_textures reads");
	whole.Layers_ = qvk_sample (atlas, QVK_LINEAR | QVK_MIP_LINEAR);
	Textures (c, &whole);
	FAULT (qvk_mips (qvk_stream_cmd (QVK_BEFORE), atlas, -1), "qvk_mips writes the image \"an atlas\" (level 1, layers 0 to 2)", "forms_textures reads");
	Textures (c, &deep);
	RIGHT (qvk_image_write (slices, 0, 1, corner, rows, 0));
	FAULT (qvk_image_write (slices, 0, 1, (qvk_rect) {1, 1, 1, 1}, rows, 0), "\"slices\" (level 0, layer 1, 1x1 at 1 1)", "forms_textures reads");

	// A pass writes too: one in BEFORE into what the open one has read.
	Textures (c, &one);
	b = qvk_pass_begin (QVK_BEFORE, &bake, 1);
	FAULT (qvk_pass_end (b), "the pass \"a late bake\" writes the image \"an atlas\" (level 0, layer 1)", "the pass \"a test's pass\" with forms_textures reads");
	Textures (c, &flat);
	b = qvk_pass_begin (QVK_BEFORE, &place, 1);
	RIGHT (qvk_pass_end (b)); // (its `area` is a new place)
	b = qvk_pass_begin (QVK_BEFORE, &place, 1);
	FAULT (qvk_pass_end (b), "the pass \"a place\" writes the image \"a sheet\" (level 0, layer 0, 4x4 at 0 0)", "forms_textures reads");
	place.area = (qvk_rect) {4, 4, 4, 4};
	b = qvk_pass_begin (QVK_BEFORE, &place, 1);
	RIGHT (qvk_pass_end (b)); // (what a pass loads itself is no other reader)
	FAULT (qvk_image_write (sheet, 0, 0, (qvk_rect) {5, 5, 1, 1}, rows, 0), "(level 0, layer 0, 1x1 at 5 5)", "the pass \"a place\" reads"); // (it was loaded)
	qvk_pass_end (c);
	qvk_submit (QVK_WINDOW);

	// Read by one pass, drawn over by a later one: the first still reads it.
	c = Begin (QVK_VIEWS, QVK_STORE);
	Textures (c, &flat);
	qvk_pass_end (c);
	c = qvk_pass_begin (QVK_VIEWS, &over, 1);
	RIGHT (qvk_pass_end (c));
	FAULT (qvk_image_write (sheet, 0, 0, all, rows, 0), "qvk_image_write writes the image \"a sheet\"", "the pass \"a test's pass\" with forms_textures reads");
	qvk_image_destroy (&atlas);
	qvk_image_destroy (&sheet);
	qvk_image_destroy (&slices);
	qvk_frame_end ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Draws and dispatches that aren't whole.

static void Whole (void)
{
	const qvk_block_forms_textures b = {0};
	const qvk_block_forms_mesh	   m = {0};
	const qvk_bind				   one[] = {{2, {data, 0, 256}}};
	const qvk_state				   none = {0};
	const qvk_pass				   p = {.name = "no view", .color = {{.image = target, .load = QVK_CLEAR}}};
	qvk_cmd						  *c = qvk_stream_cmd (QVK_VIEWS);
	const qvk_bind_image		   image[] = {{0, picture, 0}};
	const qvk_block_forms_store	   s = {0};
	const qvk_bind				   both[] = {{0, {data, 0, 256}}, {6, {data, 256, 256}}};
	const qvk_dispatch_desc		   d = {
			   .program = QVK_FORMS_STORE, .block = &s, .blocksize = sizeof (s), .storage = both, .numstorage = 2, .images = image, .numimages = 1, .x = 1, .y = 1, .z = 1};
	FAULT (Textures (c, &b), "qvk_draw outside a pass", "VIEWS");
	Fault (NULL, NULL);
	vk_check_dispatch (c, &d); // (two at once: what is missing, and a picture that can't be stored to)
	vk_check (vk_errors == before + 2 && strstr (vk_errortext, "storage images are 7, given are 1"), "a dispatch without its images: %s", vk_errortext);
	vk_errors = before;
	vk_errors_expected = false;
	faults++;
	c = qvk_pass_begin (QVK_VIEWS, &p, 1);
	FAULT (Textures (c, &b), "qvk_draw before this step's qvk_set_view", "\"no view\"");
	qvk_set_view (c, &emptyview);
	FAULT (DrawState (c, &none, NULL, 0, NULL, 0), "no program 0", "\"no view\"");
	FAULT (DrawState (c, &fullscreen, &b, sizeof (b) - 4, NULL, 0), "a block of 60 bytes, the program's has 64 (qvk_block_forms_textures)", "\"no view\"");
	FAULT (DrawState (c, &mesh, &m, sizeof (m), one, 1), "the shader's storage buffer 3 is not among the 1 given", "forms_mesh");
	qvk_pass_end (c);
	qvk_frame_end ();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A runtime's image, the tile, the direct path.

static void Runtime (void)
{
	qvk_image			 behind = Image ("behind the runtime's", QVK_RGBA8, QVK_2D_ARRAY, 16, 2, 1, QVK_DRAWN | QVK_COPIED | QVK_TILE_READ);
	const qvk_image_desc d = {.name = "the runtime's", .format = QVK_RGBA8, .kind = QVK_2D_ARRAY, .width = 16, .height = 16, .layers = 2, .use = QVK_DRAWN | QVK_COPIED | QVK_TILE_READ};
	qvk_image			 wrapped = qvk_image_wrap (vk_image (behind)->image, &d, vk_image (behind)->format, vk_image (behind)->home);
	qvk_image			 tiled = Image ("the tile's depth", QVK_D24_S8, QVK_2D_ARRAY, 16, 2, 1, QVK_DRAWN | QVK_TILE | QVK_TILE_READ);
	const uint32_t		 rows[4] = {0};
	const byte			 full[4] = {vk_caps.rate_image ? 0 : 255, vk_caps.rate_image ? 0 : 255};
	qvk_image			 rate;
	const qvk_state		 tile = {.program = QVK_FORMS_TILE, .cull = QVK_CULL_NONE}, sky = {.program = QVK_FORMS_MESH, .z = QVK_Z_WRITE, .stencil = QVK_ST_MARK_SKY};
	const qvk_state		 glass = {.program = QVK_FORMS_MESH_AT (0, 0, 0, 1), .z = QVK_Z_WRITE, .blend = QVK_BLEND_ALPHA}, smoke = {.program = QVK_FORMS_MESH, .z = QVK_Z_TEST, .blend = QVK_BLEND_ALPHA};
	const qvk_state		 always = {.program = QVK_FORMS_MESH, .z = QVK_Z_ALWAYS_WRITE};
	const qvk_range		 poses = {data, 0, 256};
	const bool			 tiler = vk_caps.tiler, rate_image = vk_caps.rate_image;
	qvk_pass			 p[2] = {{.name = "the scene",
								  .color = {{.image = wrapped, .load = QVK_CLEAR}},
								  .depth = {.image = tiled, .load = QVK_CLEAR, .store = QVK_DROP},
								  .views = 2,
								  .flipped = true}};
	qvk_cmd				*c;

	FAULT (qvk_image_write (wrapped, 0, 0, (qvk_rect) {0, 0, 2, 2}, rows, 0), "qvk_image_write: \"the runtime's\" can't be written", "a runtime's");
	FAULT (qvk_copy (qvk_stream_cmd (QVK_EYES), wrapped, 0, 0, 0, 0, target, 0, 0, (qvk_rect) {0, 0, 4, 4}), "\"the runtime's\" is a runtime's", "flipped pass");
	p[0].flipped = false;
	FAULT (c = qvk_pass_begin (QVK_EYES, p, 1), "the pass draws into \"the runtime's\", a runtime's image, whose first row is the top: that needs `flipped`", "in the pass \"the scene\" (EYES");
	if (c && c->open)
		qvk_pass_end (c);
	p[0].flipped = true;

	// The last step reads its own colour: its first draw alone.
	p[1] = (qvk_pass) {.name = "the finish", .color = {{.image = wrapped, .load = QVK_LOAD}}, .tile_reads = 1, .views = 2, .flipped = true};
	c = qvk_pass_begin (QVK_EYES, p, 2);
	qvk_set_view (c, &emptyview);
	RIGHT (Mesh (c, &mesh, poses));
	qvk_pass_next (c);
	qvk_set_view (c, &emptyview);
	RIGHT (DrawState (c, &tile, NULL, 0, NULL, 0));
	FAULT (DrawState (c, &tile, NULL, 0, NULL, 0), "a second draw that reads the pixel's colour in the tile", "\"the finish\" (EYES, step 2 of 2)");
	qvk_pass_end (c);
	qvk_frame_end ();

	vk_caps.tiler = false; // (elsewhere nothing of this matters)
	c = qvk_pass_begin (QVK_EYES, p, 1);
	qvk_set_view (c, &emptyview);
	RIGHT (Mesh (c, &glass, poses));
	RIGHT (Mesh (c, &mesh, poses));
	qvk_pass_end (c);
	vk_caps.tiler = true;
	c = qvk_pass_begin (QVK_EYES, p, 1);
	qvk_set_view (c, &emptyview);
	RIGHT (Mesh (c, &smoke, poses));
	RIGHT (Mesh (c, &glass, poses)); // (harmless as long as nothing opaque follows)
	FAULT (Mesh (c, &mesh, poses), "after one with forms_mesh MODE=0 BONES=0 MARKS=0 DIRECT=1, which blends and writes depth", "LRZ");
	RIGHT (Mesh (c, &mesh, poses)); // (said once a pass)
	qvk_pass_end (c);
	FAULT (c = qvk_pass_begin (QVK_EYES, p, 1), "a second pass of the scene into \"the runtime's\", after \"the scene\"", "in the pass \"the scene\" (EYES, step 1 of 1)");
	qvk_set_view (c, &emptyview);
	Mesh (c, &always, poses);
	FAULT (Mesh (c, &mesh, poses), "writes depth without a test (QVK_Z_ALWAYS_WRITE)", "LRZ");
	qvk_pass_end (c);
	qvk_frame_end ();
	c = qvk_pass_begin (QVK_EYES, p, 1); // (a new frame: a first pass again)
	qvk_set_view (c, &emptyview);
	Mesh (c, &mesh, poses);
	RIGHT (Mesh (c, &sky, poses));	 // the last opaque one marks the sky
	RIGHT (Mesh (c, &smoke, poses));
	FAULT (Mesh (c, &mesh, poses), "doesn't write the stencil bits that one before it wrote (1)", "LRZ");
	qvk_pass_end (c);
	qvk_frame_end ();
	c = qvk_pass_begin (QVK_EYES, p, 1);
	qvk_set_view (c, &emptyview);
	qvk_stencil_default (c, QVK_ST_MARK_REACTIVE); // all of them write the same bits
	RIGHT (Mesh (c, &mesh, poses));
	RIGHT (Mesh (c, &mesh, poses));
	qvk_pass_end (c);

	// The CPU reads a density map as the pass begins; a card's rates are read by the GPU, after every upload.
	rate = Image ("a density map", vk_caps.rate_image ? QVK_R8UI : QVK_RG8, QVK_2D, 1, 1, 1, QVK_DRAWN | QVK_RATE);
	p[0] = (qvk_pass) {.name = "foveated", .color = {{.image = target, .load = QVK_CLEAR}}, .rate = rate};
	qvk_image_write (rate, 0, 0, (qvk_rect) {0, 0, 1, 1}, full, 0);
	// Test both ways on a tiler. The image itself must retain the real device format.
	vk_caps.rate_image = false;
	FAULT (c = qvk_pass_begin (QVK_VIEWS, p, 1), "the density map \"a density map\" was written just now", "in the pass \"foveated\" (VIEWS, step 1 of 1)");
	qvk_pass_end (c);
	qvk_frame_end ();
	RIGHT (c = qvk_pass_begin (QVK_VIEWS, p, 1));
	qvk_pass_end (c);
	qvk_frame_end ();
	vk_caps.rate_image = true;
	qvk_image_write (rate, 0, 0, (qvk_rect) {0, 0, 1, 1}, full, 0);
	RIGHT (c = qvk_pass_begin (QVK_VIEWS, p, 1));
	qvk_pass_end (c);
	vk_caps.tiler = tiler;
	vk_caps.rate_image = rate_image;
	qvk_frame_end ();
	qvk_image_destroy (&rate);
	qvk_image_unwrap (&wrapped);
	qvk_image_destroy (&behind);
	qvk_image_destroy (&tiled);
}

static void Off (void) // -vknocheck: not a word, and no time
{
	const qvk_block_forms_textures b = {.Flat_ = qvk_sample (target, QVK_LINEAR)};
	const int					   count = 100000;
	double						   on, off;
	int							   k;
	qvk_cmd						  *c = Begin (QVK_VIEWS, QVK_STORE);
	qvk_block_forms_textures	   right = {.Flat_ = qvk_sample (picture, QVK_LINEAR)};
	on = Sys_DoubleTime ();
	for (k = 0; k < count; k++)
		Textures (c, &right);
	on = Sys_DoubleTime () - on;
	vk_checking = false;
	RIGHT (Textures (c, &b));
	off = Sys_DoubleTime ();
	for (k = 0; k < count; k++)
		Textures (c, &right);
	off = Sys_DoubleTime () - off;
	vk_checking = true;
	qvk_pass_end (c);
	Con_SafePrintf ("checker: a draw takes %.0f ns with it on, %.1f ns with it off\n", on * 1e9 / count, off * 1e9 / count);
}

void vk_selftest_checker (void)
{
	char		 callers[512];
	faults = 0;
	named = VR_DescribeCallers (callers, sizeof (callers), 0, 4) && strstr (callers, "vk_selftest_checker.c:");
	picture = Image ("a picture", QVK_RGBA8, QVK_2D, 8, 1, 1, QVK_COPIED);
	target = Image ("the target", QVK_RGBA8, QVK_2D, 8, 1, 1, QVK_DRAWN | QVK_COPIED);
	depth = Image ("the target's depth", QVK_D24_S8, QVK_2D, 8, 1, 1, QVK_DRAWN);
	dropped = Image ("dropped", QVK_RGBA8, QVK_2D, 8, 1, 1, QVK_DRAWN | QVK_COPIED);
	layers = Image ("five layers", QVK_RGBA8, QVK_2D_ARRAY, 8, 5, 1, 0);
	volume = Image ("a volume", QVK_RGBA8, QVK_3D, 4, 4, 1, 0);
	grid = Image ("a grid", QVK_R32UI, QVK_3D, 4, 4, 1, QVK_STORED);
	counts = Image ("whole numbers", QVK_R32UI, QVK_2D, 8, 1, 1, 0);
	shadows = Image ("a shadow map", QVK_D16, QVK_2D, 8, 1, 1, QVK_DRAWN);
	stored = Image ("a history", QVK_R32F, QVK_2D, 8, 1, 1, QVK_STORED);
	data = qvk_buffer_create ("the data", 4096, NULL);
	qvk_image_clear (picture, zero);
	qvk_image_clear (layers, zero);
	qvk_image_clear (volume, zero);
	qvk_image_clear (grid, zero);
	qvk_image_clear (counts, zero);
	qvk_image_clear (shadows, zero);
	qvk_image_clear (stored, zero);
	qvk_frame_end ();
	vk_check (vk_checking, "the checker is off");
	Sampling ();
	Late ();
	Turns ();
	Parts ();
	Whole ();
	Runtime ();
	Off ();
	Con_SafePrintf ("checker: %u faults on purpose, each said once, in words%s\n", faults, named ? ", with the caller's line" : " (without the caller's line: this program has no symbols to ask)");
	qvk_image_destroy (&picture);
	qvk_image_destroy (&target);
	qvk_image_destroy (&depth);
	qvk_image_destroy (&dropped);
	qvk_image_destroy (&layers);
	qvk_image_destroy (&volume);
	qvk_image_destroy (&grid);
	qvk_image_destroy (&counts);
	qvk_image_destroy (&shadows);
	qvk_image_destroy (&stored);
	qvk_buffer_destroy (&data);
	qvk_frame_end ();
	vk_trim ();
}
#endif
