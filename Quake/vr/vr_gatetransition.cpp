// vr_gatetransition.cpp -- see vr_gatetransition.hpp.

#include "vr_gatetransition.hpp"

#include "vr_api_content.h"
#include "vr_api_render.h"
#include "vr_backend.hpp"
#include "vr_device.hpp"
#include "vr_gatepicture.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp" // (gfx::glProgram)
#include "vr_glutil.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_stereo.hpp"
#include "vr_svstatus.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "tunables/vr_tunables_misc_g.hpp"

#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "client.h"
#include "console.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "q_sound.h"
#include "render.h"
#include "screen.h"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

#include <math.h>

#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::gatetransition
{
namespace
{

constexpr glm::vec3 violetColour{0.13f, 0.045f, 0.24f}; // the portal's shimmer, darkened: easy on the eyes when held
constexpr float     reach         = 80.f;               // the player's middle this near the gate's: stepping into it
constexpr float     longestStep   = 0.05f;              // s a frame counts at most (a new map's first frames are long)
constexpr float     longestMelt   = 1.f / 30.f;
constexpr float     longestHold   = 5.f; // s of frames with no map before the cover goes, however it happened
constexpr float     leaveSeconds  = 0.2f;
constexpr int       coveredFrames = 2; // drawn whole before the load (the headset's compositor holds the last one)
constexpr int       failedFrames  = 3; // with no load under way after its command returned

enum class Phase
{
    Idle,
    Stepping,
    Holding,
    Melting,
    Leaving,
};

struct State
{
    Phase      phase = Phase::Idle;
    za::String command;            // put off, run again once the view is covered
    bool       violet     = true;  // the cover: the violet, else the picture
    bool       forced     = false; // (vr_gate_step go: from anywhere in the hub)
    bool       returned   = false; // the command has run (vr_gate_done)
    GLuint     texture    = 0;     // the picture, carried over the load
    int        generation = -1;    // the hub's (worldGeneration)
    float      clock      = 0.f;   // the phase's, 0 to 1
    double     last       = 0.0;   // realtime of the last frame
    double     began      = 0.0;   // Sys_DoubleTime: the step, the load's start
    double     loadBegan  = 0.0;
    float      held       = 0.f;     // s of frames without the map
    int        whole      = 0;       // frames drawn wholly covered
    int        idle       = 0;       // frames with no load under way
    glm::vec3  ahead{1.f, 0.f, 0.f}; // the way through the gate
    glm::vec3  gate{0.f};            // its eye
    float      arrivalYaw = 0.f;
    int        done = 0, failed = 0; // since the start (the test's)

    GLuint program       = 0;
    bool   programFailed = false;
};
mem::Device<State> st;

// The picture over the view: each pixel's ray turned into the picture's space (x ahead, y right, z up), the texel that
// way (equal areas: vr_gatepicture.cpp). Stepping: inside a growing circle round the gate, its rim glowing. Melting:
// dissolving in soft patches. Premultiplied.
constexpr const char* coverFs = R"(#version 430
layout(binding = 0) uniform sampler2D Picture;
layout(location = 0) uniform vec4 Ahead; // w: tan of half the field of view across
layout(location = 1) uniform vec4 Right; // w: ... and up
layout(location = 2) uniform vec4 Up;    // w: how far it has dissolved (0: whole)
layout(location = 3) uniform vec4 Gate;  // xyz the gate's middle in the view (right, up, ahead), w the circle's angle
layout(location = 4) uniform vec4 Rect;  // the view in the target: x, y, 1 / w, 1 / h
layout(location = 5) uniform vec4 Glow;  // rgb the rim's, w the time
layout(location = 0) out vec4 Out;
float Hash(vec2 p)
{
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}
float Noise(vec2 p)
{
    vec2 i = floor(p), f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(Hash(i), Hash(i + vec2(1.0, 0.0)), f.x), mix(Hash(i + vec2(0.0, 1.0)), Hash(i + vec2(1.0, 1.0)), f.x), f.y);
}
void main()
{
    vec2 at = ((gl_FragCoord.xy - Rect.xy) * Rect.zw * 2.0 - 1.0) * vec2(Ahead.w, Right.w);
    vec3 d = normalize(Ahead.xyz + Right.xyz * at.x + Up.xyz * at.y);
    float texelsPerRadian = float(textureSize(Picture, 0).x) * 0.354;
    float lod = log2(max(length(fwidth(d)) * texelsPerRadian, 1.0));
    d = d.x < 0.0 ? normalize(vec3(0.0, d.yz)) : d;
    vec3 c = textureLod(Picture, d.yz / sqrt(1.0 + d.x) * 0.5 + 0.5, lod).rgb;

    vec3 eye = normalize(vec3(at, 1.0));
    float away = acos(clamp(dot(eye, Gate.xyz), -1.0, 1.0));
    vec2 round_ = eye.xy - Gate.xy;
    float turn = atan(round_.y, round_.x);
    float edge = Gate.w + 0.035 * sin(turn * 5.0 + Glow.w * 9.0) + 0.02 * sin(turn * 11.0 - Glow.w * 13.0);
    float shown = 1.0 - smoothstep(edge - 0.10, edge, away);
    float rim = exp(-abs(away - edge) * 9.0);

    float patches = Noise(d.yz * 5.0) * 0.65 + Noise(d.yz * 13.0 + 5.0) * 0.35;
    shown *= 1.0 - smoothstep(patches * 0.45, patches * 0.45 + 0.55, Up.w);
    Out = vec4(c * shown + Glow.rgb * rim * (1.0 - 0.6 * shown), shown);
}
)";

