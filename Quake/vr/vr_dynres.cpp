// vr_dynres.cpp -- see vr_dynres.hpp.

#include "vr_dynres.hpp"
#include "keys_seat.h"
#include "vr_backend.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "keys.h"
#include "glquake.h"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_main.hpp"
#include "vr_profile.hpp"
#include "vr_spacewarp.hpp"
#include "vr_tracy.h"
#include "tunables/vr_tunables_misc_m.hpp"
#include "vr_api_fs.h"
#include "vr_api_content.h"
#include "client.h"
#include "vr_ad.hpp"
#include "vr_presets.hpp"
#include "host.h"
#include "q_gltypes.h"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::dynres
{

namespace
{

constexpr float  bucketStep      = 0.05f;         // the scales tried: the ceiling, then 0.05 lower each
constexpr double unknownPeriodMs = 1000.0 / 90.0; // the display period when the backend gives none (the mock)
constexpr double dropFit         = 0.95; // a drop goes to the bucket whose predicted time is within this of the budget
constexpr double riseFit         = 0.85; // a rise only to a bucket predicted within this of the budget (hysteresis)
constexpr double holdAfterDrop   = 1.0;  // seconds after a drop before a rise
constexpr double holdAfterRise   = 0.5;  // seconds between rises
constexpr double slowRate        = 0.05; // the slow average's weight of each new frame (about 0.2 s at 90 Hz)
constexpr int    ringSize        = 32;   // frames remembered with the scale they were drawn at (read back 2-5 late)
constexpr double settleGap       = 0.1;  // seconds between two frames' eyes that make the next ones settle (a load),
constexpr int    settleFrames    = 30;   // ... for this many frames

struct DynresState
{
    int                bucket = 0; // 0: the ceiling
    float              drawnScale[ringSize]{};
    unsigned long long drawnSerial[ringSize]{};
    double             lastCost      = -1.0; // the eyes' GPU ms over the drawn scale's square: the last frame's,
    double             slowCost      = -1.0; // and its slow average
    double             changedAt     = -1e9; // nowSeconds of the last change
    bool               lastWasDrop   = false;
    unsigned long long changeSerial  = 0;    // the first frame drawn at the current bucket
    double             lastMs        = -1.0; // the newest frame's eyes' GPU ms (the status line)
    double             budgetMs      = 0.0;
    bool               on            = false; // was on at the last frame (off: reset when it comes back)
    double             printedAt     = 0.0; // vr_dynres_log 2: the last line's time, and the eyes' GPU ms summed since
    double             printSum      = 0.0;
    double             printMax      = 0.0;
    int                printFrames   = 0;
    double             frameAt       = 0.0; // nowSeconds of the last beginFrame
    unsigned long long settledSerial = 0;   // frames before this one are not read: VR's start, a load, a hitch
    bool fight       = false; // the fight floor open (vr_dynres_min_fight): the scale may go below vr_dynres_min
    int  overAtFloor = 0;     // frames over the budget at vr_dynres_min (leaky: one under takes overLeak back)
};
DynresState st;

constexpr int overLeak = 4; // a frame under the budget at the floor takes this many off the fight count

// The fight statistics (dynres::fightStats: tests, the e1m1 walk's measure): frames drawn below vr_dynres_min, all
// frames drawn while on, the fight floor's openings.
struct FightStats
{
    unsigned long long below  = 0;
    unsigned long long frames = 0;
    int                opened = 0;
};
FightStats fightStats;

GLuint loadProgram = 0;
bool   loadFailed  = false;

constexpr const char* loadVs = gfx::fullscreenTriangleVs;

// Work: the loop's iterations a pixel; Zero: 0 (a uniform, so the compiler can't drop the loop). Alpha 0 over alpha
// blending: no pixel changes.
constexpr const char* loadFs = R"(#version 430
layout(location = 0) uniform float Work;
layout(location = 1) uniform float Zero;
out vec4 out_color;
void main()
{
    float a = gl_FragCoord.x * 0.001, b = gl_FragCoord.y * 0.001;
    for (float i = 0.0; i < Work; i += 1.0)
    {
        a = fract(sin(a * 12.9898 + b) * 43758.5453);
        b = a + b * 0.5;
    }
    out_color = vec4(a, b, a + b, a * b) * Zero;
}
)";

[[nodiscard]] bool dynresEnabled()
{
    if (vr_dynres.value < 1.f)
    {
        return false;
    }
    const Backend* const be = backend();
    return be && (vr_dynres.value >= 2.f || ZA_STRCMP(be->name(), "mock") != 0);
}

// The per-map rules (questdefaults, his call 2026-12-07 on deepquest P8): the map being played now, as the rules see it.
[[nodiscard]] dynres::MapRule currentRule()
{
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        return dynres::MapRule::None;
    }
    return dynres::ruleFor(cl.mapname, VR_ActiveCampaign() == qvr::ad::campaignIndex);
}

