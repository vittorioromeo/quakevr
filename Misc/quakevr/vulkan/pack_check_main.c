// pack_check_main.c -- pack_check.py's half in C: reads the pack through vk/vk_pack.c and prints all it says, for the comparison with
// pack.py's own report. Also stands in for the engine's functions that vk_pack.c calls.
#include "q_stdinc.h"
#include "vk_pack.h"
#include "qvk_programs.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FILE *Sys_fopen (const char *path, const char *mode) { return fopen (path, mode); }

void Con_Printf (const char *fmt, ...)
{
	va_list args;
	va_start (args, fmt);
	vprintf (fmt, args);
	va_end (args);
}

void Sys_ReportError (const char *fmt, ...)
{
	va_list args;
	va_start (args, fmt);
	vprintf (fmt, args);
	va_end (args);
	exit (3);
}

qboolean Sys_IsDebuggerPresent (void)
{
	return false;
}

static void Print (void)
{
	int						  i, count;
	uint32_t				  k;
	const vk_program		 *p = vk_programs (&count);
	const vk_view_image_kind *kinds = vk_view_image_kinds ();
	printf ("count %d\n", count);
	for (i = 1; i < count; i++)
	{
		const vk_program_more *m = vk_more ((uint16_t) i);
		if (!p[i].stages)
			continue;
		printf ("program %d|%s|%u|%u|%u|%u|%u|%u|%u|%u|%u|%u|%u|%u|%u|%u|%u,%u,%u|%u|%u", i, p[i].name, p[i].stages, p[i].blocksize, p[i].storage, p[i].written, p[i].images, m->viewimages, m->settings,
				m->viewblocks, m->viewstorages, m->planes, m->uses, m->outputs, m->imagesread, p[i].fields, m->localsize[0], m->localsize[1], m->localsize[2], p[i].size[0], p[i].size[1]);
		for (k = 0; k < 16; k++)
			printf ("%c%u", k ? ',' : '|', m->attributes[k]);
		printf ("|%d%d\n", !p[i].code[0] || p[i].code[0][0] == 0x07230203, !p[i].code[1] || p[i].code[1][0] == 0x07230203);
		if (vk_pack_find (p[i].name) != i)
			printf ("WRONG: vk_pack_find (\"%s\") is %d\n", p[i].name, vk_pack_find (p[i].name));
		for (k = 0; k < p[i].fields; k++)
		{
			const vk_field *f = &vk_fields ()[p[i].firstfield + k];
			printf ("field %s|%u|%u|%u|%u|%u|%u|%u\n", f->name, f->offset, f->count, f->kind, f->number, f->flags, f->stages, f->binding);
		}
	}
	for (k = 0; k < QVK_VIEW_IMAGES; k++)
		printf ("view %u|%u|%u\n", kinds[k].kind, kinds[k].number, kinds[k].flags);
	for (k = 0; k < QVK_VIEW_BLOCKS; k++)
		printf ("block %u\n", vk_view_block_size ((int) k));
}

int main (int argc, char **argv)
{
	int i;
	if (argc > 1 && !strcmp (argv[1], "print"))
		Print ();
	for (i = 2; argc > 1 && !strcmp (argv[1], "load") && i < argc; i++) // packs to load one after the other; what each changed
	{
		int		 count, k;
		bool	 ok = vk_pack_load (argv[i]);
		printf ("load %d hash %016llx", ok, (unsigned long long) vk_pack_hash ());
		vk_programs (&count);
		for (k = 1; ok && k < count; k++)
			if (vk_pack_changed ((uint16_t) k))
				printf (" %s;", vk_programs (NULL)[k].name);
		printf ("\n");
	}
	if (argc > 4 && !strcmp (argv[1], "code")) // program, stage, settings
	{
		uint32_t size;
		vk_pack_code ((uint16_t) atoi (argv[2]), atoi (argv[3]), (uint32_t) strtoul (argv[4], NULL, 0), &size);
		printf ("code %u\n", size);
	}
	return 0;
}
