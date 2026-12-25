#version 460
// VARIANT marks: -DMARKS
// VARIANT loose: -DMARKS -DLOOSE
// Triangles all over the target, by a matrix. The program with MARKS does more, as the main pass does beside its prepass;
// LOOSE leaves `invariant` out.
layout(constant_id = 0) const uint QVR_PLANES = 0u;

layout(push_constant) uniform Push
{
    mat4 matrix;
};

#ifndef LOOSE
invariant gl_Position;
#endif
out float gl_ClipDistance[1];

#ifdef MARKS
layout(location = 0) out vec3 place;
layout(location = 1) out vec3 along;
#endif

float number(uint seed)
{
    seed = seed * 747796405u + 2891336453u;
    seed = ((seed >> ((seed >> 28u) + 4u)) ^ seed) * 277803737u;
    return float((seed >> 22u) ^ seed) / 4294967295.0;
}

void main()
{
    const uint corner = uint(gl_VertexIndex);
    const uint first  = corner / 3u * 3u;
    const vec3 middle = vec3(number(first * 3u), number(first * 3u + 1u), number(first * 3u + 2u)) * 2.0 - 1.0;
    const vec3 offset = vec3(number(corner * 7u + 11u), number(corner * 7u + 12u), number(corner * 7u + 13u)) - 0.5;
    const vec3 point  = middle * vec3(3.0, 2.0, 4.0) + offset * 1.5;

    gl_Position        = matrix * vec4(point, 1.0);
    gl_ClipDistance[0] = (QVR_PLANES & 1u) != 0u ? point.x : 1.0;
#ifdef MARKS
    place = point * 0.25 + 0.5;
    along = (matrix * vec4(offset, 0.0)).xyz * number(first);
#endif
}
