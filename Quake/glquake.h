/*
Copyright (C) 1996-2001 Id Software, Inc.
Copyright (C) 2002-2009 John Fitzgibbons and others
Copyright (C) 2007-2008 Kristian Duske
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

#ifndef GLQUAKE_H
#define GLQUAKE_H

// QVR BEGIN: includes (includes rounds) and C linkage for the C++ files
#include "q_defs.h"
#include "cvar.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"

#ifdef __cplusplus
extern "C" {
#endif
// QVR END

void GL_BeginRendering (int *x, int *y, int *width, int *height);
void GL_EndRendering (void);
void GL_Set2D (void);

extern	int glx, gly, glwidth, glheight;

// r_local.h -- private refresh defs

// QVR: the legacy alias model size and skin limits are private to gl_model.c.
#define BACKFACE_EPSILON	0.01

extern vec3_t *r_pointfile;

void R_TimeRefresh_f (void);
void R_ReadPointFile_f (void);
texture_t *R_TextureAnimation (texture_t *base, int frame);

typedef enum {
	pt_static, pt_grav, pt_slowgrav, pt_fire, pt_explode, pt_explode2, pt_blob, pt_blob2
} ptype_t;

// !!! if this is changed, it must be changed in d_ifacea.h too !!!
typedef struct particle_s
{
// driver-usable fields
	vec3_t		org;
	byte		color;
// drivers never touch the following fields
	byte		type;
	float		spawn;
	float		die;
	vec3_t		vel;
	float		ramp;
} particle_t;


//====================================================

extern	int		r_visframecount;	// ??? what difs?
extern	int		r_framecount;
extern	mplane_t	frustum[4];

extern	qboolean use_simd;

//
// view origin
//
extern	vec3_t	vup;
extern	vec3_t	vpn;
extern	vec3_t	vright;
extern	vec3_t	r_origin;

//
// screen size info
//
extern	refdef_t	r_refdef;
extern	mleaf_t		*r_viewleaf, *r_oldviewleaf;
extern	int		d_lightstylevalue[256];	// 8.8 fraction of base light value

extern	cvar_t	r_norefresh;
extern	cvar_t	r_drawentities;
extern	cvar_t	r_drawworld;
extern	cvar_t	r_drawviewmodel;
extern	cvar_t	r_speeds;
extern	cvar_t	r_pos;
extern	cvar_t	r_waterwarp;
extern	cvar_t	r_fullbright;
extern	cvar_t	r_lightmap;
extern	cvar_t	r_wateralpha;
extern	cvar_t	r_lavaalpha;
extern	cvar_t	r_telealpha;
extern	cvar_t	r_slimealpha;
extern	cvar_t	r_litwater;
extern	cvar_t	r_dynamic;
// QVR BEGIN: r_perf_off has 30 bits, more than its float value holds exactly; release builds compile the A/B switches out
#ifdef QVR_RELEASE
#define r_perf_mask 0
#else
extern int r_perf_mask;
void R_PerfMaskChanged (cvar_t *var);
#endif
// QVR END
extern	cvar_t	r_perf_off; // QVR (questopt5-7: the renderer's speed-ups off by bit, for A/B; gl_rmain.c)
void R_AliasPosedBoxInfo_f (void); // QVR (questopt5-10: r_alias_posed_box_info; r_alias.c)
extern	cvar_t	r_novis;

extern	cvar_t	r_oit;
extern	cvar_t	r_alphasort;

extern	cvar_t	gl_clear;
extern	cvar_t	gl_polyblend;
extern	cvar_t	gl_nocolors;
extern	cvar_t	gl_finish;

extern	cvar_t	gl_playermip;

extern int		gl_stencilbits;
extern	qboolean	gl_buffer_storage_able;
extern	qboolean	gl_multi_bind_able;
extern	qboolean	gl_bindless_able;
extern	qboolean	gl_clipcontrol_able;
extern	int		gl_viewport_layer_able; // QVR: gl_ViewportIndex from a vertex shader: 0 no, 1 ARB_shader_viewport_layer_array, 2 AMD_vertex_shader_viewport_index, 3 NV_viewport_array2
extern	qboolean	gl_parallel_compile_able; // QVR: GL_KHR_parallel_shader_compile (or ARB's): GL_CreateShaders reads every status at its end

extern	const char	*gl_vendor;
extern	const char	*gl_renderer;
extern	const char	*gl_version;

//==============================================================================

#define QGL_CORE_FUNCTIONS(x)\
	x(void,			DrawArraysInstanced, (GLenum mode, GLint first, GLsizei count, GLsizei primcount))\
	x(void,			DrawElementsInstanced, (GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount))\
	x(void,			DrawElementsInstancedBaseVertex, (GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex)) /* QVR: the alias mesh pools' batches (r_alias.c, questopt5-12) */ \
	x(void,			VertexAttribDivisor, (GLuint index, GLuint divisor))\
	x(void,			DrawElementsIndirect, (GLenum mode, GLenum type, const void *indirect))\
	x(void,			MultiDrawElementsIndirect, (GLenum mode, GLenum type, const void *indirect, GLsizei drawcount, GLsizei stride))\
	x(void,			ViewportIndexedf, (GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h)) /* QVR: the shadow atlas's faces drawn at once (vr/vr_lighting.cpp) */ \
	x(void,			GenBuffers, (GLsizei n, GLuint *buffers))\
	x(void,			DeleteBuffers, (GLsizei n, const GLuint *buffers))\
	x(void,			BindBuffer, (GLenum target, GLuint buffer))\
	x(void,			BindBufferRange, (GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size))\
	x(void,			BufferData, (GLenum target, GLsizeiptr size, const GLvoid *data, GLenum usage))\
	x(void,			BufferSubData, (GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid *data))\
	x(GLvoid*,		MapBuffer, (GLenum target, GLenum access))\
	x(GLboolean,	UnmapBuffer, (GLenum target))\
	x(void*,		MapBufferRange, (GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access))\
	x(void,			FlushMappedBufferRange, (GLenum target, GLintptr offset, GLsizeiptr length))\
	x(void,			CopyBufferSubData, (GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size)) /* QVR (geomodquest3): GL_WriteBufferRange's staging copy */\
	x(void,			BlendEquation, (GLenum mode)) /* QVR */\
	x(void,			FramebufferTextureLayer, (GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer))\
	x(GLsync,		FenceSync, (GLenum condition, GLbitfield flags))\
	x(void,			DeleteSync, (GLsync sync))\
	x(GLenum,		ClientWaitSync, (GLsync sync, GLbitfield flags, GLuint64 timeout))\
	x(void,			WaitSync, (GLsync sync, GLbitfield flags, GLuint64 timeout))\
	x(GLuint,		CreateProgram, (void))\
	x(void,			DeleteProgram, (GLuint program))\
	x(void,			GetProgramiv, (GLuint program, GLenum pname, GLint *params))\
	x(void,			UseProgram, (GLuint program))\
	x(void,			LinkProgram, (GLuint program))\
	x(void,			ProgramBinary, (GLuint program, GLenum binaryFormat, const void *binary, GLsizei length)) /* QVR: the program cache (GL 4.1, GL ES 3.0) */\
	x(void,			GetProgramBinary, (GLuint program, GLsizei bufSize, GLsizei *length, GLenum *binaryFormat, void *binary)) /* QVR */\
	x(void,			ProgramParameteri, (GLuint program, GLenum pname, GLint value)) /* QVR */\
	x(void,			GetProgramInfoLog, (GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog))\
	x(GLuint,		CreateShader, (GLenum type))\
	x(void,			DeleteShader, (GLuint shader))\
	x(void,			ShaderSource, (GLuint shader, GLsizei count, const GLchar* const *string, const GLint *length))\
	x(void,			CompileShader, (GLuint shader))\
	x(void,			GetShaderInfoLog, (GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog))\
	x(void,			GetShaderiv, (GLuint shader, GLenum pname, GLint *params))\
	x(void,			AttachShader, (GLuint program, GLuint shader))\
	x(void,			DetachShader, (GLuint program, GLuint shader))\
	x(void,			BindAttribLocation, (GLuint program, GLuint index, const GLchar *name))\
	x(void,			BindVertexArray, (GLuint array))\
	x(void,			GenVertexArrays, (GLsizei n, GLuint *arrays))\
	x(void,			DeleteVertexArrays, (GLsizei n, const GLuint *arrays))\
	x(void,			EnableVertexAttribArray, (GLuint index))\
	x(void,			DisableVertexAttribArray, (GLuint index))\
	x(void,			VertexAttribPointer, (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid *pointer))\
	x(void,			VertexAttribIPointer, (GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid *pointer))\
	x(GLint,		GetUniformLocation, (GLuint program, const GLchar *name))\
	x(void,			GetActiveUniform, (GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name))\
	x(void,			Uniform1i, (GLint location, GLint v0))\
	x(void,			Uniform1f, (GLint location, GLfloat v0))\
	x(void,			Uniform2f, (GLint location, GLfloat v0, GLfloat v1))\
	x(void,			Uniform3f, (GLint location, GLfloat v0, GLfloat v1, GLfloat v2))\
	x(void,			Uniform4f, (GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3))\
	x(void,			Uniform3fv, (GLint location, GLsizei count, const GLfloat *value))\
	x(void,			Uniform4fv, (GLint location, GLsizei count, const GLfloat *value))\
	x(void,			UniformMatrix4fv, (GLint location, GLsizei count, GLboolean transpose, const GLfloat *value))\
	x(void,			ActiveTexture, (GLenum texture))\
	x(void,			GenerateMipmap, (GLenum target))\
	x(void,			BindFramebuffer, (GLenum target, GLuint framebuffer))\
	x(void,			GenFramebuffers, (GLsizei n, GLuint *framebuffers))\
	x(void,			DeleteFramebuffers, (GLsizei n, const GLuint *framebuffers))\
	x(void,			FramebufferTexture2D, (GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level))\
	x(GLenum,		CheckFramebufferStatus, (GLenum target))\
	x(void,			BlitFramebuffer, (GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter))\
	x(void,			InvalidateFramebuffer, (GLenum target, GLsizei numAttachments, const GLenum *attachments)) /* QVR: GL 4.3, ES 3.0: a tiler's stores cut (vr_gl_invalidate) */\
	x(void,			DrawBuffers, (GLsizei n, const GLenum *bufs))\
	x(void,			ClearDepthf, (GLfloat d)) /* QVR: the float forms, ES's only ones (QUEST_OPTIMISATIONS.md) */\
	x(void,			DepthRangef, (GLfloat n, GLfloat f))\
	x(void,			ClearBufferfv, (GLenum buffer, GLint drawbuffer, const GLfloat *value))\
	x(void,			BlendFunci, (GLuint buf, GLenum sfactor, GLenum dfactor))\
	x(void,			DebugMessageCallback, (GLDEBUGPROC callback, const void *userParam))\
	x(void,			DebugMessageInsert, (GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *buf)) /* QVR: diagnostics mode's marker message (gl_vidsdl.c) */ \
	x(void,			ObjectLabel, (GLenum identifier, GLuint name, GLsizei length, const GLchar *label))\
	x(void,			PushDebugGroup, (GLenum source, GLuint id, GLsizei length, const char * message))\
	x(void,			PopDebugGroup, (void))\
	x(const GLubyte*,GetStringi, (GLenum name, GLuint index))\
	x(void,			TexStorage2D, (GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height))\
	x(void,			TexStorage3D, (GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth))\
	x(void,			TexStorage2DMultisample, (GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations))\
	x(void,			MinSampleShading, (GLfloat value))\
	x(void,			TexImage3D, (GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const GLvoid *pixels))\
	x(void,			TexSubImage3D, (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const GLvoid *pixels))\
	x(void,			BindImageTexture, (GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format))\
	x(void,			MemoryBarrier, (GLbitfield barriers))\
	x(void,			DispatchCompute, (GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z))\
	x(void,			GenSamplers, (GLsizei n, GLuint *samplers))\
	x(void,			DeleteSamplers, (GLsizei n, const GLuint *samplers))\
	x(void,			SamplerParameteri, (GLuint sampler, GLenum pname, GLint param))\
	x(void,			SamplerParameterf, (GLuint sampler, GLenum pname, GLfloat param))\
	x(void,			BindSampler, (GLuint unit, GLuint sampler))\
	x(void,			GenQueries, (GLsizei n, GLuint *ids))\
	x(void,			DeleteQueries, (GLsizei n, const GLuint *ids))\
	x(void,			BeginQuery, (GLenum target, GLuint id))\
	x(void,			EndQuery, (GLenum target))\
	x(void,			GetQueryiv, (GLenum target, GLenum pname, GLint *params))\
	x(void,			GetQueryObjectiv, (GLuint id, GLenum pname, GLint *params))\
	x(void,			GetQueryObjectuiv, (GLuint id, GLenum pname, GLuint *params))\
	x(void,			QueryCounter, (GLuint id, GLenum target))\
	x(void,			GetQueryObjecti64v, (GLuint id, GLenum pname, GLint64 *params))\
	x(void,			GetQueryObjectui64v, (GLuint id, GLenum pname, GLuint64 *params))\

