// The eye's pass: one fragment an output texel, the scene's depth and motion at the texel's place (nearest).
QVR_BLOCK
{
	mat4 InvViewProj;
	mat4 PrevViewProj;
	vec4 Params; // x the eye's stamp, y 1: reversed Z, zw the eye's drawn size (texels)
	vec4 Planes; // x the submitted depth's near plane (units; far: infinite), y the image: 1 OpenGL's, -1 a Vulkan runtime's; zw its size
	vec2 Tolerance; // the motion texel's depth against the scene's: relative, absolute
	vec2 Leave; // vr_spacewarp_debug: x 1 no motion at all, y 1 no models' own motion
	float ObjectMark; // the alpha of a model's own motion (the test's 2; the runtime's 1)
	float MaxMotion; // the largest |xy| given (NDC): beyond it no frame's motion is real
	QVR_TEX SceneDepth_;
	QVR_TEX Motion_; // xy uv a frame ago minus uv now, z the depth it was written at, w the stamp
};
#define SceneDepth QVR_ARRAY(SceneDepth_)
#define Motion QVR_ARRAY(Motion_)
layout(location = 0) out vec4 OutMotion;
bool finite3(vec3 v) { return !any(isnan(v)) && !any(isinf(v)); }
void main()
{
    bool reversed = Params.y > 0.5;
    ivec2 size = ivec2(Params.zw);
    ivec2 q = clamp(ivec2(QVR_FRAGCOORD.xy / Planes.zw * Params.zw), ivec2(0), size - 1);
    float d = texelFetch(SceneDepth, ivec3(q, QVR_VIEW), 0).r;
    if (reversed ? d >= 1.0 : d <= 0.0) // the lenses' hidden area (at the near plane): nothing there, far away
    {
        gl_FragDepth = 1.0;
        OutMotion = vec4(0.0);
        return;
    }
    vec2 uv = (vec2(q) + 0.5) / Params.zw;
    vec3 ndc = vec3(uv * 2.0 - 1.0, reversed ? d : d * 2.0 - 1.0);
    vec4 h = InvViewProj * vec4(ndc, 1.0);
    float zNow = 1.0 / h.w; // the distance along the view now (units: clip w)
    // The depth as Meta's GLES sample submits it: OpenGL's, near plane Planes.x, the far one infinite (1 - near / z):
    // the runtime's most used form, whatever the scene's own convention (reversed Z, its planes)
    gl_FragDepth = clamp(1.0 - Planes.x / max(zNow, 1e-6), 0.0, 1.0);
    vec4 c = PrevViewProj * vec4(h.xyz / h.w, 1.0);
    // The camera's motion (head and locomotion): NDC now minus then, z as OpenGL's NDC depth (1 - 2 near / z) in the
    // same form. A point behind (or at) the last frame's eye has no motion there: none given (it was huge or infinite:
    // the runtime's made-up frames pulled black squares from outside the picture).
    vec3 mv = c.w > Planes.x * 0.5 ? vec3(ndc.xy - c.xy / c.w, 2.0 * Planes.x * (1.0 / c.w - 1.0 / zNow)) : vec3(0.0);
    float mark = 1.0;
    vec4 m = texelFetch(Motion, ivec3(q, QVR_VIEW), 0);
    if (Leave.y < 0.5 && abs(floor(m.w) - Params.x) < 0.5 && abs(m.z - d) <= max(abs(d) * Tolerance.x, Tolerance.y))
    {
        mv = vec3(-2.0 * m.xy, 0.0); // a model's own (uv a frame ago minus uv now: NDC now minus then, depth unknown)
        mark = ObjectMark;
    }
    if (!finite3(mv) || Leave.x > 0.5)
    {
        mv = vec3(0.0);
    }
    float len = length(mv.xy);
    mv.xy *= len > MaxMotion ? MaxMotion / len : 1.0;
    mv.z = clamp(mv.z, -1.0, 1.0);
    if (Planes.y < 0.0) // Vulkan's NDC, for the runtime: y down, depth 0..1. Turned here alone
        mv *= vec3(1.0, -1.0, 0.5);
    OutMotion = vec4(mv, mark);
}
