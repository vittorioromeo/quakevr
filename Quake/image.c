/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2010-2014 QuakeSpasm developers

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

*/
//image.c -- image loading

// QVR BEGIN: includes (includes rounds: explicit lists, quakedef.h split)
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include <stdio.h>
#include <string.h>
#include "image.h"
#include "image_pixels.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "console.h"
#include "gl_texmgr.h"
#include "host.h"
#include "vr/vr_alloccount.h"
#include "vr/vr_tracy.h"
#include "vr/vr_api_runtime.h"
#include "vr/vr_api_proto.h"
#include "vr/vr_api_render.h"
// QVR END

static byte *Image_LoadPCX (FILE *f, int *width, int *height);
static byte *Image_LoadLMP (FILE *f, int *width, int *height);

#if defined(__GNUC__) || defined(__clang__) // QVR: clang-cl too (no __GNUC__)
	// Suppress unused function warnings on GCC/clang
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wunused-function"
#endif

// QVR BEGIN: stb_image's allocations on the counted heap (vr_alloccount.h)
#define STBI_MALLOC VR_HeapMalloc
#define STBI_REALLOC VR_HeapRealloc
#define STBI_FREE VR_HeapFree
#define STBIW_MALLOC VR_HeapMalloc
#define STBIW_REALLOC VR_HeapRealloc
#define STBIW_FREE VR_HeapFree
// QVR END
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#define STBI_NO_BMP
#define STBI_NO_PSD
#define STBI_NO_GIF
#define STBI_NO_HDR
#define STBI_NO_PIC
#define STBI_NO_PNM
#define STBI_NO_LINEAR
#include "stb_image.h"

#if defined(__GNUC__) || defined(__clang__) // QVR: clang-cl too (no __GNUC__)
	// Restore unused function warnings on GCC/clang
	#pragma GCC diagnostic pop
#endif

// HACK: override fopen for stbiw and lodepng to handle Unicode paths and automatic subdirectory creation
#pragma push_macro("fopen")
#define fopen Sys_fopen

#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_STATIC
#include "stb_image_write.h"

#define LODEPNG_NO_COMPILE_DECODER
#define LODEPNG_NO_COMPILE_CPP
#define LODEPNG_NO_COMPILE_ANCILLARY_CHUNKS
#define LODEPNG_NO_COMPILE_ERROR_TEXT
#include "lodepng.h"
#define LODEPNG_NO_COMPILE_ALLOCATORS // QVR: lodepng's allocations on the counted heap (below)
#undef LODEPNG_COMPILE_ALLOCATORS
#include "lodepng.c"
void* lodepng_malloc(size_t size) { return VR_HeapMalloc(size); } // QVR: the counted heap (vr_alloccount.h)
void* lodepng_realloc(void* p, size_t size) { return VR_HeapRealloc(p, size); }
void lodepng_free(void* p) { VR_HeapFree(p); }

#pragma pop_macro("fopen")

// QVR BEGIN: zlib for the game's own files (vr/vr_gatepicture.cpp), any thread; read back by miniz's tinfl
byte *Image_ZlibCompress (const byte *data, size_t size, size_t *outsize)
{
	byte *out = NULL;
	LodePNGCompressSettings settings = lodepng_default_compress_settings;
	settings.windowsize = 1024;
	settings.lazymatching = 0;
	*outsize = 0;
	if (lodepng_zlib_compress (&out, outsize, data, size, &settings))
	{
		lodepng_free (out);
		return NULL;
	}
	return out;
}
// QVR END

static char loadfilename[MAX_OSPATH]; //file scope so that error messages can use it

typedef struct stdio_buffer_s {
	FILE *f;
	unsigned char buffer[1024];
	int size;
	int pos;
} stdio_buffer_t;

static stdio_buffer_t *Buf_Alloc(FILE *f)
{
	stdio_buffer_t *buf = (stdio_buffer_t *) VR_HeapCalloc(1, sizeof(stdio_buffer_t)); // QVR: the counted heap (vr_alloccount.h)
	if (!buf)
		Sys_Error ("Buf_Alloc: out of memory");
	buf->f = f;
	return buf;
}

