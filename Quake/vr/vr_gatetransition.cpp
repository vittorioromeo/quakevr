// vr_gatetransition.cpp -- see vr_gatetransition.hpp.

#include "vr_gatetransition.hpp"

#include "vr_api_content.h"
#include "vr_api_render.h"
#include "vr_backend.hpp"
#include "vr_device.hpp"
#include "vr_gatepicture.hpp"
#include "vr_geom.hpp"
#include "vr_gfx.hpp" // (gfx::glProgram)
#include "vr_glsl_gatepicture.h"
#include "vr_glutil.hpp"
#include "vr_hand_angles.hpp" // (hands::rotateYaw)
#include "vr_hands.hpp"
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
#include "r_passes.h"
#include "render.h"
#include "screen.h"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

#include <math.h>
#include <stdlib.h>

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
constexpr float     exitAhead = 56.f; // an exit's rim opens this far ahead (an arm and a half: one depth for both eyes)
constexpr float     askedSeconds = 1.f;  // a hub button's command comes this soon after it is pressed
constexpr float     viewHeight   = 22.f; // the picture's eye over the player's origin
constexpr float     farthestHead = 48.f; // the head counts this far off the picture's eye at most
constexpr float     widestStep   = 60.f; // degrees off the way through the arch: past it the headset arrives facing the
                                         // map's own way, through the violet
constexpr float reach         = 80.f;    // the player's middle this near the gate's: stepping into it
constexpr float longestStep   = 0.05f;   // s a frame counts at most (a new map's first frames are long)
constexpr float longestMelt   = 1.f / 30.f;
constexpr float longestHold   = 5.f; // s of frames with no map before the cover goes, however it happened
constexpr float leaveSeconds  = 0.2f;
constexpr int   coveredFrames = 2; // drawn whole before the load (the headset's compositor holds the last one)
constexpr int   failedFrames  = 3; // with no load under way after its command returned

enum class Phase
{
    Idle,
    Stepping,
    Holding,
    Melting,
    Leaving,
};

enum class Cover
{
    Violet,  // the portal's, with no picture: a blend over the view
    Picture, // the portal's: where it leads
    Black,   // every other way out of a level: the portal's rim over a fade to black
};

struct State
{
    Phase      phase = Phase::Idle;
    za::String command; // put off, run again once the view is covered (none: an exit, its
                        // intermission on the way)
    Cover     cover      = Cover::Violet;
    bool      eyes       = false; // the headset's, not the window's
    double    asked      = -1e9;  // realtime a hub's button was pressed (VR_GateButton)
    bool      spaceKnown = false; // the headset: the picture's way in the room (spaceYaw), to arrive facing it
    float     spaceYaw   = 0.f;
    glm::vec3 arrivalEye{0.f};    // the picture's eye on the new map
    bool      forced     = false; // (vr_gate_step go: from anywhere in the hub)
    bool      returned   = false; // the command has run (vr_gate_done)
    GLuint    texture    = 0;     // the picture, carried over the load
    int       generation = -1;    // the hub's (worldGeneration)
    float     clock      = 0.f;   // the phase's, 0 to 1
    double    last       = 0.0;   // realtime of the last frame
    double    stepped    = 0.0;   // realtime: the step
    double    began      = 0.0;   // Sys_DoubleTime: the step, the load's start
    double    loadBegan  = 0.0;
    float     held       = 0.f;     // s of frames without the map
    int       whole      = 0;       // frames drawn wholly covered
    int       idle       = 0;       // frames with no load under way
    glm::vec3 ahead{1.f, 0.f, 0.f}; // the way through the gate
    glm::vec3 gate{0.f};            // its eye
    float     arrivalYaw = 0.f;
    int       done = 0, failed = 0; // since the start (the test's)

    GLuint program       = 0;
    bool   programFailed = false;
};
mem::Device<State> st;

