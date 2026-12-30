#include "gfx/shade_block.glsl"
#include "gfx/flatfov.glsl"

struct SoftLine
{
    vec4 aWidth;
    vec4 bPoint;
    vec4 colorA;
    vec4 colorB;
};
QVR_BUFFER(0) readonly buffer SoftLines
{
    SoftLine Lines[];
};

layout(location = 0) out vec2 uv;
layout(location = 1) out vec4 color;
layout(location = 2) out float soft;
layout(location = 3) out float viewDepth;
layout(location = 4) out vec3 worldPos;

void main()
{
    SoftLine line = Lines[QVR_INSTANCE];
    // Strip 1, 2, 0, 3 retains the original diagonal and winding.
    bool end = gl_VertexIndex < 2;
    float across = (gl_VertexIndex & 1) == 0 ? -1.0 : 1.0;
    vec3 a = line.aWidth.xyz;
    vec3 b = line.bPoint.xyz;
    float r = line.aWidth.w * 0.5;
    // Face the same camera as the original queue, including in multiview.
    vec3 eye = Params.xyz;
    // Floor shadows supply the normal in b. Preserve the CPU disc's basis, diagonal and orientation.
    bool floorDisc = line.bPoint.w < 0.0;
    if (floorDisc)
    {
        vec3 axis = cross(b, vec3(0, 1, 0));
        vec3 u = (dot(axis, axis) > 0.0 ? normalize(axis) : vec3(1, 0, 0)) * r;
        vec3 v = cross(b, u);
        uv = vec2(end ? 1.0 : -1.0, across);
        worldPos = a + uv.x * u + uv.y * v;
    }
    else if (line.bPoint.w != 0.0)
    {
        vec3 toEye = eye - a;
        if (dot(toEye, toEye) == 0.0)
        {
            gl_Position = vec4(0.0, 0.0, 0.0, 1.0);
            return;
        }
        toEye = normalize(toEye);
        vec3 side = normalize(cross(toEye, abs(toEye.z) < 0.99 ? vec3(0,0,1) : vec3(1,0,0)));
        vec3 up = cross(side, toEye);
        uv = vec2(end ? 1.0 : -1.0, across);
        worldPos = a + side * (uv.x * r) + up * (uv.y * r);
    }
    else
    {
        vec3 side = cross(b - a, eye - (a + b) * 0.5);
        if (length(side) < 1e-4)
        {
            gl_Position = vec4(0.0, 0.0, 0.0, 1.0);
            return;
        }
        uv = vec2(0.0, across);
        worldPos = (end ? b : a) + normalize(side) * (across * r);
    }
    color = end ? line.colorB : line.colorA;
    soft = 0.0;
    gl_Position = MVP * vec4(floorDisc ? worldPos : FlatFovDrawn(worldPos), 1.0);
    viewDepth = gl_Position.w;
}
