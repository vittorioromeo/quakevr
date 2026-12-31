// stb_vorbis.c -- stb_vorbis (external/stb_vorbis, unmodified) reading its track through the engine's FS_*
// (common.h), which stop at the file's end inside its PAK: with stdio's own calls it ran on into whatever lies behind
// the track. snd_vorbis.c takes its declarations with the same FILE.
// The file's name is the vendored one's: the Quest's profile (Android/quakevr.profdata) keeps a static function under the
// name of the file it is compiled in, and the decoder's are all static.

// (the headers stb_vorbis.c includes, before its file calls are mapped; its malloc.h and alloca.h name none of them)
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

// (stdio's count: a whole item or none; FS_fread counts a part of one too)
static size_t readItems(void* to, size_t size, size_t count, fshandle_t* f)
{
    return size ? FS_fread(to, 1, size * count, f) / size : 0;
}

#undef fgetc
#undef fread
#undef fseek
#undef ftell
#undef fclose
#undef fopen
#undef fopen_s
#define FILE                    fshandle_t
#define fgetc                   FS_fgetc
#define fread                   readItems
#define fseek                   FS_fseek
#define ftell                   FS_ftell
#define fclose                  FS_fclose
#define fopen(name, mode)       NULL // (stb_vorbis_open_filename: unused, the engine opens its files)
#define fopen_s(to, name, mode) 1

#include "external/stb_vorbis/stb_vorbis.c"
