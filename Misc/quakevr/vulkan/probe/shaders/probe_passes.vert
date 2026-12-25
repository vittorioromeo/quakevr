#version 460
#extension GL_GOOGLE_include_directive : require
// The scene's vertices: both eyes at once, or one eye in a pass of its own:
// VARIANT single: -DSINGLE=1
#ifndef SINGLE
    #extension GL_EXT_multiview : require
#endif

#include "probe_passes_common.glsl"

layout(location = 0) in vec3 position;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec2 lightUv;

layout(location = 0) out vec2 outUv;
layout(location = 1) out vec2 outLightUv;
layout(location = 2) out vec3 outPosition;
layout(location = 3) flat out vec4 outTint;
layout(location = 4) flat out uint outTexture;

// A depth pass of its own has to give the very same depths.
invariant gl_Position;

void main()
{
#ifdef SINGLE
    const uint view = push.view;
#else
    const uint view = gl_ViewIndex;
#endif
    const Draw draw = draws[push.draw + gl_InstanceIndex];

    gl_Position = views.viewProjection[view] * vec4(position, 1.0);
    outUv       = uv;
    outLightUv  = lightUv;
    outPosition = position;
    outTint     = draw.tint;
    outTexture  = draw.texture;
}