#define QGL_ARB_buffer_storage_FUNCTIONS(x)\
	x(void,			BufferStorage, (GLenum target, GLsizeiptr size, const void *data, GLbitfield flags))\

#define QGL_ARB_multi_bind_FUNCTIONS(x)\
	x(void,			BindBuffersRange, (GLenum target, GLuint first, GLsizei count, const GLuint *buffers, const GLintptr *offsets, const GLsizeiptr *sizes))\
	x(void,			BindTextures, (GLuint first, GLsizei count, const GLuint *textures))\
	x(void,			BindSamplers, (GLuint first, GLsizei count, const GLuint *samplers))\
	x(void,			BindImageTextures, (GLuint first, GLsizei count, const GLuint *textures))\

#define QGL_ARB_bindless_texture_FUNCTIONS(x)\
	x(GLuint64,		GetTextureHandleARB, (GLuint texture))\
	x(GLuint64,		GetTextureSamplerHandleARB, (GLuint texture, GLuint sampler))\
	x(void,			MakeTextureHandleResidentARB, (GLuint64 handle))\
	x(void,			MakeTextureHandleNonResidentARB, (GLuint64 handle))\

#define QGL_ARB_clip_control_FUNCTIONS(x)\
	x(void,			ClipControl, (GLenum origin, GLenum depth))\

#define GL_ZERO_TO_ONE		0x935F

// QVR BEGIN: GL constants the program cache needs (gl_shaders.c; GL 4.1, GL ES 3.0)
#ifndef GL_PROGRAM_BINARY_LENGTH // QVR: the program cache (gl_shaders.c; GL 4.1, GL ES 3.0)
#define GL_PROGRAM_BINARY_LENGTH			0x8741
#endif
#ifndef GL_PROGRAM_BINARY_RETRIEVABLE_HINT
#define GL_PROGRAM_BINARY_RETRIEVABLE_HINT	0x8257
#endif

// QVR END
#define QGL_ALL_FUNCTIONS(x)\
	QGL_CORE_FUNCTIONS(x)\
	QGL_ARB_buffer_storage_FUNCTIONS(x)\
	QGL_ARB_multi_bind_FUNCTIONS(x)\
	QGL_ARB_bindless_texture_FUNCTIONS(x)\
	QGL_ARB_clip_control_FUNCTIONS(x)\

#define QGL_DECLARE_FUNC(ret, name, args) extern ret (APIENTRYP GL_##name##Func) args;
QGL_ALL_FUNCTIONS(QGL_DECLARE_FUNC)
#undef QGL_DECLARE_FUNC

// QVR BEGIN: the framebuffer bindings as the engine set them (GL_BindFramebufferFunc, wrapped at GL_Init): read back with a
// glGet, NVIDIA's threaded driver waits for its thread (0.2-0.3 ms an eye, VR_RenderView's late acquire).
GLuint GL_BoundDrawFramebuffer (void);
GLuint GL_BoundReadFramebuffer (void);
void GL_CheckBoundFramebuffers (const char *where); // vr_debug_glstate: the shadow against GL, a mismatch printed
// QVR END

void GL_BeginGroup (const char *name);
void GL_EndGroup (void);
void GL_LabelNewFramebuffer (GLuint fbo, const char *name); // QVR: a just-made framebuffer's debug label

//==============================================================================

// Note: in order to simplify state management we impose a few restrictions:
// - if a shader uses N vertex attributes their indices must be [0..N-1]
// - instanced vertex attributes, if any, must come first

// Total number of vertex attributes used (instanced + non-instanced)
#define GLS_ATTRIBS(n)				((n) << GLS_ATTRIBS_SHIFT)

// Number of instanced vertex attributes used
#define GLS_INSTANCED_ATTRIBS(n)	((n) << GLS_INSTANCED_ATTRIBS_SHIFT)

typedef enum {
	GLS_NO_ZTEST				= 1 << 0,
	GLS_NO_ZWRITE				= 1 << 1,

	GLS_BLEND_OPAQUE			= 0 << 2,
	GLS_BLEND_ALPHA				= 1 << 2,
	GLS_BLEND_ALPHA_OIT			= 2 << 2,
	GLS_BLEND_MULTIPLY			= 3 << 2,
	GLS_MASK_BLEND				= 3 << 2,

	GLS_CULL_BACK				= 0 << 4,
	GLS_CULL_NONE				= 1 << 4,
	GLS_CULL_FRONT				= 2 << 4,
	GLS_MASK_CULL				= 3 << 4,

	GLS_ATTRIBS_BITS			= 3,
	GLS_ATTRIBS_SHIFT			= 6,
	GLS_ATTRIBS_MAXCOUNT		= (1 << GLS_ATTRIBS_BITS) - 1,
	GLS_MASK_ATTRIBS			= GLS_ATTRIBS_MAXCOUNT << GLS_ATTRIBS_SHIFT,

	GLS_INSTANCED_ATTRIBS_SHIFT	= GLS_ATTRIBS_SHIFT + GLS_ATTRIBS_BITS,
	GLS_MASK_INSTANCED_ATTRIBS	= GLS_ATTRIBS_MAXCOUNT << GLS_INSTANCED_ATTRIBS_SHIFT,

	GLS_DEFAULT_STATE			= GLS_BLEND_OPAQUE | GLS_CULL_BACK | GLS_ATTRIBS (1),
} glstatebits_t;

extern unsigned glstate;
void GL_SetState (unsigned mask);
void GL_ResetState (void);
void GL_SampleShading (qboolean on); // QVR: GL_SAMPLE_SHADING (vr_gl_sample_shading)

extern GLint ssbo_align; // SSBO alignment - 1
extern GLint ubo_align; // UBO alignment - 1

static inline size_t GL_AlignSSBO (size_t ofs) { return (ofs + ssbo_align) & ~ssbo_align; }
static inline size_t GL_AlignUBO (size_t ofs) { return (ofs + ubo_align) & ~ubo_align; }

//johnfitz -- anisotropic filtering
#define	GL_TEXTURE_MAX_ANISOTROPY_EXT		0x84FE
#define	GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT	0x84FF
extern	float		gl_max_anisotropy;
extern	qboolean	gl_anisotropy_able;

