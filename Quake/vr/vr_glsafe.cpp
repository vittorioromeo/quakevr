// vr_glsafe.cpp -- the renderer's start-up breadcrumbs and safe mode (1.0.1: a Radeon RX 7900 XTX crashed inside AMD's
// driver, on one of its own threads, before any map; archive/ROUND21.md "AMD start-up crash"), and the settings' lite word.
//
// Breadcrumbs (VR_GLStep): each start-up step, named before its calls, kept in memory (the crash report's "Last steps",
// vr_crash.cpp) and written while the game starts to <game folder>/crash/startup_steps.log, unbuffered (the line is in the
// file before the call that may crash), and to qconsole.log (-condebug).
//
// Safe mode (VR_GLSafeOff): what the renderer can do without off for the run, each one logged: the device's optional
// extensions and the second queue, the pipelines' file of the last runs, MSAA, and the shadow atlas at 4096.
//   - "-glsafe" or "vr_glsafe 1" (read before the window opens): this run.
//   - automatic: the last start's startup_steps.log has no end line (it died before its first map was drawn) and it
//     crashed (the crash handler's "== crashed"), or died within 20 s of its pipelines without a report (a driver killing
//     the process; never on Android, where a process gone without a report was stopped by the system or the player);
//     a start stopped while its pipelines were made, after >= 10 s of them or after living on is not counted
//     (judgeLastStart; said in the log): this start is in safe mode, and says so. Kept on later starts while a start in
//     it ends well (a release build; a dev build tries the full renderer again next time) until "vr_glsafe_retry"
//     (Debug > Profiling and Memory). Never in automated test runs (QVR_NO_ERROR_DIALOG, QVR_TEST_HIDDEN); "-noglsafe" turns it off.
// A start ends well at the first map's 30th drawn frame, or at a quit or an error (Sys_Error: not a crash).

#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_retrolight.hpp"
#include "cvars/vr_cvars_water.hpp"
#include "q_stdinc.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "glquake.h"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/Base/Strspn.hpp"
#include "Zancle/String/String.hpp"
#include "vr_eyecheck.hpp"
#include "vr_glutil.hpp"
#include "vr_startlog.hpp"
#include "vr_crash_graphics.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_envmap.hpp"
#include "vr_lighting.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "client.h"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>

using namespace qvr;

extern "C" char com_gamedir[];
extern "C" void Con_DebugLog(const char* msg);
extern "C" void Sys_mkdir(const char* path);

