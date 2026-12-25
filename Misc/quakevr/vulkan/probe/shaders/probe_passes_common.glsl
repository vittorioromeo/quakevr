// probe_passes_common.glsl -- what the shaders of probe_passes share (probe_passes_kit.hpp has the C++ side).

struct Draw
{
    vec4 tint;    // alpha: how opaque a blended draw is
    uint texture; // its first place in the table of textures
    uint spare[3];
};

layout(set = 0, binding = 0, std140) uniform Views
{
    mat4 viewProjection[2];
    vec4 eye[2];
    vec4 fog;  // rgb, density
    vec4 look; // light's power, light added, the knee's height, the knee's softness
}
views;

layout(set = 0, binding = 1, std430) readonly buffer Draws
{
    Draw draws[];
};

layout(push_constant) uniform Push
{
    uint draw;    // which one; an indirect draw has it in firstInstance instead, and 0 here
    uint view;    // of a pass that draws one view; 0 with multiview
    uint texture; // draws[draw].texture, for the shaders that take it from here
    uint spare;
}
push;