static void Buf_Free(stdio_buffer_t *buf)
{
	VR_HeapFree(buf); // QVR: the counted heap (vr_alloccount.h)
}

static inline int Buf_GetC(stdio_buffer_t *buf)
{
	if (buf->pos >= buf->size)
	{
		buf->size = fread(buf->buffer, 1, sizeof(buf->buffer), buf->f);
		buf->pos = 0;
		
		if (buf->size == 0)
			return EOF;
	}

	return buf->buffer[buf->pos++];
}

/*
============
Image_LoadImage

returns a pointer to hunk allocated RGBA data
============
*/
#include "vr/iw/image_decodememory.c" // QVR: an image file's bytes decoded on the prefetch threads (vr_imgprefetch.cpp) (moved out as it was)
byte *Image_LoadImage (const char *name, int *width, int *height, enum srcformat *fmt)
{
	// QVR BEGIN: load timing (vr_startup_times) and the decode's profiler zone around Image_LoadImageRun
	VR_TRACY_SCOPE("Image decode");
	double t0 = Sys_DoubleTime (); // QVR: load timing (vr_startup_times)
	byte *data = Image_LoadImageRun (name, width, height, fmt);
	if (data)
		VR_RangerHeadImage (name, data, *width, *height, *fmt); // QVR: the body's skins with the ranger's head (vr_rangerhead.cpp)
	VR_TimeAdd (data ? "image files found and decoded (png, tga, pcx, lmp)" : "image files looked for, none found", Sys_DoubleTime () - t0);
	return data;
}
// QVR: VR_ImageCacheFind's allocation: the hunk, as a decoded image's
static unsigned char *Image_HunkAlloc (int bytes, const char *what)
{
	return (unsigned char *) Hunk_AllocName (bytes, what);
}

static byte *Image_LoadImageRun (const char *name, int *width, int *height, enum srcformat *fmt)
{
	VR_TRACY_SCOPE("Image decode");
	// QVR END
	static const char *const stbi_formats[] = {"png", "tga", "jpg", NULL};
	FILE	*f;
	int		i;
	// QVR BEGIN: content companions (pbrmix) and names noted missing (VR_FileLookupNoted)
	if (!strncmp (name, "pbrmix/", 7)) // QVR: content companion composition, also on texture reload
		return VR_PBRImage (name, width, height, fmt);
	// QVR: no file of this name with any extension in the search paths: none of the five lookups below (vr_extmaps_dir's
	// files aren't in them: its names asked as before)
	q_snprintf (loadfilename, sizeof(loadfilename), "%s.png", name);
	if (!VR_ExtMapsIsPath (loadfilename) && COM_StemNowhere (name))
	{
		static const char *const lookedfor[] = {"png", "tga", "jpg", "pcx", "lmp"};
		if (com_lookups_noted) // (a model's load records its lookups, misses too: vr_modelkeep.cpp)
			for (i = 0; i < (int) countof (lookedfor); i++)
				VR_FileLookupNoted (va ("%s.%s", name, lookedfor[i]), 0);
		return NULL;
	}
	// QVR END

	for (i = 0; stbi_formats[i]; i++)
	{
		const char *ext = stbi_formats[i];
		q_snprintf (loadfilename, sizeof(loadfilename), "%s.%s", name, ext);
		// QVR BEGIN: vr_extmaps_dir's files (vr/vr_extmaps.cpp), not prefetched
		if (VR_ExtMapsIsPath (loadfilename)) // QVR: vr_extmaps_dir's files (vr/vr_extmaps.cpp), not prefetched
			f = VR_ExtMapsOpen (loadfilename);
		else
			COM_FOpenFile (loadfilename, &f, NULL);
		// QVR END
		if (f)
		{
			// QVR BEGIN: the decoded images kept across loads (vr_imgcache.cpp) and the next session's prefetch list
			double t0 = Sys_DoubleTime (); // QVR
			qboolean extmap = VR_ExtMapsIsPath (loadfilename); // QVR
			int length = com_filesize; // QVR: the decoded images kept across loads (vr_imgcache.cpp), by the file as opened
			byte *data = VR_ImageCacheFind (loadfilename, f, length, width, height, Image_HunkAlloc, ext);
			if (data)
			{
				fclose (f);
				*fmt = SRC_RGBA;
				return data;
			}
			long start = ftell (f); // (where the image starts: the cache's key again after the decoding)
			data = VR_ImagePrefetchTake (loadfilename, f, com_filesize, width, height); // QVR: decoded ahead (vr_imgprefetch.cpp: the start-up's list, a map load's textures)
			if (!data)
				data = stbi_load_from_file (f, width, height, NULL, 4);
			if (data && !extmap)
				VR_ImagePrefetchNote (loadfilename, Sys_DoubleTime () - t0); // QVR: the next session's list
			// QVR END
			if (data)
			{
				int numbytes = (*width) * (*height) * 4;
				byte *hunkdata = (byte *) Hunk_AllocName (numbytes, ext); // QVR: was Hunk_AllocNameNoFill (zone.c's NoFill forms, the same, were removed)
				memcpy (hunkdata, data, numbytes);
				fseek (f, start, SEEK_SET); // QVR
				if (!VR_ImageCachePut (loadfilename, f, length, data, *width, *height)) // QVR: kept for the next load
					VR_HeapFree (data);
				data = hunkdata;
				*fmt = SRC_RGBA;
				if ((developer.value || map_checks.value) && strcmp (ext, "tga") != 0)
					Con_Warning ("%s not supported by QS, consider tga\n", loadfilename);
			}
			else
				Con_Warning ("couldn't load %s (%s)\n", loadfilename, stbi_failure_reason ());
			fclose (f);
			return data;
		}
	}

	q_snprintf (loadfilename, sizeof(loadfilename), "%s.pcx", name);
	COM_FOpenFile (loadfilename, &f, NULL);
	if (f)
	{
		*fmt = SRC_RGBA;
		return Image_LoadPCX(f, width, height);
	}

	q_snprintf (loadfilename, sizeof(loadfilename), "%s.lmp", name);
	COM_FOpenFile (loadfilename, &f, NULL);
	if (f)
	{
		*fmt = SRC_INDEXED;
		return Image_LoadLMP (f, width, height);
	}

	return NULL;
}