namespace
{

constexpr int         stepCount      = 24;
constexpr int         stepLength     = 200;
constexpr const char* endLine        = "== ended: "; // the line a start that ended well writes last
constexpr const char* retryLine      = "== next start: the full renderer"; // vr_glsafe_retry
constexpr int         framesAfterMap = 30;

struct Step
{
    double ms; // since the first step
    char   text[stepLength];
};

struct GlsafeState
{
    Step                 steps[stepCount]{};
    long                 total = 0; // steps recorded (steps[total % stepCount] is the next)
    double               t0    = -1.0;
    FILE*                log   = nullptr; // startup_steps.log while the game starts
    char                 logPath[1024]{};
    bool                 started = false; // VR_GLStartupBegin ran
    bool                 ended   = false;
    int                  safe    = 0;  // 1: safe mode this run
    bool                 anew = false; // the last start crashed after its pipelines were asked for: made anew, not read
    unsigned             logged = 0;   // features whose "off" line was printed
    char                 why[256]{};   // why safe mode is on
    bool                 mapSpawned     = false;
    int                  framesSinceMap = 0;
    int                  frames         = 0;
    double               aliveMs        = 0.0; // the last "== alive" line (VR_GLFrame)
    qvr::eyecheck::State eyes; // whether there is a picture in them, and how they are drawn (vr_eyecheck.cpp)
};
GlsafeState glsafe;

constexpr double aliveEveryMs = 5000.0; // "== alive at" in startup_steps.log while the start runs (how long a stopped start lived)
// A start that never reached its first map counts against the full renderer (automatic safe mode next time) only when
// it crashed (the crash handler's "== crashed"), or died quickly after its pipelines without a report (a driver killing
// the process): never when stopped while they were made, after a slow making, or after living on a while (the Quest's
// long first compiles were stopped by hand, and the next start's safe mode ran at 1/4 of the frame rate: 2026-11-17).
constexpr double slowShadersMs = 10000.0; // a start whose shader sets took this long: stopped by hand, not counted
constexpr double quickDeathMs  = 20000.0; // counted only when it died within this of its shaders' end

double nowMs()
{
    const double t = Sys_DoubleTime() * 1000.0;
    if (glsafe.t0 < 0.0)
    {
        glsafe.t0 = t;
    }
    return t - glsafe.t0;
}

void writeLog(const char* line)
{
    if (glsafe.log)
    {
        fputs(line, glsafe.log); // (unbuffered: in the file now)
    }
}

bool testRun()
{
    return getenv("QVR_NO_ERROR_DIALOG") || getenv("QVR_TEST_HIDDEN");
}

// The last start's log: "" none; its end line ("" when it has none: a crash); whether vr_glsafe_retry asked.
struct LastStart
{
    bool   exists        = false;
    bool   ended         = false;
    bool   retry         = false;
    bool   autoSafe      = false; // it ran in automatic safe mode
    bool   crashed       = false; // "== crashed" (the crash handler)
    bool   hadSet        = false; // its pipelines were asked for (some read from the last runs' file)
    bool   inSet         = false; // its pipelines begun, not done
    double shaderMs      = 0.0;   // its pipelines' time
    double shadersDoneMs = 0.0;   // their end
    double shaderBeganMs = 0.0;   // their start
    double lastMs        = 0.0;   // its last step's or "alive" line's time
    char   lastStep[stepLength]{};
};

constexpr const char* setBegun    = "pipelines: "; // "pipelines: N begun" / "pipelines: done in X ms"
constexpr const char* aliveLine   = "== alive at ";
constexpr const char* crashedLine = "== crashed";

// One line of startup_steps.log into r (the file's text a line at a time; the decision test's lines too).
void parseLastStartLine(LastStart& r, const char* line)
{
    r.exists = true;
    if (strings::startsWith(line, endLine))
    {
        r.ended = true;
        return;
    }
    if (strings::startsWith(line, retryLine))
    {
        r.retry = true;
        return;
    }
    if (strings::startsWith(line, crashedLine))
    {
        r.crashed = true;
        return;
    }
    if (strings::startsWith(line, aliveLine))
    {
        r.lastMs = za::max(r.lastMs, atof(line + ZA_STRLEN(aliveLine)));
        return;
    }
    if (!line[0] || strings::startsWith(line, "=="))
    {
        return;
    }
    // a step: "%9.1f ms  <text>"
    char*        end  = nullptr;
    const double ms   = strtod(line, &end);
    const char*  text = end && strings::startsWith(end, " ms  ") ? end + 5 : line;
    r.lastMs          = za::max(r.lastMs, ms);
    if (ZA_STRSTR(text, "safe mode: on (automatic"))
    {
        r.autoSafe = true;
    }
    if (strings::startsWith(text, setBegun) && ZA_STRSTR(text, " begun"))
    {
        r.inSet         = true;
        r.hadSet        = true;
        r.shaderBeganMs = ms;
    }
    else if (r.inSet && strings::startsWith(text, setBegun) && ZA_STRSTR(text, " done"))
    {
        r.inSet = false;
        r.shaderMs += ms - r.shaderBeganMs;
        r.shadersDoneMs = ms;
    }
    q_strlcpy(r.lastStep, text, sizeof(r.lastStep));
}

void parseLastStartText(LastStart& r, const char* text)
{
    char line[512];
    while (*text)
    {
        const za::SizeT n = ZA_STRCSPN(text, "\r\n");
        q_strlcpy(line, text, za::min(n + 1, sizeof(line)));
        parseLastStartLine(r, line);
        text += n;
        text += ZA_STRSPN(text, "\r\n");
    }
}

LastStart readLastStart(const char* path)
{
    LastStart r;
    FILE*     f = fopen(path, "rb");
    if (!f)
    {
        return r;
    }
    char line[512];
    while (fgets(line, sizeof(line), f))
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): strcspn < strlen < sizeof(line)
        line[ZA_STRCSPN(line, "\r\n")] = 0;
        parseLastStartLine(r, line);
    }
    fclose(f);
    return r;
}

