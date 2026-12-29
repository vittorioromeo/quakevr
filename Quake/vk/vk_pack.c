// Quake/vk/vk_pack.c -- the shader pack: made by Misc/quakevr/vulkan/pack.py, embedded here, read once at start.
// The structs below are the file's own; pack.py's write_pack is the other end, and both have VK_PACK_FORMAT.
#include "../q_stdinc.h"
#include "../console.h"
#include "../sys.h"
#include "vk_pack.h"
#include "qvk_programs.h"  // both from the build's folder
#include "qvk_pack_data.h"

#define VK_PACK_FORMAT 1
#define VK_NO_CODE	   0xffffffffu

typedef struct {
	uint32_t ofs, size;
} part_t;

typedef struct {
	char	 magic[4];
	uint32_t format, platform, flags; // flags: 1 textures in a set of their own, 2 baked settings, 4 for shipping
	uint64_t interface_hash, hash;
	uint32_t count, nummodules;
	part_t	 programs, fields, bakes, modules, viewimages, viewblocks, strings, code;
} header_t;

typedef struct {
	uint32_t name, module[2];
	uint16_t stages, blocksize, storage, written, images, fields, readimages, outputs;
	uint32_t firstfield, viewimages, settings, firstbake;
	uint8_t	 planes, viewblocks, viewstorages, uses, bakes, pad[3];
	uint16_t localsize[3], pad2;
	uint8_t	 attributes[16];
} file_program_t;

typedef struct {
	uint32_t name;
	uint16_t offset, count;
	uint8_t	 kind, number, flags, stages, binding, pad[3];
} file_field_t;

typedef struct {
	uint32_t settings, module[2];
} file_bake_t;

_Static_assert (sizeof (header_t) == 104, "shaders.qvkpack's header");
_Static_assert (sizeof (file_program_t) == 76, "shaders.qvkpack's program");
_Static_assert (sizeof (file_field_t) == 16, "shaders.qvkpack's field");
_Static_assert (QVK_VIEW_BLOCKS == 8 && QVK_VIEW_IMAGES <= 32, "one byte and one word name the view's parts");

typedef struct {
	const byte			  *data;
	const header_t		  *head;
	const part_t		  *modules;
	const file_program_t  *files;
	const file_bake_t	  *bakes;
	vk_program			  *programs;
	vk_program_more		  *more;
	vk_field			  *fields;
	vk_view_image_kind	   viewimages[QVK_VIEW_IMAGES];
	uint32_t			   viewblocks[QVK_VIEW_BLOCKS];
	void				  *owned; // the file's bytes, when it came from one
} pack_t;

// The pack inside the executable. A new pack is a new qvk_pack_data.h, so this file is compiled again.
#ifdef _WIN32
#define PACK_SECTION ".section .rdata,\"dr\"\n"
#else
#define PACK_SECTION ".section .rodata\n.hidden qvk_pack_data\n"
#endif
__asm__ (PACK_SECTION ".globl qvk_pack_data\n.balign 16\nqvk_pack_data:\n.incbin \"" QVK_PACK_FILE "\"\n.byte 0\n.text\n");
extern const byte qvk_pack_data[];

static pack_t pack, before; // before: the previous pack for vk_pack_changed. Reload drains the pipeline workers first.

static bool PartFits (const part_t *p, uint32_t size, uint32_t need)
{
	return p->ofs % 4 == 0 && p->ofs <= size && p->size <= size - p->ofs && p->size >= need;
}

