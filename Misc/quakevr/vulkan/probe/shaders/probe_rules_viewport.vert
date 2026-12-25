#version 460
#extension GL_ARB_shader_viewport_layer_array : require // (gl_ViewportIndex in a vertex shader; SPIR-V 1.5: ShaderViewportIndex)
// Each instance into a viewport of its own; the quad is three times as large as the viewport, to show what cuts it.
void main()
{
    const vec2 corner[6] = vec2[6](vec2(-1, -1), vec2(1, -1), vec2(1, 1), vec2(-1, -1), vec2(1, 1), vec2(-1, 1));
    gl_Position          = vec4(corner[gl_VertexIndex] * 3.0, float(gl_InstanceIndex + 1) / 8.0, 1.0);
    gl_ViewportIndex     = gl_InstanceIndex;
}