// What the last start says about this one: 1 automatic safe mode, 0 not (`why` says which and why; "" nothing to say).
// reportOnly (Android): only a crash report counts. A process gone without one there was stopped by the system or the
// player (closed from the headset's menu, a force-stop, the memory killer; a signal, a driver's abort included, reaches
// the crash handler), never the GL failing: a start closed right after its long first compile turned safe mode on
// (hubcrash, 2026-11-24).
bool judgeLastStart(const LastStart& last, char* why, za::SizeT whySize, bool reportOnly)
{
    why[0] = 0;
    if (!last.exists || last.ended)
    {
        return false;
    }
    if (last.crashed)
    {
        q_snprintf(why,
                   whySize,
                   "on (automatic: the last start crashed before its first map, in \"%s\")",
                   last.lastStep[0] ? last.lastStep : "?");
        return true;
    }
    if (reportOnly)
    {
        q_snprintf(why,
                   whySize,
                   "off (the last start ended %.0f s in, before its first map, without a crash report: stopped "
                   "by the system or the player, not counted)",
                   last.lastMs / 1000.0);
        return false;
    }
    const double shaderMs = last.shaderMs + (last.inSet ? last.lastMs - last.shaderBeganMs : 0.0);
    if (last.inSet)
    {
        q_snprintf(why,
                   whySize,
                   "off (the last start was stopped while its pipelines were made, %.0f s in, in \"%s\": not counted)",
                   last.lastMs / 1000.0,
                   last.lastStep[0] ? last.lastStep : "?");
        return false;
    }
    if (shaderMs >= slowShadersMs)
    {
        q_snprintf(why,
                   whySize,
                   "off (the last start was stopped before its first map after %.0f s of making pipelines: a "
                   "slow start, not counted)",
                   shaderMs / 1000.0);
        return false;
    }
    if (last.lastMs - last.shadersDoneMs >= quickDeathMs)
    {
        q_snprintf(why,
                   whySize,
                   "off (the last start lived %.0f s past its pipelines and was stopped before its first map, "
                   "without a crash: not counted)",
                   (last.lastMs - last.shadersDoneMs) / 1000.0);
        return false;
    }
    q_snprintf(why,
               whySize,
               "on (automatic: the last start ended %.0f s in, before its first map, without a crash report, "
               "after \"%s\")",
               last.lastMs / 1000.0,
               last.lastStep[0] ? last.lastStep : "?");
    return true;
}

const char* featureName(int feature)
{
    switch (feature)
    {
        case VR_GLSAFE_EXTRAS:
            return "the device's optional extensions and the second queue";
        case VR_GLSAFE_PIPELINES:
            return "the pipelines kept from the last runs";
        case VR_GLSAFE_MSAA:
            return "MSAA";
        case VR_GLSAFE_SHADOW_ATLAS:
            return "the 8192 shadow atlas (4096)";
        default:
            return "?";
    }
}

} // namespace

extern "C" void VR_GLStep(const char* fmt, ...)
{
    Step& s = glsafe.steps[glsafe.total % stepCount];
    s.ms    = nowMs();
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(s.text, sizeof(s.text), fmt, args);
    va_end(args);
    glsafe.total++;
    qvr::startlog::renderStep(s.text); // the start-up trace's heartbeat (vr_startlog.cpp)
    if (glsafe.log)
    {
        char line[stepLength + 32];
        q_snprintf(line, sizeof(line), "%9.1f ms  %s\n", s.ms, s.text);
        writeLog(line);
        Con_DebugLog(line);
    }
}

extern "C" int VR_GLRecentSteps(char* out, int outSize, int count)
{
    int len           = 0;
    out[0]            = 0;
    const long first  = glsafe.total > count ? glsafe.total - count : 0;
    const long oldest = glsafe.total > stepCount ? glsafe.total - stepCount : 0;
    for (long i = first > oldest ? first : oldest; i < glsafe.total && len < outSize - 1; i++)
    {
        const Step& s = glsafe.steps[i % stepCount];
        const int   n = q_snprintf(out + len, outSize - len, "  %9.1f ms  %.*s\n", s.ms, stepLength, s.text);
        if (n < 0)
        {
            break;
        }
        len += n < outSize - len ? n : outSize - 1 - len;
    }
    return static_cast<int>(glsafe.total - (first > oldest ? first : oldest));
}