// Fills *out. Returns NULL, or why the bytes are no pack for this build.
static const char *OpenPack (const byte *data, uint32_t size, pack_t *out)
{
	const header_t	   *h = (const header_t *) data;
	const char		   *strings;
	const file_field_t *fields;
	const byte		   *kinds;
	uint32_t			i, k, numfields, numbakes;

	memset (out, 0, sizeof (*out));
	if (size < sizeof (*h) || memcmp (h->magic, "QVKP", 4))
		return "it is no shader pack";
	if (h->format != VK_PACK_FORMAT)
		return "another version of the format";
	if (h->interface_hash != QVK_INTERFACE_HASH || h->count != QVK_PROGRAM_COUNT)
		return "a block, a setting or the list of programs isn't what this executable was built with: build it again";
	if (!PartFits (&h->programs, size, h->count * sizeof (file_program_t)) || !PartFits (&h->fields, size, 0) || !PartFits (&h->bakes, size, 0) ||
		!PartFits (&h->modules, size, h->nummodules * sizeof (part_t)) || !PartFits (&h->viewimages, size, QVK_VIEW_IMAGES * 4) ||
		!PartFits (&h->viewblocks, size, QVK_VIEW_BLOCKS * 4) || !PartFits (&h->strings, size, 4) || !PartFits (&h->code, size, 0) || data[h->strings.ofs + h->strings.size - 1])
		return "it is cut short or broken";
	numfields = h->fields.size / sizeof (file_field_t);
	numbakes = h->bakes.size / sizeof (file_bake_t);
	out->data = data;
	out->head = h;
	out->modules = (const part_t *) (data + h->modules.ofs);
	out->files = (const file_program_t *) (data + h->programs.ofs);
	out->bakes = (const file_bake_t *) (data + h->bakes.ofs);
	strings = (const char *) data + h->strings.ofs;
	fields = (const file_field_t *) (data + h->fields.ofs);
	for (i = 0; i < h->nummodules; i++)
		if (out->modules[i].ofs % 4 || out->modules[i].ofs > h->code.size || out->modules[i].size > h->code.size - out->modules[i].ofs)
			return "it is cut short or broken";
	for (i = 0; i < numbakes; i++)
		for (k = 0; k < 2; k++)
			if (out->bakes[i].module[k] != VK_NO_CODE && out->bakes[i].module[k] >= h->nummodules)
				return "it is cut short or broken";
	for (i = 0; i < numfields; i++)
		if (fields[i].name >= h->strings.size)
			return "it is cut short or broken";
	for (i = 0; i < h->count; i++)
	{
		const file_program_t *f = &out->files[i];
		if (f->name >= h->strings.size || f->firstfield > numfields || f->fields > numfields - f->firstfield || f->firstbake > numbakes || f->bakes > numbakes - f->firstbake)
			return "it is cut short or broken";
		if (f->viewstorages >> QVK_VIEW_STORAGES)
			return "a view storage binding is out of range";
		if (!(f->uses & VK_BIG_BLOCK) && ((f->blocksize + 3u) & ~3u) > sizeof (((qvk_cmd *) 0)->sent.push))
			return "a block exceeds the push constant range";
		for (k = 0; k < f->fields; k++)
		{
			const file_field_t *field = &fields[f->firstfield + k];
			if (field->offset % 4 || field->offset + 4u * field->count > f->blocksize)
				return "a texture field is outside its block";
		}
		for (k = 0; k < 2; k++)
			if (f->module[k] != VK_NO_CODE && f->module[k] >= h->nummodules)
				return "it is cut short or broken";
	}

	out->programs = (vk_program *) calloc (h->count, sizeof (vk_program));
	out->more = (vk_program_more *) calloc (h->count, sizeof (vk_program_more));
	out->fields = (vk_field *) calloc (numfields + 1, sizeof (vk_field));
	if (!out->programs || !out->more || !out->fields)
		return "no memory";
	for (i = 0; i < h->count; i++)
	{
		const file_program_t *f = &out->files[i];
		vk_program			 *p = &out->programs[i];
		vk_program_more		 *m = &out->more[i];
		p->name = strings + f->name;
		for (k = 0; k < 2; k++)
			if (f->module[k] != VK_NO_CODE)
			{
				p->code[k] = (const uint32_t *) (data + h->code.ofs + out->modules[f->module[k]].ofs);
				p->size[k] = out->modules[f->module[k]].size;
			}
		p->stages = (uint8_t) f->stages;
		p->blocksize = f->blocksize;
		p->storage = f->storage;
		p->written = f->written;
		p->images = f->images;
		p->fields = f->fields;
		p->firstfield = f->firstfield;
		m->viewimages = f->viewimages;
		m->settings = f->settings;
		m->viewblocks = f->viewblocks;
		m->viewstorages = f->viewstorages;
		m->planes = f->planes;
		m->uses = f->uses;
		m->outputs = (uint8_t) f->outputs;
		m->imagesread = (uint8_t) f->readimages;
		memcpy (m->attributes, f->attributes, sizeof (m->attributes));
		for (k = 0; k < 16; k++)
		{
			if (m->attributes[k])
				m->locations |= 1u << k;
			if (m->attributes[k] & 0x10)
				m->integers |= 1u << k;
		}
		memcpy (m->localsize, f->localsize, sizeof (m->localsize));
	}
	for (i = 0; i < numfields; i++)
	{
		const file_field_t *f = &fields[i];
		out->fields[i] = (vk_field) {strings + f->name, f->offset, f->count, f->kind, f->number, f->flags, f->stages, f->binding};
	}
	kinds = data + h->viewimages.ofs;
	for (i = 0; i < QVK_VIEW_IMAGES; i++)
		out->viewimages[i] = (vk_view_image_kind) {kinds[i * 4], kinds[i * 4 + 1], kinds[i * 4 + 2]};
	memcpy (out->viewblocks, data + h->viewblocks.ofs, sizeof (out->viewblocks));
	return NULL;
}

