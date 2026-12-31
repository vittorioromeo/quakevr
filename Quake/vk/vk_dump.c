// Quake/vk/vk_dump.c -- an image's or a buffer's raw bytes by its name, to compare the port with OpenGL where a picture says too little.
// The command, the names and the bytes are the reference tree's (docs/vr-port/vulkan/DUMP_NAMES.md): the files compare byte for byte.
//   vr_dump image <name> <level> <file>    a level: GL's rows, no gaps, its layers, slices or faces one after the other
//   vr_dump buffer <name> 0 <file>         the whole buffer
//   vr_dump memory                         what they all take on the GPU, idle
//   vr_dump list <file>                    all of them with their sizes and hashes
//   vr_dump_test [<folder>]                planted ones, dumped and compared
//   vr_vk_lose [<a pass's name>]            the core told that the device was lost (no GPU is hung), with such a pass open: its report, then the end
//   vr_vk_memory [list]                    the memory in play, then after vk_trim: the same at the same map, or something leaks; each image and buffer
//   vr_vk_memory targets                   live render targets and the frames they were created in, without readback
//   vr_vk_samplers                         what the settings' samplers mean now: qvk_sampler_settings as applied
// A '_' in a name stands for a blank too; "<name>:stencil"; "<name>#<n>" where several have the name, "<name>#new" of these
// the image that was used last (of three that take turns: the last frame's).
#include "../q_stdinc.h"
#include "../sys.h"
#include "../common.h"
#include "../cmd.h"
#include "../console.h"
#include "vk_core.h"
#include "vk_pacer.h"
#include <stdio.h>

typedef struct {
	bool		   image;
	qvk_image	   i;
	qvk_buffer	   b;
	const char	  *name;
	qvk_image_desc d;
	uint32_t	   bytes; // a buffer's
} object_t;

static const char *const formatnames[QVK_FMT_COUNT] = {"?",	  "RGBA8", "SRGB8_A8", "RGBA8", "RGB10_A2", "RGBA16F", "RGBA32F",  "R11G11B10F", "R8",  "RG8",	"R8UI",
													   "R32UI", "R16F",  "R32F",	 "RG16F", "RG32UI",	  "RGBA16I", "RGBA32UI", "D16",		   "D32F", "D32FS8", "D24S8"};

static const char *ShapeOf (const qvk_image_desc *d)
{
	return d->kind == QVK_3D ? "3D" : d->kind == QVK_CUBE ? (d->layers > 1 ? "CubeArray" : "Cube") : va ("2D%s%s", d->samples > 1 ? "MS" : "", d->kind == QVK_2D_ARRAY ? "Array" : "");
}

static int LayersOf (const qvk_image_desc *d, int level) // or slices, faces
{
	int w, h, depth;
	vk_image_level_size (d, level, &w, &h, &depth);
	return d->kind == QVK_3D ? depth : vk_image_layers (d);
}

// The next image, then the next buffer. Staging, a frame's CPU memory and what is read back are the core's own.
static bool Next (bool images, uint32_t *at, object_t *o)
{
	*o = (object_t) {.image = images};
	if (images)
	{
		const vk_image_slot *s = vk_image_each (at, &o->i);
		if (!s)
			return false;
		o->name = s->name;
		o->d = s->desc;
		return true;
	}
	for (;;)
	{
		const vk_buffer_slot *s = vk_buffer_each (at, &o->b);
		if (!s)
			return false;
		if (vk_buffer_mapped (o->b))
			continue;
		o->name = s->name;
		o->bytes = s->size;
		return true;
	}
}

static const char *TextOf (const object_t *o)
{
	const qvk_image_desc *d = &o->d;
	if (!o->image)
		return va ("%u bytes", o->bytes);
	return va ("%s %dx%dx%d, %d level%s, %s%s", ShapeOf (d), d->width, d->height, LayersOf (d, 0), d->levels, d->levels == 1 ? "" : "s", formatnames[d->format],
			   d->samples > 1 ? va (", %d samples", d->samples) : "");
}