//johnfitz -- polygon offset
#define OFFSET_BMODEL 1
#define OFFSET_NONE 0
#define OFFSET_DECAL -1
#define OFFSET_FOG -2
#define OFFSET_SHOWTRIS -3
void GL_PolygonOffset (int);

typedef enum
{
	ZRANGE_FULL,
	ZRANGE_VIEWMODEL,
	ZRANGE_NEAR,
} zrange_t;
void GL_DepthRange (zrange_t range);

typedef enum
{
	ALPHAMODE_BASIC,
	ALPHAMODE_SORTED,
	ALPHAMODE_OIT,

	ALPHAMODE_COUNT
} alphamode_t;

alphamode_t R_GetAlphaMode (void);
alphamode_t R_GetEffectiveAlphaMode (void);
void R_PrepareOITDraw (int site); // QVR: before a draw into the OIT targets (site: 1 alias, 2 particles, 3 brush, 4 liquids): their clear at the view's first
void R_OITStats (void); // QVR: vr_oit_stats: since the last time, the views with the OIT pass and those that drew into it
void R_SetAlphaMode (alphamode_t mode);

//johnfitz -- rendering statistics
extern int rs_brushpolys, rs_aliaspolys, rs_skypolys;
extern int rs_dynamiclightmaps, rs_brushpasses, rs_aliaspasses, rs_skypasses;

#include "q_devstats.h" // QVR: also used by the server for packet stats

//johnfitz -- moved here from r_brush.c
extern int lightmap_bytes; // QVR

#define LMBLOCK_WIDTH	256	//FIXME: make dynamic. if we have a decent card there's no real reason not to use 4k or 16k (assuming there's no lightstyles/dynamics that need uploading...)
#define LMBLOCK_HEIGHT	256 //Alternatively, use texture arrays, which would avoid the need to switch textures as often.

typedef struct lightmap_s
{
	int			xofs;
	int			yofs;
} lightmap_t;
extern lightmap_t *lightmaps;
extern int lightmap_count;	//allocated lightmaps

extern qboolean r_fullbright_cheatsafe, r_lightmap_cheatsafe, r_drawworld_cheatsafe; //johnfitz

extern float	map_wateralpha, map_lavaalpha, map_telealpha, map_slimealpha; //ericw
extern float	map_fallbackalpha; //spike -- because we might want r_wateralpha to apply to teleporters while water itself wasn't watervised

// QVR: vertex normals live in gl_model.h for use by model builders on both sides.

//johnfitz -- fog functions called from outside gl_fog.c
void Fog_ParseServerMessage (void);
float *Fog_GetColor (void);
float Fog_GetDensity (void);
void Fog_EnableGFog (void);
void Fog_DisableGFog (void);
void Fog_SetupFrame (void);
void Fog_NewMap (void);
void Fog_Init (void);

extern float r_matview[16];
extern float r_matproj[16];
extern float r_matviewproj[16];

void R_NewGame (void);
void R_FreePlayerTextures (void); // QVR: the players' coloured skins freed (a campaign switch)

#define LIGHT_TILES_X			32
#define LIGHT_TILES_Y			16
#define LIGHT_TILES_Z			32

typedef struct gpulight_s {
	float	pos[3];
	float	radius;
	float	color[3];
	float	minlight;
	// QVR BEGIN: the VR lights' shadow, spot and portal gate fields (vr/vr_lighting.cpp)
	float	shadow[4];	// QVR: xy its faces' origin in the shadow atlas (texels), z face size (0: no shadow), w kind (vr/vr_lighting.cpp)
	float	shadow2[4];	// QVR: map lights: xy faces' origin in the static atlas, z "light", w "wait"; spot lights with a shadow: x the tan of its tile's half angle
	float	spot[4];	// QVR: spot lights: xyz the direction / (cos inner - cos outer), w cos inner / (cos inner - cos outer); zero: a point light
	float gateplane[4], gatelo[4], gatehi[4], gateinverse[3][4], gateshadow[4]; // QVR: a single portal traversal
	// QVR END
} gpulight_t;

#define QVR_MARK_STILL 0x7fffffffu // QVR: the cull's leaf of a still brush model's faces: none, tested in every view (quest90, r_brush.c)
#define QVR_WORLD_LIT_SPHERES 16 // QVR: the lights the world's cull splits the lit surfaces by, at most (C4v; more: no split)

typedef struct gpulightbuffer_s {
	float		lightstyles[MAX_LIGHTSTYLES];
	gpulight_t	lights[MAX_DLIGHTS];
} gpulightbuffer_t;

typedef struct gpuframedata_s {
	float	viewproj[16];
	float	fogdata[4];
	float	skyfogdata[4];
	vec3_t	winddir;
	float	windphase;
	float	screendither;
	float	texturedither;
	float	shadowbias;		// QVR: vr/vr_lighting.cpp
	float	dlightangle;	// QVR
	vec3_t	eyepos;
	float	time;
	float	zlogscale;
	float	zlogbias;
	int		numlights;
	// QVR BEGIN: the VR shading's frame data: light contrast, parallax, liquids, blood (vr/vr_water.cpp)
	int		shadowflags;	// QVR
	float	lighttweak[4];	// QVR: lightmap contrast, its pivot (vr_light_contrast), specular intensity, normal map strength
	float	parallax[4];	// QVR: parallax mapping (vr_parallax): depth in units (0 off), distance it ends at, steps; specular anti-aliasing (vr_specular_aa)
	float	parallax2[4];	// QVR: ... the hit's refining steps (vr_parallax_refine), the cosines its grazing fade starts and ends at (vr_parallax_grazing; 0 0: none), 1: the hits' depth written (vr_parallax_depth_write)
	float	water[4];		// QVR: liquids (vr/vr_water.cpp): waves, fresnel, refraction, glints
	float	water2[4];		// QVR: lava glow, caustics, the eye in a liquid, unused
	float	causticsorigin[4];	// QVR: the liquid volume's origin (xyz)
	float	causticsscale[4];	// QVR: one over its size (xyz); w 1: the scene's distances to refract by
	float	detail[4];			// QVR: detail textures (vr/vr_detail.cpp): strength (0 off), fade start, fade end, fine octave's scale
	float	scenetone[4];		// QVR: the brightest the world and models write (1: Quake's clamp; vr/vr_tonemap.cpp), the force grab glow's colour (vr/vr_fgfx.cpp)
	float	water3[4];		// QVR: shoreline foam (vr/vr_water.cpp: vr_water_foam, 0 off), the ripples' slopes in the shading (vr_water_ripple_normal); zw your own wounds' relief, burns' and blood's (vr/vr_wounds.cpp)
	float	retrolight[6][4];	// QVR: retro lighting (vr/vr_retrolight.cpp, VR_RetroLightFrameData; all 0: off)
	float	ripple[4];			// QVR: splash ripples (vr/vr_water.cpp: vr_water_ripples): how many, their speed, wave number, the share in the geometry
	float	rippleat[32][4];	// QVR: ... each's centre (xy), surface height (z), age in seconds (w)
	float	rippleamp[8][4];	// QVR: ... each's height now, in units
	float	decalclock[4];	// QVR: the decals on the world (vr/vr_decals.cpp: VR_DecalsFrame): now on their clock, vr_decal_life, on
	float	watercube[4];		// QVR: water reflections (vr/vr_envmap.cpp: vr_water_reflections): the water cube's centre (xyz), strength (w, 0 off)
	float	watercube2[4];		// QVR: ... the height of the surface it is for, how far from its centre it fades out, its sharpest mip level read, its last
	float	portalplane[8][4];		// QVR: teleporters (vr/vr_portals.cpp: vr_portals): the side shown in this view, its plane (normal, distance)
	float	portalmin[8][4];		// QVR: ... its box (xyz), how much of the view through it is shown (w, 0 none)
	float	portalmax[8][4];		// QVR: ... its box (xyz)
	float	portaluv[4]; // QVR: scene viewport pixels to portal composite pixels
	float	teleportlook[4]; // QVR: starry surface size and opacity
	float	ambient[4];		// QVR: the baked light's own fill light (vr_ambient_light): x is the share of Quake's full light added to the lightmap before its contrast (vr/vr_lighting.cpp, vr/vr_glsl.h)
	float	permdecals[4];	// QVR: the permanent decals' layer (vr/vr_permdecals.cpp: VR_PermDecalsFrame): on, slots a row, one over the atlas's side
	float	parallax3[4];	// QVR: parallax mapping, more: where the surface's polygon sits in the relief (0 its top, 1 its bottom: the world's); [1] the depth write's split, unused
	float	decalcarve[4];	// QVR: the carved decals (vr/vr_decals.cpp: VR_DecalCarveFrame): the depth's multiplier (0 off), the rim's, the most steps, flat past this far
	float	foam[3][4];		// QVR: the shoreline foam's look, each liquid's (vr/vr_water.cpp foamLook: 0 water, 1 lava, 2 slime): opacity (0 off), frequency, strength, unused
	float	foamcolor[3][4];	// QVR: ... its colour (rgb); the w's: the moon's direction (vr_water.cpp moonGlint)
	float	foambreath[3][4];	// QVR: ... its breathing: how much, how fast, how unevenly, unused
	float	bloodinfo[4];	// QVR: blood in the liquids (vr/vr_water.cpp: vr_water_blood): how many clouds; how much the marks' blood follows the relief (VR_BloodReliefFrame); unused
	float	bloodat[16][4];	// QVR: ... each's centre (xy), surface height (z), radius now (w)
	float	bloodamp[4][4];	// QVR: ... each's strength now
	float	sceneviewport[4];	// QVR: the scene's viewport in its targets' pixels (R_SceneViewport; vr/vr_water.cpp VR_WaterView): the refraction's and the scene distances' reads kept in it
	float	lightmapscale[4];	// QVR (brushgrow): the world vertices' lightmap coordinates' scale to the texture now (R_LightmapVScale: y, after a growth in place), unused zw
	float	carvelook[8][4];	// QVR: carvetex (8: QVR_GEOMOD_LOOKS, asserted in R_SetupView), the carved insides' tuned looks (vr/vr_geomod_rock.cpp VR_GeomodLooksFrame): saturation, colour scale, colour offset, uv scale; a call's QVR_CF_LOOK names its row
	float	gatepicture[3][4];	// QVR: the hub gate's picture (vr/vr_gatepicture.cpp): its eye (xyz), how much of it shows (w, 0 none); the gate's box
	float	wind[6][4];	// QVR: the map's gusts of wind (vr/vr_wind.cpp VR_WindFrame), the grass's, the moss's, the boughs', the dust's
	float	flash[3][4];	// QVR: lightning (vr/vr_lightning.cpp VR_LightningFrame; all 0: none alight)
	float	bolt[31][4];	// QVR: ... its bolt's pieces (QVR_BOLT_SEGMENTS, asserted in R_UploadFrameData)
	float	bloodsheen[4];	// QVR: wet/glossy blood decal sheen (vr/vr_decals.cpp VR_BloodSheenFrame): min, max, dry seconds, enabled
	// QVR END
} gpuframedata_t;

