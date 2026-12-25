// Six vertices a quad, SIDES quads round each pair of consecutive rings: the tube's own (vr_gfx_gl.cpp tube), depth
// only. A run of ropes is one draw: each rope's rings are closed by a ring of no radius at either end, so the joins
// between two ropes are lines (no pixels) and each end a cap.
layout(location = 0) uniform mat4 MVP;
layout(location = 1) uniform int Sides;
struct Ring
{
    vec4 mid;
    vec4 across;
    vec4 other;
};
layout(std430, binding = 0) readonly buffer Rings
{
    Ring rings[];
};
const ivec2 corners[6] = ivec2[6](ivec2(0, 0), ivec2(1, 0), ivec2(1, 1), ivec2(0, 0), ivec2(1, 1), ivec2(0, 1));
void main()
{
    int quad = gl_VertexID / 6;
    ivec2 c = corners[gl_VertexID % 6];
    Ring g = rings[quad / Sides + c.x];
    float th = 6.2831853 * float(quad % Sides + c.y) / float(Sides);
    vec3 pos = g.mid.xyz + (cos(th) * g.across.xyz + sin(th) * g.other.xyz) * g.mid.w;
    gl_Position = MVP * vec4(pos, 1.0);
}
