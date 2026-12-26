#version 460
// The depth under the pixel, out of the image that is the pass's own depth attachment.
layout(set = 0, binding = 0) uniform sampler2D depthNow;

layout(location = 0) out vec4 result;

void main()
{
    result = vec4(texelFetch(depthNow, ivec2(gl_FragCoord.xy), 0).r, gl_FragCoord.z, 0.0, 1.0);
}
