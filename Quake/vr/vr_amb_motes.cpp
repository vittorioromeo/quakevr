// vr_amb_motes.cpp -- dust motes and ash in the light, on the GPU (vr_amb_motes.hpp).

#include "vr_amb_motes.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>

#include "client.h"
#include "console.h"
#include "glquake.h"
#include "host.h"
#include "sys.h"

#include "cvars/vr_cvars_grass.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_profile.hpp"

namespace qvr::ambshafts::motes
{
namespace
{

// vr_amb_motes 1..3: the most motes a view, the most in one volume.
constexpr int   LEVEL_TOTAL[4]      = {0, 600, 1600, 4000};
constexpr int   LEVEL_PER_VOLUME[4] = {0, 120, 320, 800};
constexpr float BOX_UNIT            = 64.f * 64.f * 64.f;
constexpr float MOTES_PER_BOX       = 26.f; // in a 64-unit cube of lit air, at density 1
constexpr int   MIN_PER_VOLUME      = 6;

constexpr const char* vertexSource = R"(#version 430
layout(location = 0) uniform mat4 ViewProj;
layout(location = 1) uniform vec4 Eye;   // xyz, w the clock (s)
layout(location = 2) uniform vec4 Look;  // x half size, y brightness, z twinkle, w far
layout(location = 3) uniform vec4 Vol0;  // xyz base, w kind (0 column, 1 cone, 2 ball)
layout(location = 4) uniform vec4 Vol1;  // xyz axis, w length
layout(location = 5) uniform vec4 Vol2;  // rgb light, w radius
layout(location = 6) uniform vec4 Vol3;  // x seed, y ash share, z ash rise (u/s), w fade
layout(location = 7) uniform vec4 Drift; // xyz the wind's drift (u/s), w wander (units)
layout(location = 0) out vec4 vColor;    // premultiplied
layout(location = 1) out vec2 vCorner;

uint Pcg(uint v)
{
    uint s = v * 747796405u + 2891336453u;
    uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u;
    return (w >> 22u) ^ w;
}

vec4 Rand4(uint i)
{
    uint a = Pcg(i);
    uint b = Pcg(a);
    uint c = Pcg(b);
    uint d = Pcg(c);
    return vec4(uvec4(a, b, c, d) >> 8u) * (1.0 / 16777216.0);
}

void main()
{
    uint id = uint(gl_InstanceID) * 2654435761u + uint(Vol3.x) * 40503u;
    vec4 r = Rand4(id);
    vec4 r2 = Rand4(id ^ 0x9e3779b9u);
    float L = Vol1.w;
    float R = Vol2.w;
    vec3 ax = Vol1.xyz;
    vec3 side = normalize(cross(ax, abs(ax.z) < 0.9 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0)));
    vec3 up2 = cross(ax, side);
    bool ash = r2.x < Vol3.y;
    float t = Eye.w;
    vec3 off = Drift.xyz * t * (ash ? 0.6 : 1.0);
    off += Drift.w * vec3(sin(t * 0.31 + r2.y * 6.283), sin(t * 0.27 + r2.z * 6.283), 0.6 * sin(t * 0.23 + r2.w * 6.283));
    if (ash)
        off.z += Vol3.z * t + 2.0 * sin(t * 1.3 + r.w * 6.283);
    vec3 q = vec3(r.x * L, (r.y * 2.0 - 1.0) * R, (r.z * 2.0 - 1.0) * R);
    q += vec3(dot(off, ax), dot(off, side), dot(off, up2));
    q.x = mod(q.x, L);
    q.yz = mod(q.yz + R, 2.0 * R) - R;
    vec3 p = Vol0.xyz + ax * q.x + side * q.y + up2 * q.z;
    float s = q.x / L;
    float across = length(q.yz);
    float f;
    if (Vol0.w < 0.5)
        f = (1.0 - smoothstep(0.55 * R, R, across)) * smoothstep(0.0, 0.1, s) * (1.0 - smoothstep(0.6, 1.0, s));
    else if (Vol0.w < 1.5)
    {
        float rc = R * s;
        f = (1.0 - smoothstep(0.6 * rc, rc, across)) * (1.0 - smoothstep(0.7, 1.0, s)) * 2.0 / (1.0 + 4.0 * s);
    }
    else
    {
        float d = length(q - vec3(L * 0.5, 0.0, 0.0)) / R;
        f = max(1.0 - d, 0.0);
        f *= f;
    }
    f *= Vol3.w;
    float dist = length(p - Eye.xyz);
    f *= smoothstep(4.0, 12.0, dist) * (1.0 - smoothstep(Look.w * 0.7, Look.w, dist));
    float half = Look.x * (0.6 + 0.8 * r2.y) * (ash ? 2.0 : 1.0);
    float least = dist * 0.0011; // (about a pixel: smaller would shimmer; dimmer for it)
    if (half < least)
    {
        f *= (half * half) / (least * least);
        half = least;
    }
    if (f < 0.003)
    {
        gl_Position = vec4(2.0, 2.0, 2.0, 1.0);
        vColor = vec4(0.0);
        vCorner = vec2(0.0);
        return;
    }
    float glint = 1.0 - Look.z + Look.z * (0.5 + 0.5 * sin(t * (1.5 + 3.0 * r.w) + r.w * 50.0));
    vec3 lit = Vol2.rgb * Look.y;
    vColor = ash ? vec4(lit * 0.22 + vec3(0.025), 0.6) * f : vec4(lit * (f * glint), 0.0);
    int v = gl_VertexID;
    vec2 c = vec2((v == 1 || v == 2 || v == 4) ? 1.0 : -1.0, (v == 2 || v == 4 || v == 5) ? 1.0 : -1.0);
    vec3 fwd = (Eye.xyz - p) / max(dist, 0.001);
    vec3 right = normalize(cross(abs(fwd.z) > 0.99 ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 0.0, 1.0), fwd));
    vec3 up = cross(fwd, right);
    vCorner = c;
    gl_Position = ViewProj * vec4(p + (right * c.x + up * c.y) * half, 1.0);
}
)";