// Whether the player chose vr_dynres_min / vr_render_scale (a value no preset gave and not the default: the rules leave
// it alone), worked out once a host frame (presetcore::playerSet: not what a preset last wrote).
struct PlayerChoices
{
    int  frame{-1};
    bool floor{false}, scale{false};
};
PlayerChoices playerChoices; // seat-shared: the renderer's settings

[[nodiscard]] const PlayerChoices& choices()
{
    if (playerChoices.frame != host_framecount)
    {
        playerChoices.frame = host_framecount;
        playerChoices.floor = presetcore::playerSet(vr_dynres_min);
        playerChoices.scale = presetcore::playerSet(vr_render_scale);
    }
    return playerChoices;
}

// AD's maps (CPU-bound on the Quest): Render Scale at most vr_render_scale_ad_max (0: no cap), unless the player chose
// their Render Scale. Never written into vr_render_scale: the player's own value, back as it was on the next map.
[[nodiscard]] float mapCap()
{
    const float cap = vr_render_scale_ad_max.value;
    return cap > 0.f && currentRule() == dynres::MapRule::ArcaneDimensions && !choices().scale ? za::max(cap, 0.25f) : 2.f;
}

[[nodiscard]] float renderScaleSetting()
{
    return za::min(za::clamp(vr_render_scale.value, 0.25f, 2.f), mapCap());
}

[[nodiscard]] float ceilingScale()
{
    return za::clamp(za::min(vr_dynres_max.value < 0.f ? vr_render_scale.value : vr_dynres_max.value, mapCap()), 0.25f, 2.f);
}

// The floor outside fights (vr_dynres_min; in the hub vr_dynres_min_hub when lower: the hub's vista is the Quest's
// heaviest GPU view, deepquest).
[[nodiscard]] float normalFloorScale()
{
    float       floor = vr_dynres_min.value;
    const float hub   = vr_dynres_min_hub.value;
    if (hub > 0.f && currentRule() == dynres::MapRule::Hub && !choices().floor) // (the player's own floor wins)
    {
        floor = za::min(floor, hub);
    }
    return za::clamp(floor, 0.25f, ceilingScale());
}

// The fight floor (vr_dynres_min_fight), when below the normal one; else the normal one.
[[nodiscard]] float fightFloorScale()
{
    const float f = vr_dynres_min_fight.value;
    return f > 0.f ? za::clamp(f, 0.25f, normalFloorScale()) : normalFloorScale();
}

[[nodiscard]] float floorScale()
{
    return st.fight ? fightFloorScale() : normalFloorScale();
}

// The lowest bucket outside fights.
[[nodiscard]] int normalLowestBucket()
{
    return static_cast<int>(za::ceil((ceilingScale() - normalFloorScale()) / bucketStep - 1e-3f));
}

[[nodiscard]] int lowestBucket()
{
    return static_cast<int>(za::ceil((ceilingScale() - floorScale()) / bucketStep - 1e-3f));
}

[[nodiscard]] float bucketScale(int bucket)
{
    return za::max(floorScale(), ceilingScale() - static_cast<float>(bucket) * bucketStep);
}

[[nodiscard]] double budgetMs()
{
    const double period = profile::displayPeriodMs();
    // (SpaceWarp: the period is the doubled one; vr_spacewarp_budget's share of it, the rest the runtime's and headroom)
    const double share = spacewarp::frameOn() ? za::clamp(static_cast<double>(vr_spacewarp_budget.value), 0.5, 1.0) : 1.0;
    return za::clamp(static_cast<double>(vr_dynres_target.value), 0.3, 1.0) * share *
           (period > 0.0 ? period : unknownPeriodMs);
}