// The one player's client (no transition with splitscreen).
[[nodiscard]] clientseat_t& net()
{
    return *cl_seat;
}

[[nodiscard]] float eased(float t)
{
    const float x = za::clamp(t, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

[[nodiscard]] float turned(float degrees) // into -180..180
{
    const float a = fmodf(degrees, 360.f);
    return a > 180.f ? a - 360.f : a < -180.f ? a + 360.f : a;
}

[[nodiscard]] bool inMap()
{
    return net().cstatic.state == ca_connected && net().cstatic.signon == SIGNONS && net().cstate.worldmodel;
}

void finish(const char* how)
{
    Con_DPrintf("gate transition: %s, %.2f s after the step\n", how, Sys_DoubleTime() - st.began);
    if (st.texture)
    {
        GL_DeleteNativeTexture(st.texture);
        st.texture = 0;
    }
    st.phase   = Phase::Idle;
    st.command = za::String{};
    st.forced  = false;
}

void enter(Phase phase)
{
    st.phase = phase;
    st.clock = 0.f;
    st.whole = 0;
}

void leave(const char* why)
{
    st.failed++;
    Con_DPrintf("gate transition: no map came (%s)\n", why);
    enter(Phase::Leaving);
}

// What the portal's own ways out of the hub run (VR_CanChangeCampaignMap, the Next Run panel); a typed or chosen `map`
// beside it is none of them.
[[nodiscard]] bool portalCommand()
{
    const char* const name = Cmd_Argv(0);
    return (!ZA_STRCMP(name, "changelevel") && !VR_IsVrMap(Cmd_Argv(1))) || !ZA_STRCMP(name, "vr_campaign_select") ||
           !ZA_STRCMP(name, "vr_campaign_native") ||
           (!ZA_STRCMP(name, "vr_campaign_hub") && !ZA_STRCMP(Cmd_Argv(1), "vrarena"));
}

[[nodiscard]] bool stepping(glm::vec3& gate, glm::vec3& ahead)
{
    if (vr_gate_transition.value == 0.f || Cmd_Argc() < 2 || !portalCommand() || !inMap() || net().cstatic.demoplayback ||
        !svstatus::local().singlePlayer() || CL_SeatsInPlay() > 1 || !gatepicture::gatePlace(gate, ahead))
    {
        return false;
    }
    const glm::vec3 player = geom::vec(net().entities[net().cstate.viewentity].origin);
    const glm::vec3 to     = gate - player;
    return st.forced || (to.x * to.x + to.y * to.y < reach * reach && fabsf(to.z) < reach);
}

// vr_gate_wait: in the command buffer before the command put off; a frame each until the view is covered.
void wait_f()
{
    if (st.phase != Phase::Stepping)
    {
        return;
    }
    if (st.whole < coveredFrames)
    {
        Cbuf_InsertText("wait\nvr_gate_wait");
        return;
    }
    if (!st.violet)
    {
        st.texture = gatepicture::carry(); // (the hub's goes with it)
        st.violet  = !st.texture;
    }
    st.loadBegan = Sys_DoubleTime();
    st.returned  = false;
    st.held      = 0.f;
    st.idle      = 0;
    enter(Phase::Holding);
    Con_DPrintf("gate transition: covered %.2f s after the step (%s), the load starts: %s\n",
                st.loadBegan - st.began,
                st.violet ? "violet" : "the picture",
                st.command.cStr());
    Cbuf_InsertText("vr_gate_done");
    Cbuf_InsertText(st.command.cStr());
}

void done_f()
{
    st.returned = true;
}

// vr_gate_step [go <command> | eyes]: a test aid (Debug > Teleporters)
void command_f()
{
    if (Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(1), "go"))
    {
        za::String line{Cmd_Argv(2)};
        for (int i = 3; i < Cmd_Argc(); i++)
        {
            line += " ";
            line += Cmd_Argv(i);
        }
        st.forced = true;
        Cbuf_InsertText(line.cStr());
        return;
    }
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "eyes")) // (what a long load's panel stands before in the headset)
    {
        Backend* const be     = backend();
        const bool     filled = be && stereo::fillEyes(*be, violetColour);
        GLubyte        px[4]{};
        if (filled && be->eyeImageLayers() != 2)
        {
            const GLuint bound = GL_BoundDrawFramebuffer();
            GLuint       fbo   = 0;
            GL_GenFramebuffersFunc(1, &fbo);
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, fbo);
            GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, be->acquireEyeImage(1), 0);
            glReadPixels(8, 8, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
            be->releaseEyeImage(1);
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, bound);
            GL_DeleteFramebuffersFunc(1, &fbo);
        }
        Con_Printf("gate transition: eyes filled %d, %d %d %d\n", filled ? 1 : 0, px[0], px[1], px[2]);
        return;
    }
    constexpr const char* names[] = {"idle", "stepping", "holding", "melting", "leaving"};
    Con_Printf("gate transition: %s, %s, %d done, %d with no map\n",
               names[static_cast<int>(st.phase)],
               st.violet ? "violet" : "picture",
               st.done,
               st.failed);
}

