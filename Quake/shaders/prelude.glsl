// Quake/shaders/prelude.glsl: the pack tool (Misc/quakevr/vulkan/pack.py) puts it before every text, after #version and these:
//   QVR_VS, QVR_FS or QVR_CS          the stage
//   QVR_MP                            mediump in the Quest's pack, nothing in the PC's: for colours and light terms, never for positions or texture coordinates
//   QVR_QUEST                         defined in the Quest's pack alone: what C leaves out by __ANDROID__. Never round a block: both packs have one header
//   QVR_BIG_BLOCK                     the program's block is over 128 bytes (the tool finds out by itself)
//   QVR_NO_PARALLAX, ...              the bits of the settings word, by programs.txt's `setting` lines
//   QVR_VB_*, QVR_VS_*, QVR_VI_*      the view's numbers, as QVK_VB_*, QVK_VS_*, QVK_VI_* in qvk.h
//   an axis or a define of the program, where the text names it: use #if, not #ifdef
// A text has no #version, no #extension, no layout with a set or a binding of its own, and none of the built-ins that have a form here. The tool refuses them.
#extension GL_EXT_nonuniform_qualifier : require
#extension GL_EXT_scalar_block_layout : require
#ifndef QVR_CS
#extension GL_EXT_multiview : require
#endif
#ifdef QVR_VS
#extension GL_ARB_shader_viewport_layer_array : require // gl_ViewportIndex
#endif

layout(constant_id = 0) const uint QVR_PLANES = 0u; // the clip planes that apply (qvk_state.planes)
#ifdef QVR_BAKED_SETTINGS
const uint QVR_SETTINGS = QVR_BAKED_SETTINGS; // one word's own copy of the text (pack.py --settings baked)
#else
layout(constant_id = 1) const uint QVR_SETTINGS = 0u; // the lite word (qvk_constants): `if ((QVR_SETTINGS & QVR_NO_PARALLAX) == 0u)`
#endif
layout(constant_id = 2) const uint QVR_FLIPPED = 0u; // qvk_pass.flipped

layout(set = 0, binding = 5, std140) uniform QvrEyes
{
    mat4 QvrViewProj[2];
    vec4 QvrEyePos[2];
    vec4 QvrTarget; // width, height, 1/width, 1/height
};

// The table: one binding, seen as every kind of view.
layout(set = 1, binding = 0) uniform texture2D QvrT2D[];
layout(set = 1, binding = 0) uniform texture2DArray QvrTArray[];
layout(set = 1, binding = 0) uniform textureCube QvrTCube[];
layout(set = 1, binding = 0) uniform texture3D QvrT3D[];
layout(set = 1, binding = 0) uniform texture2DMS QvrTMS[];
layout(set = 1, binding = 0) uniform texture2DMSArray QvrTMSArray[];
layout(set = 1, binding = 0) uniform utexture2D QvrTU2D[];
layout(set = 1, binding = 0) uniform itexture2D QvrTI2D[];
layout(set = 1, binding = 0) uniform utexture3D QvrTU3D[];
layout(set = 1, binding = 1) uniform sampler QvrSmp[64];
layout(set = 1, binding = 1) uniform samplerShadow QvrSmpShadow[64];

// A texture in a block or a record: `QVR_TEX Scene_;` then `#define Scene QVR_2D(Scene_)`. Every form is a whole sampler, so it goes straight into texture(),
// texelFetch(), textureSize(): GLSL lets nobody hand one to a function of his own. Such a function takes a `QVR_TEX`, and says QVR_2D(it) inside.
#define QVR_TEX uint
#define QVR_2D(i) sampler2D(QvrT2D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_ARRAY(i) sampler2DArray(QvrTArray[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_CUBE(i) samplerCube(QvrTCube[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_3D(i) sampler3D(QvrT3D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_MS(i) sampler2DMS(QvrTMS[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_MS_ARRAY(i) sampler2DMSArray(QvrTMSArray[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_U2D(i) usampler2D(QvrTU2D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_I2D(i) isampler2D(QvrTI2D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_U3D(i) usampler3D(QvrTU3D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_2D_SHADOW(i) sampler2DShadow(QvrT2D[(i) & 0xFFFFFu], QvrSmpShadow[(i) >> 20]) // its sampler has QVK_SHADOW
#define QVR_2D_MIXED(i) sampler2D(QvrT2D[nonuniformEXT((i) & 0xFFFFFu)], QvrSmp[nonuniformEXT((i) >> 20)]) // the index differs inside one draw

// The program's whole block: `QVR_BLOCK { vec4 Rect; QVR_TEX Scene_; float Strength; };` Both stages that have one have the same.
#ifdef QVR_BIG_BLOCK
#define QVR_BLOCK layout(set = 2, binding = 31, std430) uniform QvrBlock
#else
#define QVR_BLOCK layout(push_constant, std430) uniform QvrBlock
#endif

#define QVR_VIEW_BLOCK(N) layout(set = 0, binding = N, std140) uniform              // QVR_VB_*: today's block numbers 0-7
#define QVR_VIEW_BUFFER(N) layout(set = 0, binding = 8 + N, std430) readonly buffer // QVR_VS_*
#define QVR_VIEW_IMAGE(N) layout(set = 0, binding = 16 + N) uniform                 // QVR_VI_*
#define QVR_BUFFER(N) layout(set = 2, binding = N, std430)                          // today's storage numbers 0-15
#define QVR_STORE(N, FORMAT) layout(set = 2, binding = 16 + N, FORMAT) uniform      // storage images 0-7

#ifdef QVR_VS
#define QVR_CLIP(N, DISTANCE) gl_ClipDistance[N] = (QVR_PLANES & (1u << N)) != 0u ? (DISTANCE) : 1.0
#define QVR_INSTANCE (gl_InstanceIndex - gl_BaseInstance) // what gl_InstanceID was; base + ID is gl_InstanceIndex alone
#endif

#ifdef QVR_FS
#define QVR_FRAGCOORD_AT(height) (QVR_FLIPPED != 0u ? vec4(gl_FragCoord.x, (height) - gl_FragCoord.y, gl_FragCoord.zw) : gl_FragCoord)
#define QVR_FRAGCOORD QVR_FRAGCOORD_AT(QvrTarget.y)
#define QVR_DFDY(x) (QVR_FLIPPED != 0u ? -dFdy(x) : dFdy(x))
#if QVR_TILE_READS // a program that reads the pixel's own colour and depth, in a chain's later step, has `define QVR_TILE_READS` or an axis of it in programs.txt
layout(input_attachment_index = 0, set = 2, binding = 24) uniform subpassInput QvrTileColor;
layout(input_attachment_index = 1, set = 2, binding = 25) uniform subpassInput QvrTileDepth;
#endif
#endif

#ifndef QVR_CS
#define QVR_VIEW gl_ViewIndex // 0 in a pass of one view; also the layer of the view's own images: QVR_ARRAY(Scene_), vec3(uv, QVR_VIEW)
#endif