//==============================================================================
//
//  TGA
//
//==============================================================================

#define TARGAHEADERSIZE 18		/* size on disk */

/*
============
Image_WriteTGA -- writes RGB or RGBA data to a TGA file

returns true if successful

TODO: support BGRA and BGR formats (since opengl can return them, and we don't have to swap)
============
*/
qboolean Image_WriteTGA (const char *name, byte *data, int width, int height, int bpp, qboolean upsidedown)
{
	int		i, size, temp, bytes;
	char	pathname[MAX_OSPATH];
	byte	header[TARGAHEADERSIZE];
	FILE	*file;
	qboolean ret;

	q_snprintf (pathname, sizeof(pathname), "%s/%s", com_gamedir, name);
	file = Sys_fopen (pathname, "wb");
	if (!file)
		return false;

	Q_memset (header, 0, TARGAHEADERSIZE);
	header[2] = 2; // uncompressed type
	header[12] = width&255;
	header[13] = width>>8;
	header[14] = height&255;
	header[15] = height>>8;
	header[16] = bpp; // pixel size
	if (upsidedown)
		header[17] = 0x20; //upside-down attribute

	// swap red and blue bytes
	bytes = bpp/8;
	size = width*height*bytes;
	for (i=0; i<size; i+=bytes)
	{
		temp = data[i];
		data[i] = data[i+2];
		data[i+2] = temp;
	}

	ret =
		fwrite (header, TARGAHEADERSIZE, 1, file) == 1 &&
		fwrite (data, 1, size, file) == size
	;

	fclose (file);

	return ret;
}

//==============================================================================
//
//  PCX
//
//==============================================================================

typedef struct
{
    char			signature;
    char			version;
    char			encoding;
    char			bits_per_pixel;
    unsigned short	xmin,ymin,xmax,ymax;
    unsigned short	hdpi,vdpi;
    byte			colortable[48];
    char			reserved;
    char			color_planes;
    unsigned short	bytes_per_line;
    unsigned short	palette_type;
    char			filler[58];
} pcxheader_t;