static const char *Refusal (const object_t *o, int level, bool stencil)
{
	if (o->d.samples > 1)
		return "more samples than one: dump what it is resolved into";
	if (o->d.use & QVK_TILE)
		return "it lives in the tile";
	if (!vk_image (o->i)->ours && !(o->d.use & QVK_COPIED))
		return "the runtime didn't make it for copies";
	if (level < 0 || level >= o->d.levels)
		return "no such level";
	if (stencil && !vk_has_stencil (o->d.format))
		return "no stencil in it";
	return NULL;
}

// A level's or a buffer's bytes, to be freed.
static byte *Bytes (const object_t *o, int level, bool stencil, size_t *size)
{
	byte *out;
	int	  w, h, depth, layer, layers;
	if (o->image)
	{
		const qvk_format as = stencil ? QVK_R8UI : o->d.format >= QVK_D16 ? QVK_R32F : o->d.format == QVK_BGRA8 ? QVK_RGBA8 : o->d.format; // (GL's order: the list calls it RGBA8)
		size_t			 one;
		vk_image_level_size (&o->d, level, &w, &h, &depth);
		layers = LayersOf (&o->d, level);
		one = (size_t) w * (size_t) h * vk_texel_bytes (as);
		*size = one * (size_t) layers;
		out = (byte *) malloc (q_max (*size, (size_t) 1));
		if (!out)
			Sys_Error ("vr_dump: out of memory");
		for (layer = 0; layer < layers; layer++)
			qvk_read (o->i, level, layer, (qvk_rect) {0, 0, w, h}, as, out + one * (size_t) layer);
		return out;
	}
	*size = o->bytes;
	out = (byte *) malloc (q_max (*size, (size_t) 1));
	if (!out)
		Sys_Error ("vr_dump: out of memory");
	qvk_read_buffer ((qvk_range) {o->b, 0, o->bytes}, out);
	return out;
}

uint64_t vk_fnv (const void *data, size_t size) // FNV-1a
{
	const byte *p = (const byte *) data;
	uint64_t	h = 0xcbf29ce484222325ull;
	size_t		k;
	for (k = 0; k < size; k++)
		h = (h ^ p[k]) * 0x100000001b3ull;
	return h;
}

static bool IsNamed (const char *name, const char *wanted)
{
	for (; *name && *wanted; name++, wanted++)
		if (*name != *wanted && !(*name == ' ' && *wanted == '_'))
			return false;
	return !*name && !*wanted;
}

static bool Dump (bool image, const char *wanted, int level, const char *path)
{
	const char *suffix = ":stencil", *why;
	char		name[256], *p;
	object_t	o, first = {0};
	uint32_t	at = 0;
	size_t		size, written;
	int			nth = -1, count = 0;
	bool		stencil = false, found = false, newest = false;
	byte	   *bytes;
	FILE	   *f;
	q_strlcpy (name, wanted, sizeof (name));
	p = strrchr (name, '#');
	if (p && p[1] >= '0' && p[1] <= '9')
	{
		nth = Q_atoi (p + 1);
		*p = 0;
	}
	else if (image && p && !strcmp (p + 1, "new"))
	{
		newest = true;
		*p = 0;
	}
	if (image && strlen (name) > strlen (suffix) && !strcmp (name + strlen (name) - strlen (suffix), suffix))
	{
		stencil = true;
		name[strlen (name) - strlen (suffix)] = 0;
	}
	while (Next (image, &at, &o))
		if (IsNamed (o.name, name))
		{
			if (count++ == q_max (nth, 0) || (newest && vk_image (o.i)->usedframe > vk_image (first.i)->usedframe))
			{
				first = o;
				found = true;
			}
		}
	if (!found)
	{
		Con_Printf ("vr_dump: FAIL no %s \"%s\"%s\n", image ? "image" : "buffer", wanted, count ? va (" (%d with that name)", count) : "");
		return false;
	}
	if (count > 1 && nth < 0 && !newest)
	{
		Con_Printf ("vr_dump: %d with the name \"%s\", the first taken (\"%s#<n>\" names one):\n", count, wanted, wanted);
		for (at = 0, count = 0; Next (image, &at, &o) && count < 8;)
			if (IsNamed (o.name, name))
				Con_Printf ("  #%d %s\n", count++, TextOf (&o));
	}
	why = image ? Refusal (&first, level, stencil) : NULL;
	if (why)
	{
		Con_Printf ("vr_dump: FAIL \"%s\" level %d (%s): %s\n", wanted, level, TextOf (&first), why);
		return false;
	}
	bytes = Bytes (&first, level, stencil, &size);
	f = fopen (path, "wb");
	written = f ? fwrite (bytes, 1, size, f) : 0;
	if (!f || fclose (f) || written != size)
		Con_Printf ("vr_dump: FAIL cannot write %s\n", path);
	else
		Con_Printf ("vr_dump: \"%s\" level %d: %s: %d bytes, hash %016llx, written to %s\n", wanted, level, TextOf (&first), (int) size, (unsigned long long) vk_fnv (bytes, size), path);
	free (bytes);
	return f && written == size;
}