// QVR BEGIN: normal maps for the VR lighting (gl_texmgr.c, vr/vr_extmaps.cpp)
struct gltexture_s *TexMgr_ShareNormalMap (struct gltexture_s *base, const char *name, int kind); // QVR: an authored file's texture already made for another skin
struct gltexture_s *TexMgr_NormalMap (struct gltexture_s *glt); // its normal map, or a flat one
struct gltexture_s *TexMgr_LoadExtNormalMap (struct gltexture_s *base, const char *name, int width, int height, byte *data,
	int worldwidth); // QVR: an external pack's normal map for base (vr/vr_extmaps.cpp), not made its own; data NULL: only one already made
qboolean TexMgr_IndexedSmooth (void); // Quake's own textures filtered smoothly (only then do they get heights)
void TexMgr_PuddleLevels_f (void); // QVR: vr_weather_grounds
qboolean TexMgr_NormalMapWaterOnly (const struct gltexture_s *nm); // QVR: its heights are only for the wet ground's water (VR_PuddleHeights)
int TexMgr_HeightSlot (const struct gltexture_s *nm); // QVR: CPU relief cache
void TexMgr_ReadHeights (struct gltexture_s *nm);
const float *TexMgr_PuddleLevels (const struct gltexture_s *nm); // QVR: the water's levels on a world normal map (VR_PuddleLevels)
int TexMgr_NormalMapGenerated (const struct gltexture_s *nm); // QVR: a normal map's verified generated components (vr/vr_pbr.cpp: 1 normal, 2 height), resolved when it was made

// QVR END
extern gpulightbuffer_t r_lightbuffer;
extern gpuframedata_t r_framedata;

void R_AnimateLight (void);
struct r_view_s;
void R_MarkSurfaces (const struct r_view_s *v); // QVR: the view: its eyes, its frustum
// QVR BEGIN: the world's cull and lit splits for the VR lights and the ES profile
const byte *R_ViewVis (void); // QVR: the PVS R_MarkSurfaces chose for the view (VR_WorldLightsCheck)
void R_MarkSurfacesLate (void); // QVR: the world split by the lights that reach it, after R_PushDlights (C4v: the split by surface)
int R_RuntimeVertexCmd (int cmd); // QVR (geomodbatch): the command a runtime brush command's vertices name (-1: none; r_brush.c)
void R_WorldLitLeavesBuild (void); // QVR: the world leaves' boxes for the split's lit commands (C4w, r_world.c)
// QVR END
qboolean R_CullBox (vec3_t emins, vec3_t emaxs);
qboolean R_CullBoxPlanes (const mplane_t *planes, vec3_t emins, vec3_t emaxs); // QVR: shadow faces
qboolean R_CullModelForEntity (entity_t *e);
// QVR: R_EntityMatrix moved to mathlib.h
// QVR BEGIN: drawn-move debugging and continuous move lerps (vr_stealth.cpp)
int VR_DebugDrawnOn (void); // QVR: vr_debug_drawn_moves set: some models' drawn moves are logged (vr_stealth.cpp)
void VR_DebugDrawnRestart (const entity_t *e, int moved); // QVR: a new move lerp starts (moved: its origin changed, not only its angles)
void VR_DebugDrawnMove (const entity_t *e, const float *drawn, float yaw); // QVR: where it is drawn this frame, its way
int VR_DebugLiftOn (void); // QVR: vr_debug_lift: riders sinking into a moving lift measured (vr_stealth.cpp)
void VR_DebugLiftDrawn (const entity_t *e, const float *drawn); // QVR: a model drawn this frame, where (a monster on a lift)
float VR_ViewLiftRise (float rise, float frametime); // QVR: V_CalcRefdef: the part of this frame's rise a lift carried (followed at once, not smoothed as a step; vr_view_lift_follow)
float R_MoveLerpBlend (const entity_t *e);
void R_MoveLerpStart (const entity_t *e, vec3_t origin, vec3_t angles); // QVR: where a move begun this frame starts from (where the last one is drawn)
int VR_MoveLerpContinuous (void); // QVR: vr_monster_lerp_continue (vr_stealth.cpp) // QVR: how far along its move from previousorigin to currentorigin a stepping entity is drawn now
float R_FrameLerpFinish (const entity_t *e); // QVR: when its frame lerp (from lerpstart) ends, with LERP_FINISH
void VR_DrawnLerpSample (const entity_t *e, int pose1, int pose2, float blend, const float *origin, const float *angles); // QVR: vr_drawnlerp_watch's frame (vr_hitmodel_diag.cpp)
// QVR END

void R_InitParticles (void);
void R_DrawParticles (qboolean alpha);
void R_DrawParticles_ShowTris (void);
void CL_RunParticles (void);
void R_ClearParticles (void);

void R_TranslatePlayerSkin (int playernum);
void R_TranslateNewPlayerSkin (int playernum); //johnfitz -- this handles cases when the actual texture changes

void R_UploadFrameData (void);

qboolean R_BModelPortalSplit (entity_t *ent); // QVR: a brush prop drawn split by a teleporter (kept by R_SortEntities)
void R_DrawBrushModels_SkyLayers (entity_t **ents, int count);
void R_DrawBrushModels_SkyCubemap (entity_t **ents, int count);
void R_DrawBrushModels_SkyStencil (entity_t **ents, int count);
void R_DrawAliasModels (entity_t **ents, int count);
struct r_view_s;
void R_AliasEyesTestInit (void); // QVR: vr_alias_eyes (vr/iw/r_alias_eyestest.c)
void R_AliasEyesTestFrame (const struct r_view_s *of); // QVR: ... after a view was drawn
// QVR BEGIN
void R_AliasShadowClip (const float plane[4]); // QVR: the shadow maps' casters cut by a light's exit plane from now on (NULL: none)
qboolean R_IsViewModelVisible (void);
entity_t **R_AliasSortByProgram (entity_t **ents, int count); // QVR (questopt5-8)
void R_AliasSortDone (entity_t **list); // QVR
int R_AliasDrawsFirst (entity_t *e); // QVR: drawn before the world in the opaque pass (VR_AliasPlayerFirst, vr_alias_near_first; 2 before the 1s)
// QVR END
void R_DrawSpriteModels (entity_t **ents, int count);
void R_DrawBrushModels_ShowTris (entity_t **ents, int count);
void R_DrawAliasModels_ShowTris (entity_t **ents, int count);
void R_DrawAliasModels_Xray (entity_t **ents, int count); // QVR: outlined through walls (vr/vr_arenaxray.cpp)
void R_DrawSpriteModels_ShowTris (entity_t **ents, int count);
void R_DrawAliasModels_ShowSkel (entity_t **ents, int count);

entity_t **R_GetVisEntities (modtype_t type, qboolean translucent, int *outcount);

// Debug drawing
void R_SetDebugGeometryZTest (qboolean ztest);
void R_EmitLine (const vec3_t a, const vec3_t b, uint32_t color);
void R_EmitWirePoint (const vec3_t origin, uint32_t color);
void R_EmitWireBox (const vec3_t mins, const vec3_t maxs, uint32_t color);
void R_EmitArrow (const vec3_t from, const vec3_t to, uint32_t color);
void R_FlushDebugGeometry (void);

void R_ClearBoundingBoxes (void);

#define MAX_BMODEL_INSTANCES	1024 // QVR: (a call's: gather_indirect.comp has it too)

#include "vr/vr_brush_draw.h" // QVR: also used when building runtime brush batches.

typedef struct bmodel_gpu_marksurf_s {
	GLuint		packedleafsky; // bit 0=sky; bits 1..31=leafindex
	GLuint		surfindex;
} bmodel_gpu_marksurf_t;

typedef struct bmodel_gpu_surf_s {
	vec4_t		plane;
	GLuint		framecount;
	GLuint		texnum;
	GLuint		numedges;
	GLuint		firstvert;
	vec3_t		mins;
	GLuint		padding0;
	vec3_t		maxs;
	GLuint		padding1;
} bmodel_gpu_surf_t;

void GL_BuildLightmaps (void);