constexpr const char* fragmentSource = R"(#version 430
layout(location = 0) in vec4 vColor;
layout(location = 1) in vec2 vCorner;
layout(location = 0) out vec4 Out;
void main()
{
    float d = dot(vCorner, vCorner);
    if (d > 1.0)
        discard;
    Out = vColor * (1.0 - d);
}
)";

struct MotesState
{
    GLuint program{0};
    bool   programFailed{false};
    int    drawn{0}, draws{0}, ash{0};
    char   line[160]{};
};
MotesState motesState; // seat-shared: one program; the last view's counts

} // namespace

void init()
{
}

void shutdown()
{
    motesState.program       = 0;
    motesState.programFailed = false;
}

void idle()
{
    motesState.drawn = motesState.draws = motesState.ash = 0;
}

void draw(const za::Span<const Volume> volumes)
{
    const int lvl = za::clamp(static_cast<int>(vr_amb_motes.value), 0, 3);
    idle();
    if (lvl == 0 || volumes.size() == 0 || vr_amb_motes_density.value <= 0.f)
    {
        return;
    }
    if (!motesState.program && !motesState.programFailed)
    {
        motesState.program       = gfx::glProgram(vertexSource, fragmentSource, "vr ambient dust motes");
        motesState.programFailed = !motesState.program;
        gfx::ownDeferred(motesState.program, &motesState.programFailed);
    }
    if (!motesState.program)
    {
        return;
    }
    QVR_GPU_PROFILE("amb motes");
    const float speed = za::max(0.f, vr_amb_motes_speed.value);
    const float wind  = za::clamp(vr_grass_wind.value, 0.f, 2.5f);
    // (the grass's wind sways the blades; the dust drifts slowly with it, and settles)
    const glm::vec3 drift = glm::vec3{2.2f, 0.9f, 0.f} * (wind * speed) + glm::vec3{0.f, 0.f, -0.35f * speed};

    GL_UseProgram(motesState.program);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, r_framedata.viewproj);
    GL_Uniform4fFunc(1, r_framedata.eyepos[0], r_framedata.eyepos[1], r_framedata.eyepos[2], static_cast<float>(cl.time));
    GL_Uniform4fFunc(2,
                     za::max(0.01f, vr_amb_motes_size.value),
                     za::max(0.f, vr_amb_motes_bright.value),
                     za::clamp(vr_amb_motes_twinkle.value, 0.f, 1.f),
                     za::clamp(vr_amb_motes_distance.value, 32.f, 8192.f));
    GL_Uniform4fFunc(7, drift.x, drift.y, drift.z, 3.f * za::min(1.f, speed));
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

    const float ashOn   = vr_amb_motes_ash.value != 0.f ? za::clamp(vr_amb_motes_ash_share.value, 0.f, 1.f) : 0.f;
    int         left    = LEVEL_TOTAL[lvl];
    const float density = za::max(0.f, vr_amb_motes_density.value);
    for (const Volume& v : volumes)
    {
        if (left <= 0)
        {
            break;
        }
        const float box   = v.length * (2.f * v.radius) * (2.f * v.radius) / BOX_UNIT;
        const float share = v.kind == VolumeKind::Cone ? 1.4f : 1.f;
        const int   want  = za::clamp(static_cast<int>(box * MOTES_PER_BOX * share * density),
                                      MIN_PER_VOLUME,
                                      LEVEL_PER_VOLUME[lvl]);
        const int   n     = za::min(want, left);
        // An explosion's site is all ash (ash off: none).
        const float ash = v.hot > 0.f
                              ? (v.kind == VolumeKind::Sphere && v.rise < 0.f ? (ashOn > 0.f ? 0.9f : -1.f) : ashOn * v.hot)
                              : 0.f;
        if (ash < 0.f)
        {
            continue;
        }
        GL_Uniform4fFunc(3, v.base.x, v.base.y, v.base.z, static_cast<float>(v.kind));
        GL_Uniform4fFunc(4, v.axis.x, v.axis.y, v.axis.z, v.length);
        GL_Uniform4fFunc(5, v.color.x, v.color.y, v.color.z, v.radius);
        GL_Uniform4fFunc(6, static_cast<float>(v.seed & 0xFFFFFFu), ash, v.rise, v.fade);
        GL_DrawArraysInstancedFunc(GL_TRIANGLES, 0, 6, n);
        left -= n;
        motesState.drawn += n;
        motesState.ash += static_cast<int>(static_cast<float>(n) * ash);
        motesState.draws++;
    }
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // (what GLS_BLEND_ALPHA expects)
}

int lastDrawn()
{
    return motesState.drawn;
}

int lastDraws()
{
    return motesState.draws;
}

int lastAsh()
{
    return motesState.ash;
}

const char* statsLine()
{
    q_snprintf(motesState.line,
               sizeof(motesState.line),
               "Motes: %d drawn (%d ash) in %d draws, of %d at most",
               motesState.drawn,
               motesState.ash,
               motesState.draws,
               LEVEL_TOTAL[za::clamp(static_cast<int>(vr_amb_motes.value), 0, 3)]);
    return motesState.line;
}

} // namespace qvr::ambshafts::motes
