#version 460
// Every draw of a multi-draw in a column of 8x8 pixels of its own, every instance in a row.
layout(push_constant) uniform Push
{
    vec4  corners[4];
    vec4  colour;
    uvec4 more; // the target's width and height; how much a draw's first index value is above the draw's before
};

layout(location = 0) in uint ownVertex;   // the vertex buffer holds each vertex's own number
layout(location = 1) in uint ownInstance; // the instance buffer: 5000 and the number

layout(location = 0) flat out uvec4 numbers;
layout(location = 1) flat out uvec4 more2;

void main()
{
    const vec2 corner[4] = vec2[4](vec2(0, 0), vec2(1, 0), vec2(1, 1), vec2(0, 1));
    const uint drawn     = uint(gl_DrawID);
    const uint row       = uint(gl_InstanceIndex - gl_BaseInstance); // GL's gl_InstanceID
    const uint which     = uint(gl_VertexIndex - gl_BaseVertex) - drawn * more.z;
    const vec2 pixel     = (vec2(drawn, row) + corner[which & 3u]) * 8.0;

    gl_Position = vec4(pixel / vec2(more.xy) * 2.0 - 1.0, 0.5, 1.0);
    numbers     = uvec4(gl_InstanceIndex, gl_BaseInstance, gl_DrawID, gl_BaseVertex);
    more2       = uvec4(gl_VertexIndex, ownVertex, ownInstance, 0u);
}