// VID_Init, before the window: the last start's log read, this one's begun, safe mode decided (vr_glsafe is read
// from the config by then).
extern "C" void VR_GLStartupBegin(void)
{
    if (glsafe.started)
    {
        return;
    }
    static constexpr crash::Graphics diagnostics{VR_GLSafeDescribe, VR_GLStartupCrashed, VR_GLRecentSteps};
    crash::attachGraphics(diagnostics);
    glsafe.started = true;
    char dir[1024];
    // (its game folder made too: a mod's folder only in the first base dir, "-basedir <Quake> -basedir <Quake VR>
    // -game <mod>", has com_gamedir in the last one, not there yet: Sys_mkdir alone stopped the start, nogamedir)
    q_snprintf(dir, sizeof(dir), "%s/crash/", com_gamedir);
    COM_CreatePath(dir);
    dir[ZA_STRLEN(dir) - 1] = '\0';
    // (a second copy of the game, -evalcopy, has its own: stopped half way, it must not look like a failed start of his)
    q_snprintf(glsafe.logPath,
               sizeof(glsafe.logPath),
               "%s/%s",
               dir,
               COM_CheckParm("-evalcopy") ? "startup_steps_copy.log" : "startup_steps.log");
    const LastStart last = readLastStart(glsafe.logPath);

    const bool autoAllowed = !COM_CheckParm("-noglsafe") && !testRun();
    char       judged[sizeof(glsafe.why)];
    const bool counted = judgeLastStart(last, judged, sizeof(judged), VR_Android() != 0);
    if (COM_CheckParm("-glsafe"))
    {
        glsafe.safe = 1;
        q_strlcpy(glsafe.why, "on (-glsafe)", sizeof(glsafe.why));
    }
    else if (vr_glsafe.value != 0.f)
    {
        glsafe.safe = 1;
        q_strlcpy(glsafe.why, "on (vr_glsafe 1)", sizeof(glsafe.why));
    }
    else if (autoAllowed && counted)
    {
        glsafe.safe = 1;
        q_strlcpy(glsafe.why, judged, sizeof(glsafe.why));
    }
    else if (autoAllowed && !last.ended && last.autoSafe && !last.retry && !VR_VersionIsDev())
    {
        // The last start ran in automatic safe mode and was stopped before its end (Task Manager, Steam's Stop, the OS
        // closing it): not counted against the full renderer (judgeLastStart), but no evidence the full renderer works
        // either: safe mode kept, as after a safe start that ended (below).
        glsafe.safe = 1;
        q_strlcpy(glsafe.why,
                  "on (automatic, kept: the last start, in safe mode, was stopped before it ended; "
                  "vr_glsafe_retry tries the full renderer again)",
                  sizeof(glsafe.why));
    }
    else if (autoAllowed && judged[0])
    {
        q_strlcpy(glsafe.why, judged, sizeof(glsafe.why)); // "off (...: not counted)"
    }
    else if (autoAllowed && last.ended && last.autoSafe && !last.retry && !VR_VersionIsDev())
    {
        glsafe.safe = 1;
        q_strlcpy(glsafe.why,
                  "on (automatic, kept: a start crashed in full mode; vr_glsafe_retry tries it again)",
                  sizeof(glsafe.why));
    }
    else
    {
        q_strlcpy(glsafe.why, "off", sizeof(glsafe.why));
    }

    glsafe.log = fopen(glsafe.logPath, "wb");
    if (glsafe.log)
    {
        setvbuf(glsafe.log, nullptr, _IONBF, 0);
    }
    char head[512];
    q_snprintf(head,
               sizeof(head),
               "== Quake VR %s start-up log (the renderer's steps, each written before it runs)\n",
               VR_BuildVersion());
    writeLog(head);
    VR_GLStep("safe mode: %s", glsafe.why);
    glsafe.anew = last.exists && !last.ended && last.crashed && last.hadSet;
    if (glsafe.anew) // (safe mode or not: a file a driver crashes on would crash every start)
    {
        VR_GLStep("the pipelines kept from the last runs are not read (the last start crashed after asking for them)");
    }
    if (glsafe.safe)
    {
        Con_Printf(
            "\x02Safe mode %s: the renderer's optional features off (startup_steps.log; Debug > Profiling and Memory; "
            "vr_glsafe_retry, or delete startup_steps.log, tries the full renderer again)\n",
            glsafe.why + 3);
    }
    else if (ZA_STRCMP(glsafe.why, "off") != 0)
    {
        Con_Printf("Safe mode %s\n", glsafe.why); // (a stopped start that was not counted: said)
    }
}