static void WriteList (const char *path)
{
	FILE	*f = fopen (path, "wb");
	object_t o;
	int		 counts[2] = {0}, nameless = 0, kind, level;
	if (!f)
	{
		Con_Printf ("vr_dump: FAIL cannot write %s\n", path);
		return;
	}
	for (kind = 0; kind < 2; kind++)
	{
		uint32_t at = 0;
		while (Next (kind == 0, &at, &o))
		{
			const char *label = strcmp (o.name, "?") ? o.name : "(none)";
			size_t		size;
			byte	   *bytes;
			counts[kind]++;
			nameless += label != o.name;
			if (kind)
			{
				bytes = Bytes (&o, 0, false, &size);
				fprintf (f, "buffer\t%s\t\t%u\t1\t1\t\t%016llx\n", label, o.bytes, (unsigned long long) vk_fnv (bytes, size));
				free (bytes);
				continue;
			}
			fprintf (f, "image\t%s\t%s\t%dx%dx%d\t%d\t%d\t%s\t", label, ShapeOf (&o.d), o.d.width, o.d.height, LayersOf (&o.d, 0), o.d.levels, o.d.samples, formatnames[o.d.format]);
			for (level = 0; level < o.d.levels; level++)
			{
				fprintf (f, level ? "," : "");
				if (Refusal (&o, level, false))
				{
					fprintf (f, "-");
					continue;
				}
				bytes = Bytes (&o, level, false, &size);
				fprintf (f, "%016llx", (unsigned long long) vk_fnv (bytes, size));
				free (bytes);
			}
			fprintf (f, "\n");
		}
	}
	fclose (f);
	Con_Printf ("vr_dump: %d textures, 0 renderbuffers, %d buffers (%d without a label) listed in %s\n", counts[0], counts[1], nameless, path);
}

