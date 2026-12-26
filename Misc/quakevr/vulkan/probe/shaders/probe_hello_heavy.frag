#version 460
// Work for the timing test, blended so that no driver can drop a layer that another one covers.
layout(constant_id = 0) const uint steps = 64;

layout(location = 0) out vec4 colour;

void main()
{
    vec2 p = gl_FragCoord.xy * 0.01;

    for(uint i = 0; i < steps; ++i)
    {
        p = vec2(sin(p.y) + p.x * 0.5, cos(p.x) - p.y * 0.5);
    }

    colour = vec4(abs(p), 0.5, 0.5);
}