void GL_DeleteBModelBuffers (void);
void GL_BuildBModelVertexBuffer (void);
void GL_BuildBModelMarkBuffers (void);
int R_CulledCommands (void); // QVR: the commands the world's GPU cull fills: the world's and the still brush models' (quest90)
void GLMesh_LoadVertexBuffer (qmodel_t *m, aliashdr_t *hdr);
void GLMesh_LoadVertexBuffers (void);
void GLMesh_DeleteVertexBuffers (void);
void GLMesh_DeleteVertexBuffer (qmodel_t *m); // QVR: one model's (Mod_ReloadAliasModel)
void GLMesh_PoolInit (void); // QVR (questopt5-12): the alias mesh pools' cvar and command (r_alias_pool, r_alias_pool_info)

int R_LightPoint (vec3_t p, float ofs, lightcache_t *cache);
// QVR BEGIN
int R_LightPointColor (vec3_t p, float ofs, lightcache_t *cache, vec3_t color); // QVR (jobpool): into `color`, thread-safe
int R_LightPointStyles (const qmodel_t *world, vec3_t p, float ofs, lightcache_t *cache, vec3_t color, const int *stylevalues); // QVR (geomodperf2): ... the styles' levels given, of `world`
qboolean R_SurfaceHoldsPoint (const msurface_t *surf, const float *p); // QVR: light sampled only on a face that holds the point (gl_rlight.c)
qboolean R_SurfaceHoldsPointOf (const qmodel_t *world, const msurface_t *surf, const float *p); // QVR: the same of a given world model
// QVR END

#define WORLDSHADER_SOLID		0
#define WORLDSHADER_ALPHATEST	1
#define WORLDSHADER_WATER		2

#define ALIASSHADER_STANDARD	0
#define ALIASSHADER_DITHER		1
#define ALIASSHADER_NOPERSP		2

typedef struct glprogs_s {
	/* 2d */
	GLuint		gui;
	GLuint		viewblend;
	GLuint		warpscale[2];		// [warp]
	GLuint		postprocess[3];		// [palettize:off/dithered/direct]
	GLuint		oit_resolve[2];		// [msaa]

	/* 3d */
	GLuint		world[2][3][3];		// [OIT][standard/dithered/banded][solid/alpha test/water]
	// QVR BEGIN: the world's VR program forms (parallax depth, unlit, the decals' retro textures)
	GLuint		world_pdo[3];		// QVR: [standard/dithered/banded] solid, not OIT, writing the parallax hits' depth (vr_parallax_depth_write)
	GLuint		world_unlit[3][2];	// QVR: [dither][alphatest] world[0][dither][alphatest] without the lights' loop (vr_gl_world_unlit; the ES profile only, else 0)
	GLuint		world_decal_retro[2][3];	// QVR: [OIT][standard/dithered/banded] solid, with the decals' retro textures' code (world[][][solid] and world_pdo go without it, NO_DECAL_RETRO): made when first needed (GL_WorldDecalRetroProgram)
	GLuint		world_unlit_nomarks[3];	// QVR: [dither] world_unlit[][solid] without the marks' code, for the faces no mark is on (GL_WorldUnlitNoMarksProgram; the unlit forms only)
	GLuint		world_unlit_decal_retro[3];	// QVR: qworld, [dither] world_unlit[][solid] with the decals' retro textures' code (GL_WorldUnlitDecalRetroProgram; the unlit forms only)
	GLuint		world_boughs[2][3][2];	// QVR: [OIT][dither][without the lights' loop] world[][][alpha test] with the trees' boughs pushed, cut and burnt (vr/vr_treeboughs.cpp): made when first needed (GL_WorldBoughsProgram)
	GLuint		world_pdo_decal_retro[3];	// QVR: [standard/dithered/banded] world_pdo's, the same
	// QVR END
	GLuint		water[2][2];		// [OIT][dither]
	GLuint		skystencil;
	GLuint		world_depth;		// QVR: the opaque world's depth pre-pass (r_world.c)
	GLuint		world_depth_pdo;	// QVR: ... bounding its parallax hits' depth (vr_parallax_depth_write)
	GLuint		world_depth_holes;	// QVR: the opaque world's depth pre-pass while the carved world has boxes (vr/vr_geomod_draw.cpp): the world's own fragments in them discarded too, else their depth keeps what is behind them occluded
	GLuint		skylayers[2];		// [dither]
	GLuint		skycubemap[2][2];	// [anim][dither]
	GLuint		skyboxside[2];		// [dither]
	GLuint		alias[2][3][2][3];	// [OIT][mode:standard/dithered/noperspective][alpha test][poseverttype]
	// QVR BEGIN: the models' VR program forms (opaque, plain, gore, skin, body, shadow depth, wounds)
	GLuint		alias_opaque[3][3];	// QVR: [mode][poseverttype] alias[0][mode][0][poseverttype] without discard (vr_gl_alias_opaque; the ES profile only, else 0)
	GLuint		alias_plain[4][3][3];	// QVR: [variant: ALIASVAR_*][mode][poseverttype] alias_opaque without the per-model features no instance of a batch has (vr_gl_alias_plain; the ES profile only, else 0)
	GLuint		alias_gore[4][3][3];	// QVR: [variant][mode][poseverttype] alias_plain keeping the wounds and dents (vr_gl_alias_gore, C4x; the ES profile only, else 0)
	GLuint		alias_skin[4][3][3];	// QVR: [variant][mode][poseverttype] ... and the skin tone (vr_gl_alias_skin, C4y; the ES profile only, else 0)
	GLuint		alias_lean[8][3][3];	// QVR (questspikes3): [variant][mode][poseverttype] the world's models' lean form: skin, recolour, wounds, glows, the elite marker (vr_models_lean; ALIASVAR_LEANVLIGHT: lit at its vertices)
	GLuint		alias_min[3][3];	// QVR (questspikes6): [mode][poseverttype] a probe: the plain form ended at its skin times its vertex light (vr_debug_armour 128)
	GLuint		alias_depth[3];		// QVR: [poseverttype] the shadow maps' casters: depth only (no fragment shader)
	GLuint		alias_depth_layered[3];	// QVR: [poseverttype] the same, drawn into all their faces at once (gl_viewport_layer_able; 0 without)
	GLuint		woundpaint[3];		// QVR: [poseverttype] a model drawn into its wound mask (vr/vr_wounds.cpp)
	GLuint		woundpaintbox;		// QVR: a held brush model's box drawn into its wound mask (vr/vr_wounds.cpp)
	// QVR END
	GLuint		sprites[2];			// [dither]
	GLuint		particles[2][2];	// [OIT][dither]
	GLuint		debug3d;
	// QVR BEGIN: the ambient effects grown on the world
	GLuint		grass; // procedural 3D grass (vr/vr_grass.cpp)
	GLuint		grass_shadow; // QVR: the grass into the flashlight's shadow tile (vr/vr_grass.cpp, grassshade)
	GLuint		grass_contact; // QVR: the grass's contact shading on the floor (vr/vr_grass.cpp, grassshade)
	// QVR BEGIN: ambshafts
	GLuint		amb_shafts; // QVR: the ambient light shafts (vr/vr_amb_shafts.cpp)
	GLuint		amb_motes; // QVR: the ambient dust motes (vr/vr_amb_motes.cpp)
	GLuint		rain; // QVR: the rain's drops and splashes (vr/vr_rain.cpp)
	GLuint		amb_sunvol; // QVR: the sky's shafts as a baked sun volume (vr/vr_amb_sunvol.cpp, shafts3)
	GLuint		amb_sunvol_cached; // QVR: filtered dust lattice for the sun volume
	GLuint		amb_sunvol_fetch; // QVR: its variant reading the scene's depth in the tile (the Quest's eyes: no distances; questcrash)
	GLuint		amb_sunvol_composite; // QVR: half-res sun volume additive composite (vr/vr_amb_sunvol.cpp)
	GLuint		carvedtext; // QVR: the signs' cut letters (vr/vr_carvedtext.cpp)
	GLuint		moss; // hanging moss and roots (vr/vr_amb_moss.cpp, ambmoss)
	GLuint		ambwebs; // the cobwebs and the flies (vr/vr_amb_webs.cpp, vr/vr_amb_flies.cpp)
	// QVR END

	/* compute */
	GLuint		clear_indirect;
	GLuint		gather_indirect;
	GLuint		cull_mark;
	GLuint		world_arrays_merge;	// QVR: made when first needed (GL_WorldArraysMergeProgram)
	GLuint		cluster_lights;
	GLuint		palette_init[3];	// [metric:naive/riemersma/oklab]
	GLuint		palette_postprocess;
} glprogs_t;

extern glprogs_t glprogs;