static void Dump_f (void)
{
	const char *what = Cmd_Argc () > 1 ? Cmd_Argv (1) : "";
	const bool	image = !strcmp (what, "image");
	if (!qvk_native_device ()->device)
		Con_Printf ("vr_dump: FAIL no device\n");
	else if (Cmd_Argc () == 3 && !strcmp (what, "list"))
		WriteList (Cmd_Argv (2));
	else if (Cmd_Argc () == 2 && !strcmp (what, "memory"))
	{
		vk_memory_numbers n;
		vk_trim ();
		n = vk_memory_count ();
		Con_Printf ("vr_dump: memory: %u pieces, %u KB\n", n.pieces, (unsigned) (n.usedbytes >> 10));
	}
	else if (Cmd_Argc () != 5 || (!image && strcmp (what, "buffer")))
		Con_Printf ("vr_dump image|buffer <name> <level> <file> | vr_dump list <file> | vr_dump memory\n");
	else
		Dump (image, Cmd_Argv (2), Q_atoi (Cmd_Argv (3)), Cmd_Argv (4));
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// The test: the reference's own planted objects and its numbers of checks.

static int	passed, failed;
static bool havecommands;

static void Check (bool good, const char *text)
{
	if (good)
		passed++;
	else
	{
		failed++;
		Con_Printf ("vr_dump_test: FAIL %s\n", text);
	}
}

static byte *ReadFile (const char *path, size_t *size)
{
	FILE *f = fopen (path, "rb");
	byte *out;
	*size = 0;
	if (!f)
		return NULL;
	fseek (f, 0, SEEK_END);
	*size = (size_t) ftell (f);
	fseek (f, 0, SEEK_SET);
	out = (byte *) calloc (*size + 1, 1);
	if (!out || fread (out, 1, *size, f) != *size)
		*size = 0;
	fclose (f);
	return out;
}

static void CheckDump (const char *folder, bool image, const char *name, int level, const byte *want, size_t size)
{
	char   path[1024], *p;
	size_t got, k;
	int	   wrong = -1;
	byte  *bytes;
	q_snprintf (path, sizeof (path), "%s/", folder);
	k = strlen (path);
	q_strlcat (path, va ("%s_%d.bin", name, level), sizeof (path));
	for (p = path + k; *p; p++) // (":stencil": no file's name on Windows)
		*p = *p == ':' ? '_' : *p;
	Dump (image, name, level, path);
	bytes = ReadFile (path, &got);
	if (bytes && got == size)
		for (k = 0, wrong = 0; k < size; k++)
			wrong += bytes[k] != want[k];
	free (bytes);
	Check (!wrong, va ("%s level %d: %d bytes read, %d wanted, %d differ", name, level, (int) got, (int) size, wrong));
	Con_Printf ("vr_dump_test: %s %s level %d: %d bytes\n", image ? "image" : "buffer", name, level, (int) got);
}

static void CheckHash (const char *list, const char *label, uint64_t a, uint64_t b)
{
	const char *want = va ("\t%016llx%s", (unsigned long long) a, b ? va (",%016llx", (unsigned long long) b) : "");
	const char *line = list ? strstr (list, va ("\t%s\t", label)) : NULL, *end = line ? strchr (line, '\n') : NULL, *at = line ? strstr (line, want) : NULL;
	Check (at && end && at < end, va ("the list's hash of \"%s\" is not%s", label, want));
}

static void Plant (byte *out, int count, int salt)
{
	int i;
	for (i = 0; i < count; i++)
		out[i] = (byte) (i * 167 + i / 251 + salt);
}

static qvk_image Make (const char *name, qvk_format f, int w, int h, int layers, int levels, uint32_t use)
{
	const qvk_image_desc d = {.name = name, .format = f, .kind = layers ? QVK_2D_ARRAY : QVK_2D, .width = w, .height = h, .layers = layers, .levels = levels, .use = use};
	return qvk_image_create (&d);
}

int vk_dump_test (const char *folder) // how many failed. The planted ones go again
{
	byte	   level0[6 * 4 * 3 * 4], level1[3 * 2 * 3 * 4], r8[7 * 5], rgb[7 * 5 * 3], rgba[7 * 5 * 4], words[5 * 3 * 4], stencils[12], stored[1003], *list;
	uint16_t   half[5 * 3 * 4];
	float	   depths[12];
	qvk_image  i[6];
	qvk_buffer b;
	char	   path[1024];
	size_t	   size;
	int		   k, c;
	passed = failed = 0;
	Plant (level0, sizeof (level0), 13);
	Plant (level1, sizeof (level1), 77);
	Plant (r8, sizeof (r8), 3);
	Plant (rgb, sizeof (rgb), 5);
	Plant (words, sizeof (words), 9);
	Plant (stored, sizeof (stored), 21);
	for (k = 0; k < 7 * 5; k++)
		for (c = 0; c < 4; c++)
			rgba[k * 4 + c] = c == 3 ? 255 : rgb[k * 3 + c];
	for (k = 0; k < 5 * 3 * 4; k++)
		half[k] = (uint16_t) (0x3C00 + k * 37);
	for (k = 0; k < 12; k++)
	{
		depths[k] = (float) k / 16.f;
		stencils[k] = (byte) (k * 21);
	}
	i[0] = Make ("vr_dump planted array", QVK_RGBA8, 6, 4, 3, 2, 0);
	for (k = 0; k < 3; k++)
	{
		qvk_image_write (i[0], 0, k, (qvk_rect) {0, 0, 6, 4}, level0 + k * 6 * 4 * 4, 0);
		qvk_image_write (i[0], 1, k, (qvk_rect) {0, 0, 3, 2}, level1 + k * 3 * 2 * 4, 0);
	}
	i[1] = Make ("vr_dump planted R8", QVK_R8, 7, 5, 0, 1, 0);
	qvk_image_write (i[1], 0, 0, (qvk_rect) {0, 0, 7, 5}, r8, 0);
	i[2] = Make ("vr_dump planted RGB8", QVK_RGBA8, 7, 5, 0, 1, 0);
	qvk_image_write (i[2], 0, 0, (qvk_rect) {0, 0, 7, 5}, rgba, 0);
	i[3] = Make ("vr_dump planted R32UI", QVK_R32UI, 5, 3, 0, 1, 0);
	qvk_image_write (i[3], 0, 0, (qvk_rect) {0, 0, 5, 3}, words, 0);
	i[4] = Make ("vr_dump planted RGBA16F", QVK_RGBA16F, 5, 3, 0, 1, 0);
	qvk_image_write (i[4], 0, 0, (qvk_rect) {0, 0, 5, 3}, half, 0);
	i[5] = Make ("vr_dump planted depth", QVK_D32F_S8, 4, 3, 0, 1, QVK_DRAWN);
	vk_image_plant (vk_stream (QVK_BEFORE), i[5], 0, 0, QVK_R32F, depths);
	vk_image_plant (vk_stream (QVK_BEFORE), i[5], 0, 0, QVK_R8UI, stencils);
	b = qvk_buffer_create ("vr_dump planted buffer", sizeof (stored), stored);

	CheckDump (folder, true, "vr_dump_planted_array", 0, level0, sizeof (level0));
	CheckDump (folder, true, "vr_dump_planted_array", 1, level1, sizeof (level1));
	CheckDump (folder, true, "vr_dump_planted_R8", 0, r8, sizeof (r8));
	CheckDump (folder, true, "vr_dump_planted_RGB8", 0, rgba, sizeof (rgba));
	CheckDump (folder, true, "vr_dump_planted_R32UI", 0, words, sizeof (words));
	CheckDump (folder, true, "vr_dump_planted_RGBA16F", 0, (const byte *) half, sizeof (half));
	CheckDump (folder, true, "vr_dump_planted_depth", 0, (const byte *) depths, sizeof (depths));
	CheckDump (folder, true, "vr_dump_planted_depth:stencil", 0, stencils, sizeof (stencils));
	CheckDump (folder, false, "vr_dump_planted_buffer", 0, stored, sizeof (stored));
	q_snprintf (path, sizeof (path), "%s/vr_dump_list.txt", folder);
	WriteList (path);
	list = ReadFile (path, &size);
	CheckHash ((const char *) list, "vr_dump planted array", vk_fnv (level0, sizeof (level0)), vk_fnv (level1, sizeof (level1)));
	CheckHash ((const char *) list, "vr_dump planted R8", vk_fnv (r8, sizeof (r8)), 0);
	CheckHash ((const char *) list, "vr_dump planted depth", vk_fnv (depths, sizeof (depths)), 0);
	CheckHash ((const char *) list, "vr_dump planted buffer", vk_fnv (stored, sizeof (stored)), 0);
	free (list);
	for (k = 0; k < 6; k++)
		qvk_image_destroy (&i[k]);
	qvk_buffer_destroy (&b);
	Con_Printf ("vr_dump_test: %d passed, %d failed\n", passed, failed);
	return failed;
}

static void DumpTest_f (void)
{
	if (qvk_native_device ()->device)
		vk_dump_test (Cmd_Argc () > 1 ? Cmd_Argv (1) : com_gamedir);
	else
		Con_Printf ("vr_dump_test: FAIL no device\n");
}

static void MemoryLine (void *ctx, const char *name, qvk_image image, uint64_t bytes, uint32_t frame)
{
	(void) ctx;
	(void) image;
	(void) frame;
	Con_Printf ("  %s: %llu bytes\n", name, (unsigned long long) bytes);
}

static void Memory_f (void)
{
	vk_memory_numbers n;
	if (!qvk_native_device ()->device)
	{
		Con_Printf ("vr_vk_memory: FAIL no device\n");
		return;
	}
	if (Cmd_Argc () == 2 && !strcmp (Cmd_Argv (1), "targets"))
	{
		uint32_t at = 0;
		qvk_image i;
		const vk_image_slot *s;
		while ((s = vk_image_each (&at, &i)) != NULL)
			if (s->ours && (s->desc.use & (QVK_DRAWN | QVK_STORED)))
				Con_Printf ("target %s: %dx%d id %u made %llu\n", s->name, s->desc.width, s->desc.height, i.id, (unsigned long long) s->madeframe);
		return;
	}
	n = vk_memory_count ();
	Con_Printf ("in play: %u pieces, %llu bytes in use, %u blocks of %llu bytes, %u allocations so far\n", n.pieces, (unsigned long long) n.usedbytes,
				n.blocks, (unsigned long long) n.blockbytes, n.allocations);
	Con_Printf ("a frame's own memory at most: %u KB of uploads, %u KB of the GPU's\n", vk_ring_most[0] >> 10, vk_ring_most[1] >> 10);
	vk_ring_most[0] = vk_ring_most[1] = 0;
	vk_trim ();
	n = vk_memory_count ();
	if (Cmd_Argc () > 1 && !strcmp (Cmd_Argv (1), "list"))
		qvk_memory_report (MemoryLine, NULL);
	Con_Printf ("vr_vk_memory: %u pieces, %llu bytes in use, %u blocks of %llu bytes\n", n.pieces, (unsigned long long) n.usedbytes, n.blocks,
				(unsigned long long) n.blockbytes);
}

static void Lose_f (void)
{
	const qvk_image_desc d = {.name = "a planted pass's target", .format = QVK_RGBA8, .width = 16, .height = 16, .use = QVK_DRAWN};
	qvk_pass			 p = {.name = Cmd_Argv (1), .color = {{.load = QVK_DISCARD}}};
	if (!qvk_native_device ()->device)
	{
		Con_Printf ("vr_vk_lose: FAIL no device\n");
		return;
	}
	if (Cmd_Argc () > 1)
	{
		p.color[0].image = qvk_image_create (&d);
		qvk_pass_begin (QVK_WINDOW, &p, 1);
	}
	vk_thread_drain ();
	vk_pace_wait (); // the mirror can still be presenting on the second queue
	vkDeviceWaitIdle (vk.device); // (a lost device runs nothing: what the end destroys is free)
	vk_lose_planted = true;
	vk_must (VK_ERROR_DEVICE_LOST, "planted by vr_vk_lose");
}

static void Samplers_f (void)
{
	int	  mode;
	float anisotropy, world, canvas;
	vk_sampler_settings_now (&mode, &anisotropy, &world, &canvas);
	Con_Printf ("vr_vk_samplers: filter mode %d, anisotropy %g, LOD bias %g, canvases' %g; %d samplers\n", mode, anisotropy, world, canvas, vk_samplers ());
}

void vk_dump_commands (void)
{
	if (havecommands)
		return;
	havecommands = true;
	Cmd_AddCommand ("vr_dump", Dump_f);
	Cmd_AddCommand ("vr_dump_test", DumpTest_f);
	Cmd_AddCommand ("vr_vk_lose", Lose_f);
	Cmd_AddCommand ("vr_vk_memory", Memory_f);
	Cmd_AddCommand ("vr_vk_pipeline_times", vk_pipeline_times);
	Cmd_AddCommand ("vr_vk_samplers", Samplers_f);
}

#if VK_DEVELOPER
void vk_selftest_dump (void)
{
	const int bad = vk_dump_test (com_gamedir);
	byte	  rows[7 * 5 * 4], want[7 * 5 * 4];
	qvk_image i;
	int		  k;
	vk_check (!bad && passed == 13, "vr_dump_test: %d passed, %d failed", passed, bad);

	// A window's or a runtime's blue may come first: the bytes are RGBA8's all the same.
	Plant (rows, sizeof (rows), 41);
	for (k = 0; k < (int) sizeof (rows); k++)
		want[k] = rows[k % 4 == 3 || k % 4 == 1 ? k : k ^ 2];
	i = Make ("vr_dump planted BGRA8", QVK_BGRA8, 7, 5, 0, 1, 0);
	qvk_image_write (i, 0, 0, (qvk_rect) {0, 0, 7, 5}, rows, 0);
	CheckDump (com_gamedir, true, "vr_dump_planted_BGRA8", 0, want, sizeof (want));
	vk_check (!failed, "a dump of BGRA8");
	qvk_image_destroy (&i);
}
#endif