// The lite word: what the settings leave unused, compiled out of the shaders by specialisation constants
// (VR_GLESWorldLite: all of it on tilers; the PC's share, vr_gl_pc_forms).
// Every bit but the sign's is taken, each by one setting (medium precision once shared vr_gl_alias_nofb's, so
// vr_gl_mediump did nothing). A new one goes into this check too.
constexpr long long liteWorldBits  = 0xbf;      // the world's features (gl_shaders.c gl_world_lite_names)
constexpr long long liteAliasBits  = 1 << 8;    // vr_gl_alias_lite
constexpr long long litePlainBits  = 1023 << 9; // vr_gl_alias_plain_mask
constexpr long long liteLightsBits = 511 << 19; // the lights' loops (gl_shaders.c GL_LightsLiteDefines)
constexpr long long liteVlightBit  = 1 << 28;   // vr_gl_alias_vlight
static_assert((liteWorldBits | VR_GL_LITE_MEDIUMP_BIT | liteAliasBits | litePlainBits | liteLightsBits | liteVlightBit |
               VR_GL_LITE_NOFB_BIT | VR_GL_LITE_FLAT_BIT) ==
                  liteWorldBits + VR_GL_LITE_MEDIUMP_BIT + liteAliasBits + litePlainBits + liteLightsBits +
                      liteVlightBit + VR_GL_LITE_NOFB_BIT + VR_GL_LITE_FLAT_BIT,
              "two of the lite form's settings share a bit");
