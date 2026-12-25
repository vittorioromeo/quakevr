#version 460
// What a fragment shader is told about rows: by the forms of the design's prelude, and by the built-ins as they are.
layout(constant_id = 2) const uint QVR_FLIPPED = 0u;

layout(push_constant) uniform Push
{
    vec4  corners[4];
    vec4  colour;
    uvec4 more; // the target's height, the viewport's
};

#define QVR_FRAGCOORD (QVR_FLIPPED != 0u ? vec4(gl_FragCoord.x, float(more.x) - gl_FragCoord.y, gl_FragCoord.zw) : gl_FragCoord)
#define QVR_DFDY(x)   (QVR_FLIPPED != 0u ? -dFdy(x) : dFdy(x))

layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 prelude;
layout(location = 1) out vec4 builtIn;

void main()
{
    const float row   = uv.y * float(more.y);
    const float front = gl_FrontFacing ? 1.0 : 0.0;
    prelude           = vec4(QVR_FRAGCOORD.xy, QVR_DFDY(row), front);
    builtIn           = vec4(gl_FragCoord.xy, dFdy(row), front);
}
