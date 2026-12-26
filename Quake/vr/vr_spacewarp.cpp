// Application SpaceWarp (vr_spacewarp.hpp): each eye's motion vectors and depth for the runtime (XR_FB_space_warp).
//
// Rows and depth: the game counts rows from the bottom, and the motion and the depth here are OpenGL's (y up, NDC depth
// -1..1). A runtime's image under Vulkan has its first row at the top and an NDC depth of 0..1: the pass into it is
// `flipped` (the picture), and spacewarp.frag turns the motion's y and halves its z where Planes.y is -1 (the values).
// Nothing else does. The test's own images (vr_spacewarp_test) stay as OpenGL's.

#include "vr_spacewarp.hpp"
#include "q_types.h"
#include "keys_seat.h"
#include "vr_glutil.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_xr.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "keys.h"
#include "glquake.h"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "vr_backend.hpp"
#include "vr_main.hpp"
#include "vr_profile.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "vr_api_fs.h"
#include "vr_api_render.h"
#include "qvk_programs.h"
#include "r_passes.h"


#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::spacewarp
{
namespace
{

// The eye's pass: one fragment an output texel, the scene's depth and motion at the texel's place (nearest). Every
// texel written, whatever the depth holds: one left out stays at the near plane, and the made-up frames tear there.
constexpr qvk_state passState{.program = QVK_SPACEWARP,
                              .vertex  = QVK_V_NONE,
                              .cull    = QVK_CULL_NONE,
                              .z       = QVK_Z_ALWAYS_WRITE,
                              .stencil = QVK_ST_OFF};

// The submitted depth's near plane (metres; the far plane infinite): Meta's GLES sample's 0.1 m halved for the hands
// close to the eyes (nearer: at the plane). 24 bits keep 1.2 cm at 100 m.
constexpr float depthNearMetres = 0.05f;
// The largest motion given (NDC, a frame): a 600 degree/s turn at half the Quest's rate moves the view ~0.3.
constexpr float maxMotionNdc = 0.6f;

// A rigid transform (rotation, then translation): world from something, in OpenXR's axes (x right, y up, z back) and
// metres.
struct Rigid
{
    glm::mat3 r{1.f};
    glm::vec3 t{0.f};
};

// vr_spacewarp_test's numbers: the last left eye's images read back.
struct Stats
{
    int       frames{0};       // eye passes with images (both eyes)
    int       skipped{0};      // frames marked skipped (jumps)
    int       camera{0};       // texels of the camera's motion
    int       object{0};       // texels of a model's own motion
    int       hidden{0};       // the hidden area's
    float     cameraMean{0.f}; // mean |xy| (NDC)
    float     objectMean{0.f};
    float     objectMax{0.f};
    int       wild{0};                      // texels not finite or past maxMotionNdc (none may be)
    float     depthMin{1.f}, depthMax{0.f}; // over the texels not hidden
    glm::vec3 deltaT{0.f};                  // the last frame's play-space delta: metres
    float     deltaYaw{0.f};                // ... degrees about the up axis
    int       width{0}, height{0};
};

struct SpacewarpState
{
    bool frameOn{false};
    // vr_spacewarp_test's own images (the eye's size over 4)
    qvk_image testMotion[2]{}, testDepth[2]{};
    // The frame's information: the play space in the world (eye 0's pass), the last frame's, the planes, a jump
    Rigid worldFromApp;
    Rigid prevWorldFromApp;
    bool  havePrev{false};
    bool  havePose{false};
    bool  jump{false};
    float nearZ{0.f}, farZ{0.f};
    bool  eyesDone[2]{false, false};
    bool  acquired[2]{false, false}; // the runtime's images drawn into, to be given back once that is submitted
    bool  wasOn{false};
    Stats stats;
    testkit::Tally    tally;
    int               skippedAtStill{0}; // (vr_spacewarp_check jumped: a skip since `still`)
    int               objectNoScreen{0}; // (vr_spacewarp_check screenon: the models' texels at `screenoff`)
    za::Vector<float> readback;
};
SpacewarpState spacewarpState; // seat-shared: the headset's frame pacing (seat 1's eyes only)

void deleteTestImages()
{
    for (int eye = 0; eye < 2; eye++)
    {
        qvk_image_destroy(&spacewarpState.testMotion[eye]);
        qvk_image_destroy(&spacewarpState.testDepth[eye]);
    }
}

// vr_spacewarp_test: the eye's own images, a quarter of the eye's size each way.
[[nodiscard]] Backend::SpaceWarpImages testImages(int eye, int drawnWidth, int drawnHeight)
{
    const int  w = za::max(16, drawnWidth / 4), h = za::max(16, drawnHeight / 4);
    const auto ensure = [w, h](qvk_image& image, qvk_format format, const char* name)
    {
        const qvk_image_desc
            desc{.name = name, .format = format, .kind = QVK_2D, .width = w, .height = h, .use = QVK_DRAWN | QVK_COPIED};
        (void)qvk_image_ensure(&image, &desc); // (its content undefined: all of it is drawn next)
    };
    ensure(spacewarpState.testMotion[eye], QVK_RGBA16F, "vr spacewarp test motion");
    ensure(spacewarpState.testDepth[eye], QVK_D24_S8, "vr spacewarp test depth");
    Backend::SpaceWarpImages out;
    out.motion = spacewarpState.testMotion[eye];
    out.depth  = spacewarpState.testDepth[eye];
    out.width  = w;
    out.height = h;
    return out;
}

// OpenXR's axes from Quake's (x forward, y left, z up): x right, y up, z back.
[[nodiscard]] glm::vec3 fromQuake(const float* v)
{
    return {-v[1], v[2], -v[0]};
}

[[nodiscard]] Rigid inverse(const Rigid& a)
{
    Rigid out;
    out.r = glm::transpose(a.r);
    out.t = -(out.r * a.t);
    return out;
}

[[nodiscard]] Rigid compose(const Rigid& a, const Rigid& b) // a after b
{
    Rigid out;
    out.r = a.r * b.r;
    out.t = a.r * b.t + a.t;
    return out;
}

// The play space in the world, from the eye's place in the world (Quake's, in metres) and in the play space (the
// runtime's pose): world-from-app = world-from-eye * inverse(app-from-eye).
[[nodiscard]] Rigid worldFromApp(const float* origin, const float* angles, const Pose& eyeInApp)
{
    vec3_t forward, right, up;
    vec3_t a = {angles[0], angles[1], angles[2]};
    AngleVectors(a, forward, right, up);
    const float back[3] = {-forward[0], -forward[1], -forward[2]};
    Rigid       worldFromEye;
    worldFromEye.r = glm::mat3(fromQuake(right), fromQuake(up), fromQuake(back));
    worldFromEye.t = fromQuake(origin) / units::metresToUnits();
    Rigid appFromEye;
    appFromEye.r = glm::mat3_cast(eyeInApp.orientation);
    appFromEye.t = eyeInApp.position;
    return compose(worldFromEye, inverse(appFromEye));
}

// vr_spacewarp_test: the left eye's images read back into the numbers vr_spacewarp_check reads.
void readStats(const Backend::SpaceWarpImages& images)
{
    Stats& s          = spacewarpState.stats;
    s.width           = images.width;
    s.height          = images.height;
    const za::SizeT n = static_cast<za::SizeT>(images.width) * static_cast<za::SizeT>(images.height);
    spacewarpState.readback.resize(n * 5);
    float* const   rgba  = spacewarpState.readback.data();
    float* const   depth = rgba + n * 4;
    const qvk_rect whole{0, 0, images.width, images.height};
    if (!qvk_read(images.motion, 0, 0, whole, QVK_RGBA32F, rgba) || !qvk_read(images.depth, 0, 0, whole, QVK_R32F, depth))
    {
        Con_Warning("VR: SpaceWarp's images could not be read back\n");
        return;
    }
    s.camera = s.object = s.hidden = 0;
    double camSum = 0.0, objSum = 0.0;
    s.objectMax = 0.f;
    s.wild      = 0;
    s.depthMin  = 1.f;
    s.depthMax  = 0.f;
    for (za::SizeT i = 0; i < n; i++)
    {
        const float* p   = rgba + i * 4;
        const float  len = za::sqrt(p[0] * p[0] + p[1] * p[1]);
        if (p[3] < 0.5f)
        {
            s.hidden++;
            continue;
        }
        s.depthMin = za::min(s.depthMin, depth[i]);
        s.depthMax = za::max(s.depthMax, depth[i]);
        if (p[3] > 1.5f)
        {
            s.object++;
            objSum += len;
            s.objectMax = za::max(s.objectMax, len);
        }
        else
        {
            s.camera++;
            camSum += len;
        }
        // (a value the runtime can't use: not finite, or past the clamp)
        const bool finite = len == len && len <= 1e30f && p[2] == p[2] && za::abs(p[2]) <= 1e30f;
        s.wild += !finite || len > maxMotionNdc + 1e-3f ? 1 : 0;
    }
    s.cameraMean = s.camera ? static_cast<float>(camSum / s.camera) : 0.f;
    s.objectMean = s.object ? static_cast<float>(objSum / s.object) : 0.f;
}

[[nodiscard]] bool testOn()
{
    return vr_spacewarp_test.value != 0.f;
}

} // namespace

void beginFrame()
{
    Backend*   be = backend();
    int        w = 0, h = 0;
    const bool offered = be && be->spaceWarpOffered(w, h);
    const bool want    = (vr_xr_spacewarp.value != 0.f && offered) || testOn();
    // (a menu, the console: the UI over the eyes is not the scene's, it has no motion vectors of its own)
    spacewarpState.frameOn     = want && key_dest == key_game && !con_forcedup;
    spacewarpState.eyesDone[0] = spacewarpState.eyesDone[1] = false;
    if (spacewarpState.frameOn != spacewarpState.wasOn)
    {
        spacewarpState.wasOn = spacewarpState.frameOn;
        Con_DPrintf("VR: SpaceWarp %s\n",
                    spacewarpState.frameOn
                        ? (offered ? "on (the game at half the display's rate)" : "on (vr_spacewarp_test)")
                        : "off this frame");
        spacewarpState.havePrev = false; // (no delta across the time it was off)
    }
}

bool frameOn()
{
    return spacewarpState.frameOn;
}

void eyePass(const EyeInputs& in)
{
    if (!spacewarpState.frameOn || in.eye < 0 || in.eye > 1 || in.drawnWidth <= 0 || in.drawnHeight <= 0)
    {
        return;
    }
    Backend* be = backend();
    QVR_GPU_PROFILE("spacewarp");
    const bool                     test   = testOn();
    const Backend::SpaceWarpImages images = test ? testImages(in.eye, in.drawnWidth, in.drawnHeight)
                                            : be ? be->acquireSpaceWarpImages(in.eye)
                                                 : Backend::SpaceWarpImages{};
    if (!images.motion.id || !images.depth.id || images.width <= 0 || images.height <= 0)
    {
        return;
    }
    spacewarpState.acquired[in.eye] = !test;
    const float         upm         = units::metresToUnits();
    const int           leave       = static_cast<int>(vr_spacewarp_debug.value);
    qvk_block_spacewarp block{
        .Params = {in.stamp, in.reversed ? 1.f : 0.f, static_cast<float>(in.drawnWidth), static_cast<float>(in.drawnHeight)},
        .Planes = {depthNearMetres * upm, test ? 1.f : -1.f, static_cast<float>(images.width), static_cast<float>(images.height)},
        .Tolerance   = {in.halfMotion ? 1.5e-3f : 2e-5f, in.halfMotion ? 1e-6f : 1.5e-7f}, // (a half: 10 bits; TAA's)
        .Leave       = {(leave & 1) ? 1.f : 0.f, (leave & 2) ? 1.f : 0.f},
        .ObjectMark  = test ? 2.f : 1.f,
        .MaxMotion   = maxMotionNdc,
        .SceneDepth_ = in.depthTex,
        .Motion_     = in.motionTex,
    };
    ZA_MEMCPY(block.InvViewProj, in.invViewProj, sizeof(block.InvViewProj));
    ZA_MEMCPY(block.PrevViewProj, in.prevViewProj, sizeof(block.PrevViewProj));
    const qvk_pass pass{
        .name    = "spacewarp",
        .color   = {{.image = images.motion, .load = QVK_DISCARD}},
        .depth   = {.image = images.depth, .load = QVK_DISCARD},
        .flipped = !test,
        .area    = {0, 0, images.width, images.height},
    };
    if (qvk_cmd* const c = R_BeginPass(QVK_VIEWS, &pass, 1, nullptr))
    {
        constexpr qvk_view none{};
        qvk_set_view(c, &none);
        gfx::fullscreen(c, passState, block);
        R_EndPass(c);
    }
    if ((test || (leave & 16)) && in.eye == 0) // (16: the runtime's images read back too, a stall: vr_spacewarp_check)
    {
        readStats(images);
    }
    spacewarpState.stats.frames++;
    spacewarpState.eyesDone[in.eye] = true;

    // The frame's information, from the left eye (the right's is the same play space)
    if (in.eye == 0 && in.origin && in.angles)
    {
        // (the distance at depth 0, then at 1: the pass's own depth, Meta's sample's form)
        spacewarpState.nearZ        = depthNearMetres;
        spacewarpState.farZ         = ZA_FLOAT_INFINITY;
        spacewarpState.worldFromApp = worldFromApp(in.origin, in.angles, frameState().eyes[0].pose);
        spacewarpState.havePose     = true;
        spacewarpState.jump         = in.jump;
    }
}

void endFrame()
{
    // (the runtime may read them from here on: the eyes' streams are submitted by now)
    for (int eye = 0; eye < 2; eye++)
    {
        if (spacewarpState.acquired[eye])
        {
            spacewarpState.acquired[eye] = false;
            if (Backend* be = backend())
            {
                be->releaseSpaceWarpImages(eye);
            }
        }
    }
    if (!spacewarpState.frameOn || !spacewarpState.havePose)
    {
        return;
    }
    Backend::SpaceWarpFrame f;
    f.nearZ         = spacewarpState.nearZ;
    f.farZ          = spacewarpState.farZ;
    const int leave = static_cast<int>(vr_spacewarp_debug.value); // (bits 4: the delta identity, 8: skipped)
    f.skip          = spacewarpState.jump || !spacewarpState.havePrev || (leave & 8);
    if (spacewarpState.havePrev)
    {
        // Inv(previous) * current (Meta's guide and sample): the current play space as the previous one saw it
        const Rigid d = (leave & 4) ? Rigid{}
                                    : compose(inverse(spacewarpState.prevWorldFromApp), spacewarpState.worldFromApp);
        f.appSpaceDelta.position    = d.t;
        f.appSpaceDelta.orientation = glm::normalize(glm::quat_cast(d.r));
        f.appSpaceDelta.valid       = true;
        spacewarpState.stats.deltaT = d.t;
        // (the yaw: the turn of the delta's back axis about up)
        spacewarpState.stats.deltaYaw = glm::degrees(za::atan2(d.r[2][0], d.r[2][2]));
    }
    spacewarpState.stats.skipped += f.skip ? 1 : 0;
    spacewarpState.prevWorldFromApp = spacewarpState.worldFromApp;
    spacewarpState.havePrev         = true;
    spacewarpState.havePose         = false;
    if (Backend* be = backend(); be && !testOn())
    {
        be->setSpaceWarpFrame(f);
    }
}

void releaseTargets()
{
    deleteTestImages();
    spacewarpState.havePrev = spacewarpState.havePose = false;
}

namespace
{

// vr_spacewarp_check begin | still | moving | turning | wrist | jumped | verdict: the test's checks on the last left
// eye's images (Misc/quakevr/spacewarp_test.sh).
void check_f()
{
    const char*     what = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const Stats&    s    = spacewarpState.stats;
    testkit::Tally& t    = spacewarpState.tally;
    Con_Printf(
        "spacewarp: %s: frames %d, skipped %d, %dx%d: camera %d (mean %.5f), models %d (mean %.5f, max %.5f), hidden "
        "%d, depth %.5f..%.5f, wild %d; delta %.4f %.4f %.4f m, yaw %.3f\n",
        what,
        s.frames,
        s.skipped,
        s.width,
        s.height,
        s.camera,
        static_cast<double>(s.cameraMean),
        s.object,
        static_cast<double>(s.objectMean),
        static_cast<double>(s.objectMax),
        s.hidden,
        static_cast<double>(s.depthMin),
        static_cast<double>(s.depthMax),
        s.wild,
        static_cast<double>(s.deltaT.x),
        static_cast<double>(s.deltaT.y),
        static_cast<double>(s.deltaT.z),
        static_cast<double>(s.deltaYaw));
    if (ZA_STRCMP(what, "begin") != 0 && ZA_STRCMP(what, "verdict") != 0 && ZA_STRCMP(what, "jumped") != 0)
    {
        t.check(s.wild == 0, "spacewarp", "motion not finite or past the clamp (the made-up frames' black squares)");
    }
    if (!ZA_STRCMP(what, "begin"))
    {
        t.reset();
        t.check(spacewarpState.frameOn, "spacewarp", "not on (vr_spacewarp_test 1, in the game, no menu)");
        t.check(s.frames > 0, "spacewarp", "no eye pass made the images");
    }
    else if (!ZA_STRCMP(what, "still"))
    {
        t.check(s.camera > s.width * s.height / 4, "spacewarp", "under a quarter of the texels are the scene's");
        t.check(s.cameraMean < 0.002f, "spacewarp", "the still world moves");
        t.check(s.object == 0 || s.objectMean < 0.002f, "spacewarp", "the still models move");
        t.check(s.depthMin < s.depthMax && s.depthMin >= 0.f && s.depthMax <= 1.f, "spacewarp", "no depth range");
        t.check(glm::length(s.deltaT) < 1e-4f && za::abs(s.deltaYaw) < 0.01f, "spacewarp", "the play space moves while still");
        spacewarpState.skippedAtStill = s.skipped;
    }
    else if (!ZA_STRCMP(what, "moving"))
    {
        t.check(s.cameraMean > 0.002f, "spacewarp", "the world does not stream by while walking");
        t.check(glm::length(s.deltaT) > 1e-3f, "spacewarp", "the play space's delta is not the walk's");
        // (walking forward, the head facing forward: the play space goes to -z in its own axes)
        t.check(s.deltaT.z < 0.f, "spacewarp", "the play space's delta is not forward");
        // (the gun and hands go with the player: still on the eyes)
        t.check(s.object == 0 || s.objectMean < s.cameraMean * 0.5f, "spacewarp", "the held models move on the eyes");
    }
    else if (!ZA_STRCMP(what, "turning"))
    {
        t.check(za::abs(s.deltaYaw) > 0.05f, "spacewarp", "the play space's delta has no turn");
        t.check(s.cameraMean > 0.002f, "spacewarp", "the world does not turn on the eyes");
    }
    else if (!ZA_STRCMP(what, "wrist"))
    {
        // (the gun moved in the hand, the player still: its own motion (the hand eases there), the world's none)
        t.check(s.object > 0 && s.objectMax > 0.001f, "spacewarp", "the moved gun has no motion of its own");
        t.check(s.cameraMean < 0.002f, "spacewarp", "the world moves with the gun");
    }
    else if (!ZA_STRCMP(what, "screenoff"))
    {
        spacewarpState.objectNoScreen = s.object; // (the held models hidden, the ammo screen off: whatever else has motion)
    }
    else if (!ZA_STRCMP(what, "screenon"))
    {
        // (the same hand move with the ammo screen shown: its texels have the gun's motion, not the world's; spacewarp3)
        t.check(s.object > spacewarpState.objectNoScreen + 8 && s.objectMax > 0.001f,
                "spacewarp",
                "the moving gun's ammo screen has no motion of its own (left behind in the made-up frames)");
    }
    else if (!ZA_STRCMP(what, "jumped"))
    {
        t.check(s.skipped > spacewarpState.skippedAtStill, "spacewarp", "no frame marked skipped after the jump");
    }
    else if (!ZA_STRCMP(what, "verdict"))
    {
        t.verdict("spacewarp");
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_spacewarp_check", check_f);
}

} // namespace qvr::spacewarp