static int worldLiteBits(void)
{
    if (vr_gl_world_lite.value <= 0.f || eyecheck::way() == eyecheck::Way::WholeShaders)
    {
        return 0;
    }
    int lite = 0;
    if (vr_parallax.value == 0.f || vr_normalmaps.value == 0.f)
    {
        lite |= 1;
    }
    if (vr_decal_carve.value == 0.f)
    {
        lite |= 2;
    }
    if (vr_gl_mediump.value != 0.f)
    {
        lite |= VR_GL_LITE_MEDIUMP_BIT; // qworld: colours and light terms at medium precision (gl_shaders.c QVR_MP; the PC's mask never keeps it)
    }
    if (vr_gl_alias_lite.value != 0.f)
    {
        lite |= 256; // C4j: the models' programs take bits 1 and 32 (gl_shaders.c GL_AliasLiteDefines)
    }
    if (vr_gl_alias_plain.value != 0.f)
    {
        // C4k: the models' plain form, its features from bit 9 (gl_shaders.c GL_AliasPlainDefinesV; vr_render.cpp
        // VR_AliasPlainNeeds)
        lite |= (static_cast<int>(vr_gl_alias_plain_mask.value) & 1023) << 9;
        // (C5f's bit 29, your body's own flat-lit form, gone in C5h: the usual form skips the loop, r_alias.c)
        // qtune: the plain, gore and skin forms' variants (gl_shaders.c GL_AliasFormVariants): bit 29 without the
        // fullbright read (a batch whose skins have none), bit 30 without the dynamic lights' loop (a batch whose
        // lights are all added flat on the CPU: your body and, with vr_gl_alias_flat, the gore; Quake's lights only)
        if (vr_gl_alias_nofb.value != 0.f)
        {
            lite |= VR_GL_LITE_NOFB_BIT;
        }
        if (vr_gl_alias_flat.value != 0.f && (vr_gl_quake_dlights.value != 0.f || vr_gl_alias_body.value >= 2.f))
        {
            lite |= VR_GL_LITE_FLAT_BIT;
        }
    }
    if (vr_gl_world_lite.value < 2.f)
    {
        return lite;
    }
    // C4i (QUEST_OPTIMISATIONS.md 6p): the other switches off in the Quest preset or his settings, each a uniform the
    // shader tests (gl_shaders.h QVR_WORLD_FS_LITE): 4 normal maps, 8 the dynamic ambient occlusion, 16 caustics, 32
    // retro lighting, 128 detail textures.
    const struct
    {
        bool off;
        int  bit;
    } more[] = {
        {vr_normalmaps.value == 0.f, 4},
        {vr_ao_dynamic.value <= 0.f && vr_ao_brush.value <= 0.f, 8},
        {vr_water_caustics.value == 0.f, 16},
        {vr_retrolight.value == 0.f, 32},
        // (Retro textures, never: with RetroBegin compiled out Adreno's compiler (Quest 3, driver 0837) can read
        // every world texture at its smallest mip level, the walls flat in their average colours (C4j,
        // QUEST_OPTIMISATIONS.md 6q). It depends on the rest of the shader: C4m's eyeshots had them textured with the
        // lights' lite form on, flat with it off (6t), so it is no safe cut (-0.8 ms in a fight, -0.4 at the start).
        // vr_gles_define QVR_LITE_NORETRO, QVR_ALITE_NORETRO (the models') still try it.)
        {vr_detail.value == 0.f, 128},
    };
    for (const auto& m : more)
    {
        lite |= m.off ? m.bit : 0;
    }
    if (vr_gl_lights_plain.value != 0.f && vr_shadow_dlights.value <= 0.f && vr_shadow_maplights.value <= 0.f &&
        (vr_portals.value <= 0.f || vr_teleporters.value <= 0.f))
    {
        // C4p (QUEST_OPTIMISATIONS.md 6w): every light plain (no shadows, portal lights, DarkPlaces falloff): the world's lights'
        // loop without their code, 1 << 26 (gl_shaders.c GL_LightsLiteDefines). The Quest 3 paid ~3.5 ms of the world's
        // shading for each light covering the view with that code merely compiled in (Adreno: registers), ~0.3 without.
        // C4q (6x): DarkPlaces' falloff in the plain loops (vr_dlight_falloff 1, the Quest preset's: the bit was never set
        // there before), and the models' loop the same (vr_glsl_alias.h ModelDynamicLights; QVR_PROBE_NOAPLAIN undoes it).
        lite |= 1 << 26;
        if (vr_rig_lights_world.value == 0.f)
        {
            lite |= 1 << 27; // C4v: the rig's small lights skipped by the world's plain loop (QVR_LITE_RIGNOWORLD)
        }
    }
    if (vr_gl_lights_lite.value != 0.f)
    {
        // C4l (QUEST_OPTIMISATIONS.md 6s; off by default since C4m, 6t: measured in one launch it cost 0.6 ms of a fight, its
        // parts' gains below were launch-to-launch variance): the dynamic lights' code the settings leave unused, out of
        // the lights' loops: 1 << 19 the map
        // lights' shadows of moving things (vr_shadow_maplights 0: no light carries one), 1 << 20 DarkPlaces' falloff
        // (vr_dlight_falloff 0; the models' loop too), 1 << 21 the shadow filter's kernel as a constant (vr_shadow_filter
        // in bits 22-23), with retro lighting off (its hard shadows pick their own), 1 << 24 the portal lights' path
        // (vr_portals 0), 1 << 25 one shadow filter's code for spot and point lights: gl_shaders.c GL_LightsLiteDefines.
        if (vr_shadow_maplights.value <= 0.f)
        {
            lite |= 1 << 19;
        }
        if (vr_dlight_falloff.value == 0.f)
        {
            lite |= 1 << 20;
        }
        if (vr_portals.value <= 0.f || vr_teleporters.value <= 0.f)
        {
            lite |= 1 << 24; // the portal lights' path (vr_portals.cpp lightGates makes none): 0 in C4m's one launch
        }
        lite |= 1 << 25; // a spot's and a point light's shadow map read by one filter's code (the same picture): -0.3 ms (C4m)
        if (lite & 32)
        {
            const int filter = static_cast<int>(vr_shadow_filter.value);
            lite |= (1 << 21) | ((filter < 0 ? 0 : filter > 3 ? 3 : filter) << 22);
        }
    }
    if (vr_gl_alias_vlight.value != 0.f && (lite & (1 << 26)) != 0 && (lite & 8) != 0)
    {
        // C4y (QUEST_OPTIMISATIONS.md 6ze): the models' plain forms lit at their vertices (gl_shaders.c
        // GL_AliasPlainDefinesV: QVR_APLAIN_VLIGHT): only with every light plain and no dynamic occlusion, which they
        // leave out (retro lighting keeps its levels, not its blocks)
        lite |= 1 << 28;
    }
    return lite;
}

// Mobile shaders omit unused features through Vulkan specialization constants.
// Use the actual device profile here so -vkmobile takes the very same paths.
extern "C" int VR_GLLiteForms(int part)
{
    if (qvk_device()->tiler)
    {
        return 1;
    }
    return (static_cast<int>(vr_gl_pc_forms.value) & part) != 0 ? 1 : 0;
}

