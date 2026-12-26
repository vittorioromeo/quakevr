// The float target's SDR picture into GL's back buffer.
layout(binding = 0) uniform sampler2D Src;
layout(location = 0) uniform vec4 Tone; // knee, white point
layout(location = 0) out vec4 Out;
#include "common/tone.glsl"

void main()
{
    Out = vec4(clamp(QvrTonemap(max(texelFetch(Src, ivec2(gl_FragCoord.xy), 0).rgb, 0.0), Tone.xy), 0.0, 1.0), 1.0);
}