int changeCount = 0; // bucket changes so far (changes(): vr_stereo_targets_test)

void change(int bucket, unsigned long long serial, double ms, float drawn)
{
    const float from = bucketScale(st.bucket);
    ++changeCount;
    if (st.fight && bucket < st.bucket && bucket <= normalLowestBucket())
    {
        st.fight       = false; // risen back to vr_dynres_min: the fight floor shut until the next fight
        st.overAtFloor = 0;
        if (vr_dynres_log.value != 0.f)
        {
            Con_Printf("dynres: fight floor shut\n");
        }
    }
    st.lastWasDrop  = bucket > st.bucket;
    st.bucket       = bucket;
    st.changedAt    = profile::nowSeconds();
    st.changeSerial = serial + ringSize; // (set to the next frame's by beginFrame)
    if (vr_dynres_log.value != 0.f)
    {
        Con_Printf("dynres: %.2f -> %.2f (eyes' GPU %.2f ms at %.2f, budget %.2f ms)\n",
                   static_cast<double>(from),
                   static_cast<double>(bucketScale(bucket)),
                   ms,
                   static_cast<double>(drawn),
                   st.budgetMs);
    }
}

// vr_menu_render_scale (C4i, QUEST_OPTIMISATIONS.md 6p): while a menu is open the eyes are drawn at least at this
// scale, so that its panel (drawn into the eyes) is as sharp as the headset shows it; 0: no floor, -1: 1 under the ES
// profile (the Quest), else none. Dynamic resolution waits meanwhile (those frames' GPU times are not its bucket's).
[[nodiscard]] float menuFloor()
{
    if (key_dest != key_menu)
    {
        return 0.f;
    }
    const float v = vr_menu_render_scale.value;
    // (-1 with vr_menu_native: none, the menu is drawn at the image's own size over the world at its scale: questvis)
    return v < 0.f ? ((VR_GLESCompat() || VR_Android()) && vr_menu_native.value == 0.f ? 1.f : 0.f) : za::min(v, 2.f);
}

} // namespace

int changes()
{
    return changeCount;
}

MapRule ruleFor(const char* map, bool adCampaign)
{
    if (!map || !map[0])
    {
        return MapRule::None;
    }
    if (!ZA_STRCMP(map, VR_HubMap()))
    {
        return MapRule::Hub;
    }
    // (AD's own maps, and the id1 maps played under AD's rules from its start map: its progs, its CPU cost)
    return adCampaign ? MapRule::ArcaneDimensions : MapRule::None;
}

RuleState ruleState()
{
    return {currentRule(), normalFloorScale(), ceilingScale()};
}

namespace
{
constexpr const char* ruleNames[] = {"none", "hub", "ad"};

// vr_dynres_rules [rule floor ceiling]: the map's rule now; given the expected ones, "vr_dynres_rules: PASS|FAIL ...".
void rules_f()
{
    const RuleState r    = ruleState();
    const char*     name = ruleNames[static_cast<int>(r.rule)];
    Con_Printf(
        "vr_dynres_rules: map %s, rule %s, floor %.2f, ceiling %.2f (vr_dynres_min %g, vr_dynres_min_hub %g, "
        "vr_render_scale %g, vr_render_scale_ad_max %g)\n",
        cls.state == ca_connected ? cl.mapname : "(none)",
        name,
        static_cast<double>(r.floor),
        static_cast<double>(r.ceiling),
        static_cast<double>(vr_dynres_min.value),
        static_cast<double>(vr_dynres_min_hub.value),
        static_cast<double>(vr_render_scale.value),
        static_cast<double>(vr_render_scale_ad_max.value));
    if (Cmd_Argc() >= 4)
    {
        const bool ok = !ZA_STRCMP(name, Cmd_Argv(1)) && za::abs(r.floor - Q_atof(Cmd_Argv(2))) < 1e-3f &&
                        za::abs(r.ceiling - Q_atof(Cmd_Argv(3))) < 1e-3f;
        Con_Printf("vr_dynres_rules: %s (expected rule %s, floor %s, ceiling %s)\n",
                   ok ? "PASS" : "FAIL",
                   Cmd_Argv(1),
                   Cmd_Argv(2),
                   Cmd_Argv(3));
    }
}
} // namespace

void init()
{
    Cmd_AddCommand("vr_dynres_rules", rules_f);
}

