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

#ifndef _QUAKE_DRAW_H
#define _QUAKE_DRAW_H

// QVR BEGIN: includes (includes rounds) and C linkage for the C++ files
#include "wad.h"
#include "screen.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

// draw.h -- these are the only functions outside the refresh allowed
// to touch the vid buffer

extern	qpic_t		*draw_disc;	// also used on sbar
extern	qboolean	custom_conchars;

extern	const vec3_t	rgb_black;
extern	const vec3_t	rgb_white;

#define CHARSIZE	8

void Draw_Init (void);
void Draw_Character (int x, int y, int num);
void Draw_CharacterEx (float x, float y, float dimx, float dimy, int num);
void Draw_Pic (int x, int y, qpic_t *pic);
void Draw_SubPic (float x, float y, float w, float h, qpic_t *pic, float s1, float t1, float s2, float t2, const float *rgb, float alpha);
struct gltexture_s; void Draw_TextureRect (float x, float y, float w, float h, struct gltexture_s *tex, float alpha); // QVR: a texture drawn whole (vr_gfx_gl.cpp draw2D::picture)
unsigned Draw_PicTexnum (qpic_t *pic, float *st); // QVR: a pic's GL texture and texture coordinates (s1 t1 s2 t2: vr_text3d.cpp's control icons)
void Draw_TransPicTranslate (int x, int y, qpic_t *pic, int top, int bottom); //johnfitz -- more parameters
void Draw_ConsoleBackground (void); //johnfitz -- removed parameter int lines
void Draw_TileClear (int x, int y, int w, int h);
void Draw_Fill (int x, int y, int w, int h, int c, float alpha); //johnfitz -- added alpha
void Draw_FillEx (float x, float y, float w, float h, const float *rgb, float alpha);
void Draw_FillQuad (const float *xy, const float *rgb, float alpha); // QVR: four corners (x, y each), in order round it
void Draw_PartialFadeScreen (float x0, float x1, float y0, float y1, float alpha);
extern float draw_textoutline; // QVR: 0..1, a dark outline round text (the menus over a see-through background)
void Draw_FadeScreen (float alpha);
void Draw_String (int x, int y, const char *str);
void Draw_StringEx (float x, float y, float dim, const char *str);
qpic_t *Draw_PicFromWad2 (const char *name, unsigned int texflags);
qpic_t *Draw_PicFromWad (const char *name);
qpic_t *Draw_CachePic (const char *path);
qpic_t *Draw_TryCachePic (const char *path, unsigned int texflags);
void Draw_Flush (void);
// QVR BEGIN: Vulkan: the window's pass for all that is drawn over it. Draw_Set2D opens it, unless a canvas is drawn into
void Draw_BeginWindow (void); // opened again as it was, without Draw_Set2D's fresh start
void Draw_EndWindow (void); // before a pass of another's in the window's stream, before a seat's view, at the frame's end
void Draw_Abort (void); // after R_AbortPasses
// QVR END
void Draw_NewGame (void);
float Draw_MenuStretch (void); // QVR: the menu canvas's y scale over its x scale (VR_MenuCanvas's row spacing; 1: none)
qboolean Draw_SetMenuRecolor (qboolean on); // QVR: the menus' browns turned red while on; returns whether it was
qboolean Draw_LoadImagePic (qpic_t *pic, const char *path, int *bounds); // QVR: a lasting, mipmapped pic of a 32-bit image file (Draw_PicBytes () bytes), and where it is not transparent

void Draw_SetClipRect (float x, float y, float width, float height);
void Draw_ResetClipping (void);

void Draw_GetCanvasTransform (canvastype canvas, drawtransform_t *transform);
void Draw_GetTransformBounds (const drawtransform_t *transform, float *left, float *top, float *right, float *bottom);

void Draw_SetCanvas (canvastype newcanvas); //johnfitz
void Draw_CanvasToPixels (float x, float y, float *px, float *py); // QVR: a spot of the canvas in effect, in the 2D pass's pixels (tests)
void Draw_SetCanvasColor (float r, float g, float b, float a);
void Draw_PushCanvasColor (float r, float g, float b, float a);
void Draw_PopCanvasColor (void);

// QVR BEGIN: C linkage for the C++ files
#ifdef __cplusplus
}
#endif
// QVR END
#endif	/* _QUAKE_DRAW_H */