/*
============
Image_LoadPCX
============
*/
static byte *Image_LoadPCX (FILE *f, int *width, int *height)
{
	VR_TRACY_SCOPE("Image decode"); // QVR: the decode's profiler zone (Tracy)
	pcxheader_t	pcx;
	int			x, y, w, h, readbyte, runlength, start;
	byte		*p, *data;
	byte		palette[768];
	stdio_buffer_t  *buf;

	start = ftell (f); //save start of file (since we might be inside a pak file, SEEK_SET might not be the start of the pcx)

	if (fread(&pcx, sizeof(pcx), 1, f) != 1)
		Sys_Error ("Failed reading header from '%s'", loadfilename);

	pcx.xmin = (unsigned short)LittleShort (pcx.xmin);
	pcx.ymin = (unsigned short)LittleShort (pcx.ymin);
	pcx.xmax = (unsigned short)LittleShort (pcx.xmax);
	pcx.ymax = (unsigned short)LittleShort (pcx.ymax);
	pcx.bytes_per_line = (unsigned short)LittleShort (pcx.bytes_per_line);

	if (pcx.signature != 0x0A)
		Sys_Error ("'%s' is not a valid PCX file", loadfilename);

	if (pcx.version != 5)
		Sys_Error ("'%s' is version %i, should be 5", loadfilename, pcx.version);

	if (pcx.encoding != 1 || pcx.bits_per_pixel != 8 || pcx.color_planes != 1)
		Sys_Error ("'%s' has wrong encoding or bit depth", loadfilename);

	w = pcx.xmax - pcx.xmin + 1;
	h = pcx.ymax - pcx.ymin + 1;

	data = (byte *) Hunk_Alloc ((w*h+1)*4); //+1 to allow reading padding byte on last line // QVR: was Hunk_AllocNoFill (zone.c's NoFill forms, the same, were removed)

	//load palette
	fseek (f, start + com_filesize - 768, SEEK_SET);
	if (fread (palette, 768, 1, f) != 1)
		Sys_Error ("Failed reading palette from '%s'", loadfilename);

	//back to start of image data
	fseek (f, start + sizeof(pcx), SEEK_SET);

	buf = Buf_Alloc(f);

	for (y=0; y<h; y++)
	{
		p = data + y * w * 4;

		for (x=0; x<(pcx.bytes_per_line); ) //read the extra padding byte if necessary
		{
			readbyte = Buf_GetC(buf);

			if(readbyte >= 0xC0)
			{
				runlength = readbyte & 0x3F;
				readbyte = Buf_GetC(buf);
			}
			else
				runlength = 1;

			while(runlength--)
			{
				p[0] = palette[readbyte*3];
				p[1] = palette[readbyte*3+1];
				p[2] = palette[readbyte*3+2];
				p[3] = 255;
				p += 4;
				x++;
			}
		}
	}

	Buf_Free(buf);
	fclose(f);

	*width = w;
	*height = h;
	return data;
}

//==============================================================================
//
//  QPIC (aka '.lmp')
//
//==============================================================================

typedef struct
{
	unsigned int width, height;
} lmpheader_t;

/*
============
Image_LoadLMP
============
*/
static byte *Image_LoadLMP (FILE *f, int *width, int *height)
{
	VR_TRACY_SCOPE("Image decode"); // QVR: the decode's profiler zone (Tracy)
	lmpheader_t	qpic;
	size_t		pix;
	int			mark;
	void		*data;

	if (fread (&qpic, sizeof(qpic), 1, f) != 1)
	{
		fclose (f);
		return NULL;
	}
	qpic.width = LittleLong (qpic.width);
	qpic.height = LittleLong (qpic.height);

	pix = qpic.width*qpic.height;

	if (com_filesize != sizeof (qpic) + pix)
	{
		fclose (f);
		return NULL;
	}

	mark = Hunk_LowMark ();
	data = (byte *) Hunk_Alloc (pix); // QVR: was Hunk_AllocNoFill (zone.c's NoFill forms, the same, were removed)
	if (fread (data, 1, pix, f) != pix)
	{
		Hunk_FreeToLowMark (mark);
		fclose (f);
		return NULL;
	}
	fclose (f);

	*width = qpic.width;
	*height = qpic.height;

	return data;
}