// Each frame's start (SCR_UpdateScreen, also the redraws from inside a load): the phases' clocks. True: not drawn.
[[nodiscard]] bool frame()
{
    const double now  = realtime;
    const float  step = static_cast<float>(za::clamp(now - st.last, 0.0, static_cast<double>(longestStep)));
    st.last           = now;
    switch (st.phase)
    {
        case Phase::Idle:
            return false;
        case Phase::Stepping:
            if (!inMap() || worldGeneration() != st.generation)
            {
                finish("another map came first");
                return false;
            }
            st.whole += st.clock >= 1.f ? 1 : 0; // (the frame before this one)
            st.clock = za::min(st.clock + step / za::max(vr_gate_transition_in.value, 0.01f), 1.f);
            st.held  = st.clock >= 1.f ? st.held + step : 0.f;
            if (st.held > 1.f) // (its command was lost)
            {
                leave("the command was dropped");
            }
            return false;
        case Phase::Holding:
        {
            if (inMap() && worldGeneration() != st.generation && !scr_disabled_for_loading)
            {
                const bool known = gatepicture::arrivalYaw(net(), st.arrivalYaw);
                if (!known)
                {
                    st.arrivalYaw = net().cstate.viewangles[YAW];
                }
                Con_DPrintf("gate transition: arrived in %s, the load %.2f s\n",
                            net().cstate.mapname,
                            Sys_DoubleTime() - st.loadBegan);
                enter(Phase::Melting);
                S_LocalSound("vr/gate_arrive.wav");
                return false;
            }
            st.held += step;
            // A load under way: connected and not yet signed on. (Signed on in the hub still: the command was refused.)
            const bool underWay = net().cstatic.state == ca_connected && net().cstatic.signon < SIGNONS;
            st.idle             = st.returned && !underWay && !scr_disabled_for_loading ? st.idle + 1 : 0;
            if (st.idle >= failedFrames || st.held > longestHold)
            {
                scr_disabled_for_loading = false;
                leave(st.held > longestHold ? "too long" : "its command returned without one");
                return false;
            }
            return true;
        }
        case Phase::Melting:
            st.whole++;
            if (st.whole > coveredFrames) // (the first frames, their shaders and uploads, under the whole cover)
            {
                st.clock += za::min(step, longestMelt) / za::max(vr_gate_transition_out.value, 0.01f);
            }
            if (st.clock >= 1.f || !inMap())
            {
                st.done++;
                finish("over");
            }
            return false;
        case Phase::Leaving:
            st.clock += step / leaveSeconds;
            if (st.clock >= 1.f)
            {
                finish("uncovered");
            }
            return false;
    }
    return false;
}