extern "C" int VR_GLESWorldLite(void)
{
    if (qvk_device()->tiler)
    {
        return worldLiteBits();
    }
    int keep = 0; // the PC: only the parts vr_gl_pc_forms takes (the lights' lite form and the vertex-lit probe never)
    if (VR_GLLiteForms(VR_GL_PCFORM_MODELS))
    {
        keep |= 256 |
                (1023 << 9); // the models' lite and plain forms (gl_shaders.c GL_AliasLiteDefines, GL_AliasPlainDefinesV)
    }
    if (VR_GLLiteForms(VR_GL_PCFORM_PLAINLIGHTS))
    {
        keep |= (1 << 26) | (1 << 27);
    }
    if (VR_GLLiteForms(VR_GL_PCFORM_LITEWORLD))
    {
        keep |= 1 | 2 | 4 | 8 | 16 | 32 | 128;
    }
    const int unlit = VR_GLLiteForms(VR_GL_PCFORM_UNLIT) ? VR_GL_PCFORM_UNLIT_BIT : 0; // (the programs made: gl_shaders.c)
    return keep || unlit ? (worldLiteBits() & keep) | unlit : 0;
}

extern "C" int VR_GLSafeOff(int feature)
{
    if (glsafe.safe && !(glsafe.logged & static_cast<unsigned>(feature)))
    {
        glsafe.logged |= static_cast<unsigned>(feature);
        VR_GLStep("safe mode: %s off", featureName(feature));
        Con_SafePrintf("Safe mode: %s off\n", featureName(feature));
    }
    return glsafe.safe || (feature == VR_GLSAFE_PIPELINES && glsafe.anew) ? 1 : 0;
}

extern "C" int VR_GLSafeMode(void)
{
    return glsafe.safe;
}

extern "C" const char* VR_GLSafeDescribe(void)
{
    return glsafe.why[0] ? glsafe.why : "not decided yet";
}

namespace
{
void endStartup(const char* how)
{
    if (glsafe.ended || !glsafe.log)
    {
        glsafe.ended = true;
        return;
    }
    VR_GLStep("start-up over: %s", how);
    char line[512];
    q_snprintf(line, sizeof(line), "%s%s; safe mode: %s\n", endLine, how, glsafe.why);
    writeLog(line);
    fclose(glsafe.log);
    glsafe.log   = nullptr;
    glsafe.ended = true;
}
} // namespace

// GL_EndRendering, before the swap: the first frames named; the start-up's end, frames after the first map spawned.
extern "C" void VR_GLFrame(void)
{
    if (glsafe.ended)
    {
        return;
    }
    glsafe.frames++;
    if (glsafe.frames <= 3)
    {
        VR_GLStep("frame %d: swap", glsafe.frames);
    }
    if (const double ms = nowMs(); glsafe.log && ms - glsafe.aliveMs >= aliveEveryMs)
    {
        glsafe.aliveMs = ms; // (how long a start stopped before its first map lived: judgeLastStart)
        char line[64];
        q_snprintf(line, sizeof(line), "%s%.1f ms\n", aliveLine, ms);
        writeLog(line);
    }
    if (glsafe.mapSpawned && ++glsafe.framesSinceMap >= framesAfterMap)
    {
        endStartup("the first map drawn");
    }
}

extern "C" void VR_GLMapSpawned(const char* map)
{
    if (!glsafe.ended && !glsafe.mapSpawned)
    {
        glsafe.mapSpawned = true;
        VR_GLStep("map %s spawned", map ? map : "?");
    }
}

// Host_Shutdown: a quit or an error (Sys_Error, reported: not a crash) ends the start-up well.
extern "C" void VR_GLStartupShutdown(int error)
{
    endStartup(error ? "an error (Sys_Error)" : "a quit before the first map");
}

extern "C" void VR_GLStartupCrashed(void)
{
    if (glsafe.log && !glsafe.ended)
    {
        writeLog("== crashed\n");
    }
}

qvr::eyecheck::State& qvr::eyecheck::state()
{
    return glsafe.eyes;
}

