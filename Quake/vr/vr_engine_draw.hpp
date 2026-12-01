// vr_engine_draw.hpp -- engine symbols of 2D drawing and the menu (gl_draw.c, gl_screen.c, menu.c) that no engine
// header declares (vr_engine.hpp's list, split so that a VR file includes only the part it uses;
// docs/vr-port/PORTING.md).

#pragma once

#include "q_types.h"
#include "cvar_type.h"
#include "q_defs.h"
#include "cvar.h"
#include "wad.h"
#include "gl_texmgr.h"
#include "Zancle/Base/SizeT.hpp"

extern "C"
{
    int        Draw_CachedPicsMax(void); // gl_draw.c
    extern int menu_numcachepics;        // gl_draw.c
    // num_temp_entities: client.h's (the current seat's)						// cl_tent.c
    extern qboolean     scr_drawloading;                                           // gl_screen.c
    extern qboolean     scr_drawdialog;                                            // gl_screen.c
    extern cvar_t       crosshair;                                                 // gl_screen.c
    extern gltexture_t* char_texture;                                              // gl_draw.c
    void                M_DrawSlider(int x, int y, float range, const char* desc); // menu.c
    void                M_DrawArrowCursor(int cx, int cy);                         // menu.c
    za::SizeT           Draw_PicBytes(void); // gl_draw.c: the bytes a pic made by Draw_ReplacePic takes
    void Draw_ReplacePic(qpic_t* pic, const char* name, int width, int height, byte* data); // gl_draw.c: a lasting pic of 8-bit data
    void Draw_ReplacePicRGBA(
        qpic_t*         pic,
        const char*     name,
        int             width,
        int             height,
        int             texwidth,
        int             texheight,
        const unsigned* data,
        qboolean        smooth); // gl_draw.c: the same of RGBA texels (texwidth x texheight drawn width x height)
}