// The violet's share now.
[[nodiscard]] float violetShare()
{
    if (!st.violet || st.phase == Phase::Idle || stereo::isStill())
    {
        return 0.f;
    }
    return st.phase == Phase::Stepping ? eased(st.clock) : st.phase == Phase::Holding ? 1.f : 1.f - eased(st.clock);
}

[[nodiscard]] bool ensureProgram()
{
    if (!st.program && !st.programFailed)
    {
        st.program       = gfx::glProgram(gfx::fullscreenTriangleVs, coverFs, "vr gate transition");
        st.programFailed = !st.program;
        gfx::ownDeferred(st.program, &st.programFailed);
    }
    return !st.programFailed;
}

[[nodiscard]] glm::vec3 pictureAxis(const vec3_t v)
{
    return {v[0], -v[1], v[2]}; // (Quake's y is to the left)
}

// The picture over the window's view in `fbo` (R_RenderView, before the flat look: as the arch's is).
void draw(const refdef_t& view, GLuint fbo)
{
    const bool   stepping = st.phase == Phase::Stepping;
    const GLuint texture  = stepping ? VR_GatePictureTexture() : st.texture;
    if (!texture || !ensureProgram())
    {
        return;
    }
    QVR_GPU_PROFILE("gate transition");
    const float   s       = stepping ? eased(st.clock) : 1.f;
    const float   tanX    = tanf(glm::radians(za::clamp(view.fov_x, 1.f, 170.f)) * 0.5f);
    const float   tanY    = tanf(glm::radians(za::clamp(view.fov_y, 1.f, 170.f)) * 0.5f);
    const vec3_t& angles  = view.viewangles;
    const bool    leaving = st.phase == Phase::Leaving;
    // The view's angles in the picture: from the arch's way through it while stepping, then straight ahead as one
    // arrives; on the new map the eye's own from the arrival's.
    const float ahead = glm::degrees(atan2f(st.ahead.y, st.ahead.x));
    const float turn  = stepping  ? turned(angles[YAW] - ahead) * (1.f - s)
                        : leaving ? 0.f
                                  : turned(angles[YAW] - st.arrivalYaw);
    vec3_t      in{stepping  ? angles[PITCH] * (1.f - s)
                   : leaving ? 0.f
                             : angles[PITCH],
                   turn,
                   stepping || leaving ? 0.f : angles[ROLL]};
    vec3_t      f, r, u;
    AngleVectors(in, f, r, u);

    glm::vec3 gate{0.f, 0.f, 1.f};
    float     circle = 10.f; // (all of it)
    if (stepping)
    {
        const glm::vec3 to = st.gate - geom::vec(view.vieworg);
        const glm::vec3 seen{glm::dot(to, geom::vec(vright)), glm::dot(to, geom::vec(vup)), glm::dot(to, geom::vec(vpn))};
        const float dist = glm::length(seen);
        if (seen.z > 8.f)
        {
            gate = seen / dist;
        }
        const float first = 0.6f * atanf(44.f / za::max(dist, 8.f)); // (inside the arch's half width)
        const float last  = acosf(za::clamp(gate.z, -1.f, 1.f)) + atanf(sqrtf(tanX * tanX + tanY * tanY)) + 0.2f;
        circle            = first + (last - first) * s;
    }
    const int x = glx + view.vrect.x, y = gly + glheight - view.vrect.y - view.vrect.height;
    const int w = view.vrect.width, h = view.vrect.height;
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, fbo);
    glViewport(x, y, w, h);
    GL_UseProgram(st.program);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, texture);
    const glm::vec3 a = pictureAxis(f), b = pictureAxis(r), c = pictureAxis(u);
    const float     glow = stepping ? 0.9f * (1.f - s * s) : 0.f;
    GL_Uniform4fFunc(0, a.x, a.y, a.z, tanX);
    GL_Uniform4fFunc(1, b.x, b.y, b.z, tanY);
    GL_Uniform4fFunc(2, c.x, c.y, c.z, stepping ? 0.f : za::clamp(st.clock, 0.f, 1.f));
    GL_Uniform4fFunc(3, gate.x, gate.y, gate.z, circle);
    GL_Uniform4fFunc(4, static_cast<float>(x), static_cast<float>(y), 1.f / static_cast<float>(w), 1.f / static_cast<float>(h));
    GL_Uniform4fFunc(5, 0.55f * glow, 0.2f * glow, 0.95f * glow, st.clock);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // what GLS_BLEND_ALPHA expects
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_gate_step", command_f);
    Cmd_AddCommand("vr_gate_wait", wait_f);
    Cmd_AddCommand("vr_gate_done", done_f);
}

