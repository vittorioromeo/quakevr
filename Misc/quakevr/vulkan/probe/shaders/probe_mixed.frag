#version 460
// The push constant, and what the set holds, as a colour.
// VARIANT bare: -DBARE=1
layout(push_constant) uniform Push
{
    uint add;
    uint spare;
};

#ifndef BARE
layout(set = 0, binding = 0) uniform Held
{
    uint held;
};
#else
const uint held = 0u;
#endif

layout(location = 0) out vec4 colour;

void main()
{
    colour = vec4(float(add + held) / 255.0, 0, 0, 1);
}