namespace
{
void retry_f()
{
    FILE* f = fopen(glsafe.logPath, "ab");
    if (!f || !glsafe.logPath[0])
    {
        Con_Printf("vr_glsafe_retry: %s cannot be written\n", glsafe.logPath);
        if (f)
        {
            fclose(f);
        }
        return;
    }
    fprintf(f, "%s (vr_glsafe_retry)\n", retryLine);
    fclose(f);
    Con_Printf("The next start tries the full renderer (automatic safe mode off; vr_glsafe is %s)\n", vr_glsafe.string);
}

void glsafeStatus_f()
{
    Con_Printf("Safe mode: %s\n", VR_GLSafeDescribe());
    for (int bit = 1; bit <= VR_GLSAFE_SHADOW_ATLAS; bit <<= 1)
    {
        Con_Printf("  %-60s %s\n", featureName(bit), glsafe.safe ? "off (safe mode)" : "allowed");
    }
    Con_Printf("Start-up log: %s\n", glsafe.logPath);
    char recent[stepCount * (stepLength + 24)];
    VR_GLRecentSteps(recent, sizeof(recent), 8);
    Con_Printf("Last steps:\n%s", recent);
}

// vr_image_readback_test (a test: Debug > Tests): the envmap's faces and levels and the shadow atlases read back from
// the device, every value a possible one. The loaded textures: vr_tex_upload_check.
void readbackTest_f()
{
    int passed = 0, failed = 0;
    qvr::envmap::readbackTest(passed, failed);
    const int envmap = passed + failed;
    qvr::lighting::readbackTest(passed, failed);
    Con_Printf("Read back: %d envmap levels, %d atlases\n", envmap, passed + failed - envmap);
    testkit::verdict("vr_image_readback_test", passed, failed);
}

// vr_glsafe_judge_test (a test: Debug > Tests): judgeLastStart on made-up startup_steps.log texts: a crash counts, a
// start stopped while its pipelines were made or after a slow making does not, a quick death after them does.
void judgeTest_f()
{
    struct Case
    {
        const char* name{};
        const char* log{};
        bool        counted{};
        bool        android = false; // judged as on Android (only a crash report counts)
    };
    const Case cases[] = {
        // clang-format off
        {"ended well", "    0.0 ms  safe mode: off\n  900.0 ms  pipelines: 97 begun\n== ended: the first map drawn\n", false},
        {"crashed at the pipelines", "    0.0 ms  safe mode: off\n  500.0 ms  pipelines: 97 begun\n== crashed\n", true},
        {"stopped at the pipelines", "    0.0 ms  safe mode: off\n  500.0 ms  pipelines: 97 begun\n== alive at 61000.0 ms\n", false},
        {"stopped after slow pipelines", "  500.0 ms  pipelines: 97 begun\n 50500.0 ms  pipelines: done in 50000 ms\n 50600.0 ms  frame 1: swap\n", false},
        {"lived on, then stopped", "  500.0 ms  pipelines: 97 begun\n 2500.0 ms  pipelines: done in 2000 ms\n 2600.0 ms  frame 1: swap\n== alive at 40000.0 ms\n", false},
        {"died quickly after the pipelines", "  500.0 ms  pipelines: 97 begun\n 2500.0 ms  pipelines: done in 2000 ms\n 2600.0 ms  frame 1: swap\n", true},
        {"died before the pipelines", "    0.0 ms  safe mode: off\n   80.0 ms  window and Vulkan device\n", true},
        {"no log", "", false},
        // Android (reportOnly): only the crash handler's line counts
        {"android: crashed", "  500.0 ms  pipelines: 97 begun\n 2500.0 ms  pipelines: done in 2000 ms\n 2600.0 ms  frame 1: swap\n== crashed\n", true, true},
        {"android: closed after the pipelines", "  500.0 ms  pipelines: 97 begun\n 2500.0 ms  pipelines: done in 2000 ms\n 2600.0 ms  frame 1: swap\n", false, true},
        {"android: closed before the pipelines", "    0.0 ms  safe mode: off\n   80.0 ms  window and Vulkan device\n", false, true},
        // clang-format on
    };
    testkit::Tally t;
    for (const Case& c : cases)
    {
        LastStart r;
        parseLastStartText(r, c.log);
        char       why[256];
        const bool counted = judgeLastStart(r, why, sizeof(why), c.android);
        Con_Printf("  %-32s %s\n", c.name, why[0] ? why : "(nothing to say)");
        t.check(counted == c.counted,
                "vr_glsafe_judge_test",
                va("%s: %s, not %s", c.name, counted ? "counted" : "not counted", c.counted ? "counted" : "not counted"));
    }
    t.verdict("vr_glsafe_judge_test");
}
} // namespace

extern "C" void VR_GLSafeInit(void)
{
    Cmd_AddCommand("vr_glsafe_retry", retry_f);
    Cmd_AddCommand("vr_glsafe_status", glsafeStatus_f);
    Cmd_AddCommand("vr_image_readback_test", readbackTest_f);
    Cmd_AddCommand("vr_rendertarget_test", qvr::gfx::renderTargetTest);
    Cmd_AddCommand("vr_glsafe_judge_test", judgeTest_f);
}