void precompilePrograms()
{
    if (gatepicture::possible())
    {
        (void)ensureProgram();
    }
}

bool defer()
{
    if (st.phase == Phase::Holding)
    {
        return false; // (the commands the first one runs: a campaign's, then its map's)
    }
    glm::vec3 gate{0.f}, ahead{0.f};
    if (!stepping(gate, ahead))
    {
        if (st.phase == Phase::Stepping)
        {
            finish("another command came first");
        }
        return false;
    }
    if (st.phase == Phase::Stepping)
    {
        return true; // (the portal touched again: the first one's command runs)
    }
    if (st.phase != Phase::Idle)
    {
        finish("cut short");
    }
    za::String line{Cmd_Argv(0)};
    line += " ";
    line += Cmd_Args();
    // (as the hub's own checks: the arch seen from either side)
    const bool behind = glm::dot(geom::vec(vpn), ahead) < 0.f;
    const bool eyes   = backend() != nullptr;
    st.command        = ZA_MOVE(line);
    st.gate           = gate;
    st.ahead          = behind ? -ahead : ahead;
    st.violet         = eyes || !VR_GatePictureTexture() || !ensureProgram();
    st.generation     = worldGeneration();
    st.last           = realtime;
    st.began          = Sys_DoubleTime();
    st.held           = 0.f;
    enter(Phase::Stepping);
    Con_DPrintf("gate transition: stepping in (%s): %s\n", st.violet ? "violet" : "the picture", st.command.cStr());
    S_LocalSound("vr/gate_rush.wav");
    Cbuf_InsertText("vr_gate_wait");
    return true;
}

bool covers()
{
    return st.phase == Phase::Holding;
}

bool violetCover()
{
    return st.violet;
}

float hudShare()
{
    switch (st.phase)
    {
        case Phase::Stepping:
            return 1.f - eased(za::clamp(st.clock * 1.6f, 0.f, 1.f)); // (gone well before the hold)
        case Phase::Holding:
            return 0.f;
        case Phase::Leaving:
            return eased(za::clamp(st.clock, 0.f, 1.f));
        case Phase::Idle:
        case Phase::Melting:
            break; // (a new map's visor starts up by itself)
    }
    return 1.f;
}

glm::vec3 violet()
{
    return violetColour;
}

} // namespace qvr::gatetransition

using namespace qvr;

extern "C" int VR_GateTransitionFrame(void)
{
    return gatetransition::frame() ? 1 : 0;
}

extern "C" int VR_GateTransitionBlending(void)
{
    return gatetransition::st.violet && gatetransition::st.phase != gatetransition::Phase::Idle ? 1 : 0;
}

extern "C" void VR_GateTransitionBlend(float* blend)
{
    const float share = gatetransition::violetShare();
    if (share <= 0.f)
    {
        return;
    }
    const float under = blend[3] * (1.f - share), all = share + under;
    for (int i = 0; i < 3; i++)
    {
        blend[i] = (gatetransition::violetColour[i] * share + blend[i] * under) / all;
    }
    blend[3] = all;
}

// Whether VR_GateTransitionDraw draws over this view (R_WarpScaleView's VR_FlatLookSource: the view then goes into the
// window's target, where the picture is drawn over it before the look).
extern "C" int VR_GateTransitionDraws(void)
{
    return gatetransition::st.phase != gatetransition::Phase::Idle && !gatetransition::st.violet &&
                   !stereo::isRenderingEye() && !stereo::isStill() && !VR_PortalDrawing()
               ? 1
               : 0;
}

extern "C" void VR_GateTransitionDraw(void)
{
    if (!VR_GateTransitionDraws())
    {
        return;
    }
    gatetransition::draw(r_refdef, GL_NeedsPostprocess() ? framebufs.composite.fbo : 0u);
}