void GL_UseProgram (GLuint program);
GLuint GL_CurrentProgram (void); // QVR (questopt5-8)
const char *GL_ProgramName (GLuint program); // QVR (drawcalls): its name, for the debug traces
void GL_ClearCachedProgram (void);
void GL_CreateShaders (void);
// QVR BEGIN: the shaders made over the loading panel's frames (gl_shaders.c; QUEST_OPTIMISATIONS.md 6zi)
qboolean GL_ShadersAsyncOn (void); // QVR: the set queued, made over the loading panel's frames (gl_shaders.c; QUEST_OPTIMISATIONS.md 6zi)
void GL_CreateShadersAsync (qboolean vrprograms); // QVR
qboolean GL_ShadersPending (void); // QVR: a queued set not done yet: nothing draws, the frames show the loading panel
qboolean GL_ShadersPump (double budget); // QVR: once a frame while pending (vr/vr_shaderload.cpp): false once done
void GL_ShadersProgress (int *done, int *total, const char **last); // QVR
int GL_ShadersCompiling (void); // QVR: the pending set's programs so far compiled from their sources (not from the program cache)
void VID_LoadingSize (int *w, int *h); // QVR: the loading panel's frames in the window (gl_vidsdl.c)
void VID_LoadingSwap (void); // QVR
void VID_ReadLastFrame (int x, int y, int w, int h, void *rgb); // QVR: pixels of the last frame drawn, presented or not (screenshot)
void VID_ReadPicture (qvk_image picture, int x, int y, int w, int h, void *rgb); // QVR: the same of another image; what lies beyond its edges is black
qboolean VID_FrameBegun (void); // QVR: between GL_BeginRendering and GL_EndRendering: the core's frame isn't anybody else's to end
int VID_LastFrameInFront (void); // QVR: that frame was presented
unsigned VID_LoadingLastFrame (void); // QVR: the last frame drawn (0: none yet), in the window's image (the panel's backdrop)
void GL_WorldLiteCheck (void); // QVR: the shaders made again when the ES lite world no longer fits the settings
// QVR END
void GL_DeleteShaders (void);
// QVR BEGIN: the program forms made on first use under the ES profile, the multiview check, reloads
GLuint GL_WorldDecalRetroProgram (int oit, int dither, qboolean pdo); // QVR
GLuint GL_WorldBoughsProgram (int oit, int dither, int unlit); // QVR: the cut-outs' while a tree's bough is pushed, cut or burnt (vr/vr_treeboughs.cpp)
void R_PrewarmBoughPrograms (void); // QVR: those made in the load of a map with trees
GLuint GL_WorldUnlitNoMarksProgram (int dither); // QVR: world_unlit without the marks' code (0 without the unlit forms)
GLuint GL_WorldUnlitDecalRetroProgram (int dither); // QVR: qworld, world_unlit with the decals' retro code (0 without the unlit forms)
// QVR: these groups' variants, made when first asked for under the ES profile (the PC makes them all at the start):
// gl_shaders.c, GL_ShadersLazyStart
enum { ALIASFORM_OPAQUE, ALIASFORM_PLAIN, ALIASFORM_GORE, ALIASFORM_SKIN, ALIASFORM_LEAN, ALIASFORM_COUNT };
qboolean GL_ShadersLazyStart (int oit, int dither, int mode); // made at the start (all on the PC; the defaults under ES)
GLuint GL_WorldProgram (int oit, int dither, int mode);
GLuint GL_AliasProgram (int oit, int mode, int alphatest, int poseverttype);
qboolean GL_WorldUnlitForms (void); // QVR: the unlit world's programs and the cull's split made (ES; the PC: vr_gl_pc_forms 4)
qboolean GL_AliasFormAvailable (int form); // the form exists here (the ES profile's; plain, gore, skin: with the lite models' bits)
GLuint GL_AliasFormProgram (int form, int mode, int poseverttype); // 0: not available
// QVR (qtune): the plain, gore and skin forms' variants: without the fullbright texture's read (a batch whose skins have
// none: vr_gl_alias_nofb), without the dynamic lights' loop (a batch whose lights are all added flat on the CPU:
// vr_gl_alias_flat). GL_AliasFormVariants: the variant bits made here; GL_AliasFormProgramV: the form's variant (only its
// bits made here; other forms: variant 0).
enum { ALIASVAR_NOFB = 1, ALIASVAR_FLAT = 2, ALIASVAR_LEANVLIGHT = 4 }; // QVR (questspikes3): LEANVLIGHT the lean form's only (vr_models_lean 2)
int GL_AliasFormVariants (void);
GLuint GL_AliasFormProgramV (int form, int variant, int mode, int poseverttype);
GLuint GL_AliasMinProgram (int mode, int poseverttype); // QVR (questspikes6): vr_debug_armour 128's probe (0 where no plain form)
GLuint GL_WaterProgram (int oit, int dither);
GLuint GL_ParticlesProgram (int oit, int dither);
int R_AliasShaderMode (void); // QVR: r_alias.c: the models' ALIASSHADER_* for the software emulation's settings
GLuint GL_WorldArraysProgram (GLuint program, qboolean *depthonly); // QVR: the world's textures in arrays (vr/vr_worldarrays.cpp)
GLuint GL_WorldArraysMergeProgram (void); // QVR
void GL_DescribeLimits (char *buf, size_t size); // QVR: the driver's limits a program can run out of, in one line (GL_Init, a failed link)
int GL_WorldRigLightsOff (void); // QVR: the world's programs skip the rig's small lights (C4v; vr_rig_lights_world 0)
void R_BModelCallTextures (texture_t *t, gltexture_t *out[4]); // QVR: a world call's four maps as the bound path binds them (r_world.c)
void R_PrewarmDecalPrograms (qboolean pdo); // QVR: those made in the map's load (vr/vr_decals.cpp prepare)
void R_PrewarmTranslucentDecalPrograms (void); // QVR: the translucent brush models' (vr/vr_decals.cpp prepareTranslucent)
void R_WorldFragments_f (void); // QVR: vr_world_fragments (r_world.c)
void R_WorldCulled_f (void); // QVR: vr_world_culled (r_world.c)
void R_ModelFragments_f (void); // QVR: vr_model_fragments (gl_rmain.c)
extern qboolean gl_multiview_draw; // QVR: the multiview pass draws: GL_UseProgram takes the twins (single-pass stereo)
struct r_view_s;
void R_ViewFromRefdef (struct r_view_s *v); // QVR: gl_rmain.c: the view of r_refdef, without its targets (vr/vr_stereo.cpp's)
void R_RenderRound (struct r_view_s *views, int count); // QVR: gl_rmain.c: views drawn as one round (R_DrawRound and what is round it)
void R_StereoViewMatrices (float proj[16], float view[16], float viewproj[16]); // QVR: the current eye's, from r_refdef
void GL_MultiviewStats (int *twins, int *missing); // QVR
int GL_MultiviewPrepare (int async); // QVR: every ported program's twin begun now (single-pass stereo on)
int GL_MultiviewPending (void); // QVR: ... how many are still compiling (async)
int GL_MultiviewCheck (void (*report) (const char *name, int ported, int ok, const char *log, void *ctx), void *ctx); // QVR: vr_multiview_check
void GL_ReloadShaders_f (void); // QVR: tests (vr_shader_reload)
void GL_ReloadShadersQueued_f (void); // QVR: vr_shader_reload_queued (the loading panel; Debug > Profiling and Memory)
// QVR END

typedef struct glframebufs_s {
	GLint			max_color_tex_samples;
	GLint			max_depth_tex_samples;
	GLint			max_samples; // lowest of max_color_tex_samples/max_depth_tex_samples

	struct {
		GLint		samples;
		GLuint		color_tex;
		GLuint		depth_stencil_tex;
		GLuint		fbo;
	}				scene;

	struct {
		GLuint		color_tex;
		GLuint		fbo;
	}				resolved_scene;

	struct {
		GLuint		color_tex;
		GLuint		depth_stencil_tex;
		GLuint		fbo;
	}				composite;

	struct {
		union {
			GLuint			mrt[2];
			struct {
				GLuint		accum_tex;
				GLuint		revealage_tex;
			};
		};
		GLuint		fbo_scene;
		GLuint		fbo_composite;
	}				oit;
// QVR BEGIN: flatscale: the scene, OIT and resolved targets' size and the factor over vid's

	// QVR (flatscale): the scene, OIT and resolved targets' size (the composite's is vid's) and the factor over vid's
	// they were made at: the window's are larger with vr_flat_render_scale above 1 (VR_SceneTargetFactor)
	int				width, height; // the composite's: vid's as they were made, not the tile's of a seat that draws
	int				scene_width, scene_height;
	float			scene_factor;
	qboolean		token; // the window's, a token's size as nothing shows it (VR_WindowTargetsToken)
	int				format; // qvk_format: the scene's and the composite's colours (gl_rmain.c)
// QVR END
} glframebufs_t;

extern glframebufs_t framebufs;
extern int gl_framebufs_serial; // QVR (flatscale): one more each GL_CreateFrameBuffers (a texture name reused at another size)

void GL_CreateFrameBuffers (void);
void GL_DeleteFrameBuffers (void);
void GL_RefreshFrameBuffers (void); // QVR: the window's made again if they no longer fit (GL_BeginRendering)
qboolean GL_OitTargetsFit (const glframebufs_t *fb); // QVR: the OIT pair is there with r_oit, and only then
void R_SceneDrawnSize (int *w, int *h); // QVR (flatscale): the part of the scene targets the view is drawn in (r_refdef.vrect / r_refdef.scale)

struct r_view_s;
void R_EyeMatrices (const struct r_view_s *v, int eye, float proj[16], float view[16]); // QVR: gl_rmain.c: an eye's own out of a view (r_passes.h)
void R_ClustersBoth_f (void); // QVR: gl_rlight.c: vr_clusters_both (developer builds)

void GLPalette_CreateResources (void);
void GLPalette_DeleteResources (void);
void GLPalette_UpdateLookupTable (void);
int GLPalette_Postprocess (void);

// QVR: alias mesh construction is private to the model loader.

typedef struct skybox_s
{
	char			name[256];
	float			wind_dist;
	float			wind_yaw;
	float			wind_pitch;
	float			wind_period;
	gltexture_t		*textures[6];
	gltexture_t		*cubemap;
	byte			*cubemap_pixels;
	void			**cubemap_offsets;
} skybox_t;

extern skybox_t		*skybox;

