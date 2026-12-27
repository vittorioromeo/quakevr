// Quake/vk/vk_check.c -- the core's errors and the checker: what the validation layer can't know (a picture read that nobody drew, a
// write that comes too early for a draw already recorded) said in words at the call that is wrong. Developer builds; -vknocheck.
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_pack.h"

#define PLACE_MASK	 0xFFFFFu
#define MOST_CALLERS 5
#define ALL_LEVELS	 UINT32_MAX

unsigned VR_DescribeCallers (char *out, int outSize, int skip, int depth); // vr_crash.cpp

uint32_t vk_errors;
char	 vk_errortext[1024];
bool	 vk_errors_expected;
bool	 vk_checking;

static const qvk_cmd   *speaker; // the stream that was last heard of
static int				beginning = -1; // its pass's step that is looked at while the pass begins
static uint16_t			lastprogram;
static const char *const streamnames[QVK_STREAMS] = {"BEFORE", "VIEWS", "EYES", "WINDOW"};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Errors.

static const char *ProgramName (uint16_t program)
{
	int				  count;
	const vk_program *list = vk_programs (&count);
	return program < count ? list[program].name : "?";
}

// "f (a.c:1) < g (b.c:2) < ...": the core's own frames say nothing to who called it.
static void Callers (char *out, size_t size)
{
	char		all[2048];
	const char *p = all;
	int			count = 0;
	out[0] = 0;
	if (!VR_DescribeCallers (all, sizeof (all), 1, 20))
		return;
	while (*p && count < MOST_CALLERS)
	{
		const char	*end = strstr (p, " < "), *file;
		const size_t n = end ? (size_t) (end - p) : strlen (p);
		char		 one[256];
		q_strlcpy (one, p, q_min (n + 1, sizeof (one)));
		file = strrchr (one, '(');
		if (!file || strncmp (file, "(vk_", 4) || !strncmp (file, "(vk_selftest", 12))
		{
			if (count++)
				q_strlcat (out, " < ", size);
			q_strlcat (out, one, size);
		}
		p += end ? n + 3 : n;
	}
}