int eyeSize(int image, int max, float scale)
{
    int size = static_cast<int>(za::lround(static_cast<double>(image) * scale));
    if (max > 0)
    {
        size = za::min(size, max);
    }
    return za::max(size, 16);
}

float allocationScale()
{
    return dynresEnabled() ? ceilingScale() : renderScaleSetting();
}

float scale()
{
    if (!dynresEnabled())
    {
        return za::max(renderScaleSetting(), menuFloor());
    }
    return za::max(bucketScale(za::min(st.bucket, lowestBucket())), menuFloor());
}

void beginFrame()
{
    const bool on = dynresEnabled();
    if (!on)
    {
        if (st.on)
        {
            st = DynresState{};
        }
        return;
    }
    st.bucket                       = za::clamp(st.bucket, 0, lowestBucket());
    const unsigned long long serial = profile::nextFrameSerial();
    // Its start, or after a gap (a map loaded, a hitch): the next frames' GPU times (textures uploaded, shaders made on
    // first use) are not the scene's, and are left out.
    const double now = profile::nowSeconds();
    if (!st.on || now - st.frameAt > settleGap)
    {
        st.settledSerial = serial + settleFrames;
        st.lastCost = st.slowCost = -1.0;
    }
    st.on                            = true;
    st.frameAt                       = now;
    st.drawnScale[serial % ringSize] = bucketScale(st.bucket);
    ++fightStats.frames;
    fightStats.below += bucketScale(st.bucket) < normalFloorScale() - 1e-4f ? 1 : 0;
    // (a menu's floor, or its native resample: not measured, those frames' GPU is not the bucket's)
    st.drawnSerial[serial % ringSize] = menuFloor() > bucketScale(st.bucket) || key_dest == key_menu ? 0 : serial;
    if (st.changeSerial > serial)
    {
        st.changeSerial = serial; // the first frame at the new bucket
    }
    VR_TracyPlot("Dynres scale", bucketScale(st.bucket));
}

void gpuFrame(unsigned long long serial, double eyesMs)
{
    if (!st.on || eyesMs <= 0.0 || st.drawnSerial[serial % ringSize] != serial || serial < st.settledSerial)
    {
        return;
    }
    const float  drawn = st.drawnScale[serial % ringSize];
    const double cost  = eyesMs / (static_cast<double>(drawn) * drawn);
    st.lastMs          = eyesMs;
    st.budgetMs        = budgetMs();
    if (st.lastCost < 0.0)
    {
        st.lastCost = st.slowCost = cost;
        return;
    }
    // Two frames in a row over: the lesser of them (one late frame, the compositor's, does not drop it).
    const double attack = za::min(cost, st.lastCost);
    st.lastCost         = cost;
    st.slowCost += slowRate * (cost - st.slowCost);
    VR_TracyPlot("Dynres budget ms", st.budgetMs);
    if (vr_dynres_log.value >= 2.f) // two lines a second: the scale, the eyes' GPU time (mean, worst)
    {
        st.printSum += eyesMs;
        st.printMax = za::max(st.printMax, eyesMs);
        ++st.printFrames;
        const double now = profile::nowSeconds();
        if (now - st.printedAt >= 0.5)
        {
            Con_Printf("dynres: at %.2f, eyes' GPU %.2f ms mean %.2f max (%d frames), budget %.2f ms\n",
                       static_cast<double>(bucketScale(st.bucket)),
                       st.printSum / st.printFrames,
                       st.printMax,
                       st.printFrames,
                       st.budgetMs);
            st.printedAt = now;
            st.printSum = st.printMax = 0.0;
            st.printFrames            = 0;
        }
    }

    const float current   = bucketScale(st.bucket);
    const bool  atCurrent = serial >= st.changeSerial; // drawn at the current bucket (else in flight before the change)
    // The fight floor (vr_dynres_min_fight): opened once the eyes stayed over the budget at vr_dynres_min for
    // vr_dynres_fight_frames (a fight, not a spike: frames under it take overLeak each back); shut by change() when the
    // scale has risen back to vr_dynres_min by the usual slow rise.
    if (!st.fight && atCurrent && fightFloorScale() < normalFloorScale() && st.bucket >= normalLowestBucket())
    {
        if (attack * current * current > st.budgetMs)
        {
            ++st.overAtFloor;
        }
        else
        {
            st.overAtFloor = za::max(0, st.overAtFloor - overLeak);
        }
        if (st.overAtFloor >= za::max(1, static_cast<int>(vr_dynres_fight_frames.value)))
        {
            st.fight = true;
            ++fightStats.opened;
            if (vr_dynres_log.value != 0.f)
            {
                Con_Printf("dynres: fight floor open (%.2f, eyes' GPU %.2f ms at %.2f, budget %.2f ms)\n",
                           static_cast<double>(fightFloorScale()),
                           eyesMs,
                           static_cast<double>(drawn),
                           st.budgetMs);
            }
        }
    }
    const int lowest = lowestBucket();
    if (atCurrent && attack * current * current > st.budgetMs && st.bucket < lowest)
    {
        int bucket = st.bucket + 1;
        while (bucket < lowest && attack * bucketScale(bucket) * bucketScale(bucket) > st.budgetMs * dropFit)
        {
            ++bucket;
        }
        change(bucket, serial, eyesMs, drawn);
        return;
    }
    if (atCurrent && st.bucket > 0 &&
        profile::nowSeconds() - st.changedAt >= (st.lastWasDrop ? holdAfterDrop : holdAfterRise))
    {
        const float up = bucketScale(st.bucket - 1);
        if (za::max(st.slowCost, attack) * up * up <= st.budgetMs * riseFit)
        {
            change(st.bucket - 1, serial, eyesMs, drawn);
        }
    }
}