void Sky_Init (void);
void Sky_ClearAll (void);
void Sky_DrawSky (void);
void Sky_NewMap (void);
void Sky_LoadTexture (qmodel_t *m, texture_t *mt);
void Sky_LoadTextureQ64 (qmodel_t *m, texture_t *mt);
void Sky_LoadSkyBox (const char *name);
void Sky_SetupFrame (void);
qboolean Sky_IsAnimated (void);

void GL_BindBuffer (GLenum target, GLuint buffer);
void GL_BindBufferRange (GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size);
void GL_BindBuffersRange (GLenum target, GLuint first, GLsizei count, const GLuint *buffers, const GLintptr *offsets, const GLsizeiptr *sizes);
GLuint GL_CreateBuffer (GLenum target, GLenum usage, const char *name, size_t size, const void *data);
void GL_WriteBufferRange (GLenum target, GLintptr offset, GLsizeiptr size, const void *data); // QVR: one no draw in flight reads
void GL_DeleteBuffer (GLuint buffer);
void GL_ClearBufferBindings (void);

void GL_CreateFrameResources (void);
void GL_DeleteFrameResources (void);
void GL_Upload (GLenum target, const void *data, size_t numbytes, GLuint *outbuf, GLbyte **outofs);
void GL_ReserveDeviceMemory (GLenum target, size_t numbytes, GLuint *outbuf, size_t *outofs);
void GL_AcquireFrameResources (void);
void GL_ReleaseFrameResources (void);
extern unsigned int gl_frameres_serial; // QVR: the frames drawn; an upload (GL_Upload) is valid in the frame it was made in only
void GL_AddGarbageBuffer (GLuint handle);

qboolean GL_NeedsSceneEffects (void);
qboolean GL_NeedsPostprocess (void);
void GL_PostProcess (void);

float GL_WaterAlphaForTextureType (textype_t type);
// QVR BEGIN: liquid alphas; the profiler's and the GL sync counters' wrappers (vr_profile_report, vr_gl_sync_report); C linkage
void R_UpdateLiquidAlpha (void); // QVR: the liquids' alphas from the settings, the map's vis and keys (gl_rmisc.c)

// QVR: every draw call counted for the profiler (vr_profcounts.drawcalls, vr_profile_report): a plain increment.
#include "vr/vr_profile.h"
// qeyeprof (vr_profile_glcalls): a GL call timed into its kind's total while vr_glct_on (vr_profile.h); else the call alone
// after a test of the flag. VR_GLCT_PTR / VR_GLCT_U: the same for a call that returns a pointer / an integer.
#define VR_GLCT(kind, call) (vr_glct_on ? (void) (vr_glct_t0 = VR_GLCTNow (), (call), VR_GLCTAdd (kind)) : (void) (call))
#define VR_GLCT_PTR(kind, call) (vr_glct_on ? VR_GLCTAddPtr (kind, (vr_glct_t0 = VR_GLCTNow (), (void *) (call))) : (void *) (call))
#define VR_GLCT_U(kind, call) (vr_glct_on ? VR_GLCTAddU (kind, (vr_glct_t0 = VR_GLCTNow (), (unsigned) (call))) : (unsigned) (call))
// eyerepeat (vr_gl_get_report): each glGet / query / flush call site counted while vr_glget_sites (vr/vr_glsafe.cpp)
#ifdef __cplusplus
extern "C" int vr_glget_sites;
#else
extern int vr_glget_sites;
#endif
#ifdef __cplusplus
extern "C"
#endif
void VR_GLGetSite (const char *file, int line, unsigned pname);
#define VR_GLGET_SITE(p) (vr_glget_sites ? VR_GLGetSite (__FILE__, __LINE__, (unsigned) (p)) : (void) 0)
// drawcalls: while vr_gl_passes traces a frame, each draw's scope, program and site noted (VR_GLDrawNote)
#define VR_GLDRAW_NOTE(multi) (++vr_profcounts.drawcalls, vr_glpass_trace ? VR_GLDrawNote (multi, __FILE__, __LINE__) : (void) 0)
#define glDrawArrays(mode, first, count) (VR_GLDRAW_NOTE (0), VR_GLCT (VR_GLCT_DRAW, glDrawArrays (mode, first, count)))
#define glDrawElements(mode, count, type, indices) (VR_GLDRAW_NOTE (0), VR_GLCT (VR_GLCT_DRAW, glDrawElements (mode, count, type, indices)))
#define GL_DrawArraysInstancedFunc(mode, first, count, n) (VR_GLDRAW_NOTE (0), VR_GLCT (VR_GLCT_DRAW, GL_DrawArraysInstancedFunc (mode, first, count, n)))
#define GL_DrawElementsInstancedFunc(mode, count, type, indices, n) (VR_GLDRAW_NOTE (0), VR_GLCT (VR_GLCT_DRAW, GL_DrawElementsInstancedFunc (mode, count, type, indices, n)))
#define GL_DrawElementsIndirectFunc(mode, type, indirect) (VR_GLDRAW_NOTE (0), VR_GLCT (VR_GLCT_DRAW, GL_DrawElementsIndirectFunc (mode, type, indirect)))
#define GL_MultiDrawElementsIndirectFunc(mode, type, indirect, n, stride) (VR_GLDRAW_NOTE (n), VR_GLCT (VR_GLCT_DRAW, GL_MultiDrawElementsIndirectFunc (mode, type, indirect, n, stride)))
#define GL_DrawElementsInstancedBaseVertexFunc(mode, count, type, indices, n, base) (VR_GLDRAW_NOTE (0), VR_GLCT (VR_GLCT_DRAW, GL_DrawElementsInstancedBaseVertexFunc (mode, count, type, indices, n, base)))
// QVR (questopt5-12): every vertex attribute pointer set is counted, so that R_FlushAliasInstances keeps the alias mesh
// pools' attributes (r_alias.c aliaspoolattribs) while nothing else has set any since
extern unsigned int gl_attribserial;
#define GL_VertexAttribPointerFunc(index, size, type, normalized, stride, pointer) (++gl_attribserial, VR_GLCT (VR_GLCT_VERTEX, GL_VertexAttribPointerFunc (index, size, type, normalized, stride, pointer)))
#define GL_VertexAttribIPointerFunc(index, size, type, stride, pointer) (++gl_attribserial, VR_GLCT (VR_GLCT_VERTEX, GL_VertexAttribIPointerFunc (index, size, type, stride, pointer)))
// qeyeprof: the other calls a frame makes, by kind
#define glBindTexture(t, x) VR_GLCT (VR_GLCT_TEXBIND, glBindTexture (t, x))
#define glTexParameteri(t, p, v) VR_GLCT (VR_GLCT_TEXBIND, glTexParameteri (t, p, v))
#define glTexParameterf(t, p, v) VR_GLCT (VR_GLCT_TEXBIND, glTexParameterf (t, p, v))
#define GL_ActiveTextureFunc(u) VR_GLCT (VR_GLCT_TEXBIND, GL_ActiveTextureFunc (u))
#define GL_BindSamplerFunc(u, s) VR_GLCT (VR_GLCT_TEXBIND, GL_BindSamplerFunc (u, s))
#define GL_BindTexturesFunc(f, n, t) VR_GLCT (VR_GLCT_TEXBIND, GL_BindTexturesFunc (f, n, t))
#define GL_BindSamplersFunc(f, n, s) VR_GLCT (VR_GLCT_TEXBIND, GL_BindSamplersFunc (f, n, s))
#define GL_BindImageTextureFunc(u, t, l, ly, y, a, f) VR_GLCT (VR_GLCT_TEXBIND, GL_BindImageTextureFunc (u, t, l, ly, y, a, f))
#define glTexImage2D(t, l, i, w, h, b, f, y, p) VR_GLCT (VR_GLCT_TEXUP, glTexImage2D (t, l, i, w, h, b, f, y, p))
#define glTexSubImage2D(t, l, x, y, w, h, f, ty, p) VR_GLCT (VR_GLCT_TEXUP, glTexSubImage2D (t, l, x, y, w, h, f, ty, p))
#define glPixelStorei(p, v) VR_GLCT (VR_GLCT_TEXUP, glPixelStorei (p, v))
#define GL_TexSubImage3DFunc(t, l, x, y, z, w, h, d, f, ty, p) VR_GLCT (VR_GLCT_TEXUP, GL_TexSubImage3DFunc (t, l, x, y, z, w, h, d, f, ty, p))
#define GL_GenerateMipmapFunc(t) VR_GLCT (VR_GLCT_TEXUP, GL_GenerateMipmapFunc (t))
#define GL_BindBufferFunc(t, b) VR_GLCT (VR_GLCT_BUFBIND, GL_BindBufferFunc (t, b))
#define GL_BindBufferRangeFunc(t, i, b, o, s) VR_GLCT (VR_GLCT_BUFBIND, GL_BindBufferRangeFunc (t, i, b, o, s))
#define GL_BindBuffersRangeFunc(t, f, n, b, o, s) VR_GLCT (VR_GLCT_BUFBIND, GL_BindBuffersRangeFunc (t, f, n, b, o, s))
#define GL_BufferDataFunc(t, s, d, u) VR_GLCT (VR_GLCT_BUFUP, GL_BufferDataFunc (t, s, d, u))
#define GL_BufferSubDataFunc(t, o, s, d) VR_GLCT (VR_GLCT_BUFUP, GL_BufferSubDataFunc (t, o, s, d))
#define GL_UnmapBufferFunc(t) ((GLboolean) VR_GLCT_U (VR_GLCT_BUFUP, GL_UnmapBufferFunc (t)))
#define GL_FlushMappedBufferRangeFunc(t, o, l) VR_GLCT (VR_GLCT_BUFUP, GL_FlushMappedBufferRangeFunc (t, o, l))
#define GL_UseProgramFunc(p) VR_GLCT (VR_GLCT_PROGRAM, GL_UseProgramFunc (p))
#define GL_Uniform1iFunc(l, a) VR_GLCT (VR_GLCT_UNIFORM, GL_Uniform1iFunc (l, a))
#define GL_Uniform1fFunc(l, a) VR_GLCT (VR_GLCT_UNIFORM, GL_Uniform1fFunc (l, a))
#define GL_Uniform2fFunc(l, a, b) VR_GLCT (VR_GLCT_UNIFORM, GL_Uniform2fFunc (l, a, b))
#define GL_Uniform3fFunc(l, a, b, c) VR_GLCT (VR_GLCT_UNIFORM, GL_Uniform3fFunc (l, a, b, c))
#define GL_Uniform4fFunc(l, a, b, c, d) VR_GLCT (VR_GLCT_UNIFORM, GL_Uniform4fFunc (l, a, b, c, d))
#define GL_Uniform3fvFunc(l, n, v) VR_GLCT (VR_GLCT_UNIFORM, GL_Uniform3fvFunc (l, n, v))
#define GL_Uniform4fvFunc(l, n, v) VR_GLCT (VR_GLCT_UNIFORM, GL_Uniform4fvFunc (l, n, v))
#define GL_UniformMatrix4fvFunc(l, n, t, v) VR_GLCT (VR_GLCT_UNIFORM, GL_UniformMatrix4fvFunc (l, n, t, v))
#define GL_BindVertexArrayFunc(a) VR_GLCT (VR_GLCT_VERTEX, GL_BindVertexArrayFunc (a))
#define GL_EnableVertexAttribArrayFunc(i) VR_GLCT (VR_GLCT_VERTEX, GL_EnableVertexAttribArrayFunc (i))
#define GL_DisableVertexAttribArrayFunc(i) VR_GLCT (VR_GLCT_VERTEX, GL_DisableVertexAttribArrayFunc (i))
#define GL_VertexAttribDivisorFunc(i, d) VR_GLCT (VR_GLCT_VERTEX, GL_VertexAttribDivisorFunc (i, d))
#define glEnable(c) VR_GLCT (VR_GLCT_STATE, glEnable (c))
#define glDisable(c) VR_GLCT (VR_GLCT_STATE, glDisable (c))
#define glDepthMask(m) VR_GLCT (VR_GLCT_STATE, glDepthMask (m))
#define glDepthFunc(f) VR_GLCT (VR_GLCT_STATE, glDepthFunc (f))
#define glBlendFunc(s, d) VR_GLCT (VR_GLCT_STATE, glBlendFunc (s, d))
#define glCullFace(m) VR_GLCT (VR_GLCT_STATE, glCullFace (m))
#define glColorMask(r, g, b, a) VR_GLCT (VR_GLCT_STATE, glColorMask (r, g, b, a))
#define glPolygonOffset(f, u) VR_GLCT (VR_GLCT_STATE, glPolygonOffset (f, u))
#define glViewport(x, y, w, h) VR_GLCT (VR_GLCT_STATE, glViewport (x, y, w, h))
#define glScissor(x, y, w, h) VR_GLCT (VR_GLCT_STATE, glScissor (x, y, w, h))
#define glStencilFunc(f, r, m) VR_GLCT (VR_GLCT_STATE, glStencilFunc (f, r, m))
#define glStencilOp(a, b, c) VR_GLCT (VR_GLCT_STATE, glStencilOp (a, b, c))
#define glStencilMask(m) VR_GLCT (VR_GLCT_STATE, glStencilMask (m))
#define GL_BlendFunciFunc(b, s, d) VR_GLCT (VR_GLCT_STATE, GL_BlendFunciFunc (b, s, d))
#define GL_BlendEquationFunc(m) VR_GLCT (VR_GLCT_STATE, GL_BlendEquationFunc (m))
#define GL_BindFramebufferFunc(t, f) VR_GLCT (VR_GLCT_FB, GL_BindFramebufferFunc (t, f))
#define GL_InvalidateFramebufferFunc(t, n, a) VR_GLCT (VR_GLCT_FB, GL_InvalidateFramebufferFunc (t, n, a))
#define GL_ClearBufferfvFunc(b, d, v) VR_GLCT (VR_GLCT_FB, GL_ClearBufferfvFunc (b, d, v))
#define GL_BlitFramebufferFunc(a, b, c, d, e, f, g, h, m, fl) VR_GLCT (VR_GLCT_FB, GL_BlitFramebufferFunc (a, b, c, d, e, f, g, h, m, fl))
#define GL_DrawBuffersFunc(n, b) VR_GLCT (VR_GLCT_FB, GL_DrawBuffersFunc (n, b))
#define glClear(m) VR_GLCT (VR_GLCT_FB, glClear (m))
#define glGetIntegerv(p, v) (VR_GLGET_SITE (p), VR_GLCT (VR_GLCT_SYNC, glGetIntegerv (p, v)))
#define glGetBooleanv(p, v) (VR_GLGET_SITE (p), glGetBooleanv (p, v))
#define glIsEnabled(c) (VR_GLGET_SITE (c), glIsEnabled (c))
#define glFlush() (VR_GLGET_SITE (0), VR_GLCT (VR_GLCT_SYNC, glFlush ()))
#define GL_QueryCounterFunc(i, t) (VR_GLGET_SITE (t), VR_GLCT (VR_GLCT_SYNC, GL_QueryCounterFunc (i, t)))
#define GL_BeginQueryFunc(t, i) (VR_GLGET_SITE (t), VR_GLCT (VR_GLCT_SYNC, GL_BeginQueryFunc (t, i)))
#define GL_EndQueryFunc(t) (VR_GLGET_SITE (t), VR_GLCT (VR_GLCT_SYNC, GL_EndQueryFunc (t)))

