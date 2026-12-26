// Quake/gl_null.c -- the OpenGL that the unported files call while the Vulkan port runs (DESIGN.md, 11): it draws nothing. No
// context, no driver and no GL library on any platform: this file is every gl* function that the engine links to or looks up by
// name, and SDL's, WGL's and GLX's calls about contexts, in front of the libraries' own.
//
// It answers what a caller needs to go on, not what a driver would say: names are handed out and known again, a buffer keeps its
// bytes, a texture its levels' sizes and formats (its texels don't exist: read back they are 0; but for a volume of
// single bytes, the water's, which a test of the game reads back), the state is what was set, every
// shader compiles, every program links, every framebuffer is complete, every query and fence is done. A drawn picture is black.
//
// Off, because nobody here answers for them: the vendors' extensions (NV, OVR, QCOM), shared memory with Direct3D (so no DLSS,
// no Reflex, no HDR), the program cache (no binary formats). An OpenXR session gets no context to bind (OpenXR: "xrCreateSession not
// called", and the game goes on flat), but for the tests' fake headset (FAKEXR_HEADSET), which draws nothing either.
// It leaves with the last GL caller (piece H3).
#include "q_defs.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "vr/vr_api_render.h"
#include "q_gl.h"
#include "q_sdl.h"
#include "vid.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_render.h"
#include "vr/vr_eyecheck.h"
#include "vr/vr_gltexels.h"
#include "vr/vr_profile.h"
#ifdef _WIN32
	#include "q_windows.h"
#endif
#include "SDL_syswm.h"
#include "vk/qvk.h"
#include "vr/vr_api_core.h"
#include "vr/vr_api_fs.h"
#include "vr/vr_api_render.h"
#include "vr/vr_gltexels.h"
#include "vr/vr_profile.h"
#include "vr/vr_tracy.h"

// (glquake.h's counting wrappers off: here are the functions themselves)
#undef glDrawArrays
#undef glDrawElements
#undef glBindTexture
#undef glTexParameteri
#undef glTexParameterf
#undef glTexImage2D
#undef glTexSubImage2D
#undef glPixelStorei
#undef glEnable
#undef glDisable
#undef glDepthMask
#undef glDepthFunc
#undef glBlendFunc
#undef glCullFace
#undef glColorMask
#undef glPolygonOffset
#undef glViewport
#undef glScissor
#undef glStencilFunc
#undef glStencilOp
#undef glStencilMask
#undef glClear
#undef glGetIntegerv
#undef glGetBooleanv
#undef glIsEnabled
#undef glFlush
#undef glFinish
#undef glReadPixels
#undef glGetTexImage

#define NULLGL_PROTOTYPE(ret, name, args) ret APIENTRY gl##name args;
QGL_ALL_FUNCTIONS (NULLGL_PROTOTYPE) // (a definition below that disagrees with the engine's table doesn't compile)
#undef NULLGL_PROTOTYPE

#define UNUSED(x) ((void) (x))

// ---- names ------------------------------------------------------------------------------------------------------------------

typedef struct
{
	void **items; // [name]: NULL for a free one. 0 is never handed out
	GLuint size, lowest;
	size_t itemsize;
} names_t;

#define LABEL_LENGTH 64

typedef struct
{
	char	label[LABEL_LENGTH];
	GLenum	target, usage;
	byte   *data;
	size_t	size, capacity;
	qboolean mapped;
} nullbuffer_t;

#define MAX_LEVELS 16

typedef struct
{
	char	label[LABEL_LENGTH];
	GLenum	target; // 0: never bound
	qboolean immutable;
	int		levels, samples;
	struct
	{
		int	   w, h, d;
		GLenum format;
	} level[MAX_LEVELS];
	GLint	baselevel, maxlevel, minfilter, magfilter, wrap[3], comparemode, comparefunc, stencilmode;
	GLfloat lodbias, anisotropy, border[4];
	byte   *volume; // a GL_R8 GL_TEXTURE_3D's first level
} nulltexture_t;

typedef struct
{
	char   label[LABEL_LENGTH];
	int	   w, h, samples;
	GLenum format;
} nullrenderbuffer_t;

#define MAX_ATTACHMENTS 10 // eight colours, depth, stencil

typedef struct
{
	char label[LABEL_LENGTH];
	struct
	{
		GLenum type; // GL_NONE, GL_TEXTURE, GL_RENDERBUFFER
		GLuint name;
		GLint  level, layer;
	} attached[MAX_ATTACHMENTS];
	GLenum drawbuffer[8], readbuffer;
} nullframebuffer_t;

typedef struct // a shader or a program: they share their names
{
	char   label[LABEL_LENGTH];
	GLenum shadertype; // 0: a program
} nullprogram_t;

typedef struct
{
	char	 label[LABEL_LENGTH];
	GLenum	 target;
	double	 begun;
	GLuint64 result;
} nullquery_t;

typedef struct
{
	char label[LABEL_LENGTH];
} nullobject_t;

static names_t buffers = {.itemsize = sizeof (nullbuffer_t)};
static names_t textures = {.itemsize = sizeof (nulltexture_t)};
static names_t renderbuffers = {.itemsize = sizeof (nullrenderbuffer_t)};
static names_t framebuffers = {.itemsize = sizeof (nullframebuffer_t)};
static names_t programs = {.itemsize = sizeof (nullprogram_t)};
static names_t queries = {.itemsize = sizeof (nullquery_t)};
static names_t samplers = {.itemsize = sizeof (nullobject_t)};
static names_t vertexarrays = {.itemsize = sizeof (nullobject_t)};

static void *Named (const names_t *n, GLuint name) { return name < n->size ? n->items[name] : NULL; }

static GLuint NewName (names_t *n)
{
	GLuint name = q_max (n->lowest, 1u);
	while (name < n->size && n->items[name])
		name++;
	if (name >= n->size)
	{
		const GLuint size = q_max (n->size * 2, 1024u);
		n->items = (void **) realloc (n->items, size * sizeof (*n->items));
		if (!n->items)
			Sys_Error ("gl_null.c: no memory for %u names", size);
		memset (n->items + n->size, 0, (size - n->size) * sizeof (*n->items));
		n->size = size;
	}
	n->items[name] = calloc (1, n->itemsize);
	if (!n->items[name])
		Sys_Error ("gl_null.c: no memory for a name");
	n->lowest = name + 1;
	return name;
}

static void NewNames (names_t *n, GLsizei count, GLuint *out)
{
	GLsizei i;
	for (i = 0; i < count; i++)
		out[i] = NewName (n);
}

static void DropName (names_t *n, GLuint name)
{
	if (!Named (n, name))
		return;
	free (n->items[name]);
	n->items[name] = NULL;
	n->lowest = q_min (n->lowest, name);
}

static void DropNames (names_t *n, GLsizei count, const GLuint *names)
{
	GLsizei i;
	for (i = 0; i < count; i++)
		DropName (n, names[i]);
}

// ---- formats ----------------------------------------------------------------------------------------------------------------

typedef struct
{
	GLenum format;
	byte   r, g, b, a, depth, stencil, blockbytes; // bits; blockbytes: of a compressed 4x4 block
	GLenum type;								   // of its channels
} nullformat_t;

static const nullformat_t formats[] = {
	{GL_RGBA8, 8, 8, 8, 8, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_RGBA, 8, 8, 8, 8, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_SRGB8_ALPHA8, 8, 8, 8, 8, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_RGB8, 8, 8, 8, 0, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_RGB, 8, 8, 8, 0, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_SRGB8, 8, 8, 8, 0, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_RGB10_A2, 10, 10, 10, 2, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_R11F_G11F_B10F, 11, 11, 10, 0, 0, 0, 0, GL_FLOAT},
	{GL_RGBA16F, 16, 16, 16, 16, 0, 0, 0, GL_FLOAT},
	{GL_RGBA32F, 32, 32, 32, 32, 0, 0, 0, GL_FLOAT},
	{GL_RGB16F, 16, 16, 16, 0, 0, 0, 0, GL_FLOAT},
	{GL_RG16F, 16, 16, 0, 0, 0, 0, 0, GL_FLOAT},
	{GL_R16F, 16, 0, 0, 0, 0, 0, 0, GL_FLOAT},
	{GL_R32F, 32, 0, 0, 0, 0, 0, 0, GL_FLOAT},
	{GL_R8, 8, 0, 0, 0, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_RED, 8, 0, 0, 0, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_RG8, 8, 8, 0, 0, 0, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_R8UI, 8, 0, 0, 0, 0, 0, 0, GL_UNSIGNED_INT},
	{GL_R32UI, 32, 0, 0, 0, 0, 0, 0, GL_UNSIGNED_INT},
	{GL_RG32UI, 32, 32, 0, 0, 0, 0, 0, GL_UNSIGNED_INT},
	{GL_RGBA32UI, 32, 32, 32, 32, 0, 0, 0, GL_UNSIGNED_INT},
	{GL_RGBA16I, 16, 16, 16, 16, 0, 0, 0, GL_INT},
	{GL_DEPTH_COMPONENT, 0, 0, 0, 0, 24, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_DEPTH_COMPONENT16, 0, 0, 0, 0, 16, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_DEPTH_COMPONENT24, 0, 0, 0, 0, 24, 0, 0, GL_UNSIGNED_NORMALIZED},
	{GL_DEPTH_COMPONENT32F, 0, 0, 0, 0, 32, 0, 0, GL_FLOAT},
	{GL_DEPTH24_STENCIL8, 0, 0, 0, 0, 24, 8, 0, GL_UNSIGNED_NORMALIZED},
	{GL_DEPTH32F_STENCIL8, 0, 0, 0, 0, 32, 8, 0, GL_FLOAT},
	{GL_COMPRESSED_RGBA_BPTC_UNORM, 8, 8, 8, 8, 0, 0, 16, GL_UNSIGNED_NORMALIZED},
	{GL_COMPRESSED_RGBA_S3TC_DXT1_EXT, 5, 6, 5, 1, 0, 0, 8, GL_UNSIGNED_NORMALIZED},
	{GL_COMPRESSED_RGBA_S3TC_DXT5_EXT, 5, 6, 5, 4, 0, 0, 16, GL_UNSIGNED_NORMALIZED},
	{GL_COMPRESSED_RED_RGTC1, 8, 0, 0, 0, 0, 0, 8, GL_UNSIGNED_NORMALIZED},
	{GL_COMPRESSED_RG_RGTC2, 8, 8, 0, 0, 0, 0, 16, GL_UNSIGNED_NORMALIZED},
};

static const nullformat_t *FormatOf (GLenum format)
{
	size_t i;
	for (i = 0; i < countof (formats); i++)
		if (formats[i].format == format)
			return &formats[i];
	return &formats[0];
}

// The bytes of one pixel as `format` and `type` hand it over.
static size_t PixelBytes (GLenum format, GLenum type)
{
	size_t channels;
	switch (type)
	{
	case GL_UNSIGNED_INT_8_8_8_8_REV:
	case GL_UNSIGNED_INT_2_10_10_10_REV:
	case GL_UNSIGNED_INT_10F_11F_11F_REV:
	case GL_UNSIGNED_INT_24_8:
		return 4;
	case GL_FLOAT_32_UNSIGNED_INT_24_8_REV:
		return 8;
	}
	switch (format)
	{
	case GL_RED:
	case GL_RED_INTEGER:
	case GL_DEPTH_COMPONENT:
	case GL_STENCIL_INDEX:
		channels = 1;
		break;
	case GL_RG:
	case GL_RG_INTEGER:
		channels = 2;
		break;
	case GL_RGB:
	case GL_RGB_INTEGER:
	case GL_BGR:
		channels = 3;
		break;
	default:
		channels = 4;
	}
	switch (type)
	{
	case GL_UNSIGNED_BYTE:
	case GL_BYTE:
		return channels;
	case GL_UNSIGNED_SHORT:
	case GL_SHORT:
	case GL_HALF_FLOAT:
		return channels * 2;
	default:
		return channels * 4;
	}
}

// ---- the state --------------------------------------------------------------------------------------------------------------

typedef enum
{
	TT_2D,
	TT_2D_ARRAY,
	TT_3D,
	TT_CUBE,
	TT_CUBE_ARRAY,
	TT_BUFFER,
	TT_2D_MS,
	TT_2D_MS_ARRAY,
	TT_COUNT
} textarget_t;

static const struct
{
	GLenum target, binding;
} textargets[TT_COUNT] = {
	{GL_TEXTURE_2D, GL_TEXTURE_BINDING_2D},
	{GL_TEXTURE_2D_ARRAY, GL_TEXTURE_BINDING_2D_ARRAY},
	{GL_TEXTURE_3D, GL_TEXTURE_BINDING_3D},
	{GL_TEXTURE_CUBE_MAP, GL_TEXTURE_BINDING_CUBE_MAP},
	{GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_BINDING_CUBE_MAP_ARRAY},
	{GL_TEXTURE_BUFFER, GL_TEXTURE_BINDING_BUFFER},
	{GL_TEXTURE_2D_MULTISAMPLE, GL_TEXTURE_BINDING_2D_MULTISAMPLE},
	{GL_TEXTURE_2D_MULTISAMPLE_ARRAY, GL_TEXTURE_BINDING_2D_MULTISAMPLE_ARRAY},
};

typedef enum
{
	BT_ARRAY,
	BT_ELEMENTS,
	BT_COPY_READ,
	BT_COPY_WRITE,
	BT_PACK,
	BT_UNPACK,
	BT_DRAW_INDIRECT,
	BT_DISPATCH_INDIRECT,
	BT_TEXTURE,
	BT_UNIFORM,
	BT_STORAGE,
	BT_COUNT
} buftarget_t;

static const struct
{
	GLenum target, binding;
} buftargets[BT_COUNT] = {
	{GL_ARRAY_BUFFER, GL_ARRAY_BUFFER_BINDING},
	{GL_ELEMENT_ARRAY_BUFFER, GL_ELEMENT_ARRAY_BUFFER_BINDING},
	{GL_COPY_READ_BUFFER, GL_COPY_READ_BUFFER_BINDING},
	{GL_COPY_WRITE_BUFFER, GL_COPY_WRITE_BUFFER_BINDING},
	{GL_PIXEL_PACK_BUFFER, GL_PIXEL_PACK_BUFFER_BINDING},
	{GL_PIXEL_UNPACK_BUFFER, GL_PIXEL_UNPACK_BUFFER_BINDING},
	{GL_DRAW_INDIRECT_BUFFER, GL_DRAW_INDIRECT_BUFFER_BINDING},
	{GL_DISPATCH_INDIRECT_BUFFER, GL_DISPATCH_INDIRECT_BUFFER_BINDING},
	{GL_TEXTURE_BUFFER, GL_TEXTURE_BUFFER_BINDING},
	{GL_UNIFORM_BUFFER, GL_UNIFORM_BUFFER_BINDING},
	{GL_SHADER_STORAGE_BUFFER, GL_SHADER_STORAGE_BUFFER_BINDING},
};

#define MAX_UNITS	 192
#define MAX_BINDINGS 96
#define MAX_CAPS	 64

typedef struct
{
	GLuint	   buffer;
	GLintptr   offset;
	GLsizeiptr size;
} binding_t;

static struct
{
	GLuint			unit, bound[MAX_UNITS][TT_COUNT], sampler[MAX_UNITS];
	GLuint			buffer[BT_COUNT];
	binding_t		uniform[MAX_BINDINGS], storage[MAX_BINDINGS];
	GLuint			program, vertexarray, drawfbo, readfbo, renderbuffer;
	GLuint			activequery[4];
	GLenum			caps[MAX_CAPS]; // those that are on
	int				numcaps, groups;
	GLint			viewport[4], scissor[4];
	GLfloat			clearcolor[4], cleardepth, depthrange[2], polygonoffset[2];
	GLboolean		colormask[4], depthmask;
	GLenum			depthfunc, blendsrc, blenddst, blendequation, cullface, frontface, polygonmode;
	GLenum			stencilfunc, stencilfail, stencilzfail, stencilzpass;
	GLint			stencilref, clearstencil, swapinterval;
	GLuint			stencilmask, stencilwritemask;
	GLenum			cliporigin, clipdepth;
	GLint			packalignment, packrowlength, unpack[6]; // unpack: GL_UNPACK_SWAP_BYTES .. GL_UNPACK_ALIGNMENT
	GLDEBUGPROC		debugcallback;
	const void	   *debuguser;
	nullframebuffer_t windowfbo; // framebuffer 0
	nulltexture_t	unbound;	 // texture 0
	uintptr_t		fences;
	qboolean		started; // the one context was asked for
} state = {
	.scissor = {0, 0, 1, 1},
	.viewport = {0, 0, 1, 1},
	.cleardepth = 1.f,
	.depthrange = {0.f, 1.f},
	.colormask = {GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE},
	.depthmask = GL_TRUE,
	.depthfunc = GL_LESS,
	.blendsrc = GL_ONE,
	.blenddst = GL_ZERO,
	.blendequation = GL_FUNC_ADD,
	.cullface = GL_BACK,
	.frontface = GL_CCW,
	.polygonmode = GL_FILL,
	.stencilfunc = GL_ALWAYS,
	.stencilfail = GL_KEEP,
	.stencilzfail = GL_KEEP,
	.stencilzpass = GL_KEEP,
	.stencilmask = ~0u,
	.stencilwritemask = ~0u,
	.cliporigin = GL_LOWER_LEFT,
	.clipdepth = GL_NEGATIVE_ONE_TO_ONE,
	.packalignment = 4,
	.unpack = {0, 0, 0, 0, 0, 4},
	.windowfbo = {.drawbuffer = {GL_BACK}, .readbuffer = GL_BACK},
};

