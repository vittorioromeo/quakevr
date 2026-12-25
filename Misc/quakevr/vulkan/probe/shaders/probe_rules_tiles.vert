#version 460
// A tile of 2x2 pixels for each draw of a multi-draw, or for each instance of one draw, with a texture of its own.
layout(set = 2, binding = 0, std430) readonly buffer Textures { uint textures[]; };

layout(push_constant) uniform Push
{
    uint across; // tiles in a row
};

layout(location = 0) flat out uint chosen;

void main()
{
    const vec2 corner[6] = vec2[6](vec2(0, 0), vec2(1, 0), vec2(1, 1), vec2(0, 0), vec2(1, 1), vec2(0, 1));
    const uint tile      = uint(gl_DrawID) + uint(gl_InstanceIndex);

    gl_Position = vec4((vec2(tile % across, tile / across) + corner[gl_VertexIndex]) / float(across) * 2.0 - 1.0, 0.5, 1.0);
    chosen      = textures[tile];
}