void vk_error (const char *fmt, ...)
{
	char	callers[512];
	va_list args;
	va_start (args, fmt);
	q_vsnprintf (vk_errortext, sizeof (vk_errortext), fmt, args);
	va_end (args);
	if (speaker && (speaker->open || beginning >= 0))
	{
		const int step = beginning >= 0 ? beginning : speaker->step;
		q_strlcat (vk_errortext, va ("; in the pass \"%s\" (%s, step %d of %d)", speaker->chain[step].name, streamnames[speaker->stream], step + 1, speaker->steps), sizeof (vk_errortext));
	}
	if (lastprogram)
		q_strlcat (vk_errortext, va ("; last program %s", ProgramName (lastprogram)), sizeof (vk_errortext));
	vk_errors++;
	if (VK_DEVELOPER || vk_errors <= 20)
	{
		Callers (callers, sizeof (callers));
		if (callers[0])
			q_strlcat (vk_errortext, va ("; called by %s", callers), sizeof (vk_errortext));
		if (!vk_errors_expected)
			Con_SafePrintf ("qvk: %s\n", vk_errortext);
	}
#if VK_DEVELOPER
	if (!vk_errors_expected && !COM_CheckParm ("-vkselftest") && !COM_CheckParm ("-vkgoon")) // (a self-test counts them)
	{
		char text[1024];
		q_strlcpy (text, vk_errortext, sizeof (text));
		speaker = NULL;
		vk_errors_expected = true; // (what the closing says is counted, not another end)
		Sys_Error ("qvk: %s", text);
	}
#endif
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What is known of an image and a buffer beside the core's own: what of it was ever written, who reads which part in this round.

#if VK_DEVELOPER
typedef struct { // who does it, put into words when there is an error
	const char *fmt, *name; // fmt has %s for the name, then %u for the number
	uint32_t	number;
} what_t;

static what_t	   What (const char *fmt, const char *name, uint32_t number) { return (what_t) {fmt, name, number}; }
static const char *Say (what_t w) { return va (w.fmt, w.name, w.number); }

typedef struct { // of an image
	uint32_t levels; // a bit each
	int		 layer, end; // of a 3D image: slices
	qvk_rect r; // w 0: all texels
} part_t;

typedef struct {
	part_t	 part;
	uint8_t	 readers;		// bits: streams
	uint16_t pass, program; // the last one that read it
} imageread_t;

typedef struct {
	uint32_t	 id;
	uint32_t	 levels; // written since it was made
	uint32_t	 round;	 // that the reads are of
	uint32_t	 wrote;	 // the last round that wrote it
	uint32_t	 readround; // ... and that read it; 0: none yet
	uint64_t	 readframe;
	imageread_t *reads;
	int			 count, most;
	uint32_t	 full;	 // levels that hold something in every layer: a clear is nothing
	uint32_t	*layers; // of each layer the levels that hold something everywhere
	byte		*texels; // of the others, once a part of a layer was written: a bit each, all levels and layers
	part_t		 last[2]; // the last such parts
	bool		 nostencil; // dropped alone
} imagenote_t;

typedef struct {
	uint32_t ofs, end;
	uint8_t	 readers;
	uint16_t pass, program;
} read_t;

typedef struct {
	uint32_t id, round;
	read_t	*reads;
	int		 count, most;
} buffernote_t;

typedef struct {
	uint8_t	 stencil;		  // qvk_stencil_default's
	int		 step, tiledraws; // draws of this step that read its own colour
	uint16_t stencilbits;	  // that a draw of this pass wrote
	uint16_t ender;			  // the program that ended LRZ, and why
	const char *why;
} passnote_t;

static imagenote_t	*imagenotes;
static buffernote_t *buffernotes;
static uint32_t		 numimagenotes, numbuffernotes;
static uint32_t		 roundnumber = 1;
static passnote_t	 passnotes[QVK_STREAMS];
static char			 passnames[256][48]; // of this round's, for the messages
static uint16_t		 passname[QVK_STREAMS], numpassnames;

static struct {
	uint64_t frame;
	uint32_t image;
	int		 layer, layers;
	char	 name[48];
} scenes[8]; // the direct path's scene passes of a frame
static int numscenes;

static void *Grown (void *list, uint32_t *count, uint32_t index, size_t bytes)
{
	const uint32_t more = q_max (*count * 2, q_max (index + 1, 1024u));
	if (index < *count)
		return list;
	list = realloc (list, more * bytes);
	if (!list)
		Sys_Error ("vk_check: out of memory");
	memset ((byte *) list + *count * bytes, 0, (more - *count) * bytes);
	*count = more;
	return list;
}

static void Forget (imagenote_t *n) // what it holds
{
	free (n->layers);
	free (n->texels);
	n->layers = NULL;
	n->texels = NULL;
	n->full = 0;
	memset (n->last, 0, sizeof (n->last));
}

static imagenote_t *ImageNote (qvk_image i)
{
	const uint32_t index = i.id & PLACE_MASK;
	imagenote_t	  *n;
	imagenotes = (imagenote_t *) Grown (imagenotes, &numimagenotes, index, sizeof (*imagenotes));
	n = &imagenotes[index];
	if (n->id != i.id)
	{
		Forget (n);
		n->id = i.id;
		n->levels = 0;
		n->nostencil = false;
		n->round = n->wrote = n->readround = 0;
	}
	if (n->round != roundnumber)
		n->count = 0;
	n->round = roundnumber;
	return n;
}

static buffernote_t *BufferNote (qvk_buffer b)
{
	const uint32_t index = b.id & PLACE_MASK;
	buffernote_t  *n;
	buffernotes = (buffernote_t *) Grown (buffernotes, &numbuffernotes, index, sizeof (*buffernotes));
	n = &buffernotes[index];
	if (n->id != b.id || n->round != roundnumber)
	{
		n->id = b.id;
		n->round = roundnumber;
		n->count = 0;
	}
	return n;
}

static uint32_t LevelMask (int level, int levels) { return levels > 31 ? ALL_LEVELS : ((1u << levels) - 1) << level; }

static const char *Reader (uint16_t pass, uint16_t program)
{
	const char *with = program ? va (" with %s", ProgramName (program)) : "";
	return pass ? va ("the pass \"%s\"%s", passnames[pass % countof (passnames)], with) : program ? va ("a dispatch%s", with) : "a copy or a read";
}

// Streams whose recorded commands run after a write by `c` that was asked for behind them: only BEFORE's are meant to come in between
// (a dispatch for a view while the scene's pass is open), so only those can be wrong. An upload comes before everything.
static uint8_t TooLate (const qvk_cmd *c) { return !c ? 0xFF : c->stream == QVK_BEFORE ? 0xFF & ~(1 << QVK_BEFORE) : 0; }

static int LayersOf (const qvk_image_desc *d) { return d->kind == QVK_3D ? d->depth : vk_image_layers (d); }

static part_t Part (const qvk_image_desc *d, int level /* -1: all */, int layer /* -1: all */, const qvk_rect *r /* NULL or empty: all of it */)
{
	part_t p = {level < 0 ? LevelMask (0, d->levels) : 1u << level, q_max (layer, 0), layer < 0 ? LayersOf (d) : layer + 1, {0}};
	int	   w, h, depth;
	if (r && r->w && level >= 0)
	{
		vk_image_level_size (d, level, &w, &h, &depth);
		if (r->x > 0 || r->y > 0 || r->x + r->w < w || r->y + r->h < h)
			p.r = *r;
	}
	return p;
}

static bool Whole (const qvk_image_desc *d, const part_t *p) { return !p->r.w && p->layer <= 0 && p->end >= LayersOf (d); }

static bool Meet (const part_t *a, const part_t *b)
{
	return a->levels & b->levels && a->layer < b->end && b->layer < a->end &&
		   (!a->r.w || !b->r.w || (a->r.x < b->r.x + b->r.w && b->r.x < a->r.x + a->r.w && a->r.y < b->r.y + b->r.h && b->r.y < a->r.y + a->r.h));
}

// Bits of the texels of one layer of one level, and how many lie before them.
static size_t TexelsBefore (const qvk_image_desc *d, int level, int layer, int *w, int *h)
{
	size_t before = 0;
	int	   k, depth;
	for (k = 0;; k++)
	{
		vk_image_level_size (d, k, w, h, &depth);
		if (k == level)
			return before + (size_t) *w * *h * layer;
		before += (size_t) *w * *h * (d->kind == QVK_3D ? depth : LayersOf (d));
	}
}

// Every row of a part in the bitmap: marks it, or asks whether anything is marked there.
static bool Texels (imagenote_t *n, const qvk_image_desc *d, const part_t *p, int level, int layer, bool mark)
{
	int			 w, h, y;
	const size_t before = TexelsBefore (d, level, layer, &w, &h);
	const int	 x0 = p->r.w ? q_max (p->r.x, 0) : 0, x1 = p->r.w ? q_min (p->r.x + p->r.w, w) : w;
	const int	 y0 = p->r.w ? q_max (p->r.y, 0) : 0, y1 = p->r.w ? q_min (p->r.y + p->r.h, h) : h;
	for (y = y0; y < y1; y++)
	{
		size_t		 at = before + (size_t) y * w + x0;
		const size_t end = before + (size_t) y * w + x1;
		while (at < end)
		{
			const int  bit = (int) (at & 7), bits = (int) q_min ((size_t) (8 - bit), end - at);
			const byte those = (byte) (((1 << bits) - 1) << bit);
			if (mark)
				n->texels[at >> 3] |= those;
			else if (n->texels[at >> 3] & those)
				return true;
			at += bits;
		}
	}
	return false;
}

static void Fill (imagenote_t *n, const qvk_image_desc *d, const part_t *p)
{
	const int layers = LayersOf (d);
	int		  level, layer, w, h;
	if (Whole (d, p))
		n->full |= p->levels;
	if (!(p->levels & ~n->full))
		return;
	if (!n->layers && !(n->layers = (uint32_t *) calloc (layers, sizeof (*n->layers))))
		Sys_Error ("vk_check: out of memory");
	if (!p->r.w)
	{
		for (layer = p->layer; layer < p->end && layer < layers; layer++)
			n->layers[layer] |= p->levels;
		return;
	}
	if (!memcmp (&n->last[p->layer & 1], p, sizeof (*p))) // (the same part of a target, frame after frame)
		return;
	n->last[p->layer & 1] = *p;
	if (!n->texels)
	{
		const size_t before = TexelsBefore (d, d->levels - 1, 0, &w, &h);
		n->texels = (byte *) calloc ((before + (size_t) w * h * layers) / 8 + 1, 1);
		if (!n->texels)
			Sys_Error ("vk_check: out of memory");
	}
	for (level = 0; level < d->levels; level++)
		for (layer = p->layer; layer < p->end && layer < layers && p->levels >> level & 1; layer++)
			if (!(n->layers[layer] >> level & 1))
				Texels (n, d, p, level, layer, true);
}

static bool Holds (imagenote_t *n, const qvk_image_desc *d, const part_t *p) // anything there
{
	const int layers = LayersOf (d);
	int		  level, layer;
	if (p->levels & n->full)
		return true;
	for (level = 0; level < d->levels && n->layers; level++)
		for (layer = p->layer; layer < p->end && layer < layers && p->levels >> level & 1; layer++)
			if (n->layers[layer] >> level & 1 || (n->texels && Texels (n, d, p, level, layer, false)))
				return true;
	return false;
}

static const char *PartName (const qvk_image_desc *d, const part_t *p)
{
	int level = 0;
	if (Whole (d, p) && (d->levels == 1 || p->levels == LevelMask (0, d->levels)))
		return "";
	while (level < 31 && !(p->levels >> level & 1))
		level++;
	return va (" (level %d, %s%s)", level, p->end - p->layer == 1 ? va ("layer %d", p->layer) : va ("layers %d to %d", p->layer, p->end - 1),
			   p->r.w ? va (", %dx%d at %d %d", p->r.w, p->r.h, p->r.x, p->r.y) : "");
}

// A draw names an image, not the texels it wants. So a layer or a rectangle that held nothing yet is a new place in an atlas, which no
// recorded draw can mean; a whole level, or a place that held something, is what they read.
static void WroteImage (const qvk_cmd *c, qvk_image i, part_t part, bool clears, what_t what)
{
	imagenote_t			 *n = ImageNote (i);
	const qvk_image_desc *d = &vk_image (i)->desc;
	const uint8_t		  late = TooLate (c);
	int					  k;
	n->levels |= part.levels;
	n->nostencil = false;
	n->wrote = roundnumber;
	for (k = 0; k < n->count; k++)
		if (n->reads[k].readers & late && Meet (&n->reads[k].part, &part) && (Whole (d, &part) || Holds (n, d, &part)))
		{
			const imageread_t was = n->reads[k];
			n->count = 0; // (said once)
			vk_error ("%s writes the image \"%s\"%s, which %s reads: it was recorded before and runs after, and would see the new content. Data that differs between two draws of a frame needs "
					  "an image or a layer of its own",
					  Say (what), vk_image (i)->name, PartName (d, &part), Reader (was.pass, was.program));
			break;
		}
	if (clears)
		Forget (n);
	else
		Fill (n, d, &part);
}

static void WroteBuffer (const qvk_cmd *c, qvk_range r, what_t what)
{
	buffernote_t *n = BufferNote (r.buf);
	const uint8_t late = TooLate (c);
	int			  k;
	for (k = 0; k < n->count; k++)
		if (n->reads[k].readers & late && r.ofs < n->reads[k].end && n->reads[k].ofs < r.ofs + r.size)
		{
			const read_t was = n->reads[k];
			n->count = 0;
			vk_error ("%s writes %u bytes at %u of the buffer \"%s\", of which %s reads %u at %u: it was recorded before and runs after, and would see the new content. Data that differs "
					  "between two draws of a frame goes through qvk_upload or qvk_gpu_space",
					  Say (what), r.size, r.ofs, vk_buffer_slot_of (r.buf, "?")->name, Reader (was.pass, was.program), was.end - was.ofs, was.ofs);
			return;
		}
}

static void ReadsBuffer (const qvk_cmd *c, qvk_range r)
{
	buffernote_t *n;
	int			  k;
	if (!r.size || !vk_buffer_alive (r.buf) || vk_buffer_mapped (r.buf)) // (a stale one: the core says it. The frame's CPU memory: nobody writes it by a call)
		return;
	n = BufferNote (r.buf);
	for (k = n->count - 1; k >= 0 && k >= n->count - 8; k--)
	{
		read_t *p = &n->reads[k];
		if (r.ofs <= p->end && p->ofs <= r.ofs + r.size && p->readers == 1 << c->stream)
		{ // (the same range again, or its neighbour)
			p->ofs = q_min (p->ofs, r.ofs);
			p->end = q_max (p->end, r.ofs + r.size);
			p->pass = c->open ? passname[c->stream] : 0;
			p->program = lastprogram;
			return;
		}
	}
	if (n->count == n->most)
	{
		n->most = q_max (n->most * 2, 16);
		n->reads = (read_t *) realloc (n->reads, n->most * sizeof (*n->reads));
		if (!n->reads)
			Sys_Error ("vk_check: out of memory");
	}
	n->reads[n->count++] = (read_t) {r.ofs, r.ofs + r.size, (uint8_t) (1 << c->stream), c->open ? passname[c->stream] : 0, lastprogram};
}

static void ReadsImage (const qvk_cmd *c, qvk_image i, part_t part, uint32_t needed /* levels: a vendor may want no more than the first */, bool stencil, what_t what)
{
	const vk_image_slot *slot = vk_image (i);
	const uint8_t		 reader = (uint8_t) (1 << c->stream);
	imagenote_t			*n;
	imageread_t			*r;
	int					 k;
	if (!slot)
		return;
	n = ImageNote (i);
	n->readround = roundnumber;
	n->readframe = qvk_frame_number ();
	for (k = n->count - 1; k >= 0 && (n->reads[k].readers != reader || memcmp (&n->reads[k].part, &part, sizeof (part))); k--)
		;
	if (k < 0)
	{
		if (n->count == n->most)
		{
			n->most = q_max (n->most * 2, 4);
			n->reads = (imageread_t *) realloc (n->reads, n->most * sizeof (*n->reads));
			if (!n->reads)
				Sys_Error ("vk_check: out of memory");
		}
		k = n->count++;
	}
	r = &n->reads[k];
	r->part = part;
	r->readers = reader;
	r->pass = c->open || beginning >= 0 ? passname[c->stream] : 0;
	r->program = lastprogram;
	if (slot->lost || (stencil && n->nostencil))
	{
		vk_error ("%s reads the image \"%s\", whose %s was dropped (QVK_DROP%s) at its last pass's end: it is filled with pink", Say (what), slot->name, slot->lost ? "content" : "stencil",
				  slot->lost ? "" : " or stencil_drop");
		return;
	}
	needed &= LevelMask (0, slot->desc.levels);
	if (slot->ours && (needed & n->levels) != needed)
	{
		int first = 0;
		while (!((needed & ~n->levels) >> first & 1))
			first++;
		vk_error ("%s reads the image \"%s\", %s", Say (what), slot->name,
				  n->levels ? va ("whose level %d nobody ever wrote: a sampler with mips needs all %d (qvk_mips)", first, slot->desc.levels) : "which nobody ever wrote");
		n->levels = ALL_LEVELS; // (said once)
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// A texture in a block or a view.

static int NumberOf (qvk_format f)
{
	return f == QVK_R8UI || f == QVK_R32UI || f == QVK_RG32UI || f == QVK_RGBA32UI ? VK_NUMBER_UINT : f == QVK_RGBA16I ? VK_NUMBER_INT : VK_NUMBER_FLOAT;
}

static const char *const kindnames[] = {"2D", "2D array", "cube", "3D"};
static const char *const numbernames[] = {"float", "int", "uint"};

static const char *Shape (int kind, int number, bool ms, bool shadow)
{
	return va ("%s %s%s%s", kind <= QVK_3D ? kindnames[kind] : "?", numbernames[number], ms ? " of several samples" : "", shadow ? " with a comparing sampler (QVK_SHADOW)" : "");
}

static bool SamePart (const qvk_target *t, int views, qvk_image i, const qvk_view_of *v)
{
	const int layers = views == 2 ? 2 : 1, first = views == 2 ? 0 : t->layer;
	return t->image.id == i.id && t->level >= v->level && t->level < v->level + v->levels && (!v->layers || (first < v->layer + v->layers && v->layer < first + layers)) &&
		   (v->layers || first + layers > v->layer);
}

static bool OwnTarget (const qvk_cmd *c, qvk_image i, const qvk_view_of *v, what_t what)
{
	const qvk_pass *p = &c->chain[c->step];
	int				t;
	for (t = 0; t < (int) countof (p->color); t++)
		if (p->color[t].image.id && SamePart (&p->color[t], p->views, i, v))
		{
			vk_error ("%s samples \"%s\", which is colour target %d of its own pass", Say (what), vk_image (i)->name, t);
			return true;
		}
	if (!p->depth.image.id || p->depth_readonly || !SamePart (&p->depth, p->views, i, v))
		return false;
	vk_error ("%s samples \"%s\", which is the depth of its own pass: that needs depth_readonly", Say (what), vk_image (i)->name);
	return true;
}

static void CheckTexture (const qvk_cmd *c, qvk_tex tex, int kind, int number, uint8_t flags, what_t what)
{
	const qvk_sampler s = vk_sampler_at (tex >> 20);
	qvk_image		  i;
	qvk_view_of		  v;
	const vk_image_slot *slot;
	bool			  ms, shadow, stencil;
	int				  is, isnumber;
	if (!(tex & PLACE_MASK) || kind == VK_FIELD_UNUSED) // the dummy of the right shape
		return;
	if (!vk_place_at (tex & PLACE_MASK, &i, &v) || !vk_image_alive (i))
	{
		vk_error ("%s: its texture %x is none, or was destroyed", Say (what), tex);
		return;
	}
	slot = vk_image (i);
	if (slot->desc.use & QVK_TILE)
		return;
	is = slot->desc.kind == QVK_3D ? QVK_3D : v.layers == 1 ? QVK_2D : slot->desc.kind == QVK_CUBE && v.layers && v.layers != 6 ? QVK_2D_ARRAY : slot->desc.kind;
	ms = slot->desc.samples > 1;
	stencil = v.aspect == QVK_ASPECT_STENCIL;
	isnumber = stencil ? VK_NUMBER_UINT : NumberOf (slot->desc.format);
	shadow = (s & QVK_SHADOW) != 0;
	if (is != kind || isnumber != number || ms != ((flags & VK_FIELD_MS) != 0) || shadow != ((flags & VK_FIELD_SHADOW) != 0))
	{
		vk_error ("%s: the shader wants %s, \"%s\" is %s", Say (what), Shape (kind, number, flags & VK_FIELD_MS, flags & VK_FIELD_SHADOW), slot->name, Shape (is, isnumber, ms, shadow));
		return;
	}
	if (!c->open || !OwnTarget (c, i, &v, what))
	{
		part_t part = Part (&slot->desc, v.level, -1, NULL);
		if (s & (QVK_MIP_NEAREST | QVK_MIP_LINEAR))
			part.levels = LevelMask (v.level, v.levels) & LevelMask (0, slot->desc.levels);
		if (slot->desc.kind != QVK_3D)
		{
			part.layer = v.layer;
			part.end = v.layers ? v.layer + v.layers : part.end;
		}
		ReadsImage (c, i, part, part.levels, stencil, what);
	}
}

// The program's block, its own buffers, and what it reads of the view.
static bool CheckProgram (const qvk_cmd *c, uint16_t program, const void *block, uint32_t blocksize, const qvk_bind *storage, uint32_t numstorage, const char *what)
{
	int					   count;
	const vk_program	  *p = vk_programs (&count);
	const vk_program_more *more;
	const vk_field		  *f;
	uint32_t			   k, n, given = 0;
	if (!program || program >= count)
	{
		vk_error ("%s: no program %d", what, program);
		return false;
	}
	p += program;
	more = vk_more (program);
	if (blocksize != p->blocksize || (blocksize && !block))
	{
		vk_error ("%s: a block of %u bytes, the program's has %u (qvk_block_%s)%s", what, blocksize, p->blocksize, p->name, block ? "" : ", and none is given");
		return false;
	}
	for (k = 0; k < numstorage; k++)
	{
		given |= 1u << storage[k].slot;
		if (!(p->written >> storage[k].slot & 1))
			ReadsBuffer (c, storage[k].r);
	}
	if (p->storage & ~given)
	{
		for (k = 0; !((p->storage & ~given) >> k & 1); k++)
			;
		vk_error ("%s: the shader's storage buffer %u is not among the %u given", what, k, numstorage);
		return false;
	}
	for (k = 0, f = vk_fields () + p->firstfield; k < p->fields; k++, f++)
		for (n = 0; n < f->count; n++)
		{
			qvk_tex tex;
			memcpy (&tex, (const byte *) block + f->offset + n * sizeof (tex), sizeof (tex));
			if (tex & PLACE_MASK)
				CheckTexture (c, tex, f->kind, f->number, f->flags, What (c->open ? "the draw: its field %s" : "the dispatch: its field %s", f->name, 0));
		}
	if (!c->view)
		return true;
	for (k = 0; k < QVK_VIEW_IMAGES; k++)
		if (more->viewimages >> k & 1 && c->view->image[k] & PLACE_MASK)
		{
			const vk_view_image_kind *is = vk_view_image_kinds () + k;
			CheckTexture (c, c->view->image[k], is->kind, is->number, is->flags, What ("the %s: the view's image %u (QVK_VI_*)", c->open ? "draw" : "dispatch", k));
		}
	for (k = 0; k < QVK_VIEW_BLOCKS; k++)
		if (more->viewblocks >> k & 1)
			ReadsBuffer (c, c->view->block[k]);
	for (k = 0; k < QVK_VIEW_STORAGES; k++)
		if (more->viewstorages >> k & 1)
			ReadsBuffer (c, c->view->storage[k]);
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Early depth rejection on a tiler (DESIGN.md, 3): the draw that ends it for the rest of the pass, once an opaque one follows.

static uint8_t StencilBits (uint8_t stencil) // that such a draw writes
{
	switch (stencil)
	{
	case QVK_ST_MARK_SKY:
		return 1;
	case QVK_ST_MARK_OIT:
		return 2;
	case QVK_ST_MARK_REACTIVE:
		return 4;
	case QVK_ST_ONCE:
	case QVK_ST_ONCE_CLEAR:
		return 0x80;
	case QVK_ST_UNDER_MARK:
	case QVK_ST_UNDER_CLEAR:
		return 0x7C;
	case QVK_ST_WASH:
		return 0xFF;
	default:
		return 0;
	}
}

static bool DirectPath (const qvk_cmd *c)
{
	const qvk_pass *p = &c->chain[0];
	return vk_caps.tiler && c->stream == QVK_EYES && p->flipped && p->depth.image.id && p->color[0].image.id;
}

static void CheckEarlyDepth (const qvk_cmd *c, const qvk_state *s, passnote_t *n)
{
	const uint8_t bits = StencilBits (s->stencil == QVK_ST_OFF ? n->stencil : s->stencil);
	const bool	  writes = !c->chain[c->step].depth_readonly && (s->z == QVK_Z_WRITE || s->z == QVK_Z_ALWAYS_WRITE);
	const bool	  opaque = writes && s->blend == QVK_BLEND_NONE;
	if (!DirectPath (c))
		return;
	if (opaque && n->stencilbits && n->stencilbits != bits && !n->ender)
	{ // (here the later one is the culprit as well: all of them write the bits, or none)
		n->ender = s->program;
		n->why = "doesn't write the stencil bits that one before it wrote";
		vk_error ("the draw ends early depth rejection (LRZ) for the rest of the pass: it %s (%x). Opaque draws all write the same bits or none, or the marks come after the last opaque one", n->why,
				  n->stencilbits);
		return;
	}
	if (opaque && n->ender)
	{
		if (n->why)
			vk_error ("an opaque draw after one with %s, which %s and so ended early depth rejection (LRZ) for the rest of the pass: it comes after the last opaque one", ProgramName (n->ender), n->why);
		n->why = NULL; // (once a pass)
		return;
	}
	if (!n->ender && writes && (s->blend != QVK_BLEND_NONE || s->z == QVK_Z_ALWAYS_WRITE))
	{
		n->ender = s->program;
		n->why = s->blend != QVK_BLEND_NONE ? "blends and writes depth" : "writes depth without a test (QVK_Z_ALWAYS_WRITE)";
	}
	n->stencilbits |= bits;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Passes.

static part_t TargetPart (const vk_image_slot *slot, const qvk_target *t, const qvk_pass *p)
{
	part_t part = Part (&slot->desc, t->level, p->views == 2 ? 0 : t->layer, &p->area);
	if (p->views == 2)
		part.end = 2;
	return part;
}

static bool SameTarget (const qvk_target *a, const qvk_target *b) { return a->image.id == b->image.id && a->level == b->level && a->layer == b->layer; }

static void CheckTarget (const qvk_cmd *c, const qvk_target *t, const qvk_pass *p, what_t what)
{
	const vk_image_slot *slot = vk_image (t->image);
	if (!slot)
		return;
	if (!slot->ours && !p->flipped)
		vk_error ("the pass draws into \"%s\", a runtime's image, whose first row is the top: that needs `flipped`", slot->name);
	if (t->load == QVK_LOAD && !(slot->desc.use & QVK_TILE) && slot->ours)
		ReadsImage (c, t->image, TargetPart (slot, t, p), 1u << t->level, false, what);
}

static void Pink (qvk_cmd *c, const qvk_target *t, int views, const vk_image_slot *slot)
{
	static const VkClearColorValue pink = {.float32 = {1.f, 0.2f, 0.6f, 1.f}}, pinkint = {.uint32 = {255, 51, 153, 255}};
	const VkClearDepthStencilValue middle = {0.5f, 0xCD};
	const bool					   depth = slot->desc.format >= QVK_D16;
	const VkImageSubresourceRange  range = {
		 depth ? VK_IMAGE_ASPECT_DEPTH_BIT | (vk_has_stencil (slot->desc.format) ? VK_IMAGE_ASPECT_STENCIL_BIT : 0) : VK_IMAGE_ASPECT_COLOR_BIT, (uint32_t) t->level, 1,
		 slot->desc.kind == QVK_3D || views == 2 ? 0 : (uint32_t) t->layer, slot->desc.kind == QVK_3D ? 1 : views == 2 ? 2 : 1};
	vk_image_to (c, t->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_CLEAR_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
	if (depth)
		vkCmdClearDepthStencilImage (c->cb, slot->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &middle, 1, &range);
	else
		vkCmdClearColorImage (c->cb, slot->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, NumberOf (slot->desc.format) ? &pinkint : &pink, 1, &range);
	vk_image_home (c, t->image, VK_PIPELINE_STAGE_2_CLEAR_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
}

static void TargetDone (qvk_cmd *c, const qvk_target *t, const qvk_pass *p, bool drop, bool stencildrop)
{
	vk_image_slot *slot;
	bool		   whole;
	if (!t->image.id || !vk_image_alive (t->image))
		return;
	slot = vk_image (t->image);
	if (slot->desc.use & QVK_TILE) // (every pass begins with it undefined)
		return;
	WroteImage (c, t->image, TargetPart (slot, t, p), false, What ("the pass \"%s\"", p->name ? p->name : "?", 0));
	slot->lost = false;
	ImageNote (t->image)->nostencil = !drop && stencildrop;
	if (!drop || !slot->ours)
		return;
	Pink (c, t, p->views, slot);
	whole = slot->desc.levels == 1 && slot->desc.kind != QVK_3D && vk_image_layers (&slot->desc) <= (p->views == 2 ? 2 : 1);
	slot->lost = whole; // (of a part the pink must do)
}

static void CheckRate (const qvk_cmd *c)
{
	const qvk_image		 i = c->chain[0].rate;
	const vk_image_slot *slot = i.id ? vk_image (i) : NULL;
	if (!slot || !slot->ours)
		return;
	ReadsImage (c, i, Part (&slot->desc, 0, -1, NULL), 1, false, What ("the pass's rate%s", "", 0));
	if (!vk_caps.rate_image && ImageNote (i)->wrote == roundnumber) // density maps are consumed earlier than shading rates
		vk_error ("the density map \"%s\" was written just now, and the CPU reads it as the pass begins: it still has its old content. Fill it some frames before", slot->name);
}

static void SceneAgain (const qvk_cmd *c)
{
	const qvk_target *t = &c->chain[c->steps - 1].color[0];
	const int		  layers = c->chain[0].views == 2 ? 2 : 1, layer = layers == 2 ? 0 : t->layer;
	int				  k;
	if (!DirectPath (c))
		return;
	if (numscenes && scenes[0].frame != qvk_frame_number ())
		numscenes = 0;
	for (k = 0; k < numscenes; k++)
		if (scenes[k].image == t->image.id && layer < scenes[k].layer + scenes[k].layers && scenes[k].layer < layer + layers)
			vk_error ("a second pass of the scene into \"%s\", after \"%s\": on the direct path all of it is one pass, or the tiles are loaded and stored again", vk_image (t->image)->name,
					  scenes[k].name);
	if (numscenes == (int) countof (scenes))
		return;
	scenes[numscenes].frame = qvk_frame_number ();
	scenes[numscenes].image = t->image.id;
	scenes[numscenes].layer = layer;
	scenes[numscenes].layers = layers;
	q_strlcpy (scenes[numscenes++].name, c->chain[0].name, sizeof (scenes[0].name));
}

static void PassBegins (qvk_cmd *c)
{
	int s, t;
	if (numpassnames == UINT16_MAX)
		numpassnames = 0;
	passname[c->stream] = ++numpassnames;
	q_strlcpy (passnames[numpassnames % countof (passnames)], c->chain[0].name ? c->chain[0].name : "?", sizeof (passnames[0]));
	passnotes[c->stream] = (passnote_t) {0};
	lastprogram = 0;
	for (s = 0; s < c->steps; s++)
	{
		const qvk_pass *p = &c->chain[s];
		bool			known;
		int				k, was;
		beginning = s;
		for (t = 0; t <= (int) countof (p->color); t++)
		{
			const qvk_target *is = t < (int) countof (p->color) ? &p->color[t] : &p->depth;
			if (!is->image.id)
				continue;
			for (k = 0, known = false; k < s && !known; k++) // (a later step goes on with what the one before left)
				for (was = 0; was <= (int) countof (p->color) && !known; was++)
					known = SameTarget (was < (int) countof (p->color) ? &c->chain[k].color[was] : &c->chain[k].depth, is);
			if (!known)
				CheckTarget (c, is, p, t < (int) countof (p->color) ? What ("the pass loads its colour target%s %u and", "", (uint32_t) t) : What ("the pass loads its depth and%s", "", 0));
			if (is->resolve.id)
			{
				const qvk_target into = {.image = is->resolve, .layer = is->resolvelayer, .load = QVK_DISCARD};
				CheckTarget (c, &into, p, What ("a resolve%s", "", 0));
			}
		}
	}
	beginning = 0;
	CheckRate (c);
	beginning = c->steps - 1;
	SceneAgain (c);
	beginning = -1;
}

// The last step that names an image says whether it is kept.
static void PassEnded (qvk_cmd *c)
{
	qvk_target done[4 * 5 * 2];
	int		   numdone = 0, s, t, k;
	for (s = c->steps - 1; s >= 0; s--)
	{
		const qvk_pass *p = &c->chain[s];
		for (t = 0; t < 10; t++)
		{
			const qvk_target *is = t % 5 < 4 ? &p->color[t % 5] : &p->depth;
			qvk_target		  what = *is;
			if (t >= 5) // the resolves: always kept
				what = (qvk_target) {.image = is->resolve, .layer = is->resolvelayer};
			for (k = 0; k < numdone && !SameTarget (&done[k], &what); k++)
				;
			if (!what.image.id || k < numdone)
				continue;
			done[numdone++] = what;
			TargetDone (c, &what, p, t < 5 && what.store == QVK_DROP, t == 4 && p->stencil_drop);
		}
	}
	lastprogram = 0;
}
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// What the core calls. Each comes back at once when the checker is off.

void vk_check_open (void)
{
	vk_checking = VK_DEVELOPER && !COM_CheckParm ("-vknocheck");
	speaker = NULL;
	lastprogram = 0;
}

void vk_check_close (void)
{
#if VK_DEVELOPER
	uint32_t k;
	for (k = 0; k < numbuffernotes; k++)
		free (buffernotes[k].reads);
	for (k = 0; k < numimagenotes; k++)
	{
		Forget (&imagenotes[k]);
		free (imagenotes[k].reads);
	}
	free (buffernotes);
	free (imagenotes);
	buffernotes = NULL;
	imagenotes = NULL;
	numbuffernotes = numimagenotes = 0;
	numscenes = 0;
	memset (passnotes, 0, sizeof (passnotes));
#endif
	speaker = NULL;
	vk_checking = false;
}

void vk_check_pass (qvk_cmd *c, bool begin)
{
	speaker = c;
#if VK_DEVELOPER
	if (vk_recording)
		vk_record_pass (c, begin);
	if (!vk_checking)
		return;
	if (begin)
		PassBegins (c);
	else
		PassEnded (c);
#else
	(void) begin;
#endif
}

void vk_check_draw (qvk_cmd *c, const qvk_draw_desc *d)
{
#if VK_DEVELOPER
	passnote_t		 *n = &passnotes[c->stream];
	const vk_program *p;
	int				  count, k;
	if (!vk_checking && !vk_recording)
		return;
	speaker = c;
	if (!c->open || !c->view || !d->state)
	{
		vk_error ("qvk_draw %s", !c->open ? va ("outside a pass, in %s", streamnames[c->stream]) : !d->state ? "without a state" : "before this step's qvk_set_view");
		return;
	}
	lastprogram = d->state->program;
	if (vk_recording)
		vk_record_draw (c, d);
	if (!vk_checking)
		return;
	if (n->step != c->step)
	{
		n->step = c->step;
		n->tiledraws = 0;
	}
	if (!CheckProgram (c, d->state->program, d->block, d->blocksize, d->storage, d->numstorage, "the draw"))
		return;
	p = vk_programs (&count) + d->state->program;
	for (k = 0; k < (int) d->numstorage; k++)
		if (p->written >> d->storage[k].slot & 1)
			WroteBuffer (c, d->storage[k].r, What ("the draw%s", "", 0));
	ReadsBuffer (c, d->vertices[0]);
	ReadsBuffer (c, d->vertices[1]);
	ReadsBuffer (c, d->indirect);
	if (d->indices.size && !d->indirect.size) // (no more than it draws: others may write behind it)
		ReadsBuffer (c, (qvk_range) {d->indices.buf, d->indices.ofs + d->first * d->indexbytes, q_min (d->count * d->indexbytes, d->indices.size)});
	else
		ReadsBuffer (c, d->indices);
	if (vk_more (d->state->program)->uses & VK_USES_TILE)
	{
		const qvk_pass *step = &c->chain[c->step];
		for (k = 0; k < 4; k++)
			if (step->tile_reads >> k & 1 && step->color[k].image.id && n->tiledraws)
			{
				vk_error ("a second draw that reads the pixel's colour in the tile, in a step that draws into that colour (tile_reads): only the step's first draw may");
				break;
			}
		n->tiledraws++;
	}
	CheckEarlyDepth (c, d->state, n);
#else
	(void) c, (void) d;
#endif
}

void vk_check_dispatch (qvk_cmd *c, const qvk_dispatch_desc *d)
{
#if VK_DEVELOPER
	const vk_program *p;
	int				  count;
	uint32_t		  k, given = 0;
	if (!vk_checking && !vk_recording)
		return;
	speaker = c;
	if (c->open)
	{
		vk_error ("qvk_dispatch while its stream's pass is open: ask for it in an earlier stream (QVK_BEFORE), or outside the pass");
		return;
	}
	lastprogram = d->program;
	if (vk_recording)
		vk_record_dispatch (c, d);
	if (!d->indirect.size && (!d->x || !d->y || !d->z)) // (nothing runs)
		return;
	if (!vk_checking || !CheckProgram (c, d->program, d->block, d->blocksize, d->storage, d->numstorage, "the dispatch"))
		return;
	p = vk_programs (&count) + d->program;
	for (k = 0; k < d->numimages; k++)
	{
		const qvk_bind_image *b = &d->images[k];
		const vk_image_slot	 *slot = b->image.id ? vk_image (b->image) : NULL;
		const what_t		  what = What ("the dispatch's storage image%s %u", "", b->slot);
		given |= 1u << b->slot;
		if (!slot)
			continue;
		if (!(slot->desc.use & QVK_STORED))
			vk_error ("%s: \"%s\" wasn't made with QVK_STORED", Say (what), slot->name);
		if (b->level < 0 || b->level >= slot->desc.levels)
		{
			vk_error ("%s: \"%s\" has no level %d", Say (what), slot->name, b->level);
			continue;
		}
		if (vk_more (d->program)->imagesread >> b->slot & 1)
			ReadsImage (c, b->image, Part (&slot->desc, b->level, -1, NULL), 1u << b->level, false, what);
		if (p->images >> (8 + b->slot) & 1)
		{
			const imagenote_t *n = ImageNote (b->image);
			if (slot->desc.use & QVK_IN_TURNS && n->readround && n->readround != roundnumber && qvk_frame_number () - n->readframe < VK_FRAMES)
				vk_error ("%s writes the image \"%s\", which a draw %d frames ago read: that may still run, and with QVK_IN_TURNS nothing waits for it. One for each of %d frames", Say (what),
						  slot->name, (int) (qvk_frame_number () - n->readframe), VK_FRAMES);
			WroteImage (c, b->image, Part (&slot->desc, b->level, -1, NULL), false, what);
			vk_image (b->image)->lost = false;
		}
	}
	if (p->images & 0xFF & ~given)
		vk_error ("the dispatch: the shader's storage images are %x, given are %x (a bit each)", p->images & 0xFF, given);
	for (k = 0; k < d->numstorage; k++)
		if (p->written >> d->storage[k].slot & 1)
			WroteBuffer (c, d->storage[k].r, What ("the dispatch%s", "", 0));
	ReadsBuffer (c, d->indirect);
#else
	(void) c, (void) d;
#endif
}

void vk_check_stencil (qvk_cmd *c, uint8_t stencil)
{
#if VK_DEVELOPER
	if (vk_recording)
		vk_record_stencil (c, stencil);
	passnotes[c->stream].stencil = stencil;
#else
	(void) c, (void) stencil;
#endif
}

void vk_check_image (const qvk_cmd *c, qvk_image i, int level, int layer, const qvk_rect *r, vk_touch how, const char *what)
{
#if VK_DEVELOPER
	part_t part;
	if (vk_recording && !c && how != VK_READS)
		vk_record_upload (i, (qvk_buffer) {0});
	if (!vk_checking || !vk_image_alive (i))
		return;
	if (c)
	{
		speaker = c;
		if (!c->open)
			lastprogram = 0;
	}
	part = Part (&vk_image (i)->desc, level, layer, r);
	if (how == VK_READS)
		ReadsImage (c, i, part, level < 0 ? 1u : part.levels, false, What ("%s", what, 0));
	else
		WroteImage (c, i, part, how == VK_CLEARS, What ("%s", what, 0));
#else
	(void) c, (void) i, (void) level, (void) layer, (void) r, (void) how, (void) what;
#endif
}

void vk_check_buffer_write (qvk_range r, const char *what)
{
#if VK_DEVELOPER
	if (vk_recording)
		vk_record_upload ((qvk_image) {0}, r.buf);
	if (vk_checking && r.size)
		WroteBuffer (NULL, r, What ("%s", what, 0));
#else
	(void) r, (void) what;
#endif
}

void vk_check_round (void)
{
#if VK_DEVELOPER
	roundnumber++;
#endif
}