//==============================================================================
//
//  STB_IMAGE_WRITE
//
//==============================================================================

// QVR BEGIN: Image_CopyFlipped is shared with Steam in image_pixels.c
// QVR END

/*
============
Image_WriteJPG -- writes using stb_image_write

returns true if successful
============
*/
qboolean Image_WriteJPG (const char *name, byte *data, int width, int height, int bpp, int quality, qboolean upsidedown)
{
	unsigned error;
	char	pathname[MAX_OSPATH];
	byte	*flipped;
	int	bytes_per_pixel;

	if (!(bpp == 32 || bpp == 24))
		Sys_Error ("bpp not 24 or 32");

	bytes_per_pixel = bpp / 8;

	q_snprintf (pathname, sizeof(pathname), "%s/%s", com_gamedir, name);

	if (!upsidedown)
	{
		flipped = Image_CopyFlipped (data, width, height, bpp);
		if (!flipped)
			return false;
	}
	else
		flipped = data;

	error = stbi_write_jpg (pathname, width, height, bytes_per_pixel, flipped, quality);
	if (!upsidedown)
		VR_HeapFree (flipped); // QVR: the counted heap (vr_alloccount.h)

	return (error != 0);
}

qboolean Image_WritePNG (const char *name, byte *data, int width, int height, int bpp, qboolean upsidedown)
{
	// QVR: the rest in Image_WritePNGPath (a full path, any thread)
	char	pathname[MAX_OSPATH];
// QVR BEGIN: Image_WritePNG to a full path, on any thread (screenshots written off the game's thread)

	q_snprintf (pathname, sizeof(pathname), "%s/%s", com_gamedir, name);
	return Image_WritePNGPath (pathname, data, width, height, bpp, upsidedown);
}

/*
============
Image_WritePNGPath -- QVR: Image_WritePNG to a full path; any thread (a screenshot is written on the game's
thread pool: vr/vr_voicenotes.cpp)
============
*/
qboolean Image_WritePNGPath (const char *pathname, byte *data, int width, int height, int bpp, qboolean upsidedown)
{
	unsigned error;
// QVR END
	byte	*flipped;
	unsigned char	*filters;
	unsigned char	*png;
	size_t		pngsize;
	LodePNGState	state;

	if (!(bpp == 32 || bpp == 24))
		Sys_Error("bpp not 24 or 32");

	// QVR: pathname is the caller's
	flipped = (!upsidedown)? Image_CopyFlipped (data, width, height, bpp) : data;
	filters = (unsigned char *) VR_HeapMalloc (height); // QVR: the counted heap (vr_alloccount.h)
	if (!filters || !flipped)
	{
		if (!upsidedown)
		  VR_HeapFree (flipped); // QVR: the counted heap (vr_alloccount.h)
		VR_HeapFree (filters);
		return false;
	}

// set some options for faster compression
	lodepng_state_init(&state);
	state.encoder.zlibsettings.use_lz77 = 0;
	state.encoder.auto_convert = 0;
	state.encoder.filter_strategy = LFS_PREDEFINED;
	memset(filters, 1, height); //use filter 1; see https://www.w3.org/TR/PNG-Filters.html
	state.encoder.predefined_filters = filters;

	if (bpp == 24)
	{
		state.info_raw.colortype = LCT_RGB;
		state.info_png.color.colortype = LCT_RGB;
	}
	else
	{
		state.info_raw.colortype = LCT_RGBA;
		state.info_png.color.colortype = LCT_RGBA;
	}

	error = lodepng_encode (&png, &pngsize, flipped, width, height, &state);
	if (error == 0)
		error = lodepng_save_file (png, pngsize, pathname);
#ifdef LODEPNG_COMPILE_ERROR_TEXT
	else if (VR_OnMainThread ()) Con_Printf("WritePNG: %s\n", lodepng_error_text (error)); // QVR: (the console is the main thread's)
#endif

	lodepng_state_cleanup (&state);
	lodepng_free (png); /* png was allocated by lodepng */
	VR_HeapFree (filters); // QVR: the counted heap (vr_alloccount.h)
	if (!upsidedown) {
	  VR_HeapFree (flipped); // QVR: the counted heap (vr_alloccount.h)
	}

	return (error == 0);
}