// The picture over the view: each pixel's ray turned into the picture's space (x ahead, y right, z up), the texel that
// way (equal areas: vr_gatepicture.cpp; in a headset followed to its distance, so each eye sees it in depth). Stepping:
// inside a growing circle round the gate, its rim glowing. Melting: dissolving in soft patches. An exit's black: the
// same circle, with sparks off its rim, over a fade. Premultiplied.
constexpr const char* coverFs = R"(#version 430
layout(binding = 0) uniform sampler2D GatePictureTex;
layout(location = 0) uniform vec4 Ahead; // w: 1 the picture, 0 black
layout(location = 1) uniform vec4 Right; // w: the sparks
layout(location = 2) uniform vec4 Up;    // w: how far it has dissolved (0: whole)
layout(location = 3) uniform vec4 Gate;  // xyz the gate's middle in the view (right, up, ahead), w the circle's angle
layout(location = 4) uniform vec4 Rect;  // the view in the target: x, y, 1 / w, 1 / h
layout(location = 5) uniform vec4 Glow;  // rgb the rim's, w the time
layout(location = 6) uniform vec4 Lens;  // -1..1 over the view to the tangents: scale, offset
layout(location = 7) uniform vec4 Head;  // xyz the eye off the picture's, w the fade over all the view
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
)" QVR_GATE_PICTURE_GLSL R"(
void main()
{
    vec2 at = ((gl_FragCoord.xy - Rect.xy) * Rect.zw * 2.0 - 1.0) * Lens.xy + Lens.zw;
    vec3 d = normalize(Ahead.xyz + Right.xyz * at.x + Up.xyz * at.y);
    float spread = length(fwidth(d));
    vec3 c = vec3(0.0);
    if (Ahead.w > 0.0)
    {
        float texelsPerRadian = float(textureSize(GatePictureTex, 0).x) * 0.354, b, k2;
        float lod = log2(max(spread * texelsPerRadian, 1.0));
        d = GatePictureMeet(Head.xyz, d, texelsPerRadian, b, k2);
        d = d.x < 0.0 ? normalize(vec3(0.0, d.yz)) : d;
        c = textureLod(GatePictureTex, GatePictureAt(d), lod).rgb;
    }

    vec3 eye = normalize(vec3(at, 1.0));
    float away = acos(clamp(dot(eye, Gate.xyz), -1.0, 1.0));
    vec2 round_ = eye.xy - Gate.xy;
    float turn = atan(round_.y, round_.x);
    float waves = Ahead.w > 0.0 ? 1.0 : clamp(Gate.w * 2.5, 0.0, 1.0); // (an exit's opens from a point: round at first)
    float edge = Gate.w + waves * (0.035 * sin(turn * 5.0 + Glow.w * 9.0) + 0.02 * sin(turn * 11.0 - Glow.w * 13.0));
    float shown = 1.0 - smoothstep(edge - 0.10, edge, away);
    float rim = exp(-abs(away - edge) * 9.0);

    float patches = Noise(d.yz * 5.0) * 0.65 + Noise(d.yz * 13.0 + 5.0) * 0.35;
    shown *= 1.0 - smoothstep(patches * 0.45, patches * 0.45 + 0.55, Up.w);
    shown = max(shown, Head.w);

    // Sparks thrown off the rim: one a slice of it, each with its own speed, starting again as it dies.
    float sparks = 0.0;
    if (Right.w > 0.0)
    {
        float slices = 72.0, slice = floor((turn / 6.2831853 + 0.5) * slices);
        float own = Hash(vec2(slice, 3.0)), life = fract(Glow.w * (1.1 + own) + Hash(vec2(slice, 11.0)));
        float across = ((turn / 6.2831853 + 0.5) * slices - slice - 0.3 - 0.4 * own) / slices * 6.2831853 * sin(min(away, 1.57));
        float along = away - edge - (0.05 + 0.30 * own) * life;
        sparks = exp(-across * across * 90000.0 - along * along * (along > 0.0 ? 40000.0 : 2500.0)) * (1.0 - life) * Right.w;
    }
    Out = vec4(c * shown + Glow.rgb * rim * (1.0 - 0.6 * shown) + vec3(0.85, 0.6, 1.0) * sparks, shown);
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

// The window's view, as last set up.
[[nodiscard]] const refdef_t& windowView()
{
    return r_refdef;
}

// The one player in play, at a level's way out: not multiplayer (a server never waits for a view, and no one else's
// view goes dark), not splitscreen, not a demo.
[[nodiscard]] bool possibleHere()
{
    return vr_gate_transition.value != 0.f && inMap() && !net().cstatic.demoplayback &&
           svstatus::local().singlePlayer() && CL_SeatsInPlay() <= 1;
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
    if (!portalCommand() || !gatepicture::gatePlace(gate, ahead))
    {
        return false;
    }
    const glm::vec3 player = geom::vec(net().entities[net().cstate.viewentity].origin);
    const glm::vec3 to     = gate - player;
    return st.forced || (to.x * to.x + to.y * to.y < reach * reach && fabsf(to.z) < reach);
}

// Any other way out: the game's own changelevel (an exit, an episode's gate, the intermission's end: never a typed
// one), what a hub's button runs (vr_gate_step go: the test's).
[[nodiscard]] bool leaving()
{
    return (!ZA_STRCMP(Cmd_Argv(0), "changelevel") && svstatus::local().changelevelIssued) || st.forced ||
           realtime - st.asked < static_cast<double>(askedSeconds);
}

// The way an exit's rim opens: level with the eyes, where they look.
void aheadOfEyes(glm::vec3& gate, glm::vec3& ahead)
{
    vec3_t    f, r, u, level{0.f, net().cstate.viewangles[YAW], 0.f};
    glm::vec3 eye = geom::vec(net().entities[net().cstate.viewentity].origin) + glm::vec3{0.f, 0.f, viewHeight};
    if (const hands::State& s = hands::current(); backend() && s.valid)
    {
        eye        = s.head;
        level[YAW] = s.headAngles.y;
    }
    else if (net().cstate.intermission)
    {
        eye        = geom::vec(windowView().vieworg);
        level[YAW] = windowView().viewangles[YAW];
    }
    AngleVectors(level, f, r, u);
    ahead = geom::vec(f);
    gate  = eye + ahead * exitAhead;
}

void begin(Cover cover, const glm::vec3& gate, const glm::vec3& ahead, za::String command)
{
    constexpr const char* names[] = {"violet", "the picture", "black"};
    st.cover                      = cover;
    st.command                    = ZA_MOVE(command);
    st.gate                       = gate;
    st.ahead                      = ahead;
    st.eyes                       = backend() != nullptr;
    st.spaceKnown                 = false;
    st.asked                      = -1e9;
    st.generation                 = worldGeneration();
    st.last                       = realtime;
    st.stepped                    = realtime;
    st.began                      = Sys_DoubleTime();
    st.held                       = 0.f;
    enter(Phase::Stepping);
    Con_DPrintf("gate transition: stepping in (%s): %s\n",
                names[static_cast<int>(cover)],
                st.command.empty() ? "the intermission" : st.command.cStr());
    // Quake's own teleport sound, one of its five at random as the game's teleporters play it: one for the step and the
    // arrival, over the load between them.
    S_CarrySound(va("misc/r_tele%d.wav", 1 + rand() % 5));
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
    if (st.cover == Cover::Picture)
    {
        st.texture = gatepicture::carry(); // (the hub's goes with it)
        st.cover   = st.texture ? Cover::Picture : Cover::Violet;
        if (st.eyes && st.texture)
        {
            // (the headset keeps the last frame where it was in the room: one arrives facing the picture's way there,
            // so neither the head's turn on the way in nor during the load makes a jump)
            const float way = glm::degrees(atan2f(st.ahead.y, st.ahead.x));
            st.spaceYaw     = way - hands::playSpaceYaw();
            st.spaceKnown   = fabsf(turned(hands::current().headAngles.y - way)) < widestStep;
        }
    }
    st.loadBegan = Sys_DoubleTime();
    st.returned  = false;
    st.held      = 0.f;
    st.idle      = 0;
    enter(Phase::Holding);
    Con_DPrintf("gate transition: covered %.2f s after the step (%s), the load starts: %s\n",
                realtime - st.stepped,
                st.cover == Cover::Violet  ? "violet"
                : st.cover == Cover::Black ? "black"
                                           : "the picture",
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
            (void)be->acquireEyeImage(1); // (no name of OpenGL's: 0)
            GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
            glReadPixels(8, 8, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, px);
            be->releaseEyeImage(1);
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, bound);
            GL_DeleteFramebuffersFunc(1, &fbo);
        }
        Con_Printf("gate transition: eyes filled %d, %d %d %d\n", filled ? 1 : 0, px[0], px[1], px[2]);
        return;
    }
    constexpr const char* names[] = {"idle", "stepping", "holding", "melting", "leaving"};
    float                 whole   = 0.f;
    const float           heard   = SNDDMA_Carried(&whole);
    Con_Printf("gate transition: its sound %.2f of %.2f s\n", heard, whole);
    Con_Printf("gate transition: %s, %s, %d done, %d with no map\n",
               names[static_cast<int>(st.phase)],
               st.cover == Cover::Violet  ? "violet"
               : st.cover == Cover::Black ? "black"
                                          : "picture",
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
            if (st.command.empty() && net().cstate.intermission) // (its first frame under the whole cover, however far it is)
            {
                Con_DPrintf("gate transition: the intermission, %.2f s after the step\n", realtime - st.stepped);
                enter(Phase::Melting);
                return false;
            }
            st.whole += st.clock >= 1.f ? 1 : 0; // (the frame before this one)
            st.clock = za::min(st.clock + step / za::max(vr_gate_transition_in.value, 0.01f), 1.f);
            st.held  = st.clock >= 1.f ? st.held + step : 0.f;
            if (st.held > 1.f) // (its command was lost)
            {
                leave(st.command.empty() ? "no intermission" : "the command was dropped");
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
                st.arrivalEye = geom::vec(net().entities[net().cstate.viewentity].origin) + glm::vec3{0.f, 0.f, viewHeight};
                if (st.eyes && st.cover == Cover::Picture && !st.spaceKnown)
                {
                    st.cover = Cover::Violet; // (faced well away from the way in: the map's own way now, not the picture's)
                }
                Con_DPrintf("gate transition: arrived in %s, the load %.2f s\n",
                            net().cstate.mapname,
                            Sys_DoubleTime() - st.loadBegan);
                float       whole = 0.f;
                const float heard = SNDDMA_Carried(&whole);
                Con_DPrintf("gate transition: its sound at %.2f of %.2f s, %.2f s after the step\n",
                            heard,
                            whole,
                            Sys_DoubleTime() - st.began);
                if (st.eyes)
                {
                    Con_DPrintf("gate transition: the head %.1f degrees off the arrival's way, the picture's way in the room %.1f off\n",
                                turned(hands::current().headAngles.y - st.arrivalYaw),
                                st.spaceKnown ? turned(st.arrivalYaw - hands::playSpaceYaw() - st.spaceYaw) : 0.f);
                }
                enter(Phase::Melting);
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

// How much of the view a plain cover hides now.
[[nodiscard]] float coverShare()
{
    return st.phase == Phase::Stepping ? eased(st.clock) : st.phase == Phase::Holding ? 1.f : 1.f - eased(st.clock);
}

// Drawn as the view's own blend: the violet, and black where the shader can't be made.
[[nodiscard]] bool blended()
{
    return st.phase != Phase::Idle && (st.cover == Cover::Violet || (st.cover == Cover::Black && st.programFailed));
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

// A view the cover is drawn over: its part of the target, its eye and angles, and its edges' tangents.
struct View
{
    GLuint    fbo;
    int       x, y, width, height;
    glm::vec3 eye;
    vec3_t    angles;
    float     left, right, up, down;
};

// The cover over a view, before its glow and grade (as the arch's picture is).
void draw(View view)
{
    const bool   stepping = st.phase == Phase::Stepping, leaving = st.phase == Phase::Leaving;
    const bool   picture = st.cover == Cover::Picture;
    const GLuint texture = !picture ? 0 : st.texture ? st.texture : VR_GatePictureTexture();
    if ((picture && !texture) || !ensureProgram())
    {
        return;
    }
    QVR_GPU_PROFILE("gate transition");
    const float s = stepping ? eased(st.clock) : 1.f;
    vec3_t      axis[3];
    AngleVectors(view.angles, axis[0], axis[1], axis[2]);
    const glm::vec3 right = geom::vec(axis[1]), up = geom::vec(axis[2]), front = geom::vec(axis[0]);

    // The view's angles in the picture. A headset: its own, from the way through the arch, then from the arrival's (the
    // play space is turned to match: arrivalSpace), and the head's place off the picture's eye. The window: from the
    // arch's way through it while stepping, then straight ahead as one arrives; on the new map the eye's own.
    const float way = stepping || leaving ? glm::degrees(atan2f(st.ahead.y, st.ahead.x)) : st.arrivalYaw;
    vec3_t      in{view.angles[PITCH], turned(view.angles[YAW] - way), view.angles[ROLL]};
    glm::vec3   head{0.f};
    if (st.eyes)
    {
        const glm::vec3 from = stepping || leaving ? hands::current().playerOrigin + glm::vec3{0.f, 0.f, viewHeight}
                                                   : st.arrivalEye;
        const glm::vec3 off  = hands::rotateYaw(view.eye - from, -way);
        head = glm::vec3{off.x, -off.y, off.z} * za::min(1.f, farthestHead / za::max(glm::length(off), 1.f));
    }
    else if (stepping || leaving)
    {
        in[PITCH] = leaving ? 0.f : in[PITCH] * (1.f - s);
        in[YAW]   = leaving ? 0.f : in[YAW] * (1.f - s);
        in[ROLL]  = 0.f;
    }
    vec3_t f, r, u;
    AngleVectors(in, f, r, u);

    glm::vec3 gate{0.f, 0.f, 1.f};
    float     circle = picture ? 10.f : -10.f; // (all of it; none: the fade alone)
    if (stepping)
    {
        const glm::vec3 to = st.gate - view.eye;
        const glm::vec3 seen{glm::dot(to, right), glm::dot(to, up), glm::dot(to, front)};
        const float     dist = glm::length(seen);
        if (seen.z > 8.f)
        {
            gate = seen / dist;
        }
        const float first = picture ? 0.6f * atanf(44.f / za::max(dist, 8.f)) : 0.02f; // (inside the arch's half width)
        const float across = za::max(-view.left, view.right), high = za::max(view.up, -view.down);
        const float last = acosf(za::clamp(gate.z, -1.f, 1.f)) + atanf(sqrtf(across * across + high * high)) + 0.2f;
        circle           = first + (last - first) * s;
    }
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, view.fbo);
    glViewport(view.x, view.y, view.width, view.height);
    GL_UseProgram(st.program);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    if (texture)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, texture);
    }
    const glm::vec3 a = pictureAxis(f), b = pictureAxis(r), c = pictureAxis(u);
    const float     glow = stepping ? 0.9f * (1.f - s * s) : 0.f;
    // (an exit's fade comes in behind the rim: the rim opens over the level, not over the dark)
    const float fade = picture ? 0.f : stepping ? eased((st.clock - 0.2f) / 0.8f) : coverShare();
    GL_Uniform4fFunc(0, a.x, a.y, a.z, picture ? 1.f : 0.f);
    GL_Uniform4fFunc(1, b.x, b.y, b.z, picture || !stepping ? 0.f : 1.f - s * s);
    GL_Uniform4fFunc(2, c.x, c.y, c.z, stepping ? 0.f : za::clamp(st.clock, 0.f, 1.f));
    GL_Uniform4fFunc(3, gate.x, gate.y, gate.z, circle);
    GL_Uniform4fFunc(4,
                     static_cast<float>(view.x),
                     static_cast<float>(view.y),
                     1.f / static_cast<float>(view.width),
                     1.f / static_cast<float>(view.height));
    GL_Uniform4fFunc(5, 0.55f * glow, 0.2f * glow, 0.95f * glow, st.clock);
    GL_Uniform4fFunc(6,
                     (view.right - view.left) * 0.5f,
                     (view.up - view.down) * 0.5f,
                     (view.right + view.left) * 0.5f,
                     (view.up + view.down) * 0.5f);
    GL_Uniform4fFunc(7, head.x, head.y, head.z, fade);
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
    (void)ensureProgram();
}

bool defer()
{
    if (st.phase == Phase::Holding)
    {
        return false; // (the commands the first one runs: a campaign's, then its map's)
    }
    glm::vec3  gate{0.f}, ahead{0.f};
    const bool here   = Cmd_Argc() > 1 && possibleHere();
    const bool portal = here && stepping(gate, ahead);
    if (!portal && !(here && leaving()) && !(Cmd_Argc() == 1 && st.forced && possibleHere()))
    {
        if (st.phase == Phase::Stepping)
        {
            finish("another command came first");
        }
        return false;
    }
    if (st.phase == Phase::Stepping && !st.command.empty())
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
    if (portal)
    {
        // (as the hub's own checks: the arch seen from either side)
        const bool behind = glm::dot(geom::vec(vpn), ahead) < 0.f;
        begin(VR_GatePictureTexture() && ensureProgram() ? Cover::Picture : Cover::Violet,
              gate,
              behind ? -ahead : ahead,
              ZA_MOVE(line));
    }
    else
    {
        (void)ensureProgram();
        aheadOfEyes(gate, ahead);
        begin(Cover::Black, gate, ahead, ZA_MOVE(line));
    }
    Cbuf_InsertText("vr_gate_wait");
    return true;
}

bool arrivalSpace(float yaw, float& spaceYaw)
{
    if (!st.eyes || st.cover != Cover::Picture || !st.spaceKnown ||
        (st.phase != Phase::Holding && st.phase != Phase::Melting))
    {
        return false;
    }
    spaceYaw = yaw - st.spaceYaw;
    return true;
}

bool covers()
{
    return st.phase == Phase::Holding;
}

void holdFrame()
{
    Backend* const be = backend();
    if (covers() && be && be->frameActive())
    {
        be->endFrame(frameState().shouldRender && holdOrFill(*be));
    }
}

bool holdOrFill(Backend& be)
{
    return be.holdEyes() || stereo::fillEyes(be, colour());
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

glm::vec3 colour()
{
    return st.cover == Cover::Black ? glm::vec3{0.f} : violetColour;
}

} // namespace qvr::gatetransition

using namespace qvr;

extern "C" int VR_GateTransitionFrame(void)
{
    const bool covered = gatetransition::frame();
    if (covered)
    {
        gatetransition::holdFrame(); // (begun by this host frame, and nothing drawn for it)
    }
    return covered ? 1 : 0;
}

extern "C" int VR_GateTransitionBlending(void)
{
    return gatetransition::blended() ? 1 : 0;
}

extern "C" void VR_GateTransitionBlend(float* blend)
{
    const float share = gatetransition::blended() && !stereo::isStill() ? gatetransition::coverShare() : 0.f;
    if (share <= 0.f)
    {
        return;
    }
    const glm::vec3 colour = gatetransition::colour();
    const float     under = blend[3] * (1.f - share), all = share + under;
    for (int i = 0; i < 3; i++)
    {
        blend[i] = (colour[i] * share + blend[i] * under) / all;
    }
    blend[3] = all;
}

// Whether VR_GateTransitionDraw draws over this view (R_WarpScaleView's VR_FlatLookSource: the view then goes into the
// window's target, where the picture is drawn over it before the look).
extern "C" int VR_GateTransitionDraws(void)
{
    return gatetransition::st.phase != gatetransition::Phase::Idle &&
                   gatetransition::st.cover != gatetransition::Cover::Violet && !stereo::isRenderingEye() &&
                   !stereo::isStill() && !VR_PortalDrawing()
               ? 1
               : 0;
}

// The cover over an eye's scene (V_RenderView's; r_passes.h), before its glow and post-process.
extern "C" void VR_Wash_Draw(qvk_cmd* /* c */, const r_view_t* v)
{
    using namespace gatetransition;
    const hands::State& s = hands::current();
    if (v->kind != R_VIEW_EYE || st.phase == Phase::Idle || st.cover == Cover::Violet || !s.valid)
    {
        return;
    }
    if (st.phase == Phase::Melting && st.whole <= coveredFrames) // (the player put in his place in the first frames)
    {
        st.arrivalEye = s.playerOrigin + glm::vec3{0.f, 0.f, viewHeight};
    }
    const Fov&       fov = frameState().eyes[v->eye].fov;
    const glm::vec3& a   = s.eyeAngles[v->eye];
    draw(View{framebufs.composite.fbo,
              v->area.x,
              v->area.y,
              v->area.w,
              v->area.h,
              s.eyeOrigin[v->eye],
              {a.x, a.y, a.z},
              tanf(fov.left),
              tanf(fov.right),
              tanf(fov.up),
              tanf(fov.down)});
}

extern "C" void VR_GateTransitionDraw(void)
{
    using namespace gatetransition;
    if (!VR_GateTransitionDraws())
    {
        return;
    }
    const refdef_t& view = windowView();
    const float     tanX = tanf(glm::radians(za::clamp(view.fov_x, 1.f, 170.f)) * 0.5f);
    const float     tanY = tanf(glm::radians(za::clamp(view.fov_y, 1.f, 170.f)) * 0.5f);
    draw(View{GL_NeedsPostprocess() ? framebufs.composite.fbo : 0u,
              glx + view.vrect.x,
              gly + glheight - view.vrect.y - view.vrect.height,
              view.vrect.width,
              view.vrect.height,
              geom::vec(view.vieworg),
              {view.viewangles[0], view.viewangles[1], view.viewangles[2]},
              -tanX,
              tanX,
              tanY,
              -tanY});
}

// The end of level's stats and the episode's end text go with the view under them.
extern "C" float VR_GateTransitionOverlay(void)
{
    using namespace gatetransition;
    return st.phase == Phase::Melting ? 1.f - coverShare() : hudShare();
}

extern "C" float VR_GateLeave(void)
{
    using namespace gatetransition;
    if (!possibleHere() || st.phase == Phase::Stepping || st.phase == Phase::Holding || net().cstate.intermission)
    {
        return 0.f;
    }
    if (st.phase != Phase::Idle)
    {
        finish("cut short");
    }
    glm::vec3 gate{0.f}, ahead{0.f};
    (void)ensureProgram();
    aheadOfEyes(gate, ahead);
    begin(Cover::Black, gate, ahead, za::String{});
    return vr_gate_transition_in.value;
}

extern "C" void VR_GateButton(void)
{
    gatetransition::st.asked = realtime;
}
