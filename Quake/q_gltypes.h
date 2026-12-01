/*
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/
#ifndef Q_GLTYPES_H
#define Q_GLTYPES_H
// QVR (build speed, includes-7): OpenGL's scalar types for headers that only store GL object names (gl_model.h:
// texture and buffer ids), without the GL API (q_gl.h: SDL_opengl.h and its glext, ~20 ms in each of the ~700 files
// that include gl_model.h through world.h and the VR headers). The same typedefs as every Khronos header (gl.h,
// glext.h, the GLES headers), so including q_gl.h before or after is fine. A file that calls GL includes q_gl.h.
typedef unsigned int GLenum;
typedef int          GLint;
typedef unsigned int GLuint;
typedef int          GLsizei;
#endif /* Q_GLTYPES_H */
