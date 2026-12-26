#version 460
layout(location = 0) in vec4  position; // fed three floats
layout(location = 1) in vec4  missing;  // the array that GL has switched off
layout(location = 2) in vec4  one;      // fed one float
layout(location = 3) in uvec4 bytes;

layout(location = 0) flat out vec4 seen;
layout(location = 1) flat out vec4 filled;
layout(location = 2) flat out vec4 whole;

void main()
{
    gl_Position = position;
    seen        = missing;
    filled      = one;
    whole       = vec4(bytes);
}
