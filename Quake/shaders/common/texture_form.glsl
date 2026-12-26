// How the functions that take a texture (QVR_S tex) read it: QVR_T(tex) is the sampler, QVR_UV(uv) the coordinates. By default tex is an index into the table
// that is the same in the whole draw. QVR_MIXED_TEXTURES: it differs inside one (the models: an instance's). WORLD_ARRAYS: a texture array's, read at the
// call's layer (WLayer). QVR_IMAGE_FORM, for a second copy of a piece: a view's own image. Include it before each piece: no guard round it.
#undef QVR_S
#undef QVR_T
#undef QVR_UV
#if QVR_IMAGE_FORM
#define QVR_S sampler2D
#define QVR_T(tex) tex
#define QVR_UV(uv) (uv)
#elif WORLD_ARRAYS
#define QVR_S QVR_TEX
#define QVR_T(tex) QVR_ARRAY(tex)
#define QVR_UV(uv) vec3(uv, WLayer)
#ifndef QVR_WLAYER_DECL
#define QVR_WLAYER_DECL
float WLayer = 0.0;
#endif
#elif QVR_MIXED_TEXTURES
#define QVR_S QVR_TEX
#define QVR_T(tex) QVR_2D_MIXED(tex)
#define QVR_UV(uv) (uv)
#else
#define QVR_S QVR_TEX
#define QVR_T(tex) QVR_2D(tex)
#define QVR_UV(uv) (uv)
#endif
