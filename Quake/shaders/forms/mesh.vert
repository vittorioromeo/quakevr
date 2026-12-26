// Vertices, a buffer of the draw's own, clip planes, instances, two views at once.
#include "view.glsl"

QVR_BLOCK
{
    vec4 Offset;
    vec3 Scale;
    float Exit;
    uint FirstPose;
};

struct FormsPose
{
    vec4 Rows[3];
    uint Skin;
};

QVR_BUFFER(2) readonly buffer FormsPoses { FormsPose Poses[]; };

layout(location = 0) in vec3 in_pos;
layout(location = 1) in vec2 in_uv;
#if BONES
layout(location = 3) in vec4 in_weights;
layout(location = 4) in uvec4 in_bones;
#endif

layout(location = 0) out vec2 out_uv;
#if !DEPTH_ONLY
layout(location = 1) out vec3 out_normal;
layout(location = 2) flat out uint out_skin;
#endif
invariant gl_Position;

void main()
{
    FormsPose pose = Poses[FirstPose + uint(QVR_INSTANCE)];
    vec3 at = in_pos * Scale + Offset.xyz;
#if BONES
    at += pose.Rows[in_bones.x % 3u].xyz * in_weights.x;
#endif
    at = vec3(dot(pose.Rows[0], vec4(at, 1.0)), dot(pose.Rows[1], vec4(at, 1.0)), dot(pose.Rows[2], vec4(at, 1.0)));
#if LAYERED
    gl_ViewportIndex = gl_InstanceIndex & 15;
    gl_Position = FormsMatrix * vec4(at, 1.0);
#else
    gl_Position = QvrViewProj[QVR_VIEW] * vec4(at, 1.0);
#endif
    QVR_CLIP(0, Exit - at.x);
    QVR_CLIP(1, at.y - FormsCentre.y);
    QVR_CLIP(2, FormsRadius - length(at - FormsCentre));
    out_uv = in_uv;
#if !DEPTH_ONLY
    out_normal = normalize(at - QvrEyePos[QVR_VIEW].xyz);
    out_skin = pose.Skin;
#endif
}
