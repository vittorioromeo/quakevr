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

// CPU pixel rows shared by the Steam integration and the renderer.
#include "image_pixels.h"
#include "vr/vr_alloccount.h"
#include <stdint.h>
#include <string.h>

byte *Image_CopyFlipped (const void *src, int width, int height, int bpp)
{
	size_t rowsize;
	byte *flipped;
	const byte *data = (const byte *)src;

	if (!data || width <= 0 || height <= 0 || bpp <= 0 || bpp % 8 != 0 ||
		(size_t)width > SIZE_MAX / (bpp / 8))
		return NULL;
	rowsize = (size_t)width * (bpp / 8);
	if ((size_t)height > SIZE_MAX / rowsize)
		return NULL;
	flipped = (byte *)VR_HeapMalloc ((size_t)height * rowsize);
	if (flipped)
		for (int y = 0; y < height; ++y)
			memcpy (flipped + y * rowsize, data + (height - 1 - y) * rowsize, rowsize);
	return flipped;
}