// QVR: the calls that make the CPU wait for the GPU, counted (vr_gl_sync_count, vr_gl_sync_report; vr/vr_glsafe.cpp): the
// Quest's frames serialised CPU and GPU (2026-11-17). A query's or a program's status read counts only when it waits.
enum { VR_GLSYNC_FINISH, VR_GLSYNC_FENCE, VR_GLSYNC_QUERY, VR_GLSYNC_READPIXELS, VR_GLSYNC_TEXIMAGE, VR_GLSYNC_MAP, VR_GLSYNC_LINK, VR_GLSYNC_KINDS };
#ifdef __cplusplus
extern "C"
#endif
void VR_GLSyncNote (int kind);
#ifdef __cplusplus
extern "C"
#endif
int VR_GLQueryWaits (GLuint id); // counting: its result not available yet (reading it waits)
#define VR_GLSYNC_IF(cond, kind) ((cond) ? VR_GLSyncNote (kind) : (void) 0)
#define glFinish() (VR_GLSyncNote (VR_GLSYNC_FINISH), glFinish ())
#define glReadPixels(x, y, w, h, format, type, data) (VR_GLSyncNote (VR_GLSYNC_READPIXELS), glReadPixels (x, y, w, h, format, type, data))
#define glGetTexImage(target, level, format, type, data) (VR_GLSyncNote (VR_GLSYNC_TEXIMAGE), glGetTexImage (target, level, format, type, data))
#define GL_ClientWaitSyncFunc(sync, flags, timeout) (VR_GLGET_SITE (0), VR_GLSyncNote (VR_GLSYNC_FENCE), (GLenum) VR_GLCT_U (VR_GLCT_SYNC, GL_ClientWaitSyncFunc (sync, flags, timeout)))
#define GL_GetQueryObjectivFunc(id, pname, params) (VR_GLGET_SITE (pname), VR_GLSYNC_IF ((pname) == GL_QUERY_RESULT && VR_GLQueryWaits (id), VR_GLSYNC_QUERY), VR_GLCT (VR_GLCT_SYNC, GL_GetQueryObjectivFunc (id, pname, params)))
#define GL_GetQueryObjectuivFunc(id, pname, params) (VR_GLGET_SITE (pname), VR_GLSYNC_IF ((pname) == GL_QUERY_RESULT && VR_GLQueryWaits (id), VR_GLSYNC_QUERY), VR_GLCT (VR_GLCT_SYNC, GL_GetQueryObjectuivFunc (id, pname, params)))
#define GL_GetQueryObjecti64vFunc(id, pname, params) (VR_GLGET_SITE (pname), VR_GLSYNC_IF ((pname) == GL_QUERY_RESULT && VR_GLQueryWaits (id), VR_GLSYNC_QUERY), VR_GLCT (VR_GLCT_SYNC, GL_GetQueryObjecti64vFunc (id, pname, params)))
#define GL_GetQueryObjectui64vFunc(id, pname, params) (VR_GLGET_SITE (pname), VR_GLSYNC_IF ((pname) == GL_QUERY_RESULT && VR_GLQueryWaits (id), VR_GLSYNC_QUERY), VR_GLCT (VR_GLCT_SYNC, GL_GetQueryObjectui64vFunc (id, pname, params)))
#define GL_MapBufferRangeFunc(target, offset, length, access) (VR_GLSYNC_IF (!((access) & (GL_MAP_UNSYNCHRONIZED_BIT | GL_MAP_PERSISTENT_BIT)), VR_GLSYNC_MAP), VR_GLCT_PTR (VR_GLCT_BUFUP, GL_MapBufferRangeFunc (target, offset, length, access)))
#define GL_GetProgramivFunc(program, pname, params) (VR_GLSYNC_IF ((pname) == GL_LINK_STATUS, VR_GLSYNC_LINK), GL_GetProgramivFunc (program, pname, params))

#ifdef __cplusplus
}
#endif
// QVR END
#endif	/* GLQUAKE_H */