bool statusLine(char* out, int size)
{
    if (!st.on)
    {
        return false;
    }
    if (st.lastMs > 0.0 && fightFloorScale() < normalFloorScale())
    {
        q_snprintf(out,
                   size,
                   "Dynamic res x%.2f of %.2f, GPU %.1f of %.1f ms, fight floor %d, %.1f%% below",
                   static_cast<double>(scale()),
                   static_cast<double>(ceilingScale()),
                   st.lastMs,
                   st.budgetMs,
                   fightStats.opened,
                   fightStats.frames
                       ? 100.0 * static_cast<double>(fightStats.below) / static_cast<double>(fightStats.frames)
                       : 0.0);
    }
    else if (st.lastMs > 0.0)
    {
        q_snprintf(out,
                   size,
                   "Dynamic res x%.2f of %.2f, GPU %.1f of %.1f ms",
                   static_cast<double>(scale()),
                   static_cast<double>(ceilingScale()),
                   st.lastMs,
                   st.budgetMs);
    }
    else
    {
        q_snprintf(out, size, "Dynamic res x%.2f of %.2f", static_cast<double>(scale()), static_cast<double>(ceilingScale()));
    }
    return true;
}

void testLoad(qvk_cmd* /* c */, const r_view_t& v)
{
    const float load = za::min(za::abs(vr_dynres_test_load.value), 1000.f);
    if (load <= 0.f || v.width <= 0 || v.height <= 0)
    {
        return;
    }
    if (vr_dynres_test_load.value < 0.f && v.eye == 1)
    {
        Cvar_SetValueQuick(&vr_dynres_test_load, 0.f); // a one-frame pulse: this frame's eyes, then none
    }
    if (!loadProgram && !loadFailed)
    {
        loadProgram = gfx::glProgram(loadVs, loadFs, "vr dynres test load");
        loadFailed  = !loadProgram;
        gfx::ownDeferred(loadProgram, &loadFailed);
    }
    if (!loadProgram)
    {
        return;
    }
    const GLuint bound = GL_BoundDrawFramebuffer();
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, framebufs.composite.fbo);
    glViewport(0, 0, v.width, v.height);
    GL_SetState(GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    GL_UseProgram(loadProgram);
    GL_Uniform1fFunc(0, load * 64.f);
    GL_Uniform1fFunc(1, 0.f);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, bound);
}


// Its GL programs made now (gfx::precompilePrograms, at start-up), as their first use would: no compile in play.
void precompilePrograms()
{
    if (!loadProgram && !loadFailed)
    {
        loadProgram = gfx::glProgram(loadVs, loadFs, "vr dynres test load");
        loadFailed  = !loadProgram;
        gfx::ownDeferred(loadProgram, &loadFailed);
    }
}

} // namespace qvr::dynres