static void ClosePack (pack_t *p)
{
	free (p->programs);
	free (p->more);
	free (p->fields);
	free (p->owned);
	memset (p, 0, sizeof (*p));
}

static const pack_t *Pack (void)
{
	if (!pack.programs)
	{
		const char *why = OpenPack (qvk_pack_data, QVK_PACK_SIZE, &pack);
		if (why)
			Sys_Error ("The shaders inside the executable can't be used: %s", why);
	}
	return &pack;
}

const vk_program *vk_programs (int *count)
{
	const pack_t *p = Pack ();
	if (count)
		*count = (int) p->head->count;
	return p->programs;
}

const vk_field *vk_fields (void)
{
	return Pack ()->fields;
}

const vk_program_more *vk_more (uint16_t program)
{
	const pack_t *p = Pack ();
	return &p->more[program < p->head->count ? program : 0];
}

const vk_view_image_kind *vk_view_image_kinds (void)
{
	return Pack ()->viewimages;
}

uint32_t vk_view_block_size (int block)
{
	return Pack ()->viewblocks[block];
}

const uint32_t *vk_pack_code (uint16_t program, int stage, uint32_t settings, uint32_t *size)
{
	const pack_t		 *p = Pack ();
	const file_program_t *f;
	uint32_t			  i;

	*size = 0;
	if (program >= p->head->count)
		return NULL;
	f = &p->files[program];
	for (i = f->firstbake; i < f->firstbake + f->bakes; i++)
		if ((p->bakes[i].settings & f->settings) == (settings & f->settings) && p->bakes[i].module[stage] != VK_NO_CODE)
		{
			const part_t *m = &p->modules[p->bakes[i].module[stage]];
			*size = m->size;
			return (const uint32_t *) (p->data + p->head->code.ofs + m->ofs);
		}
	*size = p->programs[program].size[stage];
	return p->programs[program].code[stage];
}

uint16_t vk_pack_find (const char *name)
{
	const pack_t *p = Pack ();
	uint32_t	  i;
	for (i = 1; i < p->head->count; i++)
		if (p->programs[i].stages && !strcmp (p->programs[i].name, name))
			return (uint16_t) i;
	return 0;
}

uint64_t vk_pack_hash (void)
{
	return Pack ()->head->hash;
}

bool qvk_quest_shaders (void)
{
	return Pack ()->head->platform == 1; // pack.py PLATFORMS
}

bool vk_pack_own_textures (void)
{
	return (Pack ()->head->flags & 1) != 0;
}

bool vk_pack_load (const char *path)
{
	pack_t		fresh;
	const char *why = "it can't be read";
	byte	   *data = NULL;
	long		size = 0;
	FILE	   *f = Sys_fopen (path, "rb");

	memset (&fresh, 0, sizeof (fresh));
	if (f)
	{
		if (!fseek (f, 0, SEEK_END) && (size = ftell (f)) > 0 && !fseek (f, 0, SEEK_SET) && (data = (byte *) malloc (size)) != NULL && fread (data, 1, size, f) == (size_t) size)
			why = OpenPack (data, (uint32_t) size, &fresh);
		fclose (f);
	}
	if (!why && fresh.head->platform != Pack ()->head->platform)
		why = "it is for the other platform";
	fresh.owned = data;
	if (why)
	{
		Con_Printf ("Shader pack %s: %s\n", path, why);
		ClosePack (&fresh);
		return false;
	}
	ClosePack (&before);
	before = pack;
	pack = fresh;
	return true;
}

static bool SameCode (const pack_t *a, uint32_t modulea, const pack_t *b, uint32_t moduleb)
{
	const part_t *x, *y;
	if (modulea == VK_NO_CODE || moduleb == VK_NO_CODE)
		return modulea == moduleb;
	x = &a->modules[modulea];
	y = &b->modules[moduleb];
	return x->size == y->size && !memcmp (a->data + a->head->code.ofs + x->ofs, b->data + b->head->code.ofs + y->ofs, x->size);
}

bool vk_pack_changed (uint16_t program)
{
	const file_program_t *a, *b;
	uint32_t			  i, k;
	if (!before.programs || program >= pack.head->count)
		return false;
	a = &before.files[program];
	b = &pack.files[program];
	if (a->bakes != b->bakes)
		return true;
	for (k = 0; k < 2; k++)
	{
		if (!SameCode (&before, a->module[k], &pack, b->module[k]))
			return true;
		for (i = 0; i < a->bakes; i++)
			if (before.bakes[a->firstbake + i].settings != pack.bakes[b->firstbake + i].settings ||
				!SameCode (&before, before.bakes[a->firstbake + i].module[k], &pack, pack.bakes[b->firstbake + i].module[k]))
				return true;
	}
	return false;
}
