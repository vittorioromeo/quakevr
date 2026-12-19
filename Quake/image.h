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

#ifndef GL_IMAGE_H
#define GL_IMAGE_H

// QVR BEGIN: includes (includes rounds) and C linkage for the C++ files
#include "gl_texmgr.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

// QVR BEGIN: client image I/O, same declarations in C and C++
#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
#error "Image loading and encoding belong to the client"
#endif
// The caller frees the hunk after use.
byte *Image_LoadImage (const char *name, int *width, int *height, enum srcformat *fmt);
// QVR END

qboolean Image_WriteTGA (const char *name, byte *data, int width, int height, int bpp, qboolean upsidedown);
qboolean Image_WritePNG (const char *name, byte *data, int width, int height, int bpp, qboolean upsidedown);
qboolean Image_WritePNGPath (const char *pathname, byte *data, int width, int height, int bpp, qboolean upsidedown); // QVR: a full path, any thread
byte *Image_ZlibCompress (const byte *data, size_t size, size_t *outsize); // QVR: zlib (lodepng's), any thread; VR_HeapFree it; NULL: failed
qboolean Image_WriteJPG (const char *name, byte *data, int width, int height, int bpp, int quality, qboolean upsidedown);

// QVR BEGIN: C linkage for the C++ files
#ifdef __cplusplus
}
#endif
// QVR END
#endif	/* GL_IMAGE_H */