static double NowNs (void) { return Sys_DoubleTime () * 1e9; }

// ---- strings ----------------------------------------------------------------------------------------------------------------

// Only what the engine's desktop paths ask for and this file answers.
static const char *const extensions[] = {
#ifdef __ANDROID__
	"GL_EXT_buffer_storage",
	"GL_EXT_clip_control",
	"GL_EXT_clip_cull_distance",
	"GL_EXT_color_buffer_float",
	"GL_EXT_color_buffer_half_float",
	"GL_EXT_depth_clamp",
	"GL_EXT_shader_io_blocks",
#else
	"GL_ARB_bindless_texture",
	"GL_ARB_buffer_storage",
	"GL_ARB_clip_control",
	"GL_ARB_multi_bind",
	"GL_ARB_shader_draw_parameters",
	"GL_ARB_shader_viewport_layer_array",
#endif
	"GL_EXT_texture_filter_anisotropic",
};

const GLubyte *GLAPIENTRY glGetString (GLenum name)
{
	const char *s = NULL;
	switch (name)
	{
	case GL_VENDOR:
		s = "Quake VR";
		break;
	case GL_RENDERER:
		s = "null GL (draws nothing: gl_null.c)";
		break;
	case GL_VERSION:
#ifdef __ANDROID__
		s = "OpenGL ES 3.2 null";
#else
		s = "4.6.0 null";
#endif
		break;
	case GL_SHADING_LANGUAGE_VERSION:
		s = "4.60 null";
		break;
	}
	return (const GLubyte *) s;
}

const GLubyte *APIENTRY glGetStringi (GLenum name, GLuint index)
{
	return (const GLubyte *) (name == GL_EXTENSIONS && index < countof (extensions) ? extensions[index] : NULL);
}

// ---- glGet ------------------------------------------------------------------------------------------------------------------

static const nullframebuffer_t *Framebuffer (GLuint name)
{
	const nullframebuffer_t *f = name ? (const nullframebuffer_t *) Named (&framebuffers, name) : NULL;
	return f ? f : &state.windowfbo;
}

static int SamplesOf (GLuint fbo)
{
	const nullframebuffer_t *f = Framebuffer (fbo);
	int						 i;
	for (i = 0; i < MAX_ATTACHMENTS; i++)
	{
		if (f->attached[i].type == GL_TEXTURE)
		{
			const nulltexture_t *t = (const nulltexture_t *) Named (&textures, f->attached[i].name);
			if (t)
				return t->samples;
		}
		else if (f->attached[i].type == GL_RENDERBUFFER)
		{
			const nullrenderbuffer_t *r = (const nullrenderbuffer_t *) Named (&renderbuffers, f->attached[i].name);
			if (r)
				return r->samples;
		}
	}
	return 0;
}

// The values of `pname` into v (up to four); how many. One that nobody here knows is a single 0.
static int GetState (GLenum pname, double *v)
{
	int i;
	v[0] = v[1] = v[2] = v[3] = 0.0;
	for (i = 0; i < TT_COUNT; i++)
	{
		if (textargets[i].binding == pname)
		{
			v[0] = state.bound[state.unit][i];
			return 1;
		}
	}
	for (i = 0; i < BT_COUNT; i++)
	{
		if (buftargets[i].binding == pname)
		{
			v[0] = state.buffer[i];
			return 1;
		}
	}
	if (pname >= GL_UNPACK_SWAP_BYTES && pname <= GL_UNPACK_ALIGNMENT)
	{
		v[0] = state.unpack[pname - GL_UNPACK_SWAP_BYTES];
		return 1;
	}
	if (pname >= GL_DRAW_BUFFER0 && pname < GL_DRAW_BUFFER0 + 8)
	{
		v[0] = Framebuffer (state.drawfbo)->drawbuffer[pname - GL_DRAW_BUFFER0];
		return 1;
	}
	switch (pname)
	{
#define ONE(name, value)       \
	case name:                 \
		v[0] = (double) (value); \
		return 1;
#define SOME(name, from, count)           \
	case name:                            \
		for (i = 0; i < (count); i++)     \
			v[i] = (double) (from)[i];    \
		return (count);
		SOME (GL_VIEWPORT, state.viewport, 4)
		SOME (GL_SCISSOR_BOX, state.scissor, 4)
		SOME (GL_COLOR_CLEAR_VALUE, state.clearcolor, 4)
		SOME (GL_COLOR_WRITEMASK, state.colormask, 4)
		SOME (GL_DEPTH_RANGE, state.depthrange, 2)
		ONE (GL_DEPTH_CLEAR_VALUE, state.cleardepth)
		ONE (GL_DEPTH_FUNC, state.depthfunc)
		ONE (GL_DEPTH_WRITEMASK, state.depthmask)
		ONE (GL_STENCIL_FUNC, state.stencilfunc)
		ONE (GL_STENCIL_REF, state.stencilref)
		ONE (GL_STENCIL_VALUE_MASK, state.stencilmask)
		ONE (GL_STENCIL_WRITEMASK, state.stencilwritemask)
		ONE (GL_STENCIL_CLEAR_VALUE, state.clearstencil)
		ONE (GL_BLEND_SRC_RGB, state.blendsrc)
		ONE (GL_BLEND_SRC_ALPHA, state.blendsrc)
		ONE (GL_BLEND_DST_RGB, state.blenddst)
		ONE (GL_BLEND_DST_ALPHA, state.blenddst)
		ONE (GL_BLEND_EQUATION_RGB, state.blendequation)
		ONE (GL_BLEND_EQUATION_ALPHA, state.blendequation)
		ONE (GL_CULL_FACE_MODE, state.cullface)
		ONE (GL_FRONT_FACE, state.frontface)
		ONE (GL_CLIP_ORIGIN, state.cliporigin)
		ONE (GL_CLIP_DEPTH_MODE, state.clipdepth)
		ONE (GL_CURRENT_PROGRAM, state.program)
		ONE (GL_VERTEX_ARRAY_BINDING, state.vertexarray)
		ONE (GL_DRAW_FRAMEBUFFER_BINDING, state.drawfbo)
		ONE (GL_READ_FRAMEBUFFER_BINDING, state.readfbo)
		ONE (GL_RENDERBUFFER_BINDING, state.renderbuffer)
		ONE (GL_ACTIVE_TEXTURE, GL_TEXTURE0 + state.unit)
		ONE (GL_SAMPLER_BINDING, state.sampler[state.unit])
		ONE (GL_READ_BUFFER, Framebuffer (state.readfbo)->readbuffer)
		ONE (GL_SAMPLES, SamplesOf (state.drawfbo))
		ONE (GL_PACK_ALIGNMENT, state.packalignment)
		ONE (GL_PACK_ROW_LENGTH, state.packrowlength)
		ONE (GL_IMPLEMENTATION_COLOR_READ_FORMAT, GL_RGBA)
		ONE (GL_IMPLEMENTATION_COLOR_READ_TYPE, GL_UNSIGNED_BYTE)
		ONE (GL_DEBUG_GROUP_STACK_DEPTH, state.groups + 1)
		ONE (GL_TIMESTAMP, NowNs ())
		ONE (GL_MAJOR_VERSION, 4)
		ONE (GL_MINOR_VERSION, 6)
		ONE (GL_NUM_EXTENSIONS, countof (extensions))
		// the limits: a large PC card's
		ONE (GL_MAX_TEXTURE_SIZE, 32768)
		ONE (GL_MAX_3D_TEXTURE_SIZE, 16384)
		ONE (GL_MAX_ARRAY_TEXTURE_LAYERS, 2048)
		ONE (GL_MAX_CUBE_MAP_TEXTURE_SIZE, 32768)
		ONE (GL_MAX_RENDERBUFFER_SIZE, 32768)
		ONE (GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, 16)
		ONE (GL_MAX_TEXTURE_IMAGE_UNITS, 32)
		ONE (GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS, 32)
		ONE (GL_MAX_COMPUTE_TEXTURE_IMAGE_UNITS, 32)
		ONE (GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, MAX_UNITS)
		ONE (GL_MAX_SAMPLES, 32)
		ONE (GL_MAX_COLOR_TEXTURE_SAMPLES, 32)
		ONE (GL_MAX_DEPTH_TEXTURE_SAMPLES, 32)
		ONE (GL_MAX_INTEGER_SAMPLES, 32)
		ONE (GL_MAX_DRAW_BUFFERS, 8)
		ONE (GL_MAX_COLOR_ATTACHMENTS, 8)
		ONE (GL_MAX_CLIP_DISTANCES, 8)
		ONE (GL_MAX_VIEWPORTS, 16)
		ONE (GL_MAX_VERTEX_ATTRIBS, 16)
		ONE (GL_MAX_VERTEX_OUTPUT_COMPONENTS, 128)
		ONE (GL_MAX_FRAGMENT_INPUT_COMPONENTS, 128)
		ONE (GL_MAX_VARYING_COMPONENTS, 124)
		ONE (GL_MAX_VARYING_VECTORS, 31)
		ONE (GL_MAX_UNIFORM_BLOCK_SIZE, 65536)
		ONE (GL_MAX_UNIFORM_BUFFER_BINDINGS, MAX_BINDINGS)
		ONE (GL_MAX_VERTEX_UNIFORM_BLOCKS, 14)
		ONE (GL_MAX_FRAGMENT_UNIFORM_BLOCKS, 14)
		ONE (GL_MAX_COMPUTE_UNIFORM_BLOCKS, 14)
		ONE (GL_MAX_SHADER_STORAGE_BLOCK_SIZE, 0x7fffffff)
		ONE (GL_MAX_SHADER_STORAGE_BUFFER_BINDINGS, MAX_BINDINGS)
		ONE (GL_MAX_VERTEX_SHADER_STORAGE_BLOCKS, 16)
		ONE (GL_MAX_FRAGMENT_SHADER_STORAGE_BLOCKS, 16)
		ONE (GL_MAX_COMPUTE_SHADER_STORAGE_BLOCKS, 16)
		ONE (GL_MAX_COMBINED_SHADER_STORAGE_BLOCKS, 96)
		ONE (GL_MAX_IMAGE_UNITS, 8)
		ONE (GL_MAX_VERTEX_IMAGE_UNIFORMS, 8)
		ONE (GL_MAX_FRAGMENT_IMAGE_UNIFORMS, 8)
		ONE (GL_MAX_COMPUTE_IMAGE_UNIFORMS, 8)
		ONE (GL_MAX_COMBINED_IMAGE_UNIFORMS, 48)
		ONE (GL_MAX_COMPUTE_WORK_GROUP_INVOCATIONS, 1536)
		ONE (GL_MAX_COMPUTE_SHARED_MEMORY_SIZE, 49152)
		ONE (GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT, 16)
		ONE (GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, 256)
		ONE (GL_TEXTURE_BUFFER_OFFSET_ALIGNMENT, 16)
#undef ONE
#undef SOME
	}
	return 1;
}

void GLAPIENTRY glGetIntegerv (GLenum pname, GLint *params)
{
	double	  v[4];
	const int n = GetState (pname, v);
	int		  i;
	for (i = 0; i < n; i++)
		params[i] = v[i] > 2147483647.0 ? (GLint) (GLuint) v[i] : (GLint) v[i];
}

void GLAPIENTRY glGetFloatv (GLenum pname, GLfloat *params)
{
	double	  v[4];
	const int n = GetState (pname, v);
	int		  i;
	for (i = 0; i < n; i++)
		params[i] = (GLfloat) v[i];
}

void GLAPIENTRY glGetBooleanv (GLenum pname, GLboolean *params)
{
	double	  v[4];
	const int n = GetState (pname, v);
	int		  i;
	for (i = 0; i < n; i++)
		params[i] = v[i] != 0.0;
}

static void APIENTRY glGetInteger64v (GLenum pname, GLint64 *params)
{
	double	  v[4];
	const int n = GetState (pname, v);
	int		  i;
	for (i = 0; i < n; i++)
		params[i] = (GLint64) v[i];
}

static const binding_t *IndexedBinding (GLenum pname, GLuint index)
{
	if (index >= MAX_BINDINGS)
		return NULL;
	switch (pname)
	{
	case GL_UNIFORM_BUFFER_BINDING:
	case GL_UNIFORM_BUFFER_START:
	case GL_UNIFORM_BUFFER_SIZE:
		return &state.uniform[index];
	case GL_SHADER_STORAGE_BUFFER_BINDING:
	case GL_SHADER_STORAGE_BUFFER_START:
	case GL_SHADER_STORAGE_BUFFER_SIZE:
		return &state.storage[index];
	}
	return NULL;
}

static void APIENTRY glGetInteger64i_v (GLenum pname, GLuint index, GLint64 *params)
{
	const binding_t *b = IndexedBinding (pname, index);
	switch (pname)
	{
	case GL_UNIFORM_BUFFER_START:
	case GL_SHADER_STORAGE_BUFFER_START:
		*params = b ? b->offset : 0;
		break;
	case GL_UNIFORM_BUFFER_SIZE:
	case GL_SHADER_STORAGE_BUFFER_SIZE:
		*params = b ? b->size : 0;
		break;
	case GL_SAMPLE_MASK_VALUE:
		*params = -1;
		break;
	case GL_MAX_COMPUTE_WORK_GROUP_COUNT:
		*params = 65535;
		break;
	case GL_MAX_COMPUTE_WORK_GROUP_SIZE:
		*params = 1024;
		break;
	default:
		*params = b ? b->buffer : 0;
	}
}

static void APIENTRY glGetIntegeri_v (GLenum pname, GLuint index, GLint *params)
{
	GLint64 v;
	glGetInteger64i_v (pname, index, &v);
	*params = (GLint) v;
}

GLenum GLAPIENTRY glGetError (void) { return GL_NO_ERROR; }
static GLenum APIENTRY glGetGraphicsResetStatus (void) { return GL_NO_ERROR; }

// ---- plain state ------------------------------------------------------------------------------------------------------------

GLboolean GLAPIENTRY glIsEnabled (GLenum cap)
{
	int i;
	for (i = 0; i < state.numcaps; i++)
		if (state.caps[i] == cap)
			return GL_TRUE;
	return GL_FALSE;
}

void GLAPIENTRY glEnable (GLenum cap)
{
	if (!glIsEnabled (cap) && state.numcaps < MAX_CAPS)
		state.caps[state.numcaps++] = cap;
}

void GLAPIENTRY glDisable (GLenum cap)
{
	int i;
	for (i = 0; i < state.numcaps; i++)
		if (state.caps[i] == cap)
			state.caps[i--] = state.caps[--state.numcaps];
}

