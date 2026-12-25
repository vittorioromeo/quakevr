// The texture table as the design's prelude declares it (DESIGN.md, prelude.glsl): one binding, seen as every kind of view.
#extension GL_EXT_nonuniform_qualifier : require
#extension GL_EXT_samplerless_texture_functions : require
layout(set = 1, binding = 0) uniform texture2D QvrT2D[];
layout(set = 1, binding = 0) uniform texture2DArray QvrTArray[];
layout(set = 1, binding = 0) uniform textureCube QvrTCube[];
layout(set = 1, binding = 0) uniform texture3D QvrT3D[];
layout(set = 1, binding = 0) uniform texture2DMS QvrTMS[];
layout(set = 1, binding = 0) uniform texture2DMSArray QvrTMSArray[];
layout(set = 1, binding = 0) uniform utexture2D QvrTU2D[];
layout(set = 1, binding = 0) uniform itexture2D QvrTI2D[];
layout(set = 1, binding = 1) uniform sampler QvrSmp[64];

#define QVR_2D(i)       sampler2D(QvrT2D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_ARRAY(i)    sampler2DArray(QvrTArray[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_CUBE(i)     samplerCube(QvrTCube[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_3D(i)       sampler3D(QvrT3D[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_MS(i)       sampler2DMS(QvrTMS[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_MS_ARRAY(i) sampler2DMSArray(QvrTMSArray[(i) & 0xFFFFFu], QvrSmp[(i) >> 20])
#define QVR_2D_MIXED(i) sampler2D(QvrT2D[nonuniformEXT((i) & 0xFFFFFu)], QvrSmp[nonuniformEXT((i) >> 20)])
