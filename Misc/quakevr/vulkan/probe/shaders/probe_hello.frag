#version 460
// Where the pixel is, and whether the triangle faces the front: every pixel's value is known beforehand.
layout(constant_id = 0) const uint targetSize = 64;

layout(location = 0) out vec4 colour;

void main()
{
    colour = vec4(gl_FragCoord.xy / float(targetSize), gl_FrontFacing ? 1.0 : 0.0, 1.0);
}