void GLAPIENTRY glClearColor (GLclampf red, GLclampf green, GLclampf blue, GLclampf alpha)
{
	state.clearcolor[0] = red;
	state.clearcolor[1] = green;
	state.clearcolor[2] = blue;
	state.clearcolor[3] = alpha;
}
void GLAPIENTRY glColorMask (GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
{
	state.colormask[0] = red;
	state.colormask[1] = green;
	state.colormask[2] = blue;
	state.colormask[3] = alpha;
}
void GLAPIENTRY glScissor (GLint x, GLint y, GLsizei width, GLsizei height)
{
	state.scissor[0] = x;
	state.scissor[1] = y;
	state.scissor[2] = width;
	state.scissor[3] = height;
}
void GLAPIENTRY glViewport (GLint x, GLint y, GLsizei width, GLsizei height)
{
	state.viewport[0] = x;
	state.viewport[1] = y;
	state.viewport[2] = width;
	state.viewport[3] = height;
}
void APIENTRY glViewportIndexedf (GLuint index, GLfloat x, GLfloat y, GLfloat w, GLfloat h)
{
	if (!index)
		glViewport ((GLint) x, (GLint) y, (GLsizei) w, (GLsizei) h);
}
void GLAPIENTRY glBlendFunc (GLenum sfactor, GLenum dfactor) { state.blendsrc = sfactor, state.blenddst = dfactor; }
void APIENTRY glBlendFunci (GLuint buf, GLenum sfactor, GLenum dfactor)
{
	if (!buf)
		glBlendFunc (sfactor, dfactor);
}
void APIENTRY glBlendFuncSeparate (GLenum srgb, GLenum drgb, GLenum salpha, GLenum dalpha)
{
	UNUSED (salpha), UNUSED (dalpha);
	glBlendFunc (srgb, drgb);
}
void APIENTRY glBlendEquation (GLenum mode) { state.blendequation = mode; }
void APIENTRY glBlendEquationSeparate (GLenum rgb, GLenum alpha) { UNUSED (alpha), state.blendequation = rgb; }
void GLAPIENTRY glCullFace (GLenum mode) { state.cullface = mode; }
void GLAPIENTRY glFrontFace (GLenum mode) { state.frontface = mode; }
void GLAPIENTRY glPolygonMode (GLenum face, GLenum mode) { UNUSED (face), state.polygonmode = mode; }
void GLAPIENTRY glPolygonOffset (GLfloat factor, GLfloat units) { state.polygonoffset[0] = factor, state.polygonoffset[1] = units; }
void GLAPIENTRY glClearDepth (GLclampd depth) { state.cleardepth = (GLfloat) depth; }
void APIENTRY glClearDepthf (GLfloat d) { state.cleardepth = d; }
void GLAPIENTRY glDepthFunc (GLenum func) { state.depthfunc = func; }
void GLAPIENTRY glDepthMask (GLboolean flag) { state.depthmask = flag; }
void GLAPIENTRY glDepthRange (GLclampd near_val, GLclampd far_val) { state.depthrange[0] = (GLfloat) near_val, state.depthrange[1] = (GLfloat) far_val; }
void APIENTRY glDepthRangef (GLfloat n, GLfloat f) { state.depthrange[0] = n, state.depthrange[1] = f; }
void GLAPIENTRY glStencilFunc (GLenum func, GLint ref, GLuint mask) { state.stencilfunc = func, state.stencilref = ref, state.stencilmask = mask; }
void GLAPIENTRY glStencilMask (GLuint mask) { state.stencilwritemask = mask; }
void GLAPIENTRY glStencilOp (GLenum fail, GLenum zfail, GLenum zpass) { state.stencilfail = fail, state.stencilzfail = zfail, state.stencilzpass = zpass; }
void GLAPIENTRY glClearStencil (GLint s) { state.clearstencil = s; }
void APIENTRY glClipControl (GLenum origin, GLenum depth) { state.cliporigin = origin, state.clipdepth = depth; }
void APIENTRY glMinSampleShading (GLfloat value) { UNUSED (value); }
void GLAPIENTRY glColor3f (GLfloat red, GLfloat green, GLfloat blue) { UNUSED (red), UNUSED (green), UNUSED (blue); }

void GLAPIENTRY glPixelStorei (GLenum pname, GLint param)
{
	if (pname >= GL_UNPACK_SWAP_BYTES && pname <= GL_UNPACK_ALIGNMENT)
		state.unpack[pname - GL_UNPACK_SWAP_BYTES] = param;
	else if (pname == GL_PACK_ALIGNMENT)
		state.packalignment = param;
	else if (pname == GL_PACK_ROW_LENGTH)
		state.packrowlength = param;
}

// ---- draws, clears, waits: nothing --------------------------------------------------------------------------------------------

void GLAPIENTRY glClear (GLbitfield mask) { UNUSED (mask); }
void APIENTRY glClearBufferfv (GLenum buffer, GLint drawbuffer, const GLfloat *value) { UNUSED (buffer), UNUSED (drawbuffer), UNUSED (value); }
void GLAPIENTRY glFinish (void) {}
void GLAPIENTRY glFlush (void) {}
void APIENTRY glMemoryBarrier (GLbitfield barriers) { UNUSED (barriers); }
void APIENTRY glDispatchCompute (GLuint x, GLuint y, GLuint z) { UNUSED (x), UNUSED (y), UNUSED (z); }
void GLAPIENTRY glDrawArrays (GLenum mode, GLint first, GLsizei count) { UNUSED (mode), UNUSED (first), UNUSED (count); }
void GLAPIENTRY glDrawElements (GLenum mode, GLsizei count, GLenum type, const GLvoid *indices)
{
	UNUSED (mode), UNUSED (count), UNUSED (type), UNUSED (indices);
}
void APIENTRY glDrawElementsBaseVertex (GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex)
{
	UNUSED (mode), UNUSED (count), UNUSED (type), UNUSED (indices), UNUSED (basevertex);
}
void APIENTRY glDrawArraysInstanced (GLenum mode, GLint first, GLsizei count, GLsizei primcount)
{
	UNUSED (mode), UNUSED (first), UNUSED (count), UNUSED (primcount);
}
void APIENTRY glDrawElementsInstanced (GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount)
{
	UNUSED (mode), UNUSED (count), UNUSED (type), UNUSED (indices), UNUSED (instancecount);
}
void APIENTRY glDrawElementsInstancedBaseVertex (GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount, GLint basevertex)
{
	UNUSED (mode), UNUSED (count), UNUSED (type), UNUSED (indices), UNUSED (instancecount), UNUSED (basevertex);
}
void APIENTRY glDrawElementsIndirect (GLenum mode, GLenum type, const void *indirect) { UNUSED (mode), UNUSED (type), UNUSED (indirect); }
void APIENTRY glMultiDrawElementsIndirect (GLenum mode, GLenum type, const void *indirect, GLsizei drawcount, GLsizei stride)
{
	UNUSED (mode), UNUSED (type), UNUSED (indirect), UNUSED (drawcount), UNUSED (stride);
}

// ---- buffers ------------------------------------------------------------------------------------------------------------------

static int BufferTarget (GLenum target)
{
	int i;
	for (i = 0; i < BT_COUNT && buftargets[i].target != target; i++)
		;
	return i;
}

static nullbuffer_t *BoundBuffer (GLenum target)
{
	const int t = BufferTarget (target);
	return t < BT_COUNT ? (nullbuffer_t *) Named (&buffers, state.buffer[t]) : NULL;
}

void APIENTRY glGenBuffers (GLsizei n, GLuint *names) { NewNames (&buffers, n, names); }
void APIENTRY glDeleteBuffers (GLsizei n, const GLuint *names)
{
	GLsizei i;
	int		t;
	for (i = 0; i < n; i++)
	{
		nullbuffer_t *b = (nullbuffer_t *) Named (&buffers, names[i]);
		if (!b)
			continue;
		free (b->data);
		DropName (&buffers, names[i]);
		for (t = 0; t < BT_COUNT; t++)
			if (state.buffer[t] == names[i])
				state.buffer[t] = 0;
	}
}
static GLboolean APIENTRY glIsBuffer (GLuint name)
{
	const nullbuffer_t *b = (const nullbuffer_t *) Named (&buffers, name);
	return b && b->target;
}
void APIENTRY glBindBuffer (GLenum target, GLuint buffer)
{
	const int	  t = BufferTarget (target);
	nullbuffer_t *b = (nullbuffer_t *) Named (&buffers, buffer);
	if (t < BT_COUNT)
		state.buffer[t] = buffer;
	if (b)
		b->target = target;
}
void APIENTRY glBindBufferRange (GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size)
{
	const binding_t b = {buffer, offset, size};
	glBindBuffer (target, buffer);
	if (index < MAX_BINDINGS && target == GL_UNIFORM_BUFFER)
		state.uniform[index] = b;
	else if (index < MAX_BINDINGS && target == GL_SHADER_STORAGE_BUFFER)
		state.storage[index] = b;
}
void APIENTRY glBindBuffersRange (GLenum target, GLuint first, GLsizei count, const GLuint *names, const GLintptr *offsets, const GLsizeiptr *sizes)
{
	const int	 t = BufferTarget (target);
	const GLuint bound = t < BT_COUNT ? state.buffer[t] : 0;
	GLsizei		 i;
	for (i = 0; i < count; i++)
		glBindBufferRange (target, first + i, names ? names[i] : 0, names ? offsets[i] : 0, names ? sizes[i] : 0);
	if (t < BT_COUNT)
		state.buffer[t] = bound;
}
void APIENTRY glBufferData (GLenum target, GLsizeiptr size, const GLvoid *data, GLenum usage)
{
	nullbuffer_t *b = BoundBuffer (target);
	if (!b || size < 0)
		return;
	if ((size_t) size > b->capacity || (size_t) size < b->capacity / 4)
	{
		free (b->data);
		b->data = (byte *) calloc (1, q_max ((size_t) size, (size_t) 1));
		b->capacity = size;
		if (!b->data)
			Sys_Error ("gl_null.c: no memory for a buffer of %u bytes", (unsigned) size);
	}
	b->size = size;
	b->usage = usage;
	b->mapped = false;
	if (data)
		memcpy (b->data, data, size);
}
void APIENTRY glBufferStorage (GLenum target, GLsizeiptr size, const void *data, GLbitfield flags) { glBufferData (target, size, data, flags); }

// `size` bytes at `offset` of what is bound to `target`; NULL when it hasn't got them.
static byte *BufferPart (GLenum target, GLintptr offset, GLsizeiptr size)
{
	const nullbuffer_t *b = BoundBuffer (target);
	return b && offset >= 0 && size >= 0 && (size_t) offset + (size_t) size <= b->size ? b->data + offset : NULL;
}
void APIENTRY glBufferSubData (GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid *data)
{
	byte *to = BufferPart (target, offset, size);
	if (to && size)
		memcpy (to, data, size);
}
static void APIENTRY glGetBufferSubData (GLenum target, GLintptr offset, GLsizeiptr size, void *data)
{
	const byte *from = BufferPart (target, offset, size);
	if (from && size)
		memcpy (data, from, size);
}
void APIENTRY glCopyBufferSubData (GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size)
{
	const byte *from = BufferPart (readTarget, readOffset, size);
	byte	   *to = BufferPart (writeTarget, writeOffset, size);
	if (from && to && size)
		memmove (to, from, size);
}
void *APIENTRY glMapBufferRange (GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access)
{
	nullbuffer_t *b = BoundBuffer (target);
	byte		 *part = BufferPart (target, offset, length);
	UNUSED (access);
	if (part)
		b->mapped = true;
	return part;
}
GLvoid *APIENTRY glMapBuffer (GLenum target, GLenum access)
{
	const nullbuffer_t *b = BoundBuffer (target);
	return b ? glMapBufferRange (target, 0, b->size, access) : NULL;
}
GLboolean APIENTRY glUnmapBuffer (GLenum target)
{
	nullbuffer_t *b = BoundBuffer (target);
	if (b)
		b->mapped = false;
	return b != NULL;
}
void APIENTRY glFlushMappedBufferRange (GLenum target, GLintptr offset, GLsizeiptr length) { UNUSED (target), UNUSED (offset), UNUSED (length); }

static GLint64 BufferParameter (const nullbuffer_t *b, GLenum pname)
{
	if (!b)
		return 0;
	switch (pname)
	{
	case GL_BUFFER_SIZE:
		return b->size;
	case GL_BUFFER_MAPPED:
		return b->mapped;
	case GL_BUFFER_USAGE:
		return b->usage;
	}
	return 0;
}
static void APIENTRY glGetBufferParameteriv (GLenum target, GLenum pname, GLint *params) { *params = (GLint) BufferParameter (BoundBuffer (target), pname); }
static void APIENTRY glGetNamedBufferParameteri64v (GLuint buffer, GLenum pname, GLint64 *params)
{
	*params = BufferParameter ((const nullbuffer_t *) Named (&buffers, buffer), pname);
}

// ---- textures -----------------------------------------------------------------------------------------------------------------

static int TextureTarget (GLenum target)
{
	int i;
	if (target >= GL_TEXTURE_CUBE_MAP_POSITIVE_X && target <= GL_TEXTURE_CUBE_MAP_NEGATIVE_Z)
		return TT_CUBE;
	for (i = 0; i < TT_COUNT && textargets[i].target != target; i++)
		;
	return i;
}

static nulltexture_t *BoundTexture (GLenum target)
{
	const int	   t = TextureTarget (target);
	nulltexture_t *tex = t < TT_COUNT ? (nulltexture_t *) Named (&textures, state.bound[state.unit][t]) : NULL;
	return tex ? tex : &state.unbound;
}

static void FirstBind (nulltexture_t *t, GLenum target)
{
	int i;
	if (!t || t->target)
		return;
	t->target = target;
	t->maxlevel = 1000;
	t->minfilter = GL_NEAREST_MIPMAP_LINEAR;
	t->magfilter = GL_LINEAR;
	t->comparefunc = GL_LEQUAL;
	t->stencilmode = GL_DEPTH_COMPONENT;
	t->anisotropy = 1.f;
	for (i = 0; i < 3; i++)
		t->wrap[i] = GL_REPEAT;
}

void GLAPIENTRY glGenTextures (GLsizei n, GLuint *names) { NewNames (&textures, n, names); }
void GLAPIENTRY glDeleteTextures (GLsizei n, const GLuint *names)
{
	GLsizei i;
	int		u, t;
	for (i = 0; i < n; i++)
	{
		if (!names[i] || !Named (&textures, names[i]))
			continue;
		free (((nulltexture_t *) Named (&textures, names[i]))->volume);
		DropName (&textures, names[i]);
		for (u = 0; u < MAX_UNITS; u++)
			for (t = 0; t < TT_COUNT; t++)
				if (state.bound[u][t] == names[i])
					state.bound[u][t] = 0;
	}
}
GLboolean GLAPIENTRY glIsTexture (GLuint texture)
{
	const nulltexture_t *t = (const nulltexture_t *) Named (&textures, texture);
	return t && t->target;
}
void APIENTRY glActiveTexture (GLenum texture)
{
	if (texture >= GL_TEXTURE0 && texture < GL_TEXTURE0 + MAX_UNITS)
		state.unit = texture - GL_TEXTURE0;
}
void GLAPIENTRY glBindTexture (GLenum target, GLuint texture)
{
	const int t = TextureTarget (target);
	if (t < TT_COUNT)
		state.bound[state.unit][t] = texture;
	FirstBind ((nulltexture_t *) Named (&textures, texture), target);
}
void APIENTRY glBindTextures (GLuint first, GLsizei count, const GLuint *names)
{
	GLsizei i;
	for (i = 0; i < count && first + i < MAX_UNITS; i++)
	{
		const nulltexture_t *t = names ? (const nulltexture_t *) Named (&textures, names[i]) : NULL;
		const int			 target = t ? TextureTarget (t->target) : TT_COUNT;
		if (target < TT_COUNT)
			state.bound[first + i][target] = names[i];
		else
			memset (state.bound[first + i], 0, sizeof (state.bound[first + i]));
	}
}
void APIENTRY glBindImageTexture (GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer, GLenum access, GLenum format)
{
	UNUSED (unit), UNUSED (texture), UNUSED (level), UNUSED (layered), UNUSED (layer), UNUSED (access), UNUSED (format);
}
void APIENTRY glBindImageTextures (GLuint first, GLsizei count, const GLuint *names) { UNUSED (first), UNUSED (count), UNUSED (names); }

static void SetLevel (nulltexture_t *t, int level, int w, int h, int d, GLenum format)
{
	if (level < 0 || level >= MAX_LEVELS)
		return;
	t->level[level].w = w;
	t->level[level].h = h;
	t->level[level].d = d;
	t->level[level].format = format;
}
static void SetChain (nulltexture_t *t, int from, int levels) // each level half the one before; only a 3D one's depth halves
{
	int i;
	for (i = from; i < levels && i < MAX_LEVELS; i++)
		SetLevel (t, i, q_max (t->level[i - 1].w >> 1, 1), q_max (t->level[i - 1].h >> 1, 1),
			t->target == GL_TEXTURE_3D ? q_max (t->level[i - 1].d >> 1, 1) : t->level[i - 1].d, t->level[i - 1].format);
}
void GLAPIENTRY glTexImage2D (GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const GLvoid *pixels)
{
	UNUSED (border), UNUSED (format), UNUSED (type), UNUSED (pixels);
	SetLevel (BoundTexture (target), level, width, height, 1, internalFormat);
}
void APIENTRY glTexImage3D (GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const GLvoid *pixels)
{
	nulltexture_t *t = BoundTexture (target);
	UNUSED (border);
	SetLevel (t, level, width, height, depth, internalFormat);
	if (target == GL_TEXTURE_3D && level == 0 && t != &state.unbound)
	{
		free (t->volume);
		t->volume = internalFormat == GL_R8 ? (byte *) calloc ((size_t) width * height, depth) : NULL;
		if (pixels)
			glTexSubImage3D (target, 0, 0, 0, 0, width, height, depth, format, type, pixels);
	}
}
void GLAPIENTRY glTexSubImage2D (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid *pixels)
{
	UNUSED (target), UNUSED (level), UNUSED (xoffset), UNUSED (yoffset), UNUSED (width), UNUSED (height), UNUSED (format), UNUSED (type), UNUSED (pixels);
}
void APIENTRY glTexSubImage3D (GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const GLvoid *pixels)
{
	const nulltexture_t *t = BoundTexture (target);
	const size_t		 align = q_max (state.unpack[GL_UNPACK_ALIGNMENT - GL_UNPACK_SWAP_BYTES], 1), stride = (width + align - 1) / align * align;
	int					 y, z;
	if (!t->volume || level || format != GL_RED || type != GL_UNSIGNED_BYTE || xoffset + width > t->level[0].w || yoffset + height > t->level[0].h || zoffset + depth > t->level[0].d)
		return;
	for (z = 0; z < depth; z++)
		for (y = 0; y < height; y++)
			memcpy (t->volume + ((size_t) (zoffset + z) * t->level[0].h + yoffset + y) * t->level[0].w + xoffset, (const byte *) pixels + stride * ((size_t) z * height + y), width);
}
void APIENTRY glTexStorage3D (GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth)
{
	nulltexture_t *t = BoundTexture (target);
	SetLevel (t, 0, width, height, depth, internalFormat);
	SetChain (t, 1, levels);
	t->immutable = true;
	t->levels = levels;
}
void APIENTRY glTexStorage2D (GLenum target, GLsizei levels, GLenum internalFormat, GLsizei width, GLsizei height)
{
	glTexStorage3D (target, levels, internalFormat, width, height, 1);
}
static void APIENTRY glTexStorage3DMultisample (GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLboolean fixedsamplelocations)
{
	UNUSED (fixedsamplelocations);
	glTexStorage3D (target, 1, internalFormat, width, height, depth);
	BoundTexture (target)->samples = samples;
}
void APIENTRY glTexStorage2DMultisample (GLenum target, GLsizei samples, GLenum internalFormat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations)
{
	glTexStorage3DMultisample (target, samples, internalFormat, width, height, 1, fixedsamplelocations);
}
static void APIENTRY glTexBufferRange (GLenum target, GLenum internalFormat, GLuint buffer, GLintptr offset, GLsizeiptr size)
{
	UNUSED (target), UNUSED (internalFormat), UNUSED (buffer), UNUSED (offset), UNUSED (size);
}
static void APIENTRY glTextureView (GLuint texture, GLenum target, GLuint from, GLenum internalFormat, GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers)
{
	nulltexture_t		*t = (nulltexture_t *) Named (&textures, texture);
	const nulltexture_t *o = (const nulltexture_t *) Named (&textures, from);
	GLuint				 i;
	UNUSED (minlayer);
	if (!t || !o)
		return;
	FirstBind (t, target);
	for (i = 0; i < numlevels && minlevel + i < MAX_LEVELS; i++)
		SetLevel (t, i, o->level[minlevel + i].w, o->level[minlevel + i].h, target == GL_TEXTURE_CUBE_MAP ? 1 : (int) numlayers, internalFormat);
	t->immutable = true;
	t->levels = numlevels;
	t->samples = o->samples;
}
void APIENTRY glGenerateMipmap (GLenum target)
{
	nulltexture_t *t = BoundTexture (target);
	int			   size, levels = 1;
	if (t->immutable || !t->level[0].w)
		return;
	for (size = q_max (t->level[0].w, t->level[0].h); size > 1; size >>= 1)
		levels++;
	SetChain (t, 1, levels);
}
static void APIENTRY glCopyImageSubData (GLuint src, GLenum srctarget, GLint srclevel, GLint srcx, GLint srcy, GLint srcz, GLuint dst, GLenum dsttarget, GLint dstlevel,
	GLint dstx, GLint dsty, GLint dstz, GLsizei w, GLsizei h, GLsizei d)
{
	UNUSED (src), UNUSED (srctarget), UNUSED (srclevel), UNUSED (srcx), UNUSED (srcy), UNUSED (srcz), UNUSED (dst), UNUSED (dsttarget), UNUSED (dstlevel);
	UNUSED (dstx), UNUSED (dsty), UNUSED (dstz), UNUSED (w), UNUSED (h), UNUSED (d);
}
static void APIENTRY glClearTexImage (GLuint texture, GLint level, GLenum format, GLenum type, const void *data)
{
	UNUSED (texture), UNUSED (level), UNUSED (format), UNUSED (type), UNUSED (data);
}
GLuint64 APIENTRY glGetTextureHandleARB (GLuint texture) { return 0x100000000ull | texture; }
GLuint64 APIENTRY glGetTextureSamplerHandleARB (GLuint texture, GLuint sampler) { return (GLuint64) (sampler + 2) << 32 | texture; }
void APIENTRY glMakeTextureHandleResidentARB (GLuint64 handle) { UNUSED (handle); }
void APIENTRY glMakeTextureHandleNonResidentARB (GLuint64 handle) { UNUSED (handle); }

void GLAPIENTRY glTexParameterf (GLenum target, GLenum pname, GLfloat param)
{
	nulltexture_t *t = BoundTexture (target);
	switch (pname)
	{
	case GL_TEXTURE_BASE_LEVEL:
		t->baselevel = (GLint) param;
		break;
	case GL_TEXTURE_MAX_LEVEL:
		t->maxlevel = (GLint) param;
		break;
	case GL_TEXTURE_MIN_FILTER:
		t->minfilter = (GLint) param;
		break;
	case GL_TEXTURE_MAG_FILTER:
		t->magfilter = (GLint) param;
		break;
	case GL_TEXTURE_WRAP_S:
		t->wrap[0] = (GLint) param;
		break;
	case GL_TEXTURE_WRAP_T:
		t->wrap[1] = (GLint) param;
		break;
	case GL_TEXTURE_WRAP_R:
		t->wrap[2] = (GLint) param;
		break;
	case GL_TEXTURE_COMPARE_MODE:
		t->comparemode = (GLint) param;
		break;
	case GL_TEXTURE_COMPARE_FUNC:
		t->comparefunc = (GLint) param;
		break;
	case GL_DEPTH_STENCIL_TEXTURE_MODE:
		t->stencilmode = (GLint) param;
		break;
	case GL_TEXTURE_LOD_BIAS:
		t->lodbias = param;
		break;
	case GL_TEXTURE_MAX_ANISOTROPY_EXT:
		t->anisotropy = param;
		break;
	}
}
void GLAPIENTRY glTexParameteri (GLenum target, GLenum pname, GLint param) { glTexParameterf (target, pname, (GLfloat) param); }
void GLAPIENTRY glTexParameterfv (GLenum target, GLenum pname, const GLfloat *params)
{
	if (pname == GL_TEXTURE_BORDER_COLOR)
		memcpy (BoundTexture (target)->border, params, sizeof (state.unbound.border));
	else
		glTexParameterf (target, pname, params[0]);
}
static double TextureParameter (const nulltexture_t *t, GLenum pname)
{
	switch (pname)
	{
	case GL_TEXTURE_TARGET:
		return t->target;
	case GL_TEXTURE_IMMUTABLE_FORMAT:
		return t->immutable;
	case GL_TEXTURE_IMMUTABLE_LEVELS:
		return t->levels;
	case GL_TEXTURE_BASE_LEVEL:
		return t->baselevel;
	case GL_TEXTURE_MAX_LEVEL:
		return t->maxlevel;
	case GL_TEXTURE_MIN_FILTER:
		return t->minfilter;
	case GL_TEXTURE_MAG_FILTER:
		return t->magfilter;
	case GL_TEXTURE_WRAP_S:
		return t->wrap[0];
	case GL_TEXTURE_WRAP_T:
		return t->wrap[1];
	case GL_TEXTURE_WRAP_R:
		return t->wrap[2];
	case GL_TEXTURE_COMPARE_MODE:
		return t->comparemode;
	case GL_TEXTURE_COMPARE_FUNC:
		return t->comparefunc;
	case GL_DEPTH_STENCIL_TEXTURE_MODE:
		return t->stencilmode;
	case GL_TEXTURE_LOD_BIAS:
		return t->lodbias;
	case GL_TEXTURE_MAX_ANISOTROPY_EXT:
		return t->anisotropy;
	}
	return 0.0;
}
void GLAPIENTRY glGetTexParameterfv (GLenum target, GLenum pname, GLfloat *params)
{
	if (pname == GL_TEXTURE_BORDER_COLOR)
		memcpy (params, BoundTexture (target)->border, sizeof (state.unbound.border));
	else
		*params = (GLfloat) TextureParameter (BoundTexture (target), pname);
}
void GLAPIENTRY glGetTexParameteriv (GLenum target, GLenum pname, GLint *params) { *params = (GLint) TextureParameter (BoundTexture (target), pname); }
static void APIENTRY glGetTextureParameteriv (GLuint texture, GLenum pname, GLint *params)
{
	const nulltexture_t *t = (const nulltexture_t *) Named (&textures, texture);
	*params = t ? (GLint) TextureParameter (t, pname) : 0;
}

static GLint FormatParameter (GLenum internalFormat, GLenum pname) // of a texture's level or a renderbuffer
{
	const nullformat_t *f = FormatOf (internalFormat);
	switch (pname)
	{
	case GL_TEXTURE_RED_SIZE:
	case GL_RENDERBUFFER_RED_SIZE:
		return f->r;
	case GL_TEXTURE_GREEN_SIZE:
	case GL_RENDERBUFFER_GREEN_SIZE:
		return f->g;
	case GL_TEXTURE_BLUE_SIZE:
	case GL_RENDERBUFFER_BLUE_SIZE:
		return f->b;
	case GL_TEXTURE_ALPHA_SIZE:
	case GL_RENDERBUFFER_ALPHA_SIZE:
		return f->a;
	case GL_TEXTURE_DEPTH_SIZE:
	case GL_RENDERBUFFER_DEPTH_SIZE:
		return f->depth;
	case GL_TEXTURE_STENCIL_SIZE:
	case GL_RENDERBUFFER_STENCIL_SIZE:
		return f->stencil;
	case GL_TEXTURE_RED_TYPE:
		return f->r ? f->type : GL_NONE;
	case GL_TEXTURE_GREEN_TYPE:
		return f->g ? f->type : GL_NONE;
	case GL_TEXTURE_BLUE_TYPE:
		return f->b ? f->type : GL_NONE;
	case GL_TEXTURE_ALPHA_TYPE:
		return f->a ? f->type : GL_NONE;
	case GL_TEXTURE_DEPTH_TYPE:
		return f->depth ? f->type : GL_NONE;
	case GL_TEXTURE_COMPRESSED:
		return f->blockbytes != 0;
	}
	return 0;
}
static GLint LevelParameter (const nulltexture_t *t, GLint level, GLenum pname)
{
	if (level < 0 || level >= MAX_LEVELS || !t->level[level].w)
		return 0;
	switch (pname)
	{
	case GL_TEXTURE_WIDTH:
		return t->level[level].w;
	case GL_TEXTURE_HEIGHT:
		return t->level[level].h;
	case GL_TEXTURE_DEPTH:
		return t->level[level].d;
	case GL_TEXTURE_SAMPLES:
		return t->samples;
	case GL_TEXTURE_INTERNAL_FORMAT:
		return t->level[level].format;
	case GL_TEXTURE_COMPRESSED_IMAGE_SIZE:
		return ((t->level[level].w + 3) / 4) * ((t->level[level].h + 3) / 4) * q_max (t->level[level].d, 1) * FormatOf (t->level[level].format)->blockbytes;
	}
	return FormatParameter (t->level[level].format, pname);
}
void GLAPIENTRY glGetTexLevelParameteriv (GLenum target, GLint level, GLenum pname, GLint *params) { *params = LevelParameter (BoundTexture (target), level, pname); }
static void APIENTRY glGetTextureLevelParameteriv (GLuint texture, GLint level, GLenum pname, GLint *params)
{
	const nulltexture_t *t = (const nulltexture_t *) Named (&textures, texture);
	*params = t ? LevelParameter (t, level, pname) : 0;
}

// `rows` rows of `width` pixels of zeros, as the pack state lays them out: into the memory at `out`, or, with a pack buffer
// bound, into the buffer at the offset `out`.
static void ReadZeros (int width, int rows, GLenum format, GLenum type, GLvoid *out)
{
	const size_t rowbytes = PixelBytes (format, type) * width;
	const size_t align = q_max (state.packalignment, 1);
	const size_t stride = (PixelBytes (format, type) * (state.packrowlength ? state.packrowlength : width) + align - 1) / align * align;
	byte		*to = (byte *) out;
	int			 i;
	if (width <= 0 || rows <= 0)
		return;
	if (state.buffer[BT_PACK])
		to = BufferPart (GL_PIXEL_PACK_BUFFER, (GLintptr) out, stride * (rows - 1) + rowbytes);
	for (i = 0; to && i < rows; i++)
		memset (to + stride * i, 0, rowbytes);
}
void GLAPIENTRY glReadPixels (GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLvoid *pixels)
{
	UNUSED (x), UNUSED (y);
	ReadZeros (width, height, format, type, pixels);
}
void GLAPIENTRY glGetTexImage (GLenum target, GLint level, GLenum format, GLenum type, GLvoid *pixels)
{
	const nulltexture_t *t = BoundTexture (target);
	if (t->volume && !level && format == GL_RED && type == GL_UNSIGNED_BYTE && state.packalignment == 1)
		memcpy (pixels, t->volume, (size_t) t->level[0].w * t->level[0].h * t->level[0].d);
	else if (level >= 0 && level < MAX_LEVELS)
		ReadZeros (t->level[level].w, t->level[level].h * q_max (t->level[level].d, 1), format, type, pixels);
}

// ---- samplers, vertex arrays ----------------------------------------------------------------------------------------------------

void APIENTRY glGenSamplers (GLsizei n, GLuint *names) { NewNames (&samplers, n, names); }
void APIENTRY glDeleteSamplers (GLsizei n, const GLuint *names) { DropNames (&samplers, n, names); }
void APIENTRY glSamplerParameteri (GLuint sampler, GLenum pname, GLint param) { UNUSED (sampler), UNUSED (pname), UNUSED (param); }
void APIENTRY glSamplerParameterf (GLuint sampler, GLenum pname, GLfloat param) { UNUSED (sampler), UNUSED (pname), UNUSED (param); }
void APIENTRY glBindSampler (GLuint unit, GLuint sampler)
{
	if (unit < MAX_UNITS)
		state.sampler[unit] = sampler;
}
void APIENTRY glBindSamplers (GLuint first, GLsizei count, const GLuint *names)
{
	GLsizei i;
	for (i = 0; i < count; i++)
		glBindSampler (first + i, names ? names[i] : 0);
}
void APIENTRY glGenVertexArrays (GLsizei n, GLuint *names) { NewNames (&vertexarrays, n, names); }
void APIENTRY glDeleteVertexArrays (GLsizei n, const GLuint *names) { DropNames (&vertexarrays, n, names); }
void APIENTRY glBindVertexArray (GLuint array) { state.vertexarray = array; }
void APIENTRY glEnableVertexAttribArray (GLuint index) { UNUSED (index); }
void APIENTRY glDisableVertexAttribArray (GLuint index) { UNUSED (index); }
void APIENTRY glVertexAttribDivisor (GLuint index, GLuint divisor) { UNUSED (index), UNUSED (divisor); }
void APIENTRY glVertexAttribPointer (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid *pointer)
{
	UNUSED (index), UNUSED (size), UNUSED (type), UNUSED (normalized), UNUSED (stride), UNUSED (pointer);
}
void APIENTRY glVertexAttribIPointer (GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
{
	UNUSED (index), UNUSED (size), UNUSED (type), UNUSED (stride), UNUSED (pointer);
}
void APIENTRY glGetVertexAttribiv (GLuint index, GLenum pname, GLint *params) { UNUSED (index), UNUSED (pname), *params = 0; }
void APIENTRY glGetVertexAttribPointerv (GLuint index, GLenum pname, void **pointer) { UNUSED (index), UNUSED (pname), *pointer = NULL; }

// ---- framebuffers, renderbuffers --------------------------------------------------------------------------------------------------

void APIENTRY glGenFramebuffers (GLsizei n, GLuint *names)
{
	GLsizei i;
	NewNames (&framebuffers, n, names);
	for (i = 0; i < n; i++)
	{
		nullframebuffer_t *f = (nullframebuffer_t *) Named (&framebuffers, names[i]);
		f->drawbuffer[0] = f->readbuffer = GL_COLOR_ATTACHMENT0;
	}
}
void APIENTRY glDeleteFramebuffers (GLsizei n, const GLuint *names)
{
	GLsizei i;
	for (i = 0; i < n; i++)
	{
		if (state.drawfbo == names[i])
			state.drawfbo = 0;
		if (state.readfbo == names[i])
			state.readfbo = 0;
	}
	DropNames (&framebuffers, n, names);
}
static GLboolean APIENTRY glIsFramebuffer (GLuint name) { return Named (&framebuffers, name) != NULL; }
void APIENTRY glBindFramebuffer (GLenum target, GLuint framebuffer)
{
	if (target != GL_READ_FRAMEBUFFER)
		state.drawfbo = framebuffer;
	if (target != GL_DRAW_FRAMEBUFFER)
		state.readfbo = framebuffer;
}

static nullframebuffer_t *BoundFramebuffer (GLenum target)
{
	return (nullframebuffer_t *) Framebuffer (target == GL_READ_FRAMEBUFFER ? state.readfbo : state.drawfbo);
}
static int AttachmentIndex (GLenum attachment)
{
	return attachment == GL_DEPTH_ATTACHMENT || attachment == GL_DEPTH_STENCIL_ATTACHMENT ? 8
		   : attachment == GL_STENCIL_ATTACHMENT										  ? 9
		   : attachment >= GL_COLOR_ATTACHMENT0 && attachment < GL_COLOR_ATTACHMENT0 + 8  ? (int) (attachment - GL_COLOR_ATTACHMENT0)
																						  : -1;
}
static void Attach (GLenum target, GLenum attachment, GLenum type, GLuint name, GLint level, GLint layer)
{
	nullframebuffer_t *f = BoundFramebuffer (target);
	const int		   i = AttachmentIndex (attachment);
	int				   k;
	if (i < 0)
		return;
	for (k = i; k <= (attachment == GL_DEPTH_STENCIL_ATTACHMENT ? 9 : i); k++)
	{
		f->attached[k].type = name ? type : GL_NONE;
		f->attached[k].name = name;
		f->attached[k].level = level;
		f->attached[k].layer = layer;
	}
}
void APIENTRY glFramebufferTexture2D (GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
{
	UNUSED (textarget);
	Attach (target, attachment, GL_TEXTURE, texture, level, 0);
}
void APIENTRY glFramebufferTextureLayer (GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer)
{
	Attach (target, attachment, GL_TEXTURE, texture, level, layer);
}
static void APIENTRY glFramebufferRenderbuffer (GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer)
{
	UNUSED (renderbuffertarget);
	Attach (target, attachment, GL_RENDERBUFFER, renderbuffer, 0, 0);
}
static void APIENTRY glGetFramebufferAttachmentParameteriv (GLenum target, GLenum attachment, GLenum pname, GLint *params)
{
	const nullframebuffer_t *f = BoundFramebuffer (target);
	const int				 i = AttachmentIndex (attachment);
	*params = 0;
	if (i < 0)
		return;
	switch (pname)
	{
	case GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE:
		*params = f->attached[i].type;
		break;
	case GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME:
		*params = f->attached[i].name;
		break;
	case GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL:
		*params = f->attached[i].level;
		break;
	case GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LAYER:
		*params = f->attached[i].layer;
		break;
	}
}
GLenum APIENTRY glCheckFramebufferStatus (GLenum target)
{
	const nullframebuffer_t *f = BoundFramebuffer (target);
	int						 i;
	for (i = 0; i < MAX_ATTACHMENTS; i++)
	{
		// (a texture that isn't ours, a runtime's, is taken as it is)
		const nulltexture_t *t = f->attached[i].type == GL_TEXTURE ? (const nulltexture_t *) Named (&textures, f->attached[i].name) : NULL;
		if (t && !LevelParameter (t, f->attached[i].level, GL_TEXTURE_WIDTH))
			return GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT;
	}
	return GL_FRAMEBUFFER_COMPLETE;
}
void APIENTRY glBlitFramebuffer (GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)
{
	UNUSED (srcX0), UNUSED (srcY0), UNUSED (srcX1), UNUSED (srcY1), UNUSED (dstX0), UNUSED (dstY0), UNUSED (dstX1), UNUSED (dstY1), UNUSED (mask), UNUSED (filter);
}
void APIENTRY glInvalidateFramebuffer (GLenum target, GLsizei numAttachments, const GLenum *attachments)
{
	UNUSED (target), UNUSED (numAttachments), UNUSED (attachments);
}
void APIENTRY glDrawBuffers (GLsizei n, const GLenum *bufs)
{
	nullframebuffer_t *f = BoundFramebuffer (GL_DRAW_FRAMEBUFFER);
	int				   i;
	for (i = 0; i < (int) countof (f->drawbuffer); i++)
		f->drawbuffer[i] = i < n ? bufs[i] : GL_NONE;
}
void GLAPIENTRY glDrawBuffer (GLenum mode) { glDrawBuffers (1, &mode); }
void GLAPIENTRY glReadBuffer (GLenum mode) { BoundFramebuffer (GL_READ_FRAMEBUFFER)->readbuffer = mode; }

static void APIENTRY glGenRenderbuffers (GLsizei n, GLuint *names) { NewNames (&renderbuffers, n, names); }
static void APIENTRY glDeleteRenderbuffers (GLsizei n, const GLuint *names) { DropNames (&renderbuffers, n, names); }
static GLboolean APIENTRY glIsRenderbuffer (GLuint name) { return Named (&renderbuffers, name) != NULL; }
static void APIENTRY glBindRenderbuffer (GLenum target, GLuint renderbuffer) { UNUSED (target), state.renderbuffer = renderbuffer; }
static void APIENTRY glRenderbufferStorage (GLenum target, GLenum internalFormat, GLsizei width, GLsizei height)
{
	nullrenderbuffer_t *r = (nullrenderbuffer_t *) Named (&renderbuffers, state.renderbuffer);
	UNUSED (target);
	if (!r)
		return;
	r->w = width;
	r->h = height;
	r->format = internalFormat;
}
static void APIENTRY glGetNamedRenderbufferParameteriv (GLuint renderbuffer, GLenum pname, GLint *params)
{
	const nullrenderbuffer_t *r = (const nullrenderbuffer_t *) Named (&renderbuffers, renderbuffer);
	*params = 0;
	if (!r)
		return;
	switch (pname)
	{
	case GL_RENDERBUFFER_WIDTH:
		*params = r->w;
		break;
	case GL_RENDERBUFFER_HEIGHT:
		*params = r->h;
		break;
	case GL_RENDERBUFFER_SAMPLES:
		*params = r->samples;
		break;
	case GL_RENDERBUFFER_INTERNAL_FORMAT:
		*params = r->format;
		break;
	default:
		*params = r->format ? FormatParameter (r->format, pname) : 0;
	}
}

// ---- shaders and programs: all of them compile and link ----------------------------------------------------------------------------

GLuint APIENTRY glCreateProgram (void) { return NewName (&programs); }
GLuint APIENTRY glCreateShader (GLenum type)
{
	const GLuint name = NewName (&programs);
	((nullprogram_t *) Named (&programs, name))->shadertype = type;
	return name;
}
void APIENTRY glDeleteProgram (GLuint program) { DropName (&programs, program); }
void APIENTRY glDeleteShader (GLuint shader) { DropName (&programs, shader); }
GLboolean APIENTRY glIsProgram (GLuint name)
{
	const nullprogram_t *p = (const nullprogram_t *) Named (&programs, name);
	return p && !p->shadertype;
}
void APIENTRY glShaderSource (GLuint shader, GLsizei count, const GLchar *const *string, const GLint *length)
{
	UNUSED (shader), UNUSED (count), UNUSED (string), UNUSED (length);
}
void APIENTRY glCompileShader (GLuint shader) { UNUSED (shader); }
void APIENTRY glAttachShader (GLuint program, GLuint shader) { UNUSED (program), UNUSED (shader); }
void APIENTRY glDetachShader (GLuint program, GLuint shader) { UNUSED (program), UNUSED (shader); }
void APIENTRY glLinkProgram (GLuint program) { UNUSED (program); }
void APIENTRY glUseProgram (GLuint program) { state.program = program; }
static void APIENTRY glValidateProgram (GLuint program) { UNUSED (program); }
void APIENTRY glBindAttribLocation (GLuint program, GLuint index, const GLchar *name) { UNUSED (program), UNUSED (index), UNUSED (name); }
GLint APIENTRY glGetAttribLocation (GLuint program, const GLchar *name) { return UNUSED (program), UNUSED (name), 0; }
void APIENTRY glProgramParameteri (GLuint program, GLenum pname, GLint value) { UNUSED (program), UNUSED (pname), UNUSED (value); }
void APIENTRY glProgramBinary (GLuint program, GLenum binaryFormat, const void *binary, GLsizei length)
{
	UNUSED (program), UNUSED (binaryFormat), UNUSED (binary), UNUSED (length);
}
void APIENTRY glGetProgramBinary (GLuint program, GLsizei bufSize, GLsizei *length, GLenum *binaryFormat, void *binary)
{
	UNUSED (program), UNUSED (bufSize), UNUSED (binary);
	if (length)
		*length = 0;
	*binaryFormat = 0;
}
void APIENTRY glGetShaderiv (GLuint shader, GLenum pname, GLint *params)
{
	const nullprogram_t *p = (const nullprogram_t *) Named (&programs, shader);
	*params = pname == GL_SHADER_TYPE ? (p ? (GLint) p->shadertype : 0) : pname == GL_COMPILE_STATUS || pname == GL_COMPLETION_STATUS_KHR;
}
void APIENTRY glGetProgramiv (GLuint program, GLenum pname, GLint *params)
{
	UNUSED (program);
	*params = pname == GL_LINK_STATUS || pname == GL_VALIDATE_STATUS || pname == GL_COMPLETION_STATUS_KHR;
}
static void NoLog (GLsizei bufSize, GLsizei *length, GLchar *infoLog)
{
	if (length)
		*length = 0;
	if (bufSize > 0 && infoLog)
		infoLog[0] = 0;
}
void APIENTRY glGetShaderInfoLog (GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog) { UNUSED (shader), NoLog (bufSize, length, infoLog); }
void APIENTRY glGetProgramInfoLog (GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog) { UNUSED (program), NoLog (bufSize, length, infoLog); }
GLint APIENTRY glGetUniformLocation (GLuint program, const GLchar *name) // never -1 (not there): a number of the name's own, mostly
{
	unsigned hash = 2166136261u;
	UNUSED (program);
	for (; *name; name++)
		hash = (hash ^ (byte) *name) * 16777619u;
	return hash % 1000;
}
void APIENTRY glGetActiveUniform (GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name)
{
	UNUSED (program), UNUSED (index), NoLog (bufSize, length, name);
	*size = 0;
	*type = GL_FLOAT;
}
static void APIENTRY glGetProgramInterfaceiv (GLuint program, GLenum iface, GLenum pname, GLint *params)
{
	UNUSED (program), UNUSED (iface), UNUSED (pname);
	*params = 0;
}
static void APIENTRY glGetProgramResourceiv (GLuint program, GLenum iface, GLuint index, GLsizei propcount, const GLenum *props, GLsizei count, GLsizei *length, GLint *params)
{
	UNUSED (program), UNUSED (iface), UNUSED (index), UNUSED (propcount), UNUSED (props);
	memset (params, 0, count * sizeof (*params));
	if (length)
		*length = 0;
}
static void APIENTRY glGetProgramResourceName (GLuint program, GLenum iface, GLuint index, GLsizei bufSize, GLsizei *length, GLchar *name)
{
	UNUSED (program), UNUSED (iface), UNUSED (index), NoLog (bufSize, length, name);
}
void APIENTRY glUniform1i (GLint location, GLint v0) { UNUSED (location), UNUSED (v0); }
void APIENTRY glUniform1f (GLint location, GLfloat v0) { UNUSED (location), UNUSED (v0); }
void APIENTRY glUniform2f (GLint location, GLfloat v0, GLfloat v1) { UNUSED (location), UNUSED (v0), UNUSED (v1); }
void APIENTRY glUniform3f (GLint location, GLfloat v0, GLfloat v1, GLfloat v2) { UNUSED (location), UNUSED (v0), UNUSED (v1), UNUSED (v2); }
void APIENTRY glUniform4f (GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3)
{
	UNUSED (location), UNUSED (v0), UNUSED (v1), UNUSED (v2), UNUSED (v3);
}
void APIENTRY glUniform3fv (GLint location, GLsizei count, const GLfloat *value) { UNUSED (location), UNUSED (count), UNUSED (value); }
void APIENTRY glUniform4fv (GLint location, GLsizei count, const GLfloat *value) { UNUSED (location), UNUSED (count), UNUSED (value); }
void APIENTRY glUniformMatrix4fv (GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
{
	UNUSED (location), UNUSED (count), UNUSED (transpose), UNUSED (value);
}

// ---- queries and fences: done at once -----------------------------------------------------------------------------------------------

static int ActiveQuery (GLenum target)
{
	return target == GL_TIME_ELAPSED ? 0 : target == GL_SAMPLES_PASSED ? 1 : target == GL_ANY_SAMPLES_PASSED ? 2 : 3;
}
void APIENTRY glGenQueries (GLsizei n, GLuint *ids) { NewNames (&queries, n, ids); }
void APIENTRY glDeleteQueries (GLsizei n, const GLuint *ids) { DropNames (&queries, n, ids); }
static GLboolean APIENTRY glIsQuery (GLuint name)
{
	const nullquery_t *q = (const nullquery_t *) Named (&queries, name);
	return q && q->target;
}
void APIENTRY glBeginQuery (GLenum target, GLuint id)
{
	nullquery_t *q = (nullquery_t *) Named (&queries, id);
	if (!q)
		return;
	q->target = target;
	q->begun = NowNs ();
	state.activequery[ActiveQuery (target)] = id;
}
void APIENTRY glEndQuery (GLenum target)
{
	nullquery_t *q = (nullquery_t *) Named (&queries, state.activequery[ActiveQuery (target)]);
	if (q)
		q->result = target == GL_TIME_ELAPSED ? (GLuint64) (NowNs () - q->begun) : 1;
	state.activequery[ActiveQuery (target)] = 0;
}
void APIENTRY glQueryCounter (GLuint id, GLenum target)
{
	nullquery_t *q = (nullquery_t *) Named (&queries, id);
	if (!q)
		return;
	q->target = target;
	q->result = (GLuint64) NowNs ();
}
void APIENTRY glGetQueryiv (GLenum target, GLenum pname, GLint *params)
{
	*params = pname == GL_QUERY_COUNTER_BITS ? 64 : (GLint) state.activequery[ActiveQuery (target)];
}
void APIENTRY glGetQueryObjectui64v (GLuint id, GLenum pname, GLuint64 *params)
{
	const nullquery_t *q = (const nullquery_t *) Named (&queries, id);
	*params = pname == GL_QUERY_RESULT_AVAILABLE ? 1 : q ? q->result : 0;
}
void APIENTRY glGetQueryObjecti64v (GLuint id, GLenum pname, GLint64 *params)
{
	GLuint64 v;
	glGetQueryObjectui64v (id, pname, &v);
	*params = (GLint64) v;
}
void APIENTRY glGetQueryObjectuiv (GLuint id, GLenum pname, GLuint *params)
{
	GLuint64 v;
	glGetQueryObjectui64v (id, pname, &v);
	*params = v > 0xFFFFFFFFull ? 0xFFFFFFFFu : (GLuint) v;
}
void APIENTRY glGetQueryObjectiv (GLuint id, GLenum pname, GLint *params)
{
	GLuint64 v;
	glGetQueryObjectui64v (id, pname, &v);
	*params = v > 0x7FFFFFFFull ? 0x7FFFFFFF : (GLint) v;
}
GLsync APIENTRY glFenceSync (GLenum condition, GLbitfield flags) { return UNUSED (condition), UNUSED (flags), (GLsync) ++state.fences; }
void APIENTRY glDeleteSync (GLsync sync) { UNUSED (sync); }
GLenum APIENTRY glClientWaitSync (GLsync sync, GLbitfield flags, GLuint64 timeout) { return UNUSED (sync), UNUSED (flags), UNUSED (timeout), GL_ALREADY_SIGNALED; }
void APIENTRY glWaitSync (GLsync sync, GLbitfield flags, GLuint64 timeout) { UNUSED (sync), UNUSED (flags), UNUSED (timeout); }

// ---- labels, groups, messages --------------------------------------------------------------------------------------------------------

static char *LabelOf (GLenum identifier, GLuint name)
{
	const names_t *n = identifier == GL_BUFFER		 ? &buffers
					   : identifier == GL_TEXTURE	 ? &textures
					   : identifier == GL_RENDERBUFFER ? &renderbuffers
					   : identifier == GL_FRAMEBUFFER ? &framebuffers
					   : identifier == GL_PROGRAM || identifier == GL_SHADER ? &programs
					   : identifier == GL_QUERY		 ? &queries
					   : identifier == GL_SAMPLER	 ? &samplers
					   : identifier == GL_VERTEX_ARRAY ? &vertexarrays
													 : NULL;
	return n ? (char *) Named (n, name) : NULL; // (the label is every item's first member)
}
void APIENTRY glObjectLabel (GLenum identifier, GLuint name, GLsizei length, const GLchar *label)
{
	char *to = LabelOf (identifier, name);
	if (to)
		q_snprintf (to, LABEL_LENGTH, "%.*s", length < 0 ? LABEL_LENGTH : length, label ? label : "");
}
static void APIENTRY glGetObjectLabel (GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, GLchar *label)
{
	const char *from = LabelOf (identifier, name);
	if (bufSize > 0 && label)
		q_strlcpy (label, from ? from : "", bufSize);
	if (length)
		*length = from ? q_min ((GLsizei) strlen (from), q_max (bufSize - 1, 0)) : 0;
}
void APIENTRY glPushDebugGroup (GLenum source, GLuint id, GLsizei length, const char *message)
{
	UNUSED (source), UNUSED (id), UNUSED (length), UNUSED (message);
	state.groups++;
}
void APIENTRY glPopDebugGroup (void) { state.groups = q_max (state.groups - 1, 0); }
void APIENTRY glDebugMessageCallback (GLDEBUGPROC callback, const void *userParam) { state.debugcallback = callback, state.debuguser = userParam; }
void APIENTRY glDebugMessageInsert (GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar *buf)
{
	if (state.debugcallback)
		state.debugcallback (source, type, id, severity, length < 0 ? (GLsizei) strlen (buf) : length, buf, state.debuguser);
}

// ---- the functions by name -----------------------------------------------------------------------------------------------------------

typedef void (*nullproc_t) (void);

static nullproc_t NullProc (const char *name)
{
	static const struct
	{
		const char *name;
		nullproc_t	proc;
	} procs[] = {
#define BY_NAME(ret, name, args) {"gl" #name, (nullproc_t) gl##name},
		QGL_ALL_FUNCTIONS (BY_NAME)
#undef BY_NAME
#define BY_NAME(name) {#name, (nullproc_t) name},
		// what files look up besides the engine's table
		BY_NAME (glBindRenderbuffer) BY_NAME (glBlendFuncSeparate) BY_NAME (glClearTexImage) BY_NAME (glCopyImageSubData) BY_NAME (glDeleteRenderbuffers)
		BY_NAME (glFramebufferRenderbuffer) BY_NAME (glGenRenderbuffers) BY_NAME (glGetBufferParameteriv) BY_NAME (glGetBufferSubData)
		BY_NAME (glGetFramebufferAttachmentParameteriv) BY_NAME (glGetGraphicsResetStatus) BY_NAME (glGetInteger64i_v) BY_NAME (glGetInteger64v)
		BY_NAME (glGetIntegeri_v) BY_NAME (glGetNamedBufferParameteri64v) BY_NAME (glGetNamedRenderbufferParameteriv) BY_NAME (glGetObjectLabel)
		BY_NAME (glGetProgramInterfaceiv) BY_NAME (glGetProgramResourceName) BY_NAME (glGetProgramResourceiv) BY_NAME (glGetTextureLevelParameteriv)
		BY_NAME (glGetTextureParameteriv) BY_NAME (glIsBuffer) BY_NAME (glIsFramebuffer) BY_NAME (glIsProgram) BY_NAME (glIsQuery) BY_NAME (glIsRenderbuffer)
		BY_NAME (glRenderbufferStorage) BY_NAME (glTexBufferRange) BY_NAME (glTexStorage3DMultisample) BY_NAME (glTextureView) BY_NAME (glValidateProgram)
		// what Dear ImGui's backend looks up besides
		BY_NAME (glBindTexture) BY_NAME (glBlendEquationSeparate) BY_NAME (glClear) BY_NAME (glClearColor) BY_NAME (glDeleteTextures) BY_NAME (glDisable)
		BY_NAME (glDrawElements) BY_NAME (glDrawElementsBaseVertex) BY_NAME (glEnable) BY_NAME (glFlush) BY_NAME (glGenTextures) BY_NAME (glGetAttribLocation)
		BY_NAME (glGetError) BY_NAME (glGetIntegerv) BY_NAME (glGetString) BY_NAME (glGetVertexAttribPointerv) BY_NAME (glGetVertexAttribiv)
		BY_NAME (glIsEnabled) BY_NAME (glPixelStorei) BY_NAME (glPolygonMode) BY_NAME (glReadPixels) BY_NAME (glScissor) BY_NAME (glTexImage2D)
		BY_NAME (glTexParameteri) BY_NAME (glTexSubImage2D) BY_NAME (glViewport)
#undef BY_NAME
	};
	const size_t length = strlen (name);
	size_t		 i;
	for (i = 0; i < countof (procs); i++)
	{
		// (OpenGL ES' names of core functions: glClipControlEXT)
		const size_t own = strlen (procs[i].name);
		if (!strncmp (name, procs[i].name, own) && (length == own || (length == own + 3 && (!strcmp (name + own, "EXT") || !strcmp (name + own, "OES")))))
			return procs[i].proc;
	}
	return NULL;
}

// ---- the context: SDL's calls ----------------------------------------------------------------------------------------------------------
// Defined here, so that the program's own calls end here and not in SDL2's library: no driver is loaded. The window is made
// without SDL_WINDOW_OPENGL (gl_vidsdl.c).

typedef struct
{
	SDL_Window	 *window;
	SDL_GLContext context;
	void		 *dc; // Windows: the window's device context
} current_t;

static byte					   contextmark; // its address is the one context's handle
static _Thread_local current_t current;

#ifndef __ANDROID__ // (there ImGui calls OpenGL ES' functions by their names: those above)
int imgl3wInit2 (nullproc_t (*proc) (const char *name)); // thirdparty/imgui/imgui_impl_opengl3_loader.h
#endif
void VR_OpenPassTestCommand (void); // vr/vr_openpass_test.cpp

SDL_GLContext SDLCALL SDL_GL_CreateContext (SDL_Window *window)
{
	if (!state.started)
	{
		state.started = true;
#ifndef __ANDROID__
		imgl3wInit2 (NullProc); // (before ImGui's backend starts, whose own loader would open opengl32.dll or libGL)
#endif
		VR_OpenPassTestCommand ();
	}
	SDL_GL_MakeCurrent (window, &contextmark);
	return &contextmark;
}

void SDLCALL SDL_GL_DeleteContext (SDL_GLContext context)
{
	if (current.context == context)
		memset (&current, 0, sizeof (current));
}

int SDLCALL SDL_GL_MakeCurrent (SDL_Window *window, SDL_GLContext context)
{
	memset (&current, 0, sizeof (current));
	if (!context)
		return 0;
	current.window = window;
	current.context = context;
#ifdef _WIN32
	{
		SDL_SysWMinfo info;
		SDL_VERSION (&info.version);
		if (window && SDL_GetWindowWMInfo (window, &info))
			current.dc = GetDC (info.info.win.window);
	}
#endif
	return 0;
}

SDL_Window *SDLCALL	  SDL_GL_GetCurrentWindow (void) { return current.window; }
SDL_GLContext SDLCALL SDL_GL_GetCurrentContext (void) { return current.context; }
void SDLCALL		  SDL_GL_GetDrawableSize (SDL_Window *window, int *w, int *h)
{
#if SDL_VERSION_ATLEAST(2, 26, 0)
	SDL_GetWindowSizeInPixels (window, w, h);
#else
	SDL_GetWindowSize (window, w, h);
#endif
}
void SDLCALL SDL_GL_SwapWindow (SDL_Window *window) { UNUSED (window); }
int SDLCALL	 SDL_GL_SetSwapInterval (int interval)
{
	state.swapinterval = interval;
	return 0;
}
int SDLCALL	 SDL_GL_GetSwapInterval (void) { return state.swapinterval; }
int SDLCALL	 SDL_GL_SetAttribute (SDL_GLattr attr, int value) { return UNUSED (attr), UNUSED (value), 0; }
void SDLCALL SDL_GL_ResetAttributes (void) {}
int SDLCALL	 SDL_GL_GetAttribute (SDL_GLattr attr, int *value)
{
	*value = attr == SDL_GL_DEPTH_SIZE ? 24 : attr == SDL_GL_STENCIL_SIZE ? 8 : 0;
	return 0;
}
SDL_bool SDLCALL SDL_GL_ExtensionSupported (const char *extension)
{
	size_t i;
	for (i = 0; i < countof (extensions); i++)
		if (!strcmp (extension, extensions[i]))
			return SDL_TRUE;
	return SDL_FALSE;
}
void *SDLCALL SDL_GL_GetProcAddress (const char *proc) { return (void *) NullProc (proc); }
int SDLCALL	  SDL_GL_LoadLibrary (const char *path) { return UNUSED (path), 0; }
void SDLCALL  SDL_GL_UnloadLibrary (void) {}

// ---- the context: the platform's calls, for the OpenXR binding, RenderDoc and the Direct3D bridge ----------------------------------------
// A real runtime would hand the made-up context to a driver: it is shown to the tests' fake headset alone. The others hear that no
// context is current, and don't start.

#ifdef _WIN32
static qboolean FakeHeadset (void) { return getenv ("FAKEXR_HEADSET") != NULL; }

static HGLRC WINAPI NullCurrentContext (void) { return FakeHeadset () ? (HGLRC) current.context : NULL; }
static HDC WINAPI	NullCurrentDC (void) { return FakeHeadset () ? (HDC) current.dc : NULL; }
static BOOL WINAPI	NullMakeCurrent (HDC dc, HGLRC context)
{
	current.window = context ? current.window : NULL;
	current.context = (SDL_GLContext) context;
	current.dc = context ? (void *) dc : NULL;
	return TRUE;
}
static PROC WINAPI NullGetProcAddress (LPCSTR name) { return (PROC) NullProc (name); }

// (windows.h declares them as opengl32.dll's: a call goes through the import's pointer, which is this)
void *const __imp_wglGetCurrentContext = (void *) NullCurrentContext;
void *const __imp_wglGetCurrentDC = (void *) NullCurrentDC;
void *const __imp_wglMakeCurrent = (void *) NullMakeCurrent;
void *const __imp_wglGetProcAddress = (void *) NullGetProcAddress;
#elif !defined(__ANDROID__)
// (GL/glx.h's, whose types don't matter here: none is ever there)
void		 *glXGetCurrentDisplay (void) { return NULL; }
void		 *glXGetCurrentContext (void) { return NULL; }
unsigned long glXGetCurrentDrawable (void) { return 0; }
int			  glXQueryContext (void *display, void *context, int attribute, int *value) { return UNUSED (display), UNUSED (context), UNUSED (attribute), UNUSED (value), 1; }
void		 *glXChooseFBConfig (void *display, int screen, const int *attributes, int *count) { return UNUSED (display), UNUSED (screen), UNUSED (attributes), *count = 0, NULL; }
void		 *glXGetVisualFromFBConfig (void *display, void *config) { return UNUSED (display), UNUSED (config), NULL; }
int			  glXMakeCurrent (void *display, unsigned long drawable, void *context) { return UNUSED (display), UNUSED (drawable), UNUSED (context), 0; }
nullproc_t	  glXGetProcAddressARB (const GLubyte *name) { return NullProc ((const char *) name); }
#endif

// ---- of the ported gl_rmain.c and gl_rmisc.c: what the files that aren't ported yet still call of them ----------------------------------

extern cvar_t vid_fsaa;

glframebufs_t framebufs;
int gl_framebufs_serial; // QVR (flatscale); seat-shared: the GL framebuffers' making

/*
=============
GL_CreateFBOAttachment
=============
*/
// QVR: flatscale: width, height: the attachments sized (the scene's targets can be larger than the window); was vid's
static GLuint GL_CreateFBOAttachment (GLenum format, int samples, GLenum filter, const char *name, int width, int height)
{
	GLenum target = samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D;
	GLuint texnum;

	glGenTextures (1, &texnum);
	GL_BindNative (GL_TEXTURE0, target, texnum);
	GL_ObjectLabelFunc (GL_TEXTURE, texnum, -1, name);
	if (samples > 1)
	{
		GL_TexStorage2DMultisampleFunc (target, samples, format, width, height, GL_FALSE); // QVR: flatscale: its own size (was vid.width, vid.height)
	}
	else
	{
		// QVR BEGIN: the eyes' scene foveated (vr_gl_foveation), before its storage
		int foveation = VR_SceneAttachmentFoveation (name); // QVR: the eyes' scene foveated (vr_gl_foveation), before its storage
		if (foveation)
			glTexParameteri (target, 0x8BFB, foveation); // GL_TEXTURE_FOVEATED_FEATURE_BITS_QCOM
		GL_TexStorage2DFunc (target, 1, format, width, height);
		// QVR END
		glTexParameteri (target, GL_TEXTURE_MAG_FILTER, filter);
		glTexParameteri (target, GL_TEXTURE_MIN_FILTER, filter);
	}
	glTexParameteri (target, GL_TEXTURE_MAX_LEVEL, 0);

	return texnum;
}

/*
=============
GL_CreateFBO
=============
*/
static GLuint GL_CreateFBO (GLenum target, const GLuint *colors, int numcolors, GLuint depth, GLuint stencil, const char *name)
{
	GLenum status;
	GLuint fbo;
	GLenum buffers[8];
	int i;

	if (numcolors > (int)countof (buffers))
		Sys_Error ("GL_CreateFBO: too many color buffers (%d)", numcolors);

	GL_GenFramebuffersFunc (1, &fbo);
	GL_BindFramebufferFunc (GL_FRAMEBUFFER, fbo);
	GL_ObjectLabelFunc (GL_FRAMEBUFFER, fbo, -1, name);

	for (i = 0; i < numcolors; i++)
	{
		GL_FramebufferTexture2DFunc (GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, target, colors[i], 0);
		buffers[i] = GL_COLOR_ATTACHMENT0 + i;
	}
	GL_DrawBuffersFunc (numcolors, buffers);

	if (depth)
		GL_FramebufferTexture2DFunc (GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, target, depth, 0);
	if (stencil)
		GL_FramebufferTexture2DFunc (GL_FRAMEBUFFER, GL_STENCIL_ATTACHMENT, target, stencil, 0);

	status = GL_CheckFramebufferStatusFunc (GL_FRAMEBUFFER);
	if (status != GL_FRAMEBUFFER_COMPLETE && !VR_SceneFoveationIncomplete (status, name)) // QVR: foveated eye targets made again without it
		Sys_Error ("Failed to create %s (status code 0x%X)", name, status);

	return fbo;
}

/*
=============
GL_CreateSimpleFBO
=============
*/
static GLuint GL_CreateSimpleFBO (GLenum target, GLuint colors, GLuint depth, GLuint stencil, const char *name)
{
	return GL_CreateFBO (target, colors ? &colors : NULL, colors ? 1 : 0, depth, stencil, name);
}

/*
=============
GL_CreateFrameBuffers
=============
*/
void GL_CreateFrameBuffers (void)
{
	// QVR BEGIN: the eyes' scene is float with vr_tonemap
	GLenum color_format = GL_RGB10_A2;
	GLenum depth_format = VR_SceneDepthFormat (GL_DEPTH24_STENCIL8); // QVR: the eyes' is float (vr_depth_float)
	// QVR (flatscale): the scene's targets larger than the window's for vr_flat_render_scale above 1 (1 for the eyes')
	float factor = VR_SceneTargetFactor ();
	// The window's own with no window shown (the Quest's app in VR): a token's size, 139 MB fewer at 4128 x 2208 (217 with r_oit).
	// Complete framebuffers as before, what is still drawn there clipped to them; GL_EndRendering reads nothing back.
	// vid.width and vid.height stay the window's: the interface is laid out by them.
	qboolean token = VR_WindowTargetsToken ();
	int width = token ? 16 : vid.width;
	int height = token ? 16 : vid.height;
	int scenew = q_max (1, (int) ceilf (width * factor));
	int sceneh = q_max (1, (int) ceilf (height * factor));
	framebufs.token = token;
	framebufs.width = width;
	framebufs.height = height;
	framebufs.scene_width = scenew;
	framebufs.scene_height = sceneh;
	framebufs.scene_factor = factor;
	framebufs.format = VR_SceneColorFormat (QVK_RGB10A2); // QVR: the eyes' is float with vr_tonemap
	gl_framebufs_serial++;
	// QVR END

	/* query MSAA limits */
	glGetIntegerv (GL_MAX_COLOR_TEXTURE_SAMPLES, &framebufs.max_color_tex_samples);
	glGetIntegerv (GL_MAX_DEPTH_TEXTURE_SAMPLES, &framebufs.max_depth_tex_samples);
	framebufs.max_samples = q_min (framebufs.max_color_tex_samples, framebufs.max_depth_tex_samples);

	/* main framebuffer (color + depth + stencil) */
	framebufs.composite.color_tex = GL_CreateFBOAttachment (color_format, 1, GL_NEAREST, "composite colors", width, height); // QVR: width, height
	framebufs.composite.depth_stencil_tex = GL_CreateFBOAttachment (depth_format, 1, GL_NEAREST, "composite depth/stencil", width, height); // QVR
	framebufs.composite.fbo = GL_CreateSimpleFBO (GL_TEXTURE_2D,
		framebufs.composite.color_tex,
		framebufs.composite.depth_stencil_tex,
		framebufs.composite.depth_stencil_tex,
		"composite fbo"
	);

	/* scene framebuffer (color + depth + stencil, potentially multisampled) */
	framebufs.scene.samples = VR_SceneSamples (Q_nextPow2 ((int) q_max (1.f, vid_fsaa.value))); // QVR
	framebufs.scene.samples = CLAMP (1, framebufs.scene.samples, framebufs.max_samples);
	if (framebufs.scene.samples > 1 && VR_GLSafeOff (VR_GLSAFE_MSAA)) // QVR: safe mode (vr/vr_glsafe.cpp)
		framebufs.scene.samples = 1;

	framebufs.scene.color_tex = GL_CreateFBOAttachment (color_format, framebufs.scene.samples, GL_NEAREST, "scene colors", scenew, sceneh); // QVR: flatscale: the scene's targets' size (VR_SceneTargetFactor)
	framebufs.scene.depth_stencil_tex = GL_CreateFBOAttachment (depth_format, framebufs.scene.samples, GL_NEAREST, "scene depth/stencil", scenew, sceneh);
	framebufs.scene.fbo = GL_CreateSimpleFBO (framebufs.scene.samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D,
		framebufs.scene.color_tex,
		framebufs.scene.depth_stencil_tex,
		framebufs.scene.depth_stencil_tex,
		"scene fbo"
	);

	/* weighted blended order-independent transparency (accum + revealage, potentially multisampled */
	// QVR BEGIN: only while the translucent pass draws into them (9 bytes a pixel: GL_OitTargetsFit)
	if (R_GetEffectiveAlphaMode () == ALPHAMODE_OIT)
	{
	// QVR END
	framebufs.oit.accum_tex = GL_CreateFBOAttachment (GL_RGBA16F, framebufs.scene.samples, GL_NEAREST, "oit accum", scenew, sceneh); // QVR: flatscale: the scene's targets' size (VR_SceneTargetFactor)
	framebufs.oit.revealage_tex = GL_CreateFBOAttachment (GL_R8, framebufs.scene.samples, GL_NEAREST, "oit revealage", scenew, sceneh);
	framebufs.oit.fbo_scene = GL_CreateFBO (framebufs.scene.samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D,
		framebufs.oit.mrt, 2,
		framebufs.scene.depth_stencil_tex,
		framebufs.scene.depth_stencil_tex,
		"oit scene fbo"
	);
	} // QVR

	/* resolved scene framebuffer (color only) */
	if (framebufs.scene.samples > 1)
	{
		framebufs.resolved_scene.color_tex = GL_CreateFBOAttachment (color_format, 1, GL_NEAREST, "resolved scene colors", scenew, sceneh); // QVR: flatscale: the scene's targets' size (VR_SceneTargetFactor)
		framebufs.resolved_scene.fbo = GL_CreateSimpleFBO (GL_TEXTURE_2D, framebufs.resolved_scene.color_tex, 0, 0, "resolved scene fbo");
	}
	else
	{
		framebufs.resolved_scene.color_tex = 0;
		framebufs.resolved_scene.fbo = 0;

		if (framebufs.oit.accum_tex) // QVR
		framebufs.oit.fbo_composite = GL_CreateFBO (GL_TEXTURE_2D,
			framebufs.oit.mrt, 2,
			framebufs.composite.depth_stencil_tex,
			framebufs.composite.depth_stencil_tex,
			"oit composite fbo"
		);
	}

	GL_BindFramebufferFunc (GL_FRAMEBUFFER, 0);
	GL_BindNative (GL_TEXTURE0, GL_TEXTURE_2D, 0);
}

// QVR BEGIN: GL_OitTargetsFit
/*
=============
GL_OitTargetsFit -- QVR

Whether `fb` has the OIT pair as the alpha mode now wants it: with r_oit, and only then. Who draws into a set asks before
a frame, and makes it again if not (the window's: GL_BeginRendering; the eyes' and the like: vr_stereo.cpp).
=============
*/
qboolean GL_OitTargetsFit (const glframebufs_t *fb)
{
	return (fb->oit.accum_tex != 0) == (R_GetEffectiveAlphaMode () == ALPHAMODE_OIT);
}
// QVR END

// QVR BEGIN: GL_RefreshFrameBuffers
/*
=============
GL_RefreshFrameBuffers -- QVR

The window's targets made again if they no longer fit: r_oit switched, the window no longer shown (the headset on, in the
Quest's app) or shown again. At a frame's start, nothing drawn into them yet.
=============
*/
void GL_RefreshFrameBuffers (void)
{
	if (GL_OitTargetsFit (&framebufs) && framebufs.token == VR_WindowTargetsToken ())
		return;
	GL_DeleteFrameBuffers ();
	GL_CreateFrameBuffers ();
}
// QVR END

/*
=============
GL_DeleteFrameBuffers
=============
*/
void GL_DeleteFrameBuffers (void)
{
	GL_DeleteFramebuffersFunc (1, &framebufs.resolved_scene.fbo);
	GL_DeleteFramebuffersFunc (1, &framebufs.oit.fbo_composite);
	GL_DeleteFramebuffersFunc (1, &framebufs.oit.fbo_scene);
	GL_DeleteFramebuffersFunc (1, &framebufs.scene.fbo);
	GL_DeleteFramebuffersFunc (1, &framebufs.composite.fbo);
	GL_BindFramebufferFunc (GL_FRAMEBUFFER, 0);

	GL_DeleteNativeTexture (framebufs.resolved_scene.color_tex);
	GL_DeleteNativeTexture (framebufs.oit.revealage_tex);
	GL_DeleteNativeTexture (framebufs.oit.accum_tex);
	GL_DeleteNativeTexture (framebufs.scene.depth_stencil_tex);
	GL_DeleteNativeTexture (framebufs.scene.color_tex);
	GL_DeleteNativeTexture (framebufs.composite.depth_stencil_tex);
	GL_DeleteNativeTexture (framebufs.composite.color_tex);

	memset (&framebufs, 0, sizeof (framebufs));
}

/*
=============
GL_PolygonOffset -- johnfitz

negative offset moves polygon closer to camera
=============
*/
void GL_PolygonOffset (int offset)
{
	if (gl_clipcontrol_able)
		offset = -offset;

	if (offset > 0)
	{
		glEnable (GL_POLYGON_OFFSET_FILL);
		glEnable (GL_POLYGON_OFFSET_LINE);
		glPolygonOffset(1, offset);
	}
	else if (offset < 0)
	{
		glEnable (GL_POLYGON_OFFSET_FILL);
		glEnable (GL_POLYGON_OFFSET_LINE);
		glPolygonOffset(-1, offset);
	}
	else
	{
		glDisable (GL_POLYGON_OFFSET_FILL);
		glDisable (GL_POLYGON_OFFSET_LINE);
	}
}

/*
=============
GL_DepthRange

Wrapper around glDepthRange that handles clip control/reversed Z differences
=============
*/
void GL_DepthRange (zrange_t range)
{
	switch (range)
	{
	default:
	case ZRANGE_FULL:
		GL_DepthRangefFunc (0.f, 1.f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		break;

	case ZRANGE_VIEWMODEL:
		if (gl_clipcontrol_able)
			GL_DepthRangefFunc (0.7f, 1.f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		else
			GL_DepthRangefFunc (0.f, 0.3f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		break;

	case ZRANGE_NEAR:
		if (gl_clipcontrol_able)
			GL_DepthRangefFunc (1.f, 1.f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		else
			GL_DepthRangefFunc (0.f, 0.f); // QVR: OpenGL ES has only glDepthRangef (was glDepthRange)
		break;
	}
}

// The scene's targets, its state and its translucent pass are r_passes.c's: nothing is left to put back or to clear.
void R_SetupGL (void) {}
void R_RestoreTranslucentTarget (void) {}
void R_Clear (void) {}
void R_UploadFrameData (void) {}
void R_PrepareOITDraw (int site) { UNUSED (site); }
// vr_gl_probe, gone with OpenGL: what the files not yet ported still call.
void VR_GLProbeUpload (const char *what, unsigned buffer, size_t offset, const void *data, size_t size) { UNUSED (what); UNUSED (buffer); UNUSED (offset); UNUSED (data); UNUSED (size); }
void VR_GLProbeBuffer (const char *what, unsigned buffer, size_t offset, size_t size) { UNUSED (what); UNUSED (buffer); UNUSED (offset); UNUSED (size); }
void VR_GLProbeState (const char *where) { UNUSED (where); }

static GLuint current_array_buffer;
static GLuint current_element_array_buffer;
static GLuint current_shader_storage_buffer;
static GLuint current_draw_indirect_buffer;

/*
====================
GL_CreateBuffer
====================
*/
GLuint GL_CreateBuffer (GLenum target, GLenum usage, const char *name, size_t size, const void *data)
{
	GLuint buffer;
	GL_GenBuffersFunc (1, &buffer);
	GL_BindBuffer (target, buffer);
	if (name)
		GL_ObjectLabelFunc (GL_BUFFER, buffer, -1, name);
	GL_BufferDataFunc (target, size, data, usage);
	return buffer;
}

// QVR BEGIN (geomodquest2, geomodquest3): the range write, shared by the runtime brushes and the alias mesh pools
/*
====================
GL_WriteBufferRange -- QVR (geomodquest, geomodquest2, geomodquest3)

A range of the buffer bound to target written, one no draw in flight reads (the caller's promise: a runtime brush's
free slot, an alias mesh pool's rested block). A glBufferSubData into a buffer the frames in flight draw from is a
copy of the whole buffer on the Quest's Adreno (the world's vertices: 15-25 ms a brush; QUEST_OPTIMISATIONS.md, "the
frame buffers' uploads"). Mapped unsynchronized it is not, but the Quest's GPU then stalled: after a carve's writes
the frames' fences went unsignalled for 100-350 ms (the compositor's "FenceChecker: wait timed out", ROUND28
geomodquest3). So on Android the range goes into a staging buffer (orphaned each time, glBufferData: fresh storage,
no wait) and a GPU-side glCopyBufferSubData puts it in place, in the command stream's order. The PC's drivers take the
glBufferSubData without a copy: unchanged there.
====================
*/
#ifdef __ANDROID__
static GLuint write_staging; // seat-shared: the one GL context's staging buffer (made on the first write)
#endif

void GL_WriteBufferRange (GLenum target, GLintptr offset, GLsizeiptr size, const void *data)
{
#ifdef __ANDROID__
	if (!write_staging)
		GL_GenBuffersFunc (1, &write_staging);
	GL_BindBufferFunc (GL_COPY_READ_BUFFER, write_staging);
	GL_BufferDataFunc (GL_COPY_READ_BUFFER, size, data, GL_STREAM_DRAW);
	GL_CopyBufferSubDataFunc (GL_COPY_READ_BUFFER, target, 0, offset, size);
#else
	GL_BufferSubDataFunc (target, offset, size, data);
#endif
}
// QVR END

/*
====================
GL_BindBuffer

glBindBuffer wrapper
====================
*/
void GL_BindBuffer (GLenum target, GLuint buffer)
{
	GLuint *cache;

	switch (target)
	{
		case GL_ARRAY_BUFFER:
			cache = &current_array_buffer;
			break;
		case GL_ELEMENT_ARRAY_BUFFER:
			cache = &current_element_array_buffer;
			break;
		case GL_SHADER_STORAGE_BUFFER:
			cache = &current_shader_storage_buffer;
			break;
		case GL_DRAW_INDIRECT_BUFFER:
			cache = &current_draw_indirect_buffer;
			break;
		default:
			goto apply;
	}

	if (*cache != buffer)
	{
		*cache = buffer;
	apply:
		GL_BindBufferFunc (target, buffer);
	}
}

typedef struct {
	GLuint		buffer;
	GLintptr	offset;
	GLsizeiptr	size;
} bufferrange_t;

// QVR BEGIN: questopt5-8: every binding we use (up to 17: the alias batches' 8, 9, 11, 12, 16, 17 were bound again for each
// batch, each a descriptor change the Quest's driver validates at the next draw). r_perf_off 16: those above 7 sent always.
#define CACHED_BUFFER_RANGES 32
#define CACHED_BUFFER_RANGES_OLD 8
// QVR END

static bufferrange_t ssbo_ranges[CACHED_BUFFER_RANGES];

/*
====================
GL_BindBufferRange

glBindBufferRange wrapper
====================
*/
void GL_BindBufferRange (GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size)
{
	if (target == GL_SHADER_STORAGE_BUFFER)
	{
		if (index < CACHED_BUFFER_RANGES)
		{
			bufferrange_t *range = &ssbo_ranges[index];
			if (range->buffer == buffer && range->offset == offset && range->size == size &&
				(index < CACHED_BUFFER_RANGES_OLD || !(r_perf_mask & 16))) // QVR (questopt5-8: A/B)
				return;
			range->buffer = buffer;
			range->offset = offset;
			range->size   = size;
		}
		current_shader_storage_buffer = buffer;
		VR_GLTexelsBind (index, buffer, offset, size); // QVR: (vr/vr_gltexels.cpp: few storage blocks, the Quest 2's)
	}

	GL_BindBufferRangeFunc (target, index, buffer, offset, size);
}

// QVR BEGIN: the range bound to a cached SSBO binding, to put it back after
/*
====================
GL_GetShaderStorageRange

QVR: the range bound (through GL_BindBufferRange) to a cached SSBO binding, to put it back after
borrowing the binding (vr_gfx_gl.cpp's particles)
====================
*/
qboolean GL_GetShaderStorageRange (GLuint index, GLuint *buffer, GLintptr *offset, GLsizeiptr *size)
{
	if (index >= CACHED_BUFFER_RANGES)
		return false;
	*buffer = ssbo_ranges[index].buffer;
	*offset = ssbo_ranges[index].offset;
	*size = ssbo_ranges[index].size;
	return true;
}

// QVR END
/*
====================
GL_BindBuffersRange

glBindBuffersRange wrapper with fallback
if ARB_multi_bind is not present
====================
*/
void GL_BindBuffersRange (GLenum target, GLuint first, GLsizei count, const GLuint *buffers, const GLintptr *offsets, const GLsizeiptr *sizes)
{
	GLsizei i;
	if (gl_multi_bind_able)
	{
		if (target == GL_SHADER_STORAGE_BUFFER)
		{
			for (i = 0; i < count && first + i < countof (ssbo_ranges); i++)
			{
				bufferrange_t *range = &ssbo_ranges[first + i];
				range->buffer = buffers[i];
				range->offset = offsets[i];
				range->size   = sizes[i];
			}
		}
		GL_BindBuffersRangeFunc (target, first, count, buffers, offsets, sizes);
	}
	else
	{
		for (i = 0; i < count; i++)
			GL_BindBufferRange (target, first + i, buffers[i], offsets[i], sizes[i]);
	}
}

/*
====================
GL_DeleteBuffer
====================
*/
void GL_DeleteBuffer (GLuint buffer)
{
	int i;

	if (buffer == current_array_buffer)
		current_array_buffer = 0;
	if (buffer == current_element_array_buffer)
		current_element_array_buffer = 0;
	if (buffer == current_draw_indirect_buffer)
		current_draw_indirect_buffer = 0;
	if (buffer == current_shader_storage_buffer)
		current_shader_storage_buffer = 0;

	for (i = 0; i < countof(ssbo_ranges); i++)
		if (ssbo_ranges[i].buffer == buffer)
			ssbo_ranges[i].buffer = 0;

	GL_DeleteBuffersFunc (1, &buffer);
}

/*
====================
GL_ClearBufferBindings

This must be called if you do anything that could make the cached bindings
invalid (e.g. manually binding, destroying the context).
====================
*/
void GL_ClearBufferBindings (void)
{
	int i;

	current_array_buffer = 0;
	current_element_array_buffer = 0;
	current_draw_indirect_buffer = 0;
	current_shader_storage_buffer = 0;

	for (i = 0; i < countof(ssbo_ranges); i++)
		ssbo_ranges[i].buffer = 0;

	GL_BindBufferFunc (GL_ARRAY_BUFFER, 0);
	GL_BindBufferFunc (GL_ELEMENT_ARRAY_BUFFER, 0);
	GL_BindBufferFunc (GL_DRAW_INDIRECT_BUFFER, 0);
	GL_BindBufferFunc (GL_SHADER_STORAGE_BUFFER, 0);
}

/*
============================================================================
								FRAME RESOURCES
============================================================================
*/

#define FRAMES_IN_FLIGHT 3

typedef enum
{
	FRAMERES_HOST_BUFFER_BIT	= 1 << 0,
	FRAMERES_DEVICE_BUFFER_BIT	= 1 << 1,

	FRAMERES_ALL_BITS			= FRAMERES_HOST_BUFFER_BIT | FRAMERES_DEVICE_BUFFER_BIT
} frameres_bits_t;

typedef struct frameres_t
{
	GLsync			fence;
	GLuint			device_buffer;
	GLuint			host_buffer;
	GLubyte			*host_ptr;
	GLuint			*garbage;
} frameres_t;

static frameres_t	frameres[FRAMES_IN_FLIGHT];
static int			frameres_idx = 0;
static size_t		frameres_host_offset = 0;
static size_t		frameres_device_offset = 0;
static size_t		frameres_host_buffer_size = 8 * 1024 * 1024; // QVR: was 1 MB; a big explosion's frame grew it to 5 MB (a one-off 16 ms frame; PERF_DECISIONS.md 14)
static size_t		frameres_device_buffer_size = 1 * 1024 * 1024;
unsigned int		gl_frameres_serial = 0; // QVR: the frames drawn (GL_ReleaseFrameResources): what GL_Upload gave is valid in its own only

/*
====================
GL_AddGarbageBuffer
====================
*/
void GL_AddGarbageBuffer (GLuint handle)
{
	VEC_PUSH (frameres[frameres_idx].garbage, handle);
}

/*
====================
GL_AllocFrameResources
====================
*/
static void GL_AllocFrameResources (frameres_bits_t bits)
{
	int i;
	for (i = 0; i < countof (frameres); i++)
	{
		char name[64];
		frameres_t *frame = &frameres[i];

		if (bits & FRAMERES_HOST_BUFFER_BIT)
		{
			GLbitfield flags = GL_MAP_WRITE_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;

			if (frame->host_buffer)
			{
				if (frame->host_ptr)
				{
					GL_BindBuffer (GL_ARRAY_BUFFER, frame->host_buffer);
					GL_UnmapBufferFunc (GL_ARRAY_BUFFER);
				}
				GL_AddGarbageBuffer (frame->host_buffer);
			}

			GL_GenBuffersFunc (1, &frame->host_buffer);
			GL_BindBuffer (GL_ARRAY_BUFFER, frame->host_buffer);
			q_snprintf (name, sizeof (name), "dynamic host buffer %d", i);
			GL_ObjectLabelFunc (GL_BUFFER, frame->host_buffer, -1, name);
			if (gl_buffer_storage_able)
			{
				GL_BufferStorageFunc (GL_ARRAY_BUFFER, frameres_host_buffer_size, NULL, flags);
				frame->host_ptr = GL_MapBufferRangeFunc (GL_ARRAY_BUFFER, 0, frameres_host_buffer_size, flags);
				if (!frame->host_ptr)
					Sys_Error ("GL_AllocFrameResources: MapBufferRange failed on %" SDL_PRIu64 " bytes", (uint64_t)frameres_host_buffer_size);
			}
			else
			{
				GL_BufferDataFunc (GL_ARRAY_BUFFER, frameres_host_buffer_size, NULL, GL_STREAM_DRAW);
			}
		}

		if (bits & FRAMERES_DEVICE_BUFFER_BIT)
		{
			if (frame->device_buffer)
				GL_AddGarbageBuffer (frame->device_buffer);

			GL_GenBuffersFunc (1, &frame->device_buffer);
			GL_BindBuffer (GL_SHADER_STORAGE_BUFFER, frame->device_buffer);
			q_snprintf (name, sizeof (name), "dynamic device buffer %d", i);
			GL_ObjectLabelFunc (GL_BUFFER, frame->device_buffer, -1, name);
			GL_BufferDataFunc (GL_SHADER_STORAGE_BUFFER, frameres_device_buffer_size, NULL, GL_STREAM_DRAW);
		}
	}

	if (bits & FRAMERES_HOST_BUFFER_BIT)
		frameres_host_offset = 0;
	if (bits & FRAMERES_DEVICE_BUFFER_BIT)
		frameres_device_offset = 0;
}

/*
====================
GL_CreateFrameResources
====================
*/
void GL_CreateFrameResources (void)
{
	GL_AllocFrameResources (FRAMERES_ALL_BITS);
}

/*
====================
GL_DeleteFrameResources
====================
*/
void GL_DeleteFrameResources (void)
{
	size_t i, j, num_garbage_bufs;

	glFinish ();

	for (i = 0; i < countof (frameres); i++)
	{
		frameres_t *frame = &frameres[i];

		if (frame->fence)
		{
			GL_DeleteSyncFunc (frame->fence);
			frame->fence = NULL;
		}

		for (j = 0, num_garbage_bufs = VEC_SIZE (frame->garbage); j < num_garbage_bufs; j++)
			GL_DeleteBuffer (frame->garbage[j]);
		VEC_CLEAR (frame->garbage);

		if (frame->host_ptr)
		{
			GL_BindBuffer (GL_ARRAY_BUFFER, frame->host_buffer);
			GL_UnmapBufferFunc (GL_ARRAY_BUFFER);
			frame->host_ptr = NULL;
		}

		if (frame->host_buffer)
		{
			GL_DeleteBuffer (frame->host_buffer);
			frame->host_buffer = 0;
		}

		if (frame->device_buffer)
		{
			GL_DeleteBuffer (frame->device_buffer);
			frame->device_buffer = 0;
		}
	}
}

/*
====================
GL_AcquireFrameResources
====================
*/
void GL_AcquireFrameResources (void)
{
	frameres_t *prev_frame = &frameres[(frameres_idx + FRAMES_IN_FLIGHT - 1) % FRAMES_IN_FLIGHT];
	frameres_t *frame = &frameres[frameres_idx];
	size_t i, num_garbage_bufs;

	VR_TracyBegin ("frame resources: glWaitSync", 0); // QVR: (profiling builds)
	if (prev_frame->fence)
		GL_WaitSyncFunc (prev_frame->fence, 0, GL_TIMEOUT_IGNORED);
	VR_TracyEnd (); // QVR

	if (frame->fence)
	{
		GLuint64 timeout = 1ull * 1000 * 1000 * 1000; // 1 second
		// QVR BEGIN (geomodquest2): the CPU waiting for the GPU's frame before last, in a profile scope (the hitch log names it)
		GLenum result;
		VR_ProfileBegin ("frame fence wait");
		result = GL_ClientWaitSyncFunc (frame->fence, GL_SYNC_FLUSH_COMMANDS_BIT, timeout);
		VR_ProfileEnd ();
		// QVR END
		if (result == GL_TIMEOUT_EXPIRED)
			glFinish ();
		else if (result == GL_WAIT_FAILED)
			Sys_Error ("GL_AcquireFrameResources: wait failed (0x%04X)", glGetError ());
		else if (result != GL_CONDITION_SATISFIED && result != GL_ALREADY_SIGNALED)
			Sys_Error ("GL_AcquireFrameResources: sync failed (0x%04X)", result);
		VR_TracyBegin ("frame resources: fence deleted", 0); // QVR: (profiling builds)
		GL_DeleteSyncFunc (frame->fence);
		VR_TracyEnd (); // QVR
		frame->fence = NULL;
	}

	VR_TracyBegin ("frame resources: old buffers deleted", 0); // QVR: (profiling builds)
	num_garbage_bufs = VEC_SIZE (frame->garbage);
	for (i = 0; i < num_garbage_bufs; i++)
		GL_DeleteBuffer (frame->garbage[i]);
	VEC_CLEAR (frame->garbage);
	VR_TracyEnd (); // QVR
}

/*
====================
GL_ReleaseFrameResources
====================
*/
void GL_ReleaseFrameResources (void)
{
	frameres_t *frame = &frameres[frameres_idx];

	SDL_assert (!frame->fence);
	frame->fence = GL_FenceSyncFunc (GL_SYNC_GPU_COMMANDS_COMPLETE, 0);

	if (!frame->fence)
		Sys_Error ("glFenceSync failed (error code 0x%04X)", glGetError ());

	dev_stats.gpu_upload = frameres_host_offset;
	dev_peakstats.gpu_upload = q_max (dev_peakstats.gpu_upload, dev_stats.gpu_upload);

	gl_frameres_serial++; // QVR
	if (++frameres_idx == countof (frameres))
		frameres_idx = 0;

	frameres_host_offset = 0;
	frameres_device_offset = 0;
}

/*
====================
GL_Upload
====================
*/
void GL_Upload (GLenum target, const void *data, size_t numbytes, GLuint *outbuf, GLbyte **outofs)
{
	size_t align;
	frameres_t *frame;

	align = (target == GL_UNIFORM_BUFFER) ? ubo_align : ssbo_align;
	frameres_host_offset = (frameres_host_offset + align) & ~align;

	if (frameres_host_offset + numbytes > frameres_host_buffer_size)
	{
		frameres_host_buffer_size = frameres_host_offset + ((numbytes + align) & ~align);
		frameres_host_buffer_size += frameres_host_buffer_size >> 1;
		GL_AllocFrameResources (FRAMERES_HOST_BUFFER_BIT);
	}

	frame = &frameres[frameres_idx];
	if (frame->host_ptr)
		memcpy (frame->host_ptr + frameres_host_offset, data, numbytes);
	else
	{
		GL_BindBuffer (target, frame->host_buffer);
		GL_BufferSubDataFunc (target, frameres_host_offset, numbytes, data);
	}

	*outbuf = frame->host_buffer;
	*outofs = (GLbyte*) frameres_host_offset;

	frameres_host_offset += numbytes;
}

/*
====================
GL_ReserveDeviceMemory
====================
*/
void GL_ReserveDeviceMemory (GLenum target, size_t numbytes, GLuint *outbuf, size_t *outofs)
{
	size_t align;
	frameres_t *frame;

	align = (target == GL_UNIFORM_BUFFER) ? ubo_align : ssbo_align;
	frameres_device_offset = (frameres_device_offset + align) & ~align;

	if (frameres_device_offset + numbytes > frameres_device_buffer_size)
	{
		frameres_device_buffer_size = frameres_device_offset + ((numbytes + align) & ~align);
		frameres_device_buffer_size += frameres_device_buffer_size >> 1;
		GL_AllocFrameResources (FRAMERES_DEVICE_BUFFER_BIT);
	}

	frame = &frameres[frameres_idx];

	*outbuf = frame->device_buffer;
	*outofs = frameres_device_offset;

	frameres_device_offset += numbytes;
}

// ---- the texture manager's binding (gl_texmgr.h), for the files that still bind: gl_texmgr.c hands out qvk_tex, which are no names here --

qboolean GL_BindNative (GLenum texunit, GLenum type, GLuint handle)
{
	GL_ActiveTextureFunc (texunit);
	glBindTexture (type, handle);
	return true;
}

qboolean GL_Bind (GLenum texunit, gltexture_t *texture)
{
	const GLenum type = texture && texture->flags & TEXPREF_CUBEMAP ? GL_TEXTURE_CUBE_MAP : texture && texture->flags & TEXPREF_ARRAY ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D;
	return GL_BindNative (texunit, type, TexMgr_Use (texture));
}

void GL_BindTextures (GLuint first, GLsizei count, gltexture_t **textures)
{
	GLsizei i;
	for (i = 0; i < count; i++)
		GL_Bind (GL_TEXTURE0 + first + i, textures[i]);
}

void GL_DeleteNativeTexture (GLuint texnum)
{
	VR_NativeTextureDeleted (texnum);
	glDeleteTextures (1, &texnum);
}

void GL_ClearBindings (void) {}
void GL_CheckBindCache (void) {}

GLuint gl_palette_buffer[2]; // gl_rmain.c's; the real ones: GLPalette_Range

// ---- what gl_vidsdl.c was to them ------------------------------------------------------------------------------------------------------
// The engine's table of GL functions, its state and its wrappers, for the files that still call them. (vr/iw/gl_vidsdl_fbshadow.c too.)

#define QGL_DEFINE_FUNC(ret, name, args) ret (APIENTRYP GL_##name##Func) args = gl##name;
QGL_ALL_FUNCTIONS (QGL_DEFINE_FUNC)
#undef QGL_DEFINE_FUNC

qboolean	 gl_buffer_storage_able, gl_multi_bind_able, gl_bindless_able, gl_clipcontrol_able, gl_parallel_compile_able;
int			 gl_viewport_layer_able;
int			 gl_stencilbits = 8;
unsigned	 glstate;
GLint		 ssbo_align, ubo_align;
unsigned int gl_attribserial;
qboolean	 glmarkers; // (vr/vr_profile_client.cpp)

void GL_SetState (unsigned mask)
{
	glstate = mask;
}

void GL_ResetState (void) { glstate = GLS_DEFAULT_STATE; }
void GL_SampleShading (qboolean on) { UNUSED (on); }

void GL_BeginGroup (const char *name) { VR_GLMarkerBegin (name); }
void GL_EndGroup (void) { VR_GLMarkerEnd (); }
void GL_LabelNewFramebuffer (GLuint fbo, const char *name) { glObjectLabel (GL_FRAMEBUFFER, fbo, -1, name); }

GLuint GL_BoundDrawFramebuffer (void) { return state.drawfbo; }
GLuint GL_BoundReadFramebuffer (void) { return state.readfbo; }
void   GL_CheckBoundFramebuffers (const char *where) { UNUSED (where); }

qboolean VID_ReplaceWindow (void) { return false; } // (vr/vr_d3dbridge.cpp: a window's way back from Direct3D to GL)

// VID_SetMode's end, once: the one context, and what the files above ask of a driver.
void VID_NullGLStart (SDL_Window *window)
{
#ifdef __ANDROID__
	const char *const storage = "GL_EXT_buffer_storage", *const clip = "GL_EXT_clip_control";
#else
	const char *const storage = "GL_ARB_buffer_storage", *const clip = "GL_ARB_clip_control";
#endif
	GLuint vertexarray;
	SDL_GL_CreateContext (window);
	VR_GLStartupVendor ((const char *) glGetString (GL_VENDOR), (const char *) glGetString (GL_RENDERER), (const char *) glGetString (GL_VERSION));
	glmarkers = COM_CheckParm ("-glmarkers") != 0;
	gl_buffer_storage_able = !COM_CheckParm ("-nobufferstorage") && !VR_GLSafeOff (VR_GLSAFE_BUFFER_STORAGE) && SDL_GL_ExtensionSupported (storage);
	gl_multi_bind_able = !COM_CheckParm ("-nomultibind") && !VR_GLSafeOff (VR_GLSAFE_MULTI_BIND) && SDL_GL_ExtensionSupported ("GL_ARB_multi_bind");
	gl_bindless_able = !COM_CheckParm ("-nobindless") && !VR_GLSafeOff (VR_GLSAFE_BINDLESS) && SDL_GL_ExtensionSupported ("GL_ARB_bindless_texture");
	gl_clipcontrol_able = !COM_CheckParm ("-noclipcontrol") && !VR_GLSafeOff (VR_GLSAFE_CLIP_CONTROL) && SDL_GL_ExtensionSupported (clip);
	gl_viewport_layer_able =
		!COM_CheckParm ("-noviewportlayer") && !VR_GLSafeOff (VR_GLSAFE_VIEWPORT_LAYER) && SDL_GL_ExtensionSupported ("GL_ARB_shader_viewport_layer_array");
	VR_GLLimitsDecide ();
	VR_GLESInstallForms ();
	glGenVertexArrays (1, &vertexarray);
	glBindVertexArray (vertexarray);
	glGetIntegerv (GL_SHADER_STORAGE_BUFFER_OFFSET_ALIGNMENT, &ssbo_align);
	glGetIntegerv (GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT, &ubo_align);
	ssbo_align = q_max (ssbo_align, VR_GLTexelsAlign ()) - 1;
	--ubo_align;
	glClipControl (GL_LOWER_LEFT, GL_ZERO_TO_ONE);
	glDepthFunc (gl_clipcontrol_able ? GL_GEQUAL : GL_LEQUAL);
	glFrontFace (GL_CW);
	glEnable (GL_BLEND);
	glEnable (GL_DEPTH_TEST);
	glEnable (GL_CULL_FACE);
	GL_ResetState ();
}

void VID_NullGLFrame (void) // GL_BeginRendering's
{
	GL_ResetState ();
	GL_ClearBindings ();
	GL_ClearBufferBindings ();
	GL_ClearCachedProgram ();
	glBindFramebuffer (GL_FRAMEBUFFER, GL_NeedsPostprocess () ? framebufs.composite.fbo : 0);
}
