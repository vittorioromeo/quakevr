// The vertex layouts of vk/qvk_vertex.inc: attribute `Which` of the last vertex goes into the pixel of its triangle. Made of that file.
QVR_BLOCK
{
    vec2 Pixel; // the size of one in clip space
    uint Which;
    uint Triangles; // of an instance
};
layout(location = 0) flat out vec4 out_value;

vec4 Value(float v) { return vec4(v, 0.0, 0.0, 0.0); }
vec4 Value(vec2 v) { return vec4(v, 0.0, 0.0); }
vec4 Value(vec3 v) { return vec4(v, 0.0); }
vec4 Value(vec4 v) { return v; }
vec4 Value(uint v) { return vec4(float(v), 0.0, 0.0, 0.0); }
vec4 Value(uvec4 v) { return vec4(v); }

#if LAYOUT == 0 // NONE
#define CASES 
#elif LAYOUT == 1 // WORLD
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in float in_2;
layout(location = 3) in uvec4 in_3;
layout(location = 4) in vec4 in_4;
layout(location = 5) in vec4 in_5;
layout(location = 6) in vec4 in_6;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break; case 4u: v = Value(in_4); break; case 5u: v = Value(in_5); break; case 6u: v = Value(in_6); break;
#elif LAYOUT == 2 // WORLD_WIND
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in float in_2;
layout(location = 3) in uvec4 in_3;
layout(location = 4) in float in_4;
layout(location = 5) in vec3 in_5;
layout(location = 6) in vec4 in_6;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break; case 4u: v = Value(in_4); break; case 5u: v = Value(in_5); break; case 6u: v = Value(in_6); break;
#elif LAYOUT == 3 // WORLD_DECALS
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in float in_2;
layout(location = 3) in uvec4 in_3;
layout(location = 4) in float in_4;
layout(location = 5) in vec3 in_5;
layout(location = 6) in vec4 in_6;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break; case 4u: v = Value(in_4); break; case 5u: v = Value(in_5); break; case 6u: v = Value(in_6); break;
#elif LAYOUT == 4 // ENVMAP
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in float in_2;
layout(location = 3) in uvec4 in_3;
layout(location = 4) in vec4 in_4;
layout(location = 5) in vec4 in_5;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break; case 4u: v = Value(in_4); break; case 5u: v = Value(in_5); break;
#elif LAYOUT == 5 // LIQUID
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in float in_2;
layout(location = 3) in uvec4 in_3;
layout(location = 4) in float in_4;
layout(location = 5) in vec4 in_5;
layout(location = 6) in vec4 in_6;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break; case 4u: v = Value(in_4); break; case 5u: v = Value(in_5); break; case 6u: v = Value(in_6); break;
#elif LAYOUT == 6 // SHADOW
layout(location = 0) in vec3 in_0;
#define CASES case 0u: v = Value(in_0); break;
#elif LAYOUT == 7 // SHADOW_FACES
layout(location = 1) in vec3 in_1;
layout(location = 0) in uint in_0;
#define CASES case 1u: v = Value(in_1); break; case 0u: v = Value(in_0); break;
#elif LAYOUT == 8 // IQM
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in vec2 in_2;
layout(location = 3) in vec4 in_3;
layout(location = 4) in uvec4 in_4;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break; case 4u: v = Value(in_4); break;
#elif LAYOUT == 9 // MDL
layout(location = 0) in vec2 in_0;
#define CASES case 0u: v = Value(in_0); break;
#elif LAYOUT == 10 // GUI
layout(location = 0) in vec2 in_0;
layout(location = 1) in vec2 in_1;
layout(location = 2) in vec4 in_2;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break;
#elif LAYOUT == 11 // POS_UV
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec2 in_1;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break;
#elif LAYOUT == 12 // POS_COLOR
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec4 in_1;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break;
#elif LAYOUT == 13 // POINTS
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec4 in_1;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break;
#elif LAYOUT == 14 // GFX
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec2 in_1;
layout(location = 2) in vec4 in_2;
layout(location = 3) in float in_3;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break;
#elif LAYOUT == 15 // WEB
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec2 in_1;
layout(location = 2) in vec4 in_2;
layout(location = 3) in float in_3;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break;
#elif LAYOUT == 16 // CARVED
layout(location = 0) in vec3 in_0;
layout(location = 1) in vec2 in_1;
layout(location = 2) in vec3 in_2;
layout(location = 3) in vec3 in_3;
layout(location = 4) in vec3 in_4;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break; case 4u: v = Value(in_4); break;
#elif LAYOUT == 17 // VEC4
layout(location = 0) in vec4 in_0;
#define CASES case 0u: v = Value(in_0); break;
#elif LAYOUT == 18 // VEC4_2
layout(location = 0) in vec4 in_0;
layout(location = 1) in vec4 in_1;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break;
#elif LAYOUT == 19 // VEC4_3
layout(location = 0) in vec4 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in vec4 in_2;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break;
#elif LAYOUT == 20 // VEC4_4
layout(location = 0) in vec4 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in vec4 in_2;
layout(location = 3) in vec4 in_3;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break;
#elif LAYOUT == 21 // BLADES
layout(location = 0) in vec4 in_0;
layout(location = 1) in vec4 in_1;
layout(location = 2) in vec4 in_2;
layout(location = 3) in vec4 in_3;
layout(location = 4) in uvec4 in_4;
#define CASES case 0u: v = Value(in_0); break; case 1u: v = Value(in_1); break; case 2u: v = Value(in_2); break; case 3u: v = Value(in_3); break; case 4u: v = Value(in_4); break;
#endif

void main()
{
    uint corner = uint(gl_VertexIndex) % 3u;
    vec2 at = vec2(float(uint(gl_VertexIndex) / 3u + uint(QVR_INSTANCE) * Triangles) + (corner == 0u ? 0.0 : corner == 1u ? 1.0 : 0.5), float(Which) + (corner == 2u ? 1.0 : 0.0));
    vec4 v = vec4(-1.0);
    switch (Which)
    {
        CASES
    default: break;
    }
    out_value = v;
    gl_Position = vec4(at * Pixel - 1.0, 0.0, 1.0);
}
