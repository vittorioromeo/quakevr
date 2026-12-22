// vr_bodycal.cpp -- see vr_bodycal.hpp.

#include "vr_bodycal.hpp"
#include "vr_arm_dimensions.hpp"
#include <stdlib.h>
#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "vr_avatar.hpp"
#include "vr_bodytrack.hpp"
#include "vr_config.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "vr_files.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_input.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_still.hpp"
#include "vr_setup.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Base/IsNan.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"


#include <stdio.h>
#include <time.h>

namespace qvr::bodycal
{
namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The steps

enum Step : int
{
    Stand,
    TPose,
    Forward,
    Up,
    Circles,
    Elbows,
    Wrists,
    StepCount
};

enum class BodycalKind
{
    Static, // held still, captured once
    Motion, // recorded for a few seconds
};

struct StepInfo
{
    const char* name;  // in the session files
    const char* title; // on the page and above the pose
    const char* text;  // what to do (lines)
    const char* help;  // the page's help for its row
    BodycalKind kind;
    float       seconds; // Motion: how long it records (more while the moves don't cover enough)
};

constexpr StepInfo steps[StepCount] = {
    {"stand",
     "Stand Tall",
     "Stand up straight, look ahead.\nArms straight down at your sides,\nshoulders relaxed. Hold still.",
     "Your eye height, and how high your shoulders are over your straight arms.",
     BodycalKind::Static,
     0.f},
    {"tpose",
     "T-Pose",
     "Arms straight out to the sides,\nlevel with your shoulders,\npalms down. Look ahead.",
     "Your arms' reach to the sides: how far apart your shoulders are.",
     BodycalKind::Static,
     0.f},
    {"forward",
     "Arms Forward",
     "Both arms straight out in front,\nlevel with your shoulders.\nShoulders relaxed: don't reach.",
     "Your arms' reach forward, and how far the shoulders come forward with them.",
     BodycalKind::Static,
     0.f},
    {"up",
     "Arms Up",
     "Both arms straight up above\nyour head. Look ahead.",
     "Your arms' reach up, and how far the shoulders rise with them.",
     BodycalKind::Static,
     0.f},
    {"circles",
     "Arm Circles",
     "Arms straight out in front: draw\nbig slow circles with both hands.\nKeep your elbows straight.",
     "Your hands on the sphere your straight arms sweep: where your shoulders turn, and your reach.",
     BodycalKind::Motion,
     8.f},
    {"elbows",
     "Elbows Still",
     "Elbows at your sides, forearms\nforward. Keep the elbows still\nand wave the forearms: up and\ndown, in and out.",
     "Your wrists round your still elbows: the forearm's length and where the elbow is (the upper arm).",
     BodycalKind::Motion,
     8.f},
    {"wrists",
     "Wrists",
     "Elbows at your sides, forearms\nforward and still. Bend your\nwrists up and down, and side\nto side.",
     "Your hands turning about your real wrists: checks where Hand Calibration puts the drawn wrist.",
     BodycalKind::Motion,
     6.f},
};

constexpr double readSeconds      = 2.5; // the instructions before the countdown (the first step's longer)
constexpr double firstReadSeconds = 4.0;
constexpr double stillSeconds     = 0.5;  // held this long within...
constexpr float  stillHeadCm      = 1.5f; // the head
constexpr float  stillWristCm     = 2.0f; // and each wrist
constexpr double hintAfter        = 6.0;  // a static pose not taken this long: what's wrong with it
constexpr double giveUpSeconds    = 40.0; // then left out (Redo)
constexpr double extraSeconds     = 6.0;  // a move recorded this much longer while it doesn't cover enough
constexpr double gotItSeconds     = 1.0;  // "got it" shown

// ---------------------------------------------------------------------------------------------------------------------
// The samples

// One frame's tracking, in the world, for the body's sides (0 its left, 1 its right).
struct Raw
{
    double    t{0.0};
    glm::vec3 head{0.f};
    glm::vec3 headAngles{0.f};
    float     headHeight{0.f};
    glm::vec3 wrist[2]{};
    glm::mat3 hand[2]{glm::mat3{1.f}, glm::mat3{1.f}}; // the drawn empty hand's axes: towards the fingers, the thumb, the back
    glm::vec3         grip[2]{};
    glm::mat3         gripRot[2]{glm::mat3{1.f}, glm::mat3{1.f}}; // the controller's grip pose: forward, left, up
    bool              tracked{false}; // body tracking's joints (the world, as the wrists) came with it: track
    bodytrack::Sample track{};        // (recorded whatever vr_bodycal_track says: a refit can take them or not)
};

// The same in the chest's frame (forward, left, up; real metres from the chest joint): the body standing upright under
// the head (avatar::uprightChest), facing the step's yaw.
struct Local
{
    glm::vec3 wrist[2]{};
    glm::mat3 hand[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    glm::vec3 grip[2]{};
    glm::mat3 gripRot[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    bool      hasGrip{false};
};

struct StepData
{
    bool              taken{false};
    float             yaw{0.f}; // the body's facing (degrees, world)
    za::Vector<Raw>   raw;      // Static: the capture (averaged); Motion: every frame
    za::Vector<Local> local;    // (a synthetic session file's, already in the chest's frame)
};

// ---------------------------------------------------------------------------------------------------------------------
// The result

enum Grade : int
{
    NotTaken,
    Good,
    Fair,
    Redo
};

struct StepQuality
{
    Grade      grade{NotTaken};
    float      value{0.f};    // cm: Static, the reach's residual (the worse arm); Motion, the rms of the samples kept
    float      kept{1.f};     // Motion: the share of the samples kept
    float      coverage{0.f}; // Motion: how much the moves spread (degrees or cm)
    za::String note;
};

// Body tracking's measurements (measureTracking), cm, and how they went into the result.
struct TrackResult
{
    bool      valid{false};   // the arms measured (enough tracked samples)
    bool      used{false};    // blended in (vr_bodycal_track)
    float     blend{0.f};     // vr_bodycal_track_weight then
    float     samples{0.f};   // the tracked samples' weight kept (a held pose's capture counts as 20 frames)
    float     kept{1.f};      // the share of it kept (the outliers dropped)
    float     upper{0.f};     // the tracked shoulder to the tracked elbow
    float     fore{0.f};      // the tracked elbow to the drawn wrist (as our forearm is: what Elbow Fit makes it)
    float     foreReal{0.f};  // the tracked elbow to the tracked wrist
    float     width{0.f};     // the tracked shoulders apart
    float     widthDiff{0.f}; // ... less our shoulders' in the same poses
    float     torso{0.f};     // the hips to the neck
    float     leg[2]{};       // the hip to the knee to the ankle (generated: a weak prior, shown only)
    bool      wristValid[2]{};
    glm::vec3 wristOff[2]{}; // the tracked wrist from the drawn one, along the controller: forward, left, up
    float     upperFit{0.f}, foreFit{0.f}, widthFit{0.f};   // ours, before the blend
    float blendUpper{0.f}, blendFore{0.f}, blendWidth{0.f}; // the blend each took (less where it disagrees with ours)
};

struct Result
{
    bool        valid{false};
    bool        trusted{false}; // the poses agree: Apply offered
    bool        seated{false};
    float       scale{1.f};
    float       eyeHeight{0.f}, eyeHeightNow{0.f};
    float       upper{0.f}, fore{0.f}, upperSe{0.f}, foreSe{0.f}; // cm
    float       upperNow{0.f}, foreNow{0.f};
    float       stretchNow{1.f};
    glm::vec3   offset{0.f};   // vr_bodycal_shoulders_back, _up, _out
    glm::vec3   offsetSe{0.f}; // cm (real)
    float       raise{0.f}, swing{0.f}, raiseSe{0.f}, swingSe{0.f};
    float       raiseNow{0.f}, swingNow{0.f};
    glm::vec3   eyeToShoulder{0.f}, eyeToShoulderNow{0.f}; // cm: behind the eyes, below them, from the middle
    float       reachSide[2]{};                            // cm
    StepQuality quality[StepCount];
    bool        wristValid[2]{};
    float       wristOff[2]{};     // cm: the drawn wrist from the real one
    glm::vec3   wristOffHand[2]{}; // cm, along the drawn hand: towards the fingers, the thumb, the back of the hand
    float       wristRms[2]{};
    float       rms{0.f};
    float       dropped{0.f};
    int         iterations{0};
    TrackResult track;
    za::String  when;
};

// ---------------------------------------------------------------------------------------------------------------------
// The session

enum class Sub
{
    Read,
    Countdown,
    Wait,   // Static: for the pose held still
    Record, // Motion
};

struct Session
{
    Phase            phase{Phase::Idle};
    int              returnPage{-1};
    int              world{0};
    bool             seated{false};
    za::Vector<int>  todo; // the steps still to take
    Sub              sub{Sub::Read};
    double           subStart{0.0};
    still::Countdown countdown;
    still::Window    window{{{still::Window::Kind::Point},
                             {still::Window::Kind::Point},
                             {still::Window::Kind::Point},
                             {still::Window::Kind::AveragedDirection}}};
    za::Vector<Raw>  recent; // the window's frames (the capture averages them)
    za::Vector<Raw>  recording;
    float            yaw{0.f};
    double           gotIt{-1.0};
    za::String       hint;
    za::String       message; // why it stopped
    int              lastFrame{-1};
    StepData         data[StepCount];
    float            eyeHeight{0.f}; // the height the chest frames are for (the Stand capture's, or the setting)
};
Session    ses;
int        ghostDrawnFrame = -1; // the host frame a ghost was last drawn in (VR Calibration's trace: vr_setup_debug)
Result     result;
bool       applied        = false;
int        versionCounter = 0;
za::String lineBuf[24];
za::String rowBuf[StepCount];
za::String savedFile;

void bump()
{
    versionCounter++;
}

[[nodiscard]] int currentStep()
{
    return ses.todo.empty() ? -1 : ses.todo.front();
}

[[nodiscard]] int sideHand(int side)
{
    return side == 0 ? HAND_OFF : HAND_MAIN; // (the left controller is HAND_OFF, left-handed too)
}


// Columns: forward, left, up, from Quake angles.
[[nodiscard]] glm::mat3 axesOf(const glm::vec3& angles)
{
    glm::vec3 f, r, u;
    hands::angleVectors(angles, f, r, u);
    return glm::mat3{f, -r, u};
}

// ---------------------------------------------------------------------------------------------------------------------
// The chest's frame

[[nodiscard]] hands::State stateOf(const Raw& r, float yaw)
{
    hands::State s{};
    s.valid          = true;
    s.head           = r.head;
    s.headAngles     = r.headAngles;
    s.headHeight     = r.headHeight;
    s.bodyYaw        = yaw;
    s.standingHeight = r.headHeight;
    return s;
}

struct ChestFrame
{
    glm::vec3 pos{0.f};
    glm::mat3 toLocal{1.f}; // world directions to (forward, left, up)
    float     m2u{1.f};

    [[nodiscard]] glm::vec3 point(const glm::vec3& p) const
    {
        return toLocal * (p - pos) / m2u;
    }
    [[nodiscard]] glm::mat3 axes(const glm::mat3& m) const
    {
        return toLocal * m;
    }
};

[[nodiscard]] ChestFrame chestFrame(const Raw& r, float yaw, float eyeHeight)
{
    const avatar::Frame c = avatar::uprightChest(stateOf(r, yaw), yaw, eyeHeight);
    // The chest bone's columns: up the spine, right, forward.
    const glm::mat3 flu{c.rot[2], -c.rot[1], c.rot[0]};
    return {c.pos, glm::transpose(flu), units::metresToUnits()};
}

[[nodiscard]] Local toLocal(const Raw& r, float yaw, float eyeHeight)
{
    const ChestFrame f = chestFrame(r, yaw, eyeHeight);
    Local            l;
    for (int side = 0; side < 2; side++)
    {
        l.wrist[side]   = f.point(r.wrist[side]);
        l.hand[side]    = f.axes(r.hand[side]);
        l.grip[side]    = f.point(r.grip[side]);
        l.gripRot[side] = f.axes(r.gripRot[side]);
    }
    l.hasGrip = true;
    return l;
}

[[nodiscard]] za::Vector<Local> localsOf(const StepData& d, float eyeHeight)
{
    if (!d.local.empty())
    {
        return d.local;
    }
    za::Vector<Local> out;
    out.reserve(d.raw.size());
    for (const Raw& r : d.raw)
    {
        out.pushBack(toLocal(r, d.yaw, eyeHeight));
    }
    return out;
}

// ---------------------------------------------------------------------------------------------------------------------
// The body as it is set now

struct Settings
{
    float     scale{1.f};
    glm::vec3 offset{0.f};
    float     upper{0.f}, fore{0.f}; // metres
    float     raise{25.f}, swing{20.f};
    bool      calibrated{false};
};

// Flat-screen play poses the default body, never the Body Calibration (his decision 2026-12-04, "Flat uses defaults":
// it had moved the flat hands and guns ~1.8 u nearer the centre, ROUND26 "flatdefarms"). The settings stay the
// headset's (the menu and the calibration show and change them); only the readers that pose a body (measuredArmCm,
// armTweakCm, shoulderOffset, shoulderRise, shoulderSwing, and ownArms from them) give
// the default body's values, so a flat player's body, as he and others see it, is the default one.
[[nodiscard]] bool flatDefaults()
{
    return flatplay::active();
}

// The calibration's values pose the body: calibrated, and not in flat-screen play.
[[nodiscard]] bool posedCalibrated()
{
    return calibrated() && !flatDefaults();
}

// The body as drawn (with the tweaks), or (tweaks false) as measured, or the default body: the fit starts from that, so
// that what it measures doesn't depend on the tweaks. (Flat-screen play: the default body, no tweaks to take off.)
[[nodiscard]] Settings current(float eyeHeight, bool tweaks = true)
{
    Settings s;
    s.scale       = eyeHeight / units::modelEyeHeight;
    const float t = tweaks || flatDefaults() ? 1.f : 0.f;
    s.offset      = shoulderOffset() - (1.f - t) * glm::vec3{vr_body_tweak_shoulders_back.value,
                                                             vr_body_tweak_shoulders_up.value,
                                                             vr_body_tweak_shoulders_out.value};
    float bu = 0.f, bf = 0.f;
    avatar::armBones(bu, bf);
    const float length = CLAMP(0.5f, vr_body_arm_length.value, 2.f);
    // As avatar.cpp's armLengths: measured (or the model's times Arm Length), the tweak on top.
    const float mu = measuredArmCm(0), mf = measuredArmCm(1);
    s.upper      = za::max(0.05f, (mu > 0.f ? mu * 0.01f : bu * s.scale * length) + t * armTweakCm(0) * 0.01f);
    s.fore       = za::max(0.05f, (mf > 0.f ? mf * 0.01f : bf * s.scale * length) + t * armTweakCm(1) * 0.01f);
    s.raise      = shoulderRise() - (1.f - t) * vr_body_tweak_shoulder_rise.value;
    s.swing      = shoulderSwing() - (1.f - t) * vr_body_tweak_shoulder_swing.value;
    s.calibrated = posedCalibrated();
    return s;
}

[[nodiscard]] avatar::ShoulderModel modelOf(const Settings& s)
{
    avatar::ShoulderModel m;
    m.scale          = s.scale;
    m.offset         = s.offset;
    m.armLength      = s.upper + s.fore;
    m.upDegrees      = s.raise;
    m.forwardDegrees = s.swing;
    m.calibrated     = s.calibrated;
    return m;
}

// The shoulder at rest (the arm hanging), in the chest's frame.
[[nodiscard]] glm::vec3 restShoulder(int side, const avatar::ShoulderModel& m)
{
    return avatar::shoulderInChest(side, glm::vec3{0.f, 0.f, -2.f}, m);
}

// ---------------------------------------------------------------------------------------------------------------------
// The fit: the shoulders' place, the reach and the forearm, the shoulders' rise and swing, and the elbows of the Elbows
// step, from all the samples at once (Levenberg-Marquardt, then Tukey's biweight on the recorded moves' samples, four
// times over). Each residual is in centimetres.

enum Param : int
{
    PBack,
    PUp,
    POut,
    PReach, // metres: the shoulder joint to the drawn wrist, the arm straight
    PFore,  // metres
    PRaise, // degrees
    PSwing,
    PElbowL, // 3: the left elbow in the Elbows step (the chest's frame)
    PElbowR    = PElbowL + 3,
    ParamCount = PElbowR + 3
};

enum ObsKind : int
{
    ObsReach, // |wrist - shoulder(wrist)| = reach (the arm straight)
    ObsElbow, // |wrist - elbow| = forearm (the Elbows step)
    ObsLink,  // |elbow - shoulder| = reach - forearm (the upper arm)
};

struct Obs
{
    ObsKind   kind;
    int       step;
    int       side;
    glm::vec3 w;
    double    weight; // its fixed weight (a capture counts as many samples)
};

constexpr double resUnit       = 0.01;       // metres per unit of residual
constexpr double captureWeight = 4.47213595; // sqrt(20)
// Priors: the shoulders' rise and swing (degrees), their spread; the forearm's share of the reach, its spread (metres).
constexpr double priorRaise = 20.0, priorRaiseSd = 8.0, priorSwing = 15.0, priorSwingSd = 8.0;
constexpr double priorForeShare = 0.45, priorForeSd = 0.05;
constexpr double priorOffsetSd = 0.15; // metres of the model: vr_bodycal_shoulders_*
constexpr double priorElbowSd  = 1.0;  // metres: the elbows only where the Elbows step says

struct FitInput
{
    float           scale{1.f};
    za::Vector<Obs> obs;
    glm::vec3       elbow0[2]{};
};

struct FitOutput
{
    za::Array<double, ParamCount> p{};
    za::Array<double, ParamCount> se{};
    za::Vector<double>            residual; // per observation, cm
    za::Vector<double>            weight;   // the robust weight at the end (0: dropped)
    double                        upperSe{0.0};
    int                           iterations{0};
    bool                          ok{false};
};

[[nodiscard]] avatar::ShoulderModel modelOf(const za::Array<double, ParamCount>& p, float scale)
{
    avatar::ShoulderModel m;
    m.scale          = scale;
    m.offset         = glm::vec3{static_cast<float>(p[PBack]), static_cast<float>(p[PUp]), static_cast<float>(p[POut])};
    m.armLength      = static_cast<float>(p[PReach]);
    m.upDegrees      = static_cast<float>(p[PRaise]);
    m.forwardDegrees = static_cast<float>(p[PSwing]);
    m.calibrated     = true;
    return m;
}

// The residuals of the observations (not weighted), then the priors'.
void residuals(const FitInput& in, const za::Array<double, ParamCount>& p, za::Vector<double>& out)
{
    const avatar::ShoulderModel m = modelOf(p, in.scale);
    const glm::dvec3 elbow[2] = {{p[PElbowL], p[PElbowL + 1], p[PElbowL + 2]}, {p[PElbowR], p[PElbowR + 1], p[PElbowR + 2]}};
    out.resize(in.obs.size() + 5 + 6);
    for (za::SizeT i = 0; i < in.obs.size(); i++)
    {
        const Obs&       o = in.obs[i];
        const glm::dvec3 w{o.w};
        double           r = 0.0;
        switch (o.kind)
        {
            case ObsReach:
            {
                const glm::dvec3 s{avatar::shoulderInChest(o.side, o.w, m)};
                r = glm::length(w - s) - p[PReach];
                break;
            }
            case ObsElbow:
                r = glm::length(w - elbow[o.side]) - p[PFore];
                break;
            case ObsLink:
            {
                const glm::dvec3 s{avatar::shoulderInChest(o.side, o.w, m)};
                r = glm::length(elbow[o.side] - s) - (p[PReach] - p[PFore]);
                break;
            }
        }
        out[i] = r / resUnit;
    }
    za::SizeT k = in.obs.size();
    out[k++]    = (p[PRaise] - priorRaise) / priorRaiseSd;
    out[k++]    = (p[PSwing] - priorSwing) / priorSwingSd;
    out[k++]    = (p[PFore] - priorForeShare * p[PReach]) / priorForeSd;
    out[k++]    = p[PBack] / priorOffsetSd + 0.0 * p[PUp];
    out[k++]    = p[POut] / priorOffsetSd;
    for (int side = 0; side < 2; side++)
    {
        for (int c = 0; c < 3; c++)
        {
            out[k++] = (elbow[side][c] - in.elbow0[side][c]) / priorElbowSd;
        }
    }
}

// Solves A x = b (n x n, row-major) by Gaussian elimination with partial pivoting; false if singular.
[[nodiscard]] bool solve(za::Vector<double> a, za::Vector<double> b, int n, za::Vector<double>& x)
{
    for (int c = 0; c < n; c++)
    {
        int best = c;
        for (int r = c + 1; r < n; r++)
        {
            if (za::abs(a[r * n + c]) > za::abs(a[best * n + c]))
            {
                best = r;
            }
        }
        if (za::abs(a[best * n + c]) < 1e-300)
        {
            return false;
        }
        if (best != c)
        {
            for (int k = 0; k < n; k++)
            {
                za::genericSwap(a[c * n + k], a[best * n + k]);
            }
            za::genericSwap(b[c], b[best]);
        }
        for (int r = c + 1; r < n; r++)
        {
            const double f = a[r * n + c] / a[c * n + c];
            if (f == 0.0)
            {
                continue;
            }
            for (int k = c; k < n; k++)
            {
                a[r * n + k] -= f * a[c * n + k];
            }
            b[r] -= f * b[c];
        }
    }
    x.clear();
    x.resize(n, 0.0);
    for (int r = n - 1; r >= 0; r--)
    {
        double v = b[r];
        for (int k = r + 1; k < n; k++)
        {
            v -= a[r * n + k] * x[k];
        }
        x[r] = v / a[r * n + r];
    }
    return true;
}

[[nodiscard]] double stepOf(int j)
{
    return j == PRaise || j == PSwing ? 1e-2 : 1e-5;
}

// Levenberg-Marquardt on the weighted residuals; returns the last Jacobian's normal matrix (for the covariance).
void levenberg(const FitInput&                in,
               const za::Vector<double>&      weights,
               za::Array<double, ParamCount>& p,
               za::Vector<double>&            jtj,
               double&                        cost,
               int&                           iterations)
{
    const int          n  = ParamCount;
    const za::SizeT    no = in.obs.size();
    za::Vector<double> r, rp, rm;
    const auto         weighted = [&](const za::Array<double, ParamCount>& q, za::Vector<double>& out)
    {
        residuals(in, q, out);
        for (za::SizeT i = 0; i < no; i++)
        {
            out[i] *= weights[i];
        }
    };
    const auto sumSq = [](const za::Vector<double>& v)
    {
        double s = 0.0;
        for (double x : v)
        {
            s += x * x;
        }
        return s;
    };
    weighted(p, r);
    cost                      = sumSq(r);
    double             lambda = 1e-3;
    const za::SizeT    m      = r.size();
    za::Vector<double> J(m * n);
    for (int it = 0; it < 80; it++)
    {
        iterations++;
        for (int j = 0; j < n; j++)
        {
            za::Array<double, ParamCount> a = p, b = p;
            const double                  h = stepOf(j);
            a[j] += h;
            b[j] -= h;
            weighted(a, rp);
            weighted(b, rm);
            for (za::SizeT i = 0; i < m; i++)
            {
                J[i * n + j] = (rp[i] - rm[i]) / (2.0 * h);
            }
        }
        jtj.clear();
        jtj.resize(n * n, 0.0);
        za::Vector<double> g(n, 0.0);
        for (za::SizeT i = 0; i < m; i++)
        {
            const double* row = &J[i * n];
            for (int a = 0; a < n; a++)
            {
                g[a] += row[a] * r[i];
                for (int b = a; b < n; b++)
                {
                    jtj[a * n + b] += row[a] * row[b];
                }
            }
        }
        for (int a = 0; a < n; a++)
        {
            for (int b = 0; b < a; b++)
            {
                jtj[a * n + b] = jtj[b * n + a];
            }
        }
        bool   improved = false;
        double largest  = 0.0;
        for (int tries = 0; tries < 12; tries++)
        {
            za::Vector<double> A = jtj, rhs(n), step;
            for (int a = 0; a < n; a++)
            {
                A[a * n + a] += lambda * (jtj[a * n + a] + 1e-9);
                rhs[a] = -g[a];
            }
            if (!solve(A, rhs, n, step))
            {
                lambda *= 4.0;
                continue;
            }
            za::Array<double, ParamCount> q = p;
            largest                         = 0.0;
            for (int a = 0; a < n; a++)
            {
                q[a] += step[a];
                largest = za::max(largest, za::abs(step[a]) / stepOf(a));
            }
            q[PReach] = za::max(q[PReach], 0.2);
            q[PFore]  = CLAMP(0.08, q[PFore], q[PReach] - 0.08);
            q[PRaise] = CLAMP(0.0, q[PRaise], 45.0);
            q[PSwing] = CLAMP(0.0, q[PSwing], 45.0);
            za::Vector<double> rq;
            weighted(q, rq);
            const double c = sumSq(rq);
            if (c < cost)
            {
                p                 = q;
                r                 = ZA_MOVE(rq);
                const double drop = cost - c;
                cost              = c;
                lambda            = za::max(lambda / 3.0, 1e-9);
                improved          = drop > 1e-9 * cost;
                break;
            }
            lambda *= 4.0;
        }
        if (!improved || largest < 1e-3)
        {
            break;
        }
    }
}

[[nodiscard]] FitOutput fit(const FitInput& in, const za::Array<double, ParamCount>& start)
{
    FitOutput out;
    out.p                 = start;
    const za::SizeT    no = in.obs.size();
    za::Vector<double> weights(no);
    for (za::SizeT i = 0; i < no; i++)
    {
        weights[i] = in.obs[i].weight;
    }
    za::Vector<double> jtj;
    double             cost = 0.0;
    za::Vector<double> r;
    for (int round = 0; round < 4; round++)
    {
        levenberg(in, weights, out.p, jtj, cost, out.iterations);
        residuals(in, out.p, r);
        // Tukey's biweight on the moves' samples (weight 1), by kind: the spread from their median absolute deviation.
        for (int kind : {ObsReach, ObsElbow})
        {
            za::Vector<double> vals;
            for (za::SizeT i = 0; i < no; i++)
            {
                if (in.obs[i].kind == kind && in.obs[i].weight == 1.0)
                {
                    vals.pushBack(r[i]);
                }
            }
            if (vals.size() < 10)
            {
                continue;
            }
            za::Vector<double> sorted = vals; // (sorted whole: the middle one is std::nth_element's, the same value)
            za::quickSort(sorted.begin(), sorted.end());
            const double med = sorted[sorted.size() / 2];
            for (double& v : sorted)
            {
                v = za::abs(v - med);
            }
            za::quickSort(sorted.begin(), sorted.end());
            const double spread = za::max(1.4826 * sorted[sorted.size() / 2], 0.3);
            for (za::SizeT i = 0; i < no; i++)
            {
                if (in.obs[i].kind == kind && in.obs[i].weight == 1.0)
                {
                    const double u = r[i] / (4.685 * spread);
                    weights[i]     = za::abs(u) < 1.0 ? (1.0 - u * u) * (1.0 - u * u) : 0.0;
                }
            }
        }
    }
    levenberg(in, weights, out.p, jtj, cost, out.iterations);
    residuals(in, out.p, r);
    out.residual.assignRange(r.begin(), r.begin() + static_cast<za::PtrDiffT>(no));
    out.weight = weights;

    // The covariance: (J'J)^-1 times the residuals' variance.
    double used = 0.0;
    for (za::SizeT i = 0; i < no; i++)
    {
        used += weights[i] > 0.0 ? 1.0 : 0.0;
    }
    const double       dof = za::max(1.0, used + 11.0 - static_cast<double>(ParamCount));
    const double       s2  = cost / dof;
    const int          n   = ParamCount;
    za::Vector<double> cov(n * n, 0.0);
    bool               okCov = true;
    for (int c = 0; c < n && okCov; c++)
    {
        za::Vector<double> e(n, 0.0), col;
        e[c]  = 1.0;
        okCov = solve(jtj, e, n, col);
        for (int k = 0; k < n && okCov; k++)
        {
            cov[k * n + c] = col[k] * s2;
        }
    }
    if (okCov)
    {
        for (int k = 0; k < n; k++)
        {
            out.se[k] = za::sqrt(za::max(0.0, cov[k * n + k]));
        }
        out.upperSe = za::sqrt(
            za::max(0.0, cov[PReach * n + PReach] + cov[PFore * n + PFore] - 2.0 * cov[PReach * n + PFore]));
    }
    out.ok = ZA_ISFINITE(out.p[PReach]) && out.p[PReach] > 0.3 && out.p[PReach] < 1.2 && out.p[PFore] > 0.1;
    return out;
}

// The wrist: the point that stays still in the controller's frame as the hand turns about it (the real wrist), from
// the grip poses (R p + t = c: p in the grip's frame, c in the chest's). The drawn wrist's place in the grip's frame,
// and its offset from the real one along the drawn hand's axes.
struct Pivot
{
    bool      ok{false};
    glm::vec3 real{0.f}, drawn{0.f}; // in the grip's frame
    glm::vec3 offsetHand{0.f};       // drawn - real, along the hand (towards the fingers, the thumb, its back), metres
    float     rms{0.f};              // metres
    float     spread{0.f};           // degrees: the smaller of the turns' two widest spreads
};

[[nodiscard]] Pivot pivot(const za::Vector<Local>& ls, int side)
{
    Pivot              pv;
    za::Vector<double> A(36, 0.0), b(6, 0.0), x;
    int                n = 0;
    for (const Local& l : ls)
    {
        if (!l.hasGrip)
        {
            continue;
        }
        const glm::mat3& R = l.gripRot[side];
        const glm::vec3& t = l.grip[side];
        // Rows [R | -I], right side -t.
        for (int row = 0; row < 3; row++)
        {
            double a[6];
            for (int c = 0; c < 3; c++)
            {
                a[c]     = R[c][row];
                a[3 + c] = row == c ? -1.0 : 0.0;
            }
            for (int i = 0; i < 6; i++)
            {
                b[i] += a[i] * -t[row];
                for (int j = 0; j < 6; j++)
                {
                    A[i * 6 + j] += a[i] * a[j];
                }
            }
        }
        n++;
    }
    if (n < 30 || !solve(A, b, 6, x))
    {
        return pv;
    }
    pv.real = glm::vec3{static_cast<float>(x[0]), static_cast<float>(x[1]), static_cast<float>(x[2])};
    const glm::vec3       centre{static_cast<float>(x[3]), static_cast<float>(x[4]), static_cast<float>(x[5])};
    double                sq = 0.0;
    glm::vec3             drawn{0.f}, offset{0.f};
    glm::mat3             ref = ls.front().gripRot[side];
    za::Vector<glm::vec3> turns;
    for (const Local& l : ls)
    {
        const glm::mat3& R = l.gripRot[side];
        const glm::vec3  e = R * pv.real + l.grip[side] - centre;
        sq += glm::dot(e, e);
        const glm::vec3 d = glm::transpose(R) * (l.wrist[side] - l.grip[side]);
        drawn += d;
        const glm::mat3 handInGrip = glm::transpose(R) * l.hand[side];
        offset += glm::transpose(handInGrip) * (d - pv.real);
        const glm::quat q     = glm::quat_cast(R * glm::transpose(ref));
        const float     angle = 2.f * za::acos(za::fmin(1.f, za::abs(q.w)));
        const glm::vec3 axis  = glm::length(glm::vec3{q.x, q.y, q.z}) > 1e-6f
                                    ? glm::normalize(glm::vec3{q.x, q.y, q.z}) * (q.w < 0.f ? -1.f : 1.f)
                                    : glm::vec3{0.f};
        turns.pushBack(axis * glm::degrees(angle));
    }
    const float k = 1.f / static_cast<float>(ls.size());
    pv.drawn      = drawn * k;
    pv.offsetHand = offset * k;
    pv.rms        = static_cast<float>(za::sqrt(sq / static_cast<double>(ls.size())));
    // The turns' spread: the covariance's two largest eigenvalues (a 3x3 by power iteration, deflated).
    glm::vec3 mean{0.f};
    for (const glm::vec3& t : turns)
    {
        mean += t;
    }
    mean *= k;
    glm::mat3 C{0.f};
    for (const glm::vec3& t : turns)
    {
        C += glm::outerProduct(t - mean, t - mean) * k;
    }
    float eig[2]{};
    for (int e = 0; e < 2; e++)
    {
        glm::vec3 v{0.577f, 0.577f, 0.577f};
        for (int it = 0; it < 50; it++)
        {
            const glm::vec3 w = C * v;
            if (glm::length(w) < 1e-9f)
            {
                break;
            }
            v = glm::normalize(w);
        }
        eig[e] = glm::dot(v, C * v);
        C -= eig[e] * glm::outerProduct(v, v);
    }
    pv.spread = za::sqrt(za::max(0.f, eig[1]));
    pv.ok     = true;
    return pv;
}

// The two largest spreads (standard deviations) of a set of points or directions.
void spreads(const za::Vector<glm::vec3>& pts, float& first, float& second)
{
    first = second = 0.f;
    if (pts.size() < 3)
    {
        return;
    }
    glm::vec3 mean{0.f};
    for (const glm::vec3& p : pts)
    {
        mean += p;
    }
    mean /= static_cast<float>(pts.size());
    glm::mat3 C{0.f};
    for (const glm::vec3& p : pts)
    {
        C += glm::outerProduct(p - mean, p - mean) / static_cast<float>(pts.size());
    }
    float eig[2]{};
    for (int e = 0; e < 2; e++)
    {
        glm::vec3 v{0.6f, 0.5f, 0.62f};
        for (int it = 0; it < 60; it++)
        {
            const glm::vec3 w = C * v;
            if (glm::length(w) < 1e-12f)
            {
                break;
            }
            v = glm::normalize(w);
        }
        eig[e] = glm::dot(v, C * v);
        C -= eig[e] * glm::outerProduct(v, v);
    }
    first  = za::sqrt(za::max(0.f, eig[0]));
    second = za::sqrt(za::max(0.f, eig[1]));
}

// How well a recorded move covers what the step needs (Circles: the arms' directions, degrees; Elbows: the wrists'
// sweep, cm; Wrists: the hands' turns, degrees), the least of both arms.
[[nodiscard]] float coverage(int step, const za::Vector<Local>& ls, const avatar::ShoulderModel& m)
{
    float least = 1e9f;
    for (int side = 0; side < 2; side++)
    {
        za::Vector<glm::vec3> pts;
        for (const Local& l : ls)
        {
            if (step == Circles)
            {
                const glm::vec3 d = l.wrist[side] - restShoulder(side, m);
                pts.pushBack(glm::degrees(1.f) * glm::normalize(d));
            }
            else if (step == Elbows)
            {
                pts.pushBack(l.wrist[side] * 100.f);
            }
        }
        float a = 0.f, b = 0.f;
        if (step == Wrists)
        {
            const Pivot pv = pivot(ls, side);
            b              = pv.ok ? pv.spread : 0.f;
        }
        else
        {
            spreads(pts, a, b);
        }
        least = za::min(least, b);
    }
    return least;
}

constexpr float circlesNeed = 10.f; // degrees (a circle 30 degrees round has 21)
constexpr float elbowsNeed  = 5.f;  // cm
constexpr float wristsNeed  = 8.f;  // degrees

[[nodiscard]] float coverageNeeded(int step)
{
    return step == Circles ? circlesNeed : step == Elbows ? elbowsNeed : wristsNeed;
}

// ---------------------------------------------------------------------------------------------------------------------
// From the samples to the result

// The shoulders' place relative to the eyes of a body standing `eyeHeight` tall, the head level (cm: behind the eyes,
// below them, from the middle).
[[nodiscard]] glm::vec3 eyeToShoulder(const avatar::ShoulderModel& m, float eyeHeight)
{
    Raw r;
    r.head                    = glm::vec3{0.f, 0.f, eyeHeight * units::metresToUnits()};
    r.headAngles              = glm::vec3{0.f};
    r.headHeight              = eyeHeight;
    const avatar::Frame c     = avatar::uprightChest(stateOf(r, 0.f), 0.f, eyeHeight);
    const glm::vec3     s     = restShoulder(0, m); // forward, left, up
    const glm::vec3     world = c.pos + (c.rot[2] * s.x - c.rot[1] * s.y + c.rot[0] * s.z) * units::metresToUnits();
    const glm::vec3     rel   = (world - r.head) / units::metresToUnits() * 100.f;
    return {-rel.x, -rel.z, za::abs(rel.y)};
}

[[nodiscard]] Grade gradeStatic(float cm)
{
    return cm <= 1.5f ? Good : cm <= 3.f ? Fair : Redo;
}

[[nodiscard]] Grade gradeMotion(float rms, float kept, bool covered)
{
    if (!covered || kept < 0.7f || rms > 2.f)
    {
        return Redo;
    }
    return rms <= 1.f && kept >= 0.85f ? Good : Fair;
}

// ---------------------------------------------------------------------------------------------------------------------
// Body tracking's measurements: the tracked joints recorded with the poses (where the headset sends them), each length
// a robust weighted mean over the samples: each sample weighted by its joints' weights (the source's confidence; a
// joint the headset only guesses, as Quest 3's legs, much less: bodytrack::GUESSED_WEIGHT), a held pose's capture
// counting as many frames, and those more than three spreads (1.48 MADs) off the weighted median dropped.

struct Weighted
{
    float v;
    float w;
};

constexpr float trackMinWeight     = 10.f; // the samples' weight needed for a length (half a held pose's)
constexpr float trackCaptureWeight = 20.f; // a held pose's capture (captureWeight squared)
constexpr float trackWristGate = 0.15f; // metres: a tracked wrist further than this from the drawn one: not that sample's arm
constexpr float trackAgree    = 0.15f; // a tracked length this share off ours blends in fully...
constexpr float trackDisagree = 0.3f;  // ... this far off, not at all

[[nodiscard]] float weightedMedian(za::Vector<Weighted>& xs, double total)
{
    za::quickSort(xs.begin(), xs.end(), [](const Weighted& a, const Weighted& b) { return a.v < b.v; });
    double run = 0.0;
    for (const Weighted& x : xs)
    {
        run += x.w;
        if (run >= 0.5 * total)
        {
            return x.v;
        }
    }
    return xs.back().v;
}

// The weighted mean of `xs` without its outliers (`floor`: the least spread allowed, in its units); false with too
// little weight. `keptWeight`, `totalWeight` add up what was kept and what came.
[[nodiscard]] bool robustMean(za::Vector<Weighted> xs, float floor, float& mean, double& keptWeight, double& totalWeight)
{
    double total = 0.0;
    for (const Weighted& x : xs)
    {
        total += x.w;
    }
    if (total < trackMinWeight)
    {
        return false;
    }
    const float          median = weightedMedian(xs, total);
    za::Vector<Weighted> dev;
    dev.reserve(xs.size());
    for (const Weighted& x : xs)
    {
        dev.pushBack({za::abs(x.v - median), x.w});
    }
    const float cut = za::max(floor, 3.f * 1.4826f * weightedMedian(dev, total));
    double      sum = 0.0, kept = 0.0;
    for (const Weighted& x : xs)
    {
        if (za::abs(x.v - median) <= cut)
        {
            sum += static_cast<double>(x.v) * x.w;
            kept += x.w;
        }
    }
    if (kept <= 0.0)
    {
        return false;
    }
    mean = static_cast<float>(sum / kept);
    keptWeight += kept;
    totalWeight += total;
    return true;
}

// From the poses' tracked samples (`locals` their wrists in the chest's frame, frame by frame) and the fitted body `m`.
[[nodiscard]] TrackResult measureTracking(const za::Vector<Local> (&locals)[StepCount], const avatar::ShoulderModel& m)
{
    using namespace bodytrack;
    TrackResult          t;
    const float          m2u = units::metresToUnits();
    za::Vector<Weighted> upper, fore, foreReal, width, widthDiff, torso, leg[2], wristOff[2][3];
    for (int st = 0; st < StepCount; st++)
    {
        const StepData& d = ses.data[st];
        if (!d.taken || d.raw.empty() || locals[st].size() != d.raw.size())
        {
            continue;
        }
        const bool      held  = steps[st].kind == BodycalKind::Static;
        const za::SizeT every = held ? 1 : za::max<za::SizeT>(1, d.raw.size() / 240);
        for (za::SizeT i = 0; i < d.raw.size(); i += every)
        {
            const Raw& r = d.raw[i];
            if (!r.tracked)
            {
                continue;
            }
            const Sample& s  = r.track;
            const float   k  = held ? trackCaptureWeight : 1.f;
            const auto    w2 = [&](int a, int b) { return k * za::min(s.weight[a], s.weight[b]); };
            const auto len = [&](const glm::vec3& a, const glm::vec3& b) { return glm::distance(a, b) / m2u * 100.f; };
            bool       armOk[2]{};
            for (int side = 0; side < 2; side++)
            {
                const int       sh = CalShoulderL + side, el = CalElbowL + side, wr = CalWristL + side;
                const glm::vec3 off = (s.pos[wr] - r.wrist[side]) / m2u;
                armOk[side]         = s.weight[wr] > 0.f && glm::length(off) <= trackWristGate;
                if (!armOk[side])
                {
                    continue;
                }
                upper.pushBack({len(s.pos[sh], s.pos[el]), w2(sh, el)});
                fore.pushBack({len(s.pos[el], r.wrist[side]), w2(el, wr)});
                foreReal.pushBack({len(s.pos[el], s.pos[wr]), w2(el, wr)});
                const glm::vec3 g = glm::transpose(r.gripRot[side]) * off * 100.f; // forward, left, up
                for (int c = 0; c < 3; c++)
                {
                    wristOff[side][c].pushBack({g[c], k * s.weight[wr]});
                }
                const int hip = CalHipL + side, knee = CalKneeL + side, ank = CalAnkleL + side;
                leg[side].pushBack({len(s.pos[hip], s.pos[knee]) + len(s.pos[knee], s.pos[ank]),
                                    k * za::min(s.weight[hip], za::min(s.weight[knee], s.weight[ank]))});
            }
            if (armOk[0] && armOk[1])
            {
                const float tw = len(s.pos[CalShoulderL], s.pos[CalShoulderR]);
                const float ow = glm::distance(avatar::shoulderInChest(0, locals[st][i].wrist[0], m),
                                               avatar::shoulderInChest(1, locals[st][i].wrist[1], m)) *
                                 100.f;
                width.pushBack({tw, w2(CalShoulderL, CalShoulderR)});
                widthDiff.pushBack({tw - ow, w2(CalShoulderL, CalShoulderR)});
            }
            torso.pushBack({len(s.pos[CalHips], s.pos[CalNeck]), w2(CalHips, CalNeck)});
        }
    }
    double kept = 0.0, total = 0.0, ignore = 0.0;
    t.valid   = robustMean(upper, 1.f, t.upper, kept, total) && robustMean(fore, 1.f, t.fore, kept, total);
    t.samples = static_cast<float>(kept / 2.0);
    t.kept    = total > 0.0 ? static_cast<float>(kept / total) : 1.f;
    double ik = 0.0;
    if (!robustMean(foreReal, 1.f, t.foreReal, ik, ignore))
    {
        t.foreReal = 0.f;
    }
    if (!robustMean(width, 1.f, t.width, ik, ignore) || !robustMean(widthDiff, 1.f, t.widthDiff, ik, ignore))
    {
        t.width = t.widthDiff = 0.f;
    }
    if (!robustMean(torso, 1.f, t.torso, ik, ignore))
    {
        t.torso = 0.f;
    }
    for (int side = 0; side < 2; side++)
    {
        // (Generated legs weigh GUESSED_WEIGHT a frame: shown once enough of them add up, never applied.)
        if (!robustMean(leg[side], 1.f, t.leg[side], ik, ignore))
        {
            t.leg[side] = 0.f;
        }
        t.wristValid[side] = true;
        for (int c = 0; c < 3; c++)
        {
            t.wristValid[side] = robustMean(wristOff[side][c], 0.5f, t.wristOff[side][c], ik, ignore) && t.wristValid[side];
        }
    }
    return t;
}

void analyse()
{
    Result r;
    r.seated       = ses.seated;
    r.eyeHeightNow = units::eyeHeight();
    // The eye height: standing, the Stand capture's.
    r.eyeHeight = r.eyeHeightNow;
    if (!ses.seated && ses.data[Stand].taken && !ses.data[Stand].raw.empty())
    {
        r.eyeHeight = ses.data[Stand].raw.front().headHeight;
    }
    else if (!ses.seated && ses.eyeHeight > 0.5f)
    {
        r.eyeHeight = ses.eyeHeight;
    }
    r.eyeHeight = CLAMP(0.8f, r.eyeHeight, 2.4f);
    r.scale     = r.eyeHeight / units::modelEyeHeight;

    const Settings now = current(r.eyeHeightNow);
    r.upperNow         = now.upper * 100.f;
    r.foreNow          = now.fore * 100.f;
    r.stretchNow       = za::max(1.f, vr_body_arm_stretch.value);
    r.raiseNow         = now.raise;
    r.swingNow         = now.swing;
    r.eyeToShoulderNow = eyeToShoulder(modelOf(now), r.eyeHeightNow);

    // The chest frames at the new height; the current body's shoulders there (as measured: the tweaks left out), for
    // the samples' first checks and the fit's start.
    Settings ref                         = current(r.eyeHeightNow, false);
    ref.scale                            = r.scale;
    const avatar::ShoulderModel refModel = modelOf(ref);
    const float                 reach0   = ref.upper + ref.fore;
    za::Vector<Local>           locals[StepCount];
    for (int st = 0; st < StepCount; st++)
    {
        if (ses.data[st].taken)
        {
            locals[st] = localsOf(ses.data[st], r.eyeHeight);
        }
    }

    FitInput in;
    in.scale = r.scale;
    glm::vec3 elbowMean[2]{};
    for (int st = 0; st < StepCount; st++)
    {
        const za::Vector<Local>& ls = locals[st];
        if (ls.empty())
        {
            continue;
        }
        if (steps[st].kind == BodycalKind::Static)
        {
            for (int side = 0; side < 2; side++)
            {
                in.obs.pushBack({ObsReach, st, side, ls.front().wrist[side], captureWeight});
            }
            continue;
        }
        if (st == Wrists)
        {
            continue;
        }
        // At most 240 samples an arm, evenly.
        const za::SizeT every = za::max<za::SizeT>(1, ls.size() / 240);
        int             counted[2]{};
        for (za::SizeT i = 0; i < ls.size(); i += every)
        {
            for (int side = 0; side < 2; side++)
            {
                const glm::vec3 w = ls[i].wrist[side];
                const glm::vec3 d = w - restShoulder(side, refModel);
                if (st == Circles)
                {
                    // The arm out in front (the moves between left out).
                    if (glm::length(d) < 0.6f * reach0 || d.x <= 0.f)
                    {
                        continue;
                    }
                    in.obs.pushBack({ObsReach, st, side, w, 1.0});
                }
                else
                {
                    // The wrist below the shoulder, the arm bent.
                    if (d.z >= 0.f || glm::length(d) > 0.9f * reach0)
                    {
                        continue;
                    }
                    in.obs.pushBack({ObsElbow, st, side, w, 1.0});
                    elbowMean[side] += w;
                    counted[side]++;
                }
            }
        }
        if (st == Elbows)
        {
            for (int side = 0; side < 2; side++)
            {
                if (counted[side] > 20)
                {
                    elbowMean[side] /= static_cast<float>(counted[side]);
                    in.obs.pushBack({ObsLink, st, side, elbowMean[side], captureWeight});
                }
            }
        }
    }

    // The start: the body as it is (at the new height), the elbows under the shoulders.
    za::Array<double, ParamCount> p0{};
    p0[PBack]  = ref.offset.x;
    p0[PUp]    = ref.offset.y;
    p0[POut]   = ref.offset.z;
    p0[PReach] = za::max(0.35f, reach0);
    p0[PFore]  = priorForeShare * p0[PReach];
    p0[PRaise] = priorRaise;
    p0[PSwing] = priorSwing;
    for (int side = 0; side < 2; side++)
    {
        const glm::vec3 e = restShoulder(side, refModel) - glm::vec3{0.f, 0.f, ref.upper};
        in.elbow0[side]   = e;
        for (int c = 0; c < 3; c++)
        {
            p0[PElbowL + side * 3 + c] = e[c];
        }
    }

    int reachObs = 0;
    for (const Obs& o : in.obs)
    {
        reachObs += o.kind == ObsReach ? 1 : 0;
    }
    if (reachObs < 4)
    {
        r.valid = false;
        r.when  = "too few poses to measure";
        result  = r;
        return;
    }

    const FitOutput f = fit(in, p0);
    r.iterations      = f.iterations;
    r.valid           = f.ok;
    const auto& p     = f.p;
    r.upper           = static_cast<float>((p[PReach] - p[PFore]) * 100.0);
    r.fore            = static_cast<float>(p[PFore] * 100.0);
    r.upperSe         = static_cast<float>(f.upperSe * 100.0);
    r.foreSe          = static_cast<float>(f.se[PFore] * 100.0);
    r.offset = glm::vec3{static_cast<float>(p[PBack]), static_cast<float>(p[PUp]), static_cast<float>(p[POut])};
    r.offsetSe = glm::vec3{static_cast<float>(f.se[PBack]), static_cast<float>(f.se[PUp]), static_cast<float>(f.se[POut])} *
                 r.scale * 100.f;
    r.raise         = static_cast<float>(p[PRaise]);
    r.swing         = static_cast<float>(p[PSwing]);
    r.raiseSe       = static_cast<float>(f.se[PRaise]);
    r.swingSe       = static_cast<float>(f.se[PSwing]);
    r.eyeToShoulder = eyeToShoulder(modelOf(p, r.scale), r.eyeHeight);

    // Each step's fit, each side's reach.
    double sq = 0.0, sw = 0.0;
    int    dropped = 0, moves = 0;
    double sideSum[2]{}, sideW[2]{};
    for (int st = 0; st < StepCount; st++)
    {
        StepQuality& q = r.quality[st];
        if (!ses.data[st].taken)
        {
            q.grade = NotTaken;
            continue;
        }
        double s2 = 0.0, w2 = 0.0, worst = 0.0;
        int    n = 0, kept = 0;
        for (za::SizeT i = 0; i < in.obs.size(); i++)
        {
            const Obs& o = in.obs[i];
            if (o.step != st || o.kind == ObsLink)
            {
                continue;
            }
            n++;
            const double w = f.weight[i];
            if (w > 0.0)
            {
                kept++;
            }
            s2 += w * f.residual[i] * f.residual[i];
            w2 += w;
            worst = za::max(worst, za::abs(f.residual[i]));
            if (o.kind == ObsReach)
            {
                sideSum[o.side] += w * f.residual[i];
                sideW[o.side] += w;
            }
        }
        if (steps[st].kind == BodycalKind::Static)
        {
            q.value = static_cast<float>(worst * resUnit * 100.0);
            q.grade = n ? gradeStatic(q.value) : Redo;
            if (q.grade == Redo)
            {
                q.note = "the arms' reach doesn't match the other poses: were they straight?";
            }
        }
        else if (st != Wrists)
        {
            q.value            = w2 > 0.0 ? static_cast<float>(za::sqrt(s2 / w2) * resUnit * 100.0) : 99.f;
            q.kept             = n ? static_cast<float>(kept) / static_cast<float>(n) : 0.f;
            q.coverage         = coverage(st, locals[st], modelOf(p, r.scale));
            const bool covered = q.coverage >= coverageNeeded(st);
            q.grade            = n ? gradeMotion(q.value, q.kept, covered) : Redo;
            q.note = !n              ? "no samples in the pose"
                     : !covered      ? (st == Circles ? "circles too small" : "forearms moved too little")
                     : q.kept < 0.7f ? (st == Circles ? "arms not kept straight" : "elbows didn't stay still")
                                     : "";
            dropped += n - kept;
            moves += n;
        }
        sq += s2;
        sw += w2;
    }
    r.rms     = sw > 0.0 ? static_cast<float>(za::sqrt(sq / sw) * resUnit * 100.0) : 0.f;
    r.dropped = moves ? static_cast<float>(dropped) / static_cast<float>(moves) : 0.f;
    for (int side = 0; side < 2; side++)
    {
        r.reachSide[side] = static_cast<float>(
            (p[PReach] + (sideW[side] > 0.0 ? sideSum[side] / sideW[side] * resUnit : 0.0)) * 100.0);
    }

    // The wrists: the hand calibration's check.
    if (ses.data[Wrists].taken)
    {
        StepQuality& q        = r.quality[Wrists];
        float        worstRms = 0.f;
        bool         ok       = true;
        for (int side = 0; side < 2; side++)
        {
            const Pivot pv     = pivot(locals[Wrists], side);
            r.wristValid[side] = pv.ok;
            ok                 = ok && pv.ok;
            if (pv.ok)
            {
                r.wristOff[side]     = glm::length(pv.offsetHand) * 100.f;
                r.wristOffHand[side] = pv.offsetHand * 100.f;
                r.wristRms[side]     = pv.rms * 100.f;
                worstRms             = za::max(worstRms, pv.rms * 100.f);
            }
        }
        q.value            = worstRms;
        q.coverage         = coverage(Wrists, locals[Wrists], modelOf(p, r.scale));
        const bool covered = q.coverage >= wristsNeed;
        q.grade            = !ok ? Redo : !covered || worstRms > 2.f ? Redo : worstRms > 1.f ? Fair : Good;
        q.note = !ok ? "no samples" : !covered ? "wrists bent too little" : worstRms > 2.f ? "forearms moved" : "";
    }

    // Trusted when the poses agree: the samples within 2.5 cm (rms) of the fit, and the moves not to be redone (a held
    // pose off by a little more only says so).
    r.trusted = r.valid && r.rms <= 2.5f;
    for (int st : {Circles, Elbows})
    {
        r.trusted = r.trusted && r.quality[st].grade != Redo;
    }

    // Body tracking (vr_bodycal_track): the tracked arm bones and shoulders' width blended into ours by
    // vr_bodycal_track_weight (the headset may scale its skeleton to your height: not all of it). The width goes in as
    // the shoulders further out (each by half), the fit's other measurements as they are.
    TrackResult& tr = r.track;
    tr              = measureTracking(locals, modelOf(p, r.scale));
    tr.upperFit     = r.upper;
    tr.foreFit      = r.fore;
    tr.widthFit     = 2.f * r.eyeToShoulder.z;
    tr.blend        = CLAMP(0.f, vr_bodycal_track_weight.value, 1.f);
    tr.used         = r.valid && tr.valid && vr_bodycal_track.value != 0.f && tr.blend > 0.f;
    // A sanity check against ours: a tracked length within trackAgree of ours blends in fully, one off by
    // trackDisagree or more not at all (a space, scale or wrist mismatch, not a body); its weight eased between.
    const auto agree = [](float ours, float tracked)
    {
        const float off = ours > 1.f ? za::abs(tracked / ours - 1.f) : 1.f;
        const float u   = CLAMP(0.f, (off - trackAgree) / (trackDisagree - trackAgree), 1.f);
        return 1.f - u * u * (3.f - 2.f * u);
    };
    tr.blendUpper = tr.blend * agree(tr.upperFit, tr.upper);
    tr.blendFore  = tr.blend * agree(tr.foreFit, tr.fore);
    tr.blendWidth = tr.width > 0.f ? tr.blend * agree(tr.widthFit, tr.widthFit + tr.widthDiff) : 0.f;
    tr.used       = tr.used && tr.blendUpper + tr.blendFore + tr.blendWidth > 0.f;
    if (tr.used)
    {
        r.upper                         = glm::mix(r.upper, tr.upper, tr.blendUpper);
        r.fore                          = glm::mix(r.fore, tr.fore, tr.blendFore);
        za::Array<double, ParamCount> q = p;
        q[PFore]                        = r.fore * 0.01;
        q[PReach]                       = (r.upper + r.fore) * 0.01;
        if (tr.width > 0.f)
        {
            // Our shoulders' width against vr_bodycal_shoulders_out, near the fit's (cm a metre).
            const float                   w0 = 2.f * eyeToShoulder(modelOf(q, r.scale), r.eyeHeight).z;
            za::Array<double, ParamCount> q1 = q;
            q1[POut] += 0.01;
            const float slope = (2.f * eyeToShoulder(modelOf(q1, r.scale), r.eyeHeight).z - w0) / 0.01f;
            if (za::abs(slope) > 1.f)
            {
                q[POut] += CLAMP(-0.1f, tr.widthDiff * tr.blendWidth / slope, 0.1f);
            }
        }
        r.offset.z      = static_cast<float>(q[POut]);
        r.eyeToShoulder = eyeToShoulder(modelOf(q, r.scale), r.eyeHeight);
    }

    char         stamp[32];
    const time_t t = time(nullptr);
    strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M", localtime(&t));
    r.when = stamp;
    result = r;
}

// ---------------------------------------------------------------------------------------------------------------------
// Applying (and previewing) the result

struct Setting
{
    cvar_t*    cvar;
    za::String value;
};

[[nodiscard]] za::Vector<Setting> candidate()
{
    const Result&       r = result;
    za::Vector<Setting> list;
    const auto          add = [&](cvar_t& c, const char* fmt, float v) { list.pushBack({&c, va(fmt, v)}); };
    if (!r.seated)
    {
        add(vr_height_calibration, "%.4f", r.eyeHeight);
    }
    add(vr_bodycal_upper_arm, "%.1f", r.upper);
    add(vr_bodycal_forearm, "%.1f", r.fore);
    add(vr_bodycal_shoulders_back, "%.3f", r.offset.x);
    add(vr_bodycal_shoulders_up, "%.3f", r.offset.y);
    add(vr_bodycal_shoulders_out, "%.3f", r.offset.z);
    add(vr_bodycal_shoulder_rise, "%.1f", r.raise);
    add(vr_bodycal_shoulder_swing, "%.1f", r.swing);
    // The tweaks (vr_body_tweak_*) stay on top of the new measurements; the first calibration sets them to 0 (they were
    // made for the default body, which the measurements replace). In the list either way, for the preview and Undo.
    for (cvar_t* c :
         {&vr_body_tweak_upper_arm,
          &vr_body_tweak_forearm,
          &vr_body_tweak_shoulders_back,
          &vr_body_tweak_shoulders_up,
          &vr_body_tweak_shoulders_out,
          &vr_body_tweak_shoulder_rise,
          &vr_body_tweak_shoulder_swing})
    {
        list.pushBack({c, calibrated() ? za::String(c->string) : za::String("0")});
    }
    return list;
}

[[nodiscard]] za::Vector<Setting> snapshot(const za::Vector<Setting>& of)
{
    za::Vector<Setting> list;
    for (const Setting& s : of)
    {
        list.pushBack({s.cvar, s.cvar->string});
    }
    return list;
}

void write(const za::Vector<Setting>& list)
{
    for (const Setting& s : list)
    {
        Cvar_SetQuick(s.cvar, s.value.cStr());
    }
}

za::Vector<Setting> originals;  // the settings before the preview
za::String heightBeforeStand;   // vr_height_calibration before this run's Stand Tall set it ("": not set): Apply's Undo
                                // and history take it back
bool  previewOn        = false; // the result's values set for the preview
bool  calibratedBefore = false; // the settings before the preview: calibrated, tweaked (the page's note)
bool  tweakedBefore    = false;
bool  showNew          = true; // the preview shows the new values
float bodyDebugBefore  = -1.f; // vr_body_debug before the preview showed the body

void setPreview(bool on)
{
    if (on == previewOn)
    {
        return;
    }
    if (on)
    {
        calibratedBefore = calibrated();
        tweakedBefore    = tweaked();
        originals        = snapshot(candidate());
        write(candidate());
    }
    else
    {
        write(originals);
    }
    previewOn = on;
}

void showBody(bool on)
{
    if (on && bodyDebugBefore < 0.f)
    {
        bodyDebugBefore = vr_body_debug.value;
        Cvar_SetValueQuick(&vr_body_debug, vr_bodycal_preview.value >= 2.f ? 3.f : 2.f);
    }
    else if (!on && bodyDebugBefore >= 0.f)
    {
        Cvar_SetValueQuick(&vr_body_debug, bodyDebugBefore);
        bodyDebugBefore = -1.f;
    }
}

// vr_bodycal_undo: the settings before the last Apply ("name value;..."), kept with the config.
void saveUndo(const za::Vector<Setting>& before)
{
    za::String s;
    for (const Setting& b : before)
    {
        s += za::String(b.cvar->name) + " " + b.value + ";";
    }
    Cvar_SetQuick(&vr_bodycal_undo, s.cStr());
}

// ---------------------------------------------------------------------------------------------------------------------
// Previous Calibrations (bodycal_history.txt in the game folder, next to the config; archive/ROUND21.md, "Body
// calibration history"): the settings each Apply, Undo or Revert replaced, the last HISTORY_MAX of them, each with when
// it was applied (if known) and when it was replaced. Reverting to one makes it the settings again and puts the
// replaced ones in the list in its place, so that any change here can be taken back.

constexpr int HISTORY_MAX = 4;

// What a calibration is: the height (standing), the measurements and the tweaks on top.
cvar_t* const historyCvars[] =
    {&vr_height_calibration,
     &vr_bodycal_upper_arm,
     &vr_bodycal_forearm,
     &vr_bodycal_shoulders_back,
     &vr_bodycal_shoulders_up,
     &vr_bodycal_shoulders_out,
     &vr_bodycal_shoulder_rise,
     &vr_bodycal_shoulder_swing,
     &vr_body_tweak_upper_arm,
     &vr_body_tweak_forearm,
     &vr_body_tweak_shoulders_back,
     &vr_body_tweak_shoulders_up,
     &vr_body_tweak_shoulders_out,
     &vr_body_tweak_shoulder_rise,
     &vr_body_tweak_shoulder_swing};

struct HistoryEntry
{
    za::String made;     // when it was applied (saveSession's stamp; "-": not known, the settings before any)
    za::String replaced; // when other settings took its place
    za::String settings; // "name=value;..." (historyText)
};

struct History
{
    bool                     loaded{false};
    za::String               gamedir;          // the folder it was read from
    za::String               currentMade{"-"}; // the settings now: when they were applied,
    za::String               currentSettings;  // and what they were (historyText; empty: not known)
    za::Vector<HistoryEntry> entries;          // oldest first
};
History history;

[[nodiscard]] za::String historyText()
{
    za::String s;
    for (const cvar_t* c : historyCvars)
    {
        s += za::String(c->name) + "=" + c->string + ";";
    }
    return s;
}

[[nodiscard]] za::String historyPath()
{
    return za::String(com_gamedir) + "/bodycal_history.txt";
}

[[nodiscard]] za::String stampNow()
{
    char         stamp[32];
    const time_t t = time(nullptr);
    strftime(stamp, sizeof(stamp), "%Y-%m-%d_%H-%M-%S", localtime(&t));
    return stamp;
}

[[nodiscard]] bool sameText(const za::String& a, const za::String& b)
{
    return !ZA_STRCMP(a.cStr(), b.cStr());
}

void loadHistory()
{
    if (history.loaded && sameText(history.gamedir, za::String(com_gamedir)))
    {
        return;
    }
    history         = History{};
    history.loaded  = true;
    history.gamedir = com_gamedir;
    za::String text;
    if (!files::readText(historyPath().cStr(), text))
    {
        return;
    }
    files::forLines(text,
                    [](za::StringView line)
    {
        files::Words w{line};
        za::String   kind;
        if (!(w >> kind))
        {
            return;
        }
        if (sameText(kind, "current"))
        {
            za::String made, settings;
            if (w >> made)
            {
                history.currentMade = made;
            }
            if (w >> settings)
            {
                history.currentSettings = settings;
            }
        }
        else if (sameText(kind, "entry"))
        {
            HistoryEntry e;
            if (w >> e.made >> e.replaced >> e.settings)
            {
                history.entries.pushBack(static_cast<HistoryEntry&&>(e));
            }
        }
    });
    while (static_cast<int>(history.entries.size()) > HISTORY_MAX)
    {
        history.entries.erase(history.entries.begin());
    }
}

void saveHistory()
{
    za::String text =
        "# Quake VR: Body Calibration's previous calibrations (Options > Body and Equipment > Body Calibration: "
        "Previous Calibrations), oldest first\n";
    text += "current " + history.currentMade + " " + history.currentSettings + "\n";
    for (const HistoryEntry& e : history.entries)
    {
        text += "entry " + e.made + " " + e.replaced + " " + e.settings + "\n";
    }
    if (!files::writeText(historyPath().cStr(), text))
    {
        Con_Printf("Body Calibration: can't write %s\n", historyPath().cStr());
    }
}

// The settings changed (Apply, Undo, Revert) from `before` (historyText) to the ones now: those before go in the list
// (unless nothing changed), and the ones now come out of it if they were in it (keeping when they were applied). The
// settings the list last had as the current ones go in too when they were changed otherwise since (the console, an old
// config put back), so that no calibration is lost.
void recordChange(const za::String& before)
{
    loadHistory();
    const za::String now    = stampNow();
    const za::String after  = historyText();
    const auto       listed = [](const za::String& settings)
    {
        for (const HistoryEntry& e : history.entries)
        {
            if (sameText(e.settings, settings))
            {
                return true;
            }
        }
        return false;
    };
    za::String beforeMade = history.currentMade;
    if (!history.currentSettings.empty() && !sameText(history.currentSettings, before))
    {
        if (!sameText(history.currentSettings, after) && !listed(history.currentSettings))
        {
            history.entries.pushBack(HistoryEntry{history.currentMade, now, history.currentSettings});
        }
        beforeMade = "-";
    }
    za::String made = now;
    for (za::SizeT i = 0; i < history.entries.size(); i++)
    {
        if (sameText(history.entries[i].settings, after))
        {
            made = history.entries[i].made;
            history.entries.erase(history.entries.begin() + i);
            break;
        }
    }
    if (!sameText(before, after) && !listed(before))
    {
        history.entries.pushBack(HistoryEntry{beforeMade, now, before});
    }
    while (static_cast<int>(history.entries.size()) > HISTORY_MAX)
    {
        history.entries.erase(history.entries.begin());
    }
    history.currentMade     = made;
    history.currentSettings = after;
    saveHistory();
}

// A setting's value in an entry's settings (NaN: not there).
[[nodiscard]] float historyValue(const za::String& settings, const char* name)
{
    float out = ZA_FLOAT_NAN;
    files::forPieces(settings,
                     ';',
                     [&](za::StringView item)
    {
        const char*     at = item.data();
        const za::SizeT n  = ZA_STRLEN(name);
        if (item.size() > n && !ZA_STRNCMP(at, name, n) && at[n] == '=')
        {
            out = static_cast<float>(atof(za::String(item.substrByPosLen(n + 1, item.size() - n - 1)).cStr()));
        }
    });
    return out;
}

// "2026-10-09_17-51-39" as "2026-10-09 17:51".
[[nodiscard]] za::String stampShown(const za::String& stamp)
{
    const char* c = stamp.cStr();
    if (ZA_STRLEN(c) < 16)
    {
        return stamp;
    }
    return za::String(c, 10) + " " + za::String(c + 11, 2) + ":" + za::String(c + 14, 2);
}

// The settings written (an entry's), as Undo writes its own.
void writeHistorySettings(const za::String& settings)
{
    files::forPieces(settings,
                     ';',
                     [](za::StringView item)
    {
        for (za::SizeT i = 0; i < item.size(); i++)
        {
            if (item.data()[i] == '=')
            {
                const za::String name(item.substrByPosLen(0, i));
                const za::String value(item.substrByPosLen(i + 1, item.size() - i - 1));
                Cvar_Set(name.cStr(), value.cStr());
                return;
            }
        }
    });
}

// ---------------------------------------------------------------------------------------------------------------------
// The session's file (bodycal/<date>.txt): the settings, each step's frames, the result.

void saveSession()
{
    const za::String dir = za::String(com_gamedir) + "/bodycal";
    Sys_mkdir(dir.cStr());
    char         stamp[32];
    const time_t t = time(nullptr);
    strftime(stamp, sizeof(stamp), "%Y-%m-%d_%H-%M-%S", localtime(&t));
    const za::String path = dir + "/" + stamp + ".txt";
    FILE*            f    = fopen(path.cStr(), "w");
    if (!f)
    {
        return;
    }
    fprintf(f,
            "# Quake VR body calibration (vr_bodycal_refit <this file> fits it again; docs/vr-port/archive/ROUND21.md, \"Body "
            "calibration\")\n");
    fprintf(f, "seated %d\neye_height %.4f\n", ses.seated ? 1 : 0, ses.eyeHeight);
    fprintf(f, "settings");
    for (cvar_t* c : za::InitializerList<
             cvar_t*>{&vr_height_calibration,
                      &vr_world_scale,
                      &vr_body_torso_back,
                      &vr_body_eye_forward,
                      &vr_body_eye_up,
                      &vr_bodycal_shoulders_back,
                      &vr_bodycal_shoulders_up,
                      &vr_bodycal_shoulders_out,
                      &vr_bodycal_upper_arm,
                      &vr_bodycal_forearm,
                      &vr_bodycal_shoulder_rise,
                      &vr_bodycal_shoulder_swing,
                      &vr_body_tweak_upper_arm,
                      &vr_body_tweak_forearm,
                      &vr_body_tweak_shoulders_back,
                      &vr_body_tweak_shoulders_up,
                      &vr_body_tweak_shoulders_out,
                      &vr_body_tweak_shoulder_rise,
                      &vr_body_tweak_shoulder_swing,
                      &vr_body_arm_length,
                      &vr_body_arm_stretch,
                      &vr_gunangle,
                      &vr_gunyaw,
                      &vr_handcal_x,
                      &vr_handcal_y,
                      &vr_handcal_z,
                      &vr_handcal_roll})
    {
        fprintf(f, " %s=%s", c->name, c->string);
    }
    fprintf(f, "\n");
    const float m2u = units::metresToUnits();
    for (int st = 0; st < StepCount; st++)
    {
        const StepData& d = ses.data[st];
        if (!d.taken)
        {
            continue;
        }
        fprintf(f, "step %s yaw %.3f\n", steps[st].name, d.yaw);
        // r: time, head (metres, world / units per metre), head angles, head height, then per side: wrist, hand axes
        // (fingers, thumb, back), grip, grip axes (forward, left, up).
        for (const Raw& r : d.raw)
        {
            fprintf(f,
                    "r %.4f %.5f %.5f %.5f %.3f %.3f %.3f %.4f",
                    r.t,
                    r.head.x / m2u,
                    r.head.y / m2u,
                    r.head.z / m2u,
                    r.headAngles.x,
                    r.headAngles.y,
                    r.headAngles.z,
                    r.headHeight);
            for (int side = 0; side < 2; side++)
            {
                const glm::vec3 w = r.wrist[side] / m2u, g = r.grip[side] / m2u;
                fprintf(f, "  %.5f %.5f %.5f", w.x, w.y, w.z);
                for (int c = 0; c < 3; c++)
                {
                    fprintf(f, " %.4f %.4f %.4f", r.hand[side][c].x, r.hand[side][c].y, r.hand[side][c].z);
                }
                fprintf(f, "  %.5f %.5f %.5f", g.x, g.y, g.z);
                for (int c = 0; c < 3; c++)
                {
                    fprintf(f, " %.4f %.4f %.4f", r.gripRot[side][c].x, r.gripRot[side][c].y, r.gripRot[side][c].z);
                }
            }
            fprintf(f, "\n");
            // t: body tracking's joints with it (bodytrack::CalJoint's order: metres, world / units per metre, and each
            // one's weight).
            if (r.tracked)
            {
                fprintf(f, "t");
                for (int j = 0; j < bodytrack::CalJointCount; j++)
                {
                    const glm::vec3 p = r.track.pos[j] / m2u;
                    fprintf(f, "  %.5f %.5f %.5f %.3f", p.x, p.y, p.z, r.track.weight[j]);
                }
                fprintf(f, "\n");
            }
        }
        // (A synthetic session's samples, already in the chest's frame.)
        for (const Local& l : d.local)
        {
            fprintf(f, "l");
            for (int side = 0; side < 2; side++)
            {
                fprintf(f, "  %.5f %.5f %.5f", l.wrist[side].x, l.wrist[side].y, l.wrist[side].z);
                if (l.hasGrip)
                {
                    for (int c = 0; c < 3; c++)
                    {
                        fprintf(f, " %.4f %.4f %.4f", l.hand[side][c].x, l.hand[side][c].y, l.hand[side][c].z);
                    }
                    fprintf(f, "  %.5f %.5f %.5f", l.grip[side].x, l.grip[side].y, l.grip[side].z);
                    for (int c = 0; c < 3; c++)
                    {
                        fprintf(f, " %.4f %.4f %.4f", l.gripRot[side][c].x, l.gripRot[side][c].y, l.gripRot[side][c].z);
                    }
                }
            }
            fprintf(f, "\n");
        }
    }
    const Result& r = result;
    fprintf(f,
            "result valid %d eye_height %.4f upper %.2f fore %.2f shoulders %.4f %.4f %.4f raise %.2f swing %.2f rms %.2f "
            "dropped %.3f reach_left %.2f reach_right %.2f wrist_off %.2f %.2f\n",
            r.valid ? 1 : 0,
            r.eyeHeight,
            r.upper,
            r.fore,
            r.offset.x,
            r.offset.y,
            r.offset.z,
            r.raise,
            r.swing,
            r.rms,
            r.dropped,
            r.reachSide[0],
            r.reachSide[1],
            r.wristOff[0],
            r.wristOff[1]);
    fclose(f);
    savedFile = path;
    Con_Printf("Body Calibration: saved %s\n", path.cStr());
}

[[nodiscard]] bool loadSession(const char* name, za::String& error)
{
    za::String path = name;
    za::String text;
    bool       opened = files::readText(path.cStr(), text);
    if (!opened)
    {
        path   = za::String(com_gamedir) + "/" + name;
        opened = files::readText(path.cStr(), text);
    }
    if (!opened)
    {
        path   = za::String(com_gamedir) + "/bodycal/" + name;
        opened = files::readText(path.cStr(), text);
    }
    if (!opened)
    {
        error = za::String("can't open ") + name;
        return false;
    }
    Session s;
    s.eyeHeight                   = units::eyeHeight();
    int                        st = -1;
    za::Vector<za::StringView> lines;
    files::forLines(text, [&](za::StringView l) { lines.pushBack(l); });
    const float m2u = units::metresToUnits();
    for (const za::StringView line : lines)
    {
        files::Words w{line};
        za::String   key;
        if (!(w >> key) || key[0] == '#')
        {
            continue;
        }
        if (key == "seated")
        {
            int v = 0;
            w >> v;
            s.seated = v != 0;
        }
        else if (key == "eye_height")
        {
            w >> s.eyeHeight;
        }
        else if (key == "step")
        {
            za::String n, y;
            w >> n >> y;
            st = -1;
            for (int i = 0; i < StepCount; i++)
            {
                st = n == steps[i].name ? i : st;
            }
            if (st >= 0)
            {
                s.data[st]       = StepData{};
                s.data[st].taken = true;
                if (y == "yaw")
                {
                    w >> s.data[st].yaw;
                }
            }
        }
        else if (key == "r" && st >= 0)
        {
            Raw       r;
            glm::vec3 head;
            w >> r.t >> head.x >> head.y >> head.z >> r.headAngles.x >> r.headAngles.y >> r.headAngles.z >> r.headHeight;
            r.head = head * m2u;
            for (int side = 0; side < 2; side++)
            {
                glm::vec3 v;
                w >> v.x >> v.y >> v.z;
                r.wrist[side] = v * m2u;
                for (int c = 0; c < 3; c++)
                {
                    w >> r.hand[side][c].x >> r.hand[side][c].y >> r.hand[side][c].z;
                }
                w >> v.x >> v.y >> v.z;
                r.grip[side] = v * m2u;
                for (int c = 0; c < 3; c++)
                {
                    w >> r.gripRot[side][c].x >> r.gripRot[side][c].y >> r.gripRot[side][c].z;
                }
            }
            if (w)
            {
                s.data[st].raw.pushBack(r);
            }
        }
        else if (key == "t" && st >= 0 && !s.data[st].raw.empty())
        {
            Raw&              r = s.data[st].raw.back();
            bodytrack::Sample t;
            bool              any = false;
            for (int j = 0; j < bodytrack::CalJointCount; j++)
            {
                glm::vec3 v;
                w >> v.x >> v.y >> v.z >> t.weight[j];
                t.pos[j] = v * m2u;
                any      = any || t.weight[j] > 0.f;
            }
            if (w && any)
            {
                r.track   = t;
                r.tracked = true;
            }
        }
        else if (key == "l" && st >= 0)
        {
            Local             l;
            za::Vector<float> v;
            float             x;
            while (w >> x)
            {
                v.pushBack(x);
            }
            if (v.size() == 6)
            {
                l.wrist[0] = {v[0], v[1], v[2]};
                l.wrist[1] = {v[3], v[4], v[5]};
            }
            else if (v.size() == 2 * 24)
            {
                for (int side = 0; side < 2; side++)
                {
                    const float* q = &v[static_cast<za::SizeT>(side) * 24];
                    l.wrist[side]  = {q[0], q[1], q[2]};
                    for (int c = 0; c < 3; c++)
                    {
                        l.hand[side][c] = {q[3 + c * 3], q[4 + c * 3], q[5 + c * 3]};
                    }
                    l.grip[side] = {q[12], q[13], q[14]};
                    for (int c = 0; c < 3; c++)
                    {
                        l.gripRot[side][c] = {q[15 + c * 3], q[16 + c * 3], q[17 + c * 3]};
                    }
                }
                l.hasGrip = true;
            }
            else
            {
                continue;
            }
            s.data[st].local.pushBack(l);
        }
    }
    for (int i = 0; i < StepCount; i++)
    {
        if (s.data[i].taken && s.data[i].raw.empty() && s.data[i].local.empty())
        {
            s.data[i].taken = false;
        }
    }
    const int page = ses.returnPage;
    ses            = ZA_MOVE(s);
    ses.returnPage = page;
    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// The flow

void stopCapture(const char* why)
{
    ses.phase   = result.valid && !applied ? Phase::Result : Phase::Idle;
    ses.message = why ? why : "";
    ses.todo.clear();
    if (why && *why)
    {
        Con_Printf("Body Calibration: %s\n", why);
    }
    bump();
    if (ses.returnPage >= 0 && key_dest != key_menu)
    {
        menu::reopen(ses.returnPage);
    }
}

void finish()
{
    analyse();
    applied = false;
    saveSession();
    ses.todo.clear();
    if (result.valid)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Talk);
        ses.phase = Phase::Result;
        showNew   = true;
        Con_Printf(
            "Body Calibration: upper arm %.1f cm, forearm %.1f cm, reach %.1f cm; shoulders %.1f cm below the eyes, "
            "%.1f behind, %.1f apart; eye height %.3f m; fit %.2f cm rms, %.0f%% dropped\n",
            result.upper,
            result.fore,
            result.upper + result.fore,
            result.eyeToShoulder.y,
            result.eyeToShoulder.x,
            2.f * result.eyeToShoulder.z,
            result.eyeHeight,
            result.rms,
            100.f * result.dropped);
    }
    else
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
        ses.phase   = Phase::Idle;
        ses.message = "couldn't measure: redo the poses";
        Con_Printf("Body Calibration: couldn't measure (%s)\n", result.when.cStr());
    }
    bump();
    if (ses.returnPage >= 0 && key_dest != key_menu)
    {
        menu::reopen(ses.returnPage);
    }
}

void beginStep(double now)
{
    ses.sub      = Sub::Read;
    ses.subStart = now;
    ses.window.clear();
    ses.recent.clear();
    ses.recording.clear();
    ses.hint.clear();
}

void nextStep(double now)
{
    if (!ses.todo.empty())
    {
        ses.todo.erase(ses.todo.begin());
    }
    bump();
    if (ses.todo.empty())
    {
        finish();
        return;
    }
    beginStep(now);
}

bool begin(za::Vector<int> todo, int returnPage)
{
    if (!vrActive() || cls.state != ca_connected)
    {
        Con_Printf("Body Calibration: in a game, with the headset\n");
        return false;
    }
    if (ses.phase == Phase::Capturing)
    {
        return false;
    }
    setPreview(false);
    showBody(false);
    if (key_dest == key_menu)
    {
        menuui::backToGame(HAND_MAIN);
    }
    Cbuf_AddText("-attack\n-offhandattack\n");
    ses.returnPage = returnPage;
    ses.world      = worldGeneration();
    ses.phase      = Phase::Capturing;
    ses.todo       = ZA_MOVE(todo);
    ses.message.clear();
    ses.lastFrame = -1;
    // The ghost faces where the head looks now until the first pose's countdown ends (it took the last session's yaw,
    // world yaw 0 at the first: off to a side, or behind, for the first pose's reading and countdown; the author,
    // 2026-10-10: "it disappears for the first step"). VR Calibration then sets its height step's (setGhostYaw).
    const hands::State& hs = hands::current();
    if (hs.valid)
    {
        ses.yaw = hs.headAngles.y;
    }
    beginStep(realtime);
    bump();
    const int step = currentStep();
    Con_Printf("Body Calibration: %s, %d pose%s from %s\n",
               ses.seated ? "seated" : "standing",
               static_cast<int>(ses.todo.size()),
               ses.todo.size() == 1 ? "" : "s",
               step >= 0 ? steps[step].title : "-");
    return true;
}

[[nodiscard]] za::Vector<int> allSteps(bool seated)
{
    za::Vector<int> v;
    for (int i = seated ? TPose : Stand; i < StepCount; i++)
    {
        v.pushBack(i);
    }
    return v;
}

// Why the pose held isn't the step's (empty: it is), from the averaged frame.
[[nodiscard]] za::String wrongPose(int step, const Raw& r)
{
    // Stand Tall is the first measurement of the height (VR Calibration has no height step before it): its pose is
    // judged at the height held, not the setting's.
    const float                 eyeH     = step == Stand && r.headHeight > 0.5f ? r.headHeight : ses.eyeHeight;
    const Local                 l        = toLocal(r, ses.yaw, eyeH);
    Settings                    now      = current(eyeH);
    const avatar::ShoulderModel m        = modelOf(now);
    const float                 reach    = now.upper + now.fore;
    const char*                 sides[2] = {"left", "right"};
    for (int side = 0; side < 2; side++)
    {
        const glm::vec3 d   = l.wrist[side] - restShoulder(side, m);
        const float     len = glm::length(d);
        const glm::vec3 out{0.f, side == 0 ? 1.f : -1.f, 0.f};
        switch (step)
        {
            case Stand:
                if (za::abs(r.headAngles.x) > 25.f)
                {
                    return "look ahead";
                }
                if (still::degreesBetween(d, {0.f, 0.f, -1.f}) > 30.f || len < 0.7f * reach)
                {
                    return va("%s arm: straight down at your side", sides[side]);
                }
                break;
            case TPose:
                if (still::degreesBetween(d, out) > 30.f || len < 0.6f * reach)
                {
                    return va("%s arm: straight out to the side", sides[side]);
                }
                break;
            case Forward:
                if (still::degreesBetween(d, {1.f, 0.f, 0.f}) > 30.f || len < 0.6f * reach)
                {
                    return va("%s arm: straight out in front", sides[side]);
                }
                break;
            case Up:
                if (still::degreesBetween(d, {0.f, 0.f, 1.f}) > 35.f || len < 0.6f * reach)
                {
                    return va("%s arm: straight up", sides[side]);
                }
                break;
            default:
                break;
        }
    }
    return {};
}

[[nodiscard]] Raw rawOf(const hands::State& s, double now, bool& ok)
{
    Raw r;
    r.t          = now;
    r.head       = s.head;
    r.headAngles = s.headAngles;
    r.headHeight = s.headHeight;
    ok           = true;
    for (int side = 0; side < 2; side++)
    {
        const int       hand = sideHand(side);
        view::EmptyHand e;
        ok              = ok && view::emptyHandPose(s, hand, e);
        r.wrist[side]   = e.wrist;
        r.hand[side]    = glm::mat3{e.forward, e.up, e.back};
        r.grip[side]    = s.gripPos[hand];
        r.gripRot[side] = axesOf(s.gripRot[hand]);
    }
    r.tracked = bodytrack::sample(r.track);
    return r;
}

// The average of frames (positions averaged, axes of the middle one; each tracked joint over the frames that have it,
// by its weight, the weight the mean of all the frames').
[[nodiscard]] Raw average(const za::Vector<Raw>& rs)
{
    Raw         m = rs[rs.size() / 2];
    const float k = 1.f / static_cast<float>(rs.size());
    m.head        = glm::vec3{0.f};
    m.headHeight  = 0.f;
    for (int side = 0; side < 2; side++)
    {
        m.wrist[side] = m.grip[side] = glm::vec3{0.f};
    }
    m.tracked = false;
    m.track   = bodytrack::Sample{};
    glm::vec3 jointSum[bodytrack::CalJointCount]{};
    for (const Raw& r : rs)
    {
        m.head += r.head * k;
        m.headHeight += r.headHeight * k;
        for (int side = 0; side < 2; side++)
        {
            m.wrist[side] += r.wrist[side] * k;
            m.grip[side] += r.grip[side] * k;
        }
        if (r.tracked)
        {
            for (int j = 0; j < bodytrack::CalJointCount; j++)
            {
                jointSum[j] += r.track.pos[j] * r.track.weight[j];
                m.track.weight[j] += r.track.weight[j];
            }
        }
    }
    for (int j = 0; j < bodytrack::CalJointCount; j++)
    {
        if (m.track.weight[j] > 0.f)
        {
            m.track.pos[j] = jointSum[j] / m.track.weight[j];
            m.track.weight[j] *= k;
            m.tracked = true;
        }
    }
    return m;
}

// ---------------------------------------------------------------------------------------------------------------------
// What the player sees: the text and the ghost

// The ghost's arm on `side` for `step` at `t` seconds: the upper arm's and the forearm's directions, and the hand's
// (forward, left, up of the player; the ghost is mirrored).
void ghostArm(int step, int side, float t, glm::vec3& upper, glm::vec3& fore, glm::vec3& hand)
{
    const float     sg = side == 0 ? 1.f : -1.f;
    const glm::vec3 F{1.f, 0.f, 0.f}, L{0.f, 1.f, 0.f}, U{0.f, 0.f, 1.f};
    const auto      rot = [](const glm::vec3& axis, float deg, const glm::vec3& v)
    { return glm::mat3_cast(glm::angleAxis(glm::radians(deg), glm::normalize(axis))) * v; };
    switch (step)
    {
        case Stand:
            // (calibux2: 8 degrees out, a relaxed arm hanging clear of the body model's sides, not against them)
            upper = fore = hand = glm::normalize(-U + 0.14f * sg * L);
            break;
        case TPose:
            upper = fore = hand = sg * L;
            break;
        case Forward:
            upper = fore = hand = F;
            break;
        case Up:
            upper = fore = hand = glm::normalize(U + 0.05f * F);
            break;
        case Circles:
        {
            const float w = glm::two_pi<float>() / 2.6f;
            upper = fore = hand = glm::normalize(F + 0.45f * (za::cos(w * t) * U + za::sin(w * t) * sg * L));
            break;
        }
        case Elbows:
        {
            upper            = -U;
            const float flex = 90.f + 35.f * za::sin(glm::two_pi<float>() * t / 2.2f);
            fore             = rot(U, 30.f * za::sin(glm::two_pi<float>() * t / 3.1f) * sg, rot(-L, flex, -U));
            hand             = fore;
            break;
        }
        default: // Wrists
        {
            upper = -U;
            fore  = F;
            hand  = rot(U,
                        20.f * za::sin(glm::two_pi<float>() * t / 2.7f) * sg,
                        rot(-L, 40.f * za::sin(glm::two_pi<float>() * t / 1.9f), F));
            break;
        }
    }
}

// The ghost's pose for the demonstration figure (vr_caldemo.cpp): each arm exactly as the stickman's (calibux2: from
// the body's own shoulders, at its own bones' lengths), the controller in the hand pointing along it, its top up (or
// ahead, the arm hanging; behind, raised; ahead, out to the side palm down).
[[nodiscard]] caldemo::Pose ghostPose(int step, float t)
{
    caldemo::Pose p;
    p.arms = true;
    for (int side = 0; side < 2; side++)
    {
        const float     sg = side == 0 ? 1.f : -1.f;
        const glm::vec3 shoulder{-0.01f, 0.19f * sg, 1.42f}; // (the first frame's guess: the stickman's)
        glm::vec3       u, f, h;
        ghostArm(step, side, t, u, f, h);
        const glm::vec3 wrist = shoulder + u * 0.29f + f * 0.26f;
        const glm::vec3 ref   = step == TPose         ? glm::vec3{1.f, 0.f, 0.f}
                                : za::abs(h.z) > 0.9f ? glm::vec3{h.z > 0.f ? -1.f : 1.f, 0.f, 0.f}
                                                      : glm::vec3{0.f, 0.f, 1.f};
        p.grip[side]          = wrist + h * 0.08f;
        p.point[side]         = h;
        p.up[side]            = glm::normalize(ref - h * glm::dot(ref, h));
        p.upper[side]         = u;
        p.fore[side]          = f;
    }
    return p;
}

// The ghost facing the player 1.7 m ahead of where `yaw` looks: the demonstration figure (your body holding
// controllers: the author, 2026-12-04), or where it can't be drawn the stickman.
void drawGhost(const hands::State& s, int step, float t, float yaw)
{
    ghostDrawnFrame = host_framecount;
    if (caldemo::show(s, yaw, ghostPose(step, t)))
    {
        return;
    }
    const float     m2u = units::metresToUnits();
    const float     k   = units::eyeHeight() / units::modelEyeHeight;
    const glm::vec3 fwd = hands::forward(glm::vec3{0.f, yaw, 0.f});
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    const glm::vec3 floor{s.head.x, s.head.y, s.head.z - s.headHeight * m2u};
    const glm::vec3 centre = floor + fwd * (1.7f * m2u);
    // A point of the player's own body (forward, left, up; metres of the model) as the ghost facing them shows it: a
    // mirror's image.
    const auto at = [&](const glm::vec3& p)
    { return centre + (-fwd * p.x + left * p.y + glm::vec3{0.f, 0.f, p.z}) * (k * m2u); };
    const glm::vec4 body{0.35f, 0.85f, 1.f, 0.45f}, arm{0.4f, 1.f, 1.f, 0.9f};
    const float     width = 0.012f * m2u;
    const auto      seg   = [&](const glm::vec3& a, const glm::vec3& b, const glm::vec4& c)
    { lines::line(at(a), at(b), width, c, c); };

    const glm::vec3 neck{-0.01f, 0.f, 1.47f}, chest{-0.01f, 0.f, 1.28f}, pelvis{0.f, 0.f, 0.95f}, head{0.02f, 0.f, 1.6f};
    // The head: a ring facing the player.
    for (int i = 0; i < 12; i++)
    {
        const float a0 = glm::two_pi<float>() * static_cast<float>(i) / 12.f,
                    a1 = glm::two_pi<float>() * static_cast<float>(i + 1) / 12.f;
        seg(head + glm::vec3{0.f, 0.1f * za::cos(a0), 0.11f * za::sin(a0)},
            head + glm::vec3{0.f, 0.1f * za::cos(a1), 0.11f * za::sin(a1)},
            body);
    }
    seg(neck, glm::vec3{0.f, 0.f, 1.49f}, body);
    seg(neck, chest, body);
    seg(chest, pelvis, body);
    for (int side = 0; side < 2; side++)
    {
        const float     sg = side == 0 ? 1.f : -1.f;
        const glm::vec3 shoulder{-0.01f, 0.19f * sg, 1.42f}, hip{0.f, 0.09f * sg, 0.92f}, knee{0.01f, 0.09f * sg, 0.5f},
            ankle{-0.02f, 0.09f * sg, 0.08f}, toe{0.13f, 0.09f * sg, 0.02f};
        seg(neck, shoulder, body);
        seg(pelvis, hip, body);
        seg(hip, knee, body);
        seg(knee, ankle, body);
        seg(ankle, toe, body);
        glm::vec3 u, f, h;
        ghostArm(step, side, t, u, f, h);
        const glm::vec3 elbow = shoulder + u * 0.29f, wrist = elbow + f * 0.26f, tip = wrist + h * 0.09f;
        seg(shoulder, elbow, arm);
        seg(elbow, wrist, arm);
        seg(wrist, tip, arm);
    }
}

[[nodiscard]] za::String gold(const char* s)
{
    za::String out;
    for (const char* c = s; *c; c++)
    {
        out += static_cast<char>(*c | 0x80);
    }
    return out;
}

void drawText(const hands::State& s, int step, double now)
{
    int index = 1, total = static_cast<int>(ses.todo.size());
    for (int i = 0; i < StepCount; i++)
    {
        if (ses.data[i].taken && ses.todo.end() == za::find(ses.todo.begin(), ses.todo.end(), i))
        {
            index++;
            total++;
        }
    }
    za::String text = gold("BODY CALIBRATION") + va("  %d of %d\n", index, total);
    text += gold(steps[step].title);
    text += "\n";
    text += steps[step].text;
    text += "\n\n";
    if (ses.gotIt >= 0.0 && now - ses.gotIt < gotItSeconds)
    {
        text += "got it";
    }
    else if (ses.sub == Sub::Read)
    {
        text += "get ready";
    }
    else if (ses.sub == Sub::Countdown)
    {
        text += va("get into the pose: %d", ses.countdown.remaining(now));
    }
    else if (ses.sub == Sub::Wait)
    {
        text += ses.hint.empty() ? za::String("hold still") : ses.hint;
    }
    else
    {
        const double length = steps[step].seconds;
        const double t      = now - ses.subStart;
        const int    bars   = CLAMP(0, static_cast<int>(20.0 * t / length), 20);
        text += za::String(static_cast<za::SizeT>(bars), '=') + za::String(static_cast<za::SizeT>(20 - bars), '.');
        if (!ses.hint.empty())
        {
            text += "\n" + ses.hint;
        }
    }
    text += va("\n%s: stop", input::menuButtonName());
    const float     m2u = units::metresToUnits();
    const float     yaw = setup::viewTextYaw(s); // (smoothed, as VR Calibration's other texts)
    const glm::vec3 fwd = hands::forward(glm::vec3{0.f, yaw, 0.f});
    const glm::vec3 at  = s.head + fwd * (0.9f * m2u) - glm::vec3{0.f, 0.f, caldemo::textDrop(0.18f) * m2u};
    text3d::queueOverlay(text, at, glm::vec3{0.f, yaw, 0.f}, 0.045f);
}

// ---------------------------------------------------------------------------------------------------------------------
// Commands

void start_f()
{
    const bool seated = Cmd_Argc() > 1 ? !q_strcasecmp(Cmd_Argv(1), "seated") : vr_bodycal_seated.value != 0.f;
    Cvar_SetValueQuick(&vr_bodycal_seated, seated ? 1.f : 0.f);
    restart(-1);
}

void step_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_bodycal_step <1..%d>: that pose again (the others kept), then the fit\n", StepCount);
        return;
    }
    redo(atoi(Cmd_Argv(1)) - 1, -1);
}

void print_f()
{
    for (int i = 0; statusLine(i); i++)
    {
        Con_Printf("%s\n", statusLine(i));
    }
    for (int i = 0; i < StepCount; i++)
    {
        Con_Printf("%s\n", stepRow(i));
    }
    const Result& r = result;
    if (r.valid)
    {
        Con_Printf(
            "bodycal: upper %.2f +-%.2f fore %.2f +-%.2f cm; shoulders back %.4f up %.4f out %.4f (+-%.1f %.1f %.1f cm); "
            "raise %.1f +-%.1f swing %.1f +-%.1f; eye %.4f; reach L %.2f R %.2f; eye->shoulder behind %.2f below %.2f "
            "half %.2f; rms %.2f dropped %.3f; wrist off L %.2f (%.2f %.2f %.2f, rms %.2f) R %.2f (%.2f %.2f %.2f, "
            "rms %.2f); iterations %d\n",
            r.upper,
            r.upperSe,
            r.fore,
            r.foreSe,
            r.offset.x,
            r.offset.y,
            r.offset.z,
            r.offsetSe.x,
            r.offsetSe.y,
            r.offsetSe.z,
            r.raise,
            r.raiseSe,
            r.swing,
            r.swingSe,
            r.eyeHeight,
            r.reachSide[0],
            r.reachSide[1],
            r.eyeToShoulder.x,
            r.eyeToShoulder.y,
            r.eyeToShoulder.z,
            r.rms,
            r.dropped,
            r.wristOff[0],
            r.wristOffHand[0].x,
            r.wristOffHand[0].y,
            r.wristOffHand[0].z,
            r.wristRms[0],
            r.wristOff[1],
            r.wristOffHand[1].x,
            r.wristOffHand[1].y,
            r.wristOffHand[1].z,
            r.wristRms[1],
            r.iterations);
        const TrackResult& t = r.track;
        Con_Printf("bodycal track: took upper %.2f fore %.2f width %.2f\n", t.blendUpper, t.blendFore, t.blendWidth);
        Con_Printf(
            "bodycal track: valid %d used %d blend %.2f samples %.0f kept %.3f; upper %.2f (ours %.2f) fore %.2f (ours "
            "%.2f, to the tracked wrist %.2f); apart %.2f (ours %.2f, %+.2f in the same poses); torso %.2f; legs %.2f "
            "%.2f; wrist off L %.2f %.2f %.2f R %.2f %.2f %.2f cm (fwd left up)\n",
            t.valid,
            t.used,
            t.blend,
            t.samples,
            t.kept,
            t.upper,
            t.upperFit,
            t.fore,
            t.foreFit,
            t.foreReal,
            t.width,
            t.widthFit,
            t.widthDiff,
            t.torso,
            t.leg[0],
            t.leg[1],
            t.wristOff[0].x,
            t.wristOff[0].y,
            t.wristOff[0].z,
            t.wristOff[1].x,
            t.wristOff[1].y,
            t.wristOff[1].z);
        for (int i = 0; i < StepCount; i++)
        {
            const StepQuality& q = r.quality[i];
            Con_Printf("bodycal step %s grade %d value %.2f kept %.3f coverage %.1f %s\n",
                       steps[i].name,
                       q.grade,
                       q.value,
                       q.kept,
                       q.coverage,
                       q.note.cStr());
        }
    }
}

void refit_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_bodycal_refit <file>: fits a saved session (bodycal/<date>.txt) again, the result to Apply\n");
        return;
    }
    if (ses.phase == Phase::Capturing)
    {
        return;
    }
    za::String error;
    if (!loadSession(Cmd_Argv(1), error))
    {
        Con_Printf("Body Calibration: %s\n", error.cStr());
        return;
    }
    setPreview(false);
    analyse();
    applied   = false;
    ses.phase = result.valid ? Phase::Result : Phase::Idle;
    bump();
    print_f();
}

void apply_f()
{
    apply();
}

void cancel_f()
{
    cancel();
}

// The command shares its name with the cvar it undoes from, and a command is run before a cvar is set: the saved
// config's `vr_bodycal_undo "..."` line comes here, and sets the cvar (it was lost at every start before).
void undo_f()
{
    if (Cmd_Argc() >= 2)
    {
        Cvar_SetQuick(&vr_bodycal_undo, Cmd_Argv(1));
        return;
    }
    undo();
}

// vr_bodycal_debug: each empty hand's wrist (tracking metres from the head, as vr_mock_hand takes them) and the drawn
// hand's, and the chest frame's view of both wrists.
bool debugNext = false;
void debug_f()
{
    debugNext = true;
}

// vr_bodycal_history: Previous Calibrations, newest first (1..); vr_bodycal_revert <n>: back to the n-th.
void history_f()
{
    const int n = historyCount();
    Con_Printf("Body Calibration: now applied %s; %d previous\n", history.currentMade.cStr(), n);
    for (int i = 0; i < n; i++)
    {
        const HistoryEntry& e = history.entries[history.entries.size() - 1 - static_cast<za::SizeT>(i)];
        Con_Printf("%d: %s (replaced %s): %s\n", i + 1, historyRow(i), e.replaced.cStr(), e.settings.cStr());
    }
}

void revert_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_bodycal_revert <n> (vr_bodycal_history lists them, 1 the newest)\n");
        return;
    }
    revert(Q_atoi(Cmd_Argv(1)) - 1);
}

// The menu's texts, valid until the same function's next call (the menu draws them at once).
struct BodycalReadouts
{
    za::String stepHelp;
    za::String measured[4]; // measuredLine's
    za::String historyRows[HISTORY_MAX];
    za::String historyHelp;
    auto       members()
    {
        return qvr::mem::list(stepHelp, measured, historyRows, historyHelp);
    }
};
mem::Scratch<BodycalReadouts> readouts{"bodycal readouts"};

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

void init()
{
    Cmd_AddCommand("vr_bodycal", start_f);
    Cmd_AddCommand("vr_bodycal_step", step_f);
    Cmd_AddCommand("vr_bodycal_refit", refit_f);
    Cmd_AddCommand("vr_bodycal_print", print_f);
    Cmd_AddCommand("vr_bodycal_apply", apply_f);
    Cmd_AddCommand("vr_bodycal_cancel", cancel_f);
    Cmd_AddCommand("vr_bodycal_undo", undo_f);
    Cmd_AddCommand("vr_bodycal_debug", debug_f);
    Cmd_AddCommand("vr_bodycal_history", history_f);
    Cmd_AddCommand("vr_bodycal_revert", revert_f);
}

Phase phase()
{
    return ses.phase;
}

bool start(int returnPage)
{
    ses.seated = vr_bodycal_seated.value != 0.f;
    za::Vector<int> todo;
    for (int i : allSteps(ses.seated))
    {
        if (!ses.data[i].taken)
        {
            todo.pushBack(i);
        }
    }
    if (todo.empty())
    {
        return restart(returnPage);
    }
    if (ses.eyeHeight <= 0.f)
    {
        ses.eyeHeight = units::eyeHeight();
    }
    return begin(todo, returnPage);
}

bool restart(int returnPage)
{
    if (ses.phase == Phase::Capturing)
    {
        return false;
    }
    setPreview(false);
    const bool seated = vr_bodycal_seated.value != 0.f;
    for (StepData& d : ses.data)
    {
        d = StepData{};
    }
    ses.seated        = seated;
    ses.eyeHeight     = units::eyeHeight();
    heightBeforeStand = za::String{}; // a new run
    result            = Result{};
    return begin(allSteps(seated), returnPage);
}

bool redo(int step, int returnPage)
{
    if (step < 0 || step >= StepCount || (ses.seated && step == Stand))
    {
        return false;
    }
    setPreview(false);
    if (ses.eyeHeight <= 0.f)
    {
        ses.eyeHeight = units::eyeHeight();
    }
    return begin({step}, returnPage);
}

void apply()
{
    if (ses.phase != Phase::Result || !result.valid || !result.trusted)
    {
        return;
    }
    setPreview(false);
    za::Vector<Setting> list = candidate();
    // The Height as it was before Stand Tall set it at its capture, for Undo and the history (put back for the
    // snapshots only: the list's write below sets the new one again in the same frame). A seated result has no height
    // of its own (Stand Tall taken standing, the rest continued seated): the one Stand Tall set goes in its list.
    if (!heightBeforeStand.empty())
    {
        if (result.seated)
        {
            list.pushBack({&vr_height_calibration, vr_height_calibration.string});
        }
        Cvar_SetQuick(&vr_height_calibration, heightBeforeStand.cStr());
        heightBeforeStand = za::String{};
    }
    const za::String before = historyText();
    saveUndo(snapshot(list));
    write(list);
    recordChange(before); // (Previous Calibrations)
    applied   = true;
    ses.phase = Phase::Idle;
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
    Con_Printf("Body Calibration: applied (upper arm %.1f cm, forearm %.1f cm)\n", result.upper, result.fore);
    bump();
    // Saved at once: the config was written only when the game quit, so a game ended otherwise (stopped from the
    // debugger, killed) lost it (the author's calibration of 29 September, 00:41).
    saveConfigNow();
}

void endPreview()
{
    setPreview(false);
}

void stop()
{
    if (ses.phase == Phase::Capturing)
    {
        stopCapture("stopped: Continue takes the rest");
    }
}

void cancel()
{
    if (ses.phase != Phase::Result)
    {
        return;
    }
    setPreview(false);
    ses.phase    = Phase::Idle;
    result.valid = false;
    bump();
}

bool trusted()
{
    return result.valid && result.trusted;
}

bool canUndo()
{
    return vr_bodycal_undo.string[0] != 0 && ses.phase != Phase::Capturing;
}

void undo()
{
    if (!canUndo())
    {
        return;
    }
    setPreview(false);
    const za::String before = historyText();
    files::forPieces(vr_bodycal_undo.string,
                     ';',
                     [](za::StringView item)
    {
        files::Words w{item};
        za::String   name, value;
        if (w >> name >> value)
        {
            Cvar_Set(name.cStr(), value.cStr());
        }
    });
    Cvar_SetQuick(&vr_bodycal_undo, "");
    recordChange(before); // (Previous Calibrations: the undone ones go in the list)
    applied = false;
    Con_Printf("Body Calibration: the settings from before it are back\n");
    bump();
    saveConfigNow();
}

int historyCount()
{
    loadHistory();
    return static_cast<int>(history.entries.size());
}

const char* historyRow(int i)
{
    if (i < 0 || i >= historyCount() || i >= HISTORY_MAX)
    {
        return "";
    }
    const HistoryEntry& e     = history.entries[history.entries.size() - 1 - static_cast<za::SizeT>(i)];
    const float         upper = historyValue(e.settings, "vr_bodycal_upper_arm");
    const float         fore  = historyValue(e.settings, "vr_bodycal_forearm");
    const float         eyes  = historyValue(e.settings, "vr_height_calibration");
    const za::String    when  = sameText(e.made, "-") ? "before " + stampShown(e.replaced) : stampShown(e.made);
    const za::String    arms  = upper > 0.f && fore > 0.f ? za::String(va("arms %.1f + %.1f cm", upper, fore))
                                                          : za::String("default arms");
    za::String&         out   = readouts.historyRows[i];
    out                       = "Revert: " + when + ", " + arms + za::String(va(", eyes %.2f m", eyes));
    return out.cStr();
}

const char* historyHelp(int i)
{
    if (i < 0 || i >= historyCount())
    {
        return "";
    }
    const HistoryEntry& e   = history.entries[history.entries.size() - 1 - static_cast<za::SizeT>(i)];
    const auto          v   = [&](const char* name) { return historyValue(e.settings, name); };
    za::String&         out = readouts.historyHelp;
    out                     = za::String(
        va("Applied %s, replaced %s. Upper arm %.1f cm, forearm %.1f cm, shoulders back %.3f up %.3f out "
           "%.3f m, rise %.0f swing %.0f deg; tweaks %+.1f %+.1f cm. Revert sets them again (the settings "
           "now go into this list; Undo takes it back).",
           sameText(e.made, "-") ? "(not known)" : stampShown(e.made).cStr(),
           stampShown(e.replaced).cStr(),
           v("vr_bodycal_upper_arm"),
           v("vr_bodycal_forearm"),
           v("vr_bodycal_shoulders_back"),
           v("vr_bodycal_shoulders_up"),
           v("vr_bodycal_shoulders_out"),
           v("vr_bodycal_shoulder_rise"),
           v("vr_bodycal_shoulder_swing"),
           v("vr_body_tweak_upper_arm"),
           v("vr_body_tweak_forearm")));
    return out.cStr();
}

void revert(int i)
{
    if (ses.phase == Phase::Capturing || i < 0 || i >= historyCount())
    {
        return;
    }
    setPreview(false);
    const za::String    target = history.entries[history.entries.size() - 1 - static_cast<za::SizeT>(i)].settings;
    const za::String    before = historyText();
    za::Vector<Setting> was;
    for (cvar_t* c : historyCvars)
    {
        was.pushBack({c, c->string});
    }
    saveUndo(was); // Undo: back to the settings before the revert
    writeHistorySettings(target);
    recordChange(before);
    applied = false;
    qvr::menuui::uiSound(qvr::menuui::UiSound::Select);
    Con_Printf("Body Calibration: reverted to %s (upper arm %s cm, forearm %s cm)\n",
               history.currentMade.cStr(),
               vr_bodycal_upper_arm.string,
               vr_bodycal_forearm.string);
    bump();
    saveConfigNow();
}

bool partial()
{
    int taken = 0, all = 0;
    for (int i : allSteps(ses.seated))
    {
        all++;
        taken += ses.data[i].taken ? 1 : 0;
    }
    return taken > 0 && taken < all && ses.phase == Phase::Idle;
}

bool showingNew()
{
    return showNew;
}

void switchShown()
{
    showNew = !showNew;
    bump();
}

int version()
{
    return versionCounter;
}

const char* statusLine(int i)
{
    int        n   = 0;
    const auto add = [&](const za::String& s)
    {
        if (n < 24)
        {
            lineBuf[n++] = s;
        }
    };
    if (ses.phase == Phase::Capturing)
    {
        const int step = currentStep();
        add(va("Calibrating: %s", step >= 0 ? steps[step].title : "-"));
    }
    else if (result.valid && (ses.phase == Phase::Result || applied))
    {
        const Result& r = result;
        if (!applied && !r.trusted)
        {
            add(va("The poses disagree (%.1f cm):", r.rms));
            add("redo those marked REDO below");
        }
        add(applied ? va("Applied (%s):", r.when.cStr()) : za::String("Measured:        now     new"));
        if (!r.seated)
        {
            add(va("Eye height    %6.2f  %6.2f m ", r.eyeHeightNow, r.eyeHeight));
        }
        add(va("Upper arm     %6.1f  %6.1f cm", r.upperNow, r.upper));
        add(va("Forearm       %6.1f  %6.1f cm", r.foreNow, r.fore));
        add(va("Reach         %6.1f  %6.1f cm", r.upperNow + r.foreNow, r.upper + r.fore));
        add(va("Shoulders:                     "));
        add(va(" below eyes   %6.1f  %6.1f cm", r.eyeToShoulderNow.y, r.eyeToShoulder.y));
        add(va(" behind eyes  %6.1f  %6.1f cm", r.eyeToShoulderNow.x, r.eyeToShoulder.x));
        add(va(" apart        %6.1f  %6.1f cm", 2.f * r.eyeToShoulderNow.z, 2.f * r.eyeToShoulder.z));
        add(va(" rise, swing %3.0f/%-3.0f %3.0f/%-3.0f deg", r.raiseNow, r.swingNow, r.raise, r.swing));
        add(va("Left, right reach %.1f, %.1f cm", r.reachSide[0], r.reachSide[1]));
        if (r.wristValid[0] && r.wristValid[1])
        {
            add(va("Drawn wrists %.1f, %.1f cm off", r.wristOff[0], r.wristOff[1]));
        }
        add(va("Fit: %.1f cm, %.0f%% of samples dropped", r.rms, 100.f * r.dropped));
        if (const TrackResult& t = r.track; t.valid)
        {
            const bool partly = t.used && za::min(t.blendUpper, za::min(t.blendFore, t.blendWidth)) < t.blend - 0.01f;
            add(!t.used  ? za::String(vr_bodycal_track.value != 0.f ? "Body tracking: too far off ours, not used"
                                                                    : "Body tracking: measured, not used")
                : partly ? za::String(va("Body tracking: up to %.0f%% (some off ours)", 100.f * t.blend))
                         : za::String(va("Body tracking: %.0f%% blended in", 100.f * t.blend)));
            add(va(" arms %.1f + %.1f, apart %.1f cm", t.upper, t.fore, t.width));
            add(va(" torso %.1f cm, wrists %.1f, %.1f cm off",
                   t.torso,
                   glm::length(t.wristOff[0]),
                   glm::length(t.wristOff[1])));
        }
        if (!applied)
        {
            add(va("Old arms reached %.1f cm stretched", (r.upperNow + r.foreNow) * r.stretchNow));
            // Apply keeps the tweaks once calibrated (the preview has them), and sets them to 0 the first time.
            const bool cal = previewOn ? calibratedBefore : calibrated();
            if (previewOn ? tweakedBefore : tweaked())
            {
                add(cal ? "Your tweaks stay on top (Arms page)" : "Apply sets your tweaks to 0");
            }
        }
    }
    else if (!ses.message.empty())
    {
        add("Stopped: " + ses.message);
    }
    return i >= 0 && i < n ? lineBuf[i].cStr() : nullptr;
}

int stepCount()
{
    return StepCount;
}

bool stepUsed(int i)
{
    return i >= 0 && i < StepCount && !(i == Stand && vr_bodycal_seated.value != 0.f);
}

const char* stepRow(int i)
{
    if (i < 0 || i >= StepCount)
    {
        return "";
    }
    const StepQuality& q = result.quality[i];
    za::String         state;
    if (!ses.data[i].taken)
    {
        state = "not taken";
    }
    else if (!result.valid)
    {
        state = "taken";
    }
    else
    {
        const char* grade = q.grade == Good ? "good" : q.grade == Fair ? "fair" : q.grade == Redo ? "REDO" : "";
        state             = va("%.1f cm %s", q.value, grade);
    }
    rowBuf[i] = va("Redo %d %-13s %s", i + 1, steps[i].title, state.cStr());
    return rowBuf[i].cStr();
}

const char* stepHelp(int i)
{
    if (i < 0 || i >= StepCount)
    {
        return "";
    }
    const StepQuality& q   = result.quality[i];
    za::String&        buf = readouts.stepHelp;
    buf = za::String(steps[i].help) + (q.note.empty() ? "" : za::String(" Last time: ") + q.note + ".") +
          " Takes this pose again; the others are kept.";
    return buf.cStr();
}

void setGhostYaw(float yaw)
{
    if (ses.phase == Phase::Capturing && ses.sub != Sub::Wait && ses.sub != Sub::Record)
    {
        ses.yaw = yaw;
    }
}

int ghostFrame()
{
    return ghostDrawnFrame;
}

int demoSteps()
{
    return StepCount;
}

bool demoPose(int step, float t, caldemo::Pose& out)
{
    if (step < 0 || step >= StepCount)
    {
        return false;
    }
    out = ghostPose(step, t);
    return true;
}

void drawStandingGhost(float yaw)
{
    const hands::State& s = hands::current();
    if (s.valid)
    {
        drawGhost(s, Stand, 0.f, yaw);
    }
}

void frame()
{
    migrate(); // round 21's arm settings typed in the console (a config's were moved after it ran)

    // The preview: the result's values on the body shown in front, while its page is open.
    const bool pageOpen = key_dest == key_menu && ses.returnPage >= 0 && menu::currentPage() == ses.returnPage;
    setPreview(ses.phase == Phase::Result && pageOpen && showNew);
    showBody(ses.phase == Phase::Result && pageOpen && vr_bodycal_preview.value > 0.f);

    if (ses.phase != Phase::Capturing)
    {
        return;
    }
    if (key_dest == key_menu || ses.world != worldGeneration() || cls.state != ca_connected || cl.intermission ||
        !vrActive() || cl.stats[STAT_HEALTH] <= 0)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
        stopCapture("stopped (the menu, the map or the game changed): Continue takes the rest");
        return;
    }
    const hands::State& s    = hands::current();
    int                 step = currentStep();
    if (!s.valid || step < 0)
    {
        return;
    }
    const double now = realtime;
    if (ses.sub == Sub::Read)
    {
        const bool first = ses.todo.size() == static_cast<za::SizeT>(StepCount) ||
                           (ses.seated && ses.todo.size() == static_cast<za::SizeT>(StepCount - 1));
        if (now - ses.subStart >= (first ? firstReadSeconds : readSeconds))
        {
            ses.sub      = Sub::Countdown;
            ses.subStart = now;
            ses.countdown.start(now);
        }
    }
    else if (ses.sub == Sub::Countdown)
    {
        if (ses.countdown.update(now))
        {
            ses.sub      = steps[step].kind == BodycalKind::Static ? Sub::Wait : Sub::Record;
            ses.subStart = now;
            ses.yaw      = s.headAngles.y; // the body faces where the head looks now ("look ahead")
            ses.window.clear();
            ses.recent.clear();
            ses.recording.clear();
            ses.hint.clear();
        }
    }
    else if (ses.sub == Sub::Wait && now - ses.subStart > giveUpSeconds)
    {
        qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
        Con_Printf("Body Calibration: %s not taken (%s)\n", steps[step].title, ses.hint.cStr());
        nextStep(now);
        // The next pose's text and ghost this frame too (the ghost skipped a frame: VR Calibration's stickman, the
        // author, 2026-10-10: never gone from its first showing to the end).
        step = currentStep();
        if (ses.phase != Phase::Capturing || step < 0)
        {
            return;
        }
    }
    drawText(s, step, now);
    drawGhost(s, step, static_cast<float>(now - ses.subStart), ses.yaw);
}

void viewFrame(const hands::State& s)
{
    if (debugNext)
    {
        debugNext      = false;
        bool        ok = false;
        const Raw   r  = rawOf(s, realtime, ok);
        const Local l  = toLocal(r, s.headAngles.y, units::eyeHeight());
        for (int side = 0; side < 2; side++)
        {
            const glm::vec3 d = (r.wrist[side] - s.head) / units::metresToUnits();
            glm::vec3       hf, hr, hu;
            hands::angleVectors(glm::vec3{0.f, s.headAngles.y, 0.f}, hf, hr, hu);
            Con_Printf(
                "bodycal debug %s: empty wrist (from the head: fwd %.4f left %.4f up %.4f) chest-local %.4f %.4f %.4f; "
                "grip chest-local %.4f %.4f %.4f; jointed %d\n",
                side == 0 ? "L" : "R",
                glm::dot(d, hf),
                -glm::dot(d, hr),
                d.z,
                l.wrist[side].x,
                l.wrist[side].y,
                l.wrist[side].z,
                l.grip[side].x,
                l.grip[side].y,
                l.grip[side].z,
                ok ? 1 : 0);
        }
    }

    if (ses.phase != Phase::Capturing || host_framecount == ses.lastFrame)
    {
        return;
    }
    ses.lastFrame  = host_framecount;
    const int step = currentStep();
    if (step < 0 || (ses.sub != Sub::Wait && ses.sub != Sub::Record))
    {
        return;
    }
    const double now = realtime;
    bool         ok  = false;
    const Raw    r   = rawOf(s, now, ok);
    if (!ok)
    {
        return;
    }

    if (ses.sub == Sub::Record)
    {
        ses.recording.pushBack(r);
        const double t      = now - ses.subStart;
        const double length = steps[step].seconds;
        if (t < length)
        {
            return;
        }
        // Enough of the move? (Checked twice a second past its length.)
        if (static_cast<int>(t * 2.0) == static_cast<int>((t - host_frametime) * 2.0) && t < length + extraSeconds)
        {
            return;
        }
        StepData d;
        d.taken             = true;
        d.yaw               = ses.yaw;
        d.raw               = ses.recording;
        const Settings now0 = current(ses.eyeHeight);
        const float    cov  = coverage(step, localsOf(d, ses.eyeHeight), modelOf(now0));
        if (cov < coverageNeeded(step) && t < length + extraSeconds)
        {
            ses.hint = step == Circles  ? "bigger circles"
                       : step == Elbows ? "wave the forearms further"
                                        : "bend the wrists further";
            return;
        }
        ses.data[step] = ZA_MOVE(d);
        ses.gotIt      = now;
        S_LocalSound(cov >= coverageNeeded(step) ? "weapons/pkup.wav" : "misc/menu3.wav");
        Con_Printf("Body Calibration: %s recorded, %d frames, coverage %.1f (%.1f needed)\n",
                   steps[step].title,
                   static_cast<int>(ses.data[step].raw.size()),
                   cov,
                   coverageNeeded(step));
        nextStep(now);
        return;
    }

    // Wait: the pose held still.
    const float m2u = units::metresToUnits();
    ses.window.tolerance(0, stillHeadCm * 0.01f * m2u);
    ses.window.tolerance(1, stillWristCm * 0.01f * m2u);
    ses.window.tolerance(2, stillWristCm * 0.01f * m2u);
    const glm::vec3 channels[] = {r.head, r.wrist[0], r.wrist[1], hands::forward(glm::vec3{0.f, r.headAngles.y, 0.f})};
    ses.window.add(now, channels, stillSeconds + 0.25);
    ses.recent.pushBack(r);
    while (!ses.recent.empty() && now - ses.recent.front().t > stillSeconds + 1e-3)
    {
        ses.recent.erase(ses.recent.begin());
    }
    za::Vector<glm::vec3> mean;
    const bool            still = ses.window.still(now, stillSeconds, mean);
    if (!still)
    {
        if (now - ses.subStart > hintAfter)
        {
            ses.hint = "hold still";
        }
        return;
    }
    Raw capture = average(ses.recent);
    // The body faces where the head looked while held (averaged).
    const glm::vec3 look   = mean[3];
    ses.yaw                = glm::degrees(za::atan2(look.y, look.x));
    const za::String wrong = wrongPose(step, capture);
    if (!wrong.empty())
    {
        if (now - ses.subStart > hintAfter)
        {
            ses.hint = wrong;
        }
        return;
    }
    StepData& d = ses.data[step];
    d           = StepData{};
    d.taken     = true;
    d.yaw       = ses.yaw;
    d.raw.pushBack(capture);
    if (step == Stand)
    {
        ses.eyeHeight = capture.headHeight; // the chest frames of the steps after it
        // Standing, the Height at once (the author's call, round 22): kept whatever happens to the steps after it
        // (poses that don't agree, Cancel, a skip or a stop), as VR Calibration's separate height step set it; an
        // applied result sets it again. It also restarts the learnt standing height (vr_hands.cpp senseLean).
        if (!ses.seated && capture.headHeight >= 0.8f && capture.headHeight <= 2.4f)
        {
            if (heightBeforeStand.empty())
            {
                heightBeforeStand = vr_height_calibration.string; // once a run (a redo keeps the first)
            }
            Cvar_SetValueQuick(&vr_height_calibration, capture.headHeight);
            Con_Printf("Body Calibration: height set: your eyes at %.2f m (Stand Tall)\n", capture.headHeight);
        }
    }
    ses.gotIt = now;
    qvr::menuui::uiSound(qvr::menuui::UiSound::Pickup);
    Con_Printf("Body Calibration: %s taken\n", steps[step].title);
    nextStep(now);
}

// ---------------------------------------------------------------------------------------------------------------------
// The arms' settings: the measurements with the tweaks on top

namespace
{

// The default body's shoulders, uncalibrated: metres from the model's joints (back, up, out; round 21 shipped them 4 cm
// forward, vr_defaults.cfg), degrees of rise and swing (the compiled defaults before the split).
constexpr float defaultRise  = 25.f;
constexpr float defaultSwing = 20.f;

// A measured shoulder place (vr_bodycal_shoulders_*, metres from the model's) past this either way is no measurement
// (the fit's lie within a few cm): the default body's is used for it. His config had vr_bodycal_shoulders_back 10, the
// shoulders 10 m behind him: in the headset only the hands were drawn, the arms, torso and wrist gadget far behind
// (ROUND28 "vrarms").
constexpr float measuredShoulderLimit = 0.25f;
// The shoulders' place with the tweaks on top, at most this either way (multiplayer sends it within 0.5 m).
constexpr float shoulderOffsetLimit = 0.5f;

[[nodiscard]] bool measuredShoulderOk(float v)
{
    return za::fabs(v) <= measuredShoulderLimit; // (NaN: not)
}

// The measured shoulder place, a value past measuredShoulderLimit replaced by the default body's.
[[nodiscard]] glm::vec3 measuredShoulders()
{
    const float m[3]{vr_bodycal_shoulders_back.value, vr_bodycal_shoulders_up.value, vr_bodycal_shoulders_out.value};
    glm::vec3   out;
    for (int c = 0; c < 3; c++)
    {
        out[c] = measuredShoulderOk(m[c]) ? m[c] : defaultShoulders[c];
    }
    return out;
}

// The measured place last warned about (a console line once each time it goes out of range).
// seat-shared: the warning is about the config's settings (one for the whole game), not a seat's
glm::vec3 warnedShoulders{0.f};

void warnMeasuredShoulders()
{
    const glm::vec3 m{vr_bodycal_shoulders_back.value, vr_bodycal_shoulders_up.value, vr_bodycal_shoulders_out.value};
    if ((measuredShoulderOk(m.x) && measuredShoulderOk(m.y) && measuredShoulderOk(m.z)) ||
        ZA_MEMCMP(&m, &warnedShoulders, sizeof(m)) == 0) // (as bytes: "nan" is never equal)
    {
        return;
    }
    warnedShoulders = m;
    Con_Printf(
        "Body: the measured shoulders (vr_bodycal_shoulders_back %g, _up %g, _out %g) are past %g m: the default "
        "body's used there. Calibrate the body again to measure them.\n",
        static_cast<double>(m.x),
        static_cast<double>(m.y),
        static_cast<double>(m.z),
        static_cast<double>(measuredShoulderLimit));
}

// Round 21's settings, their measurements and their tweaks, in the same order: the upper arm, the forearm, the
// shoulders' back, up and out, their rise and their swing.
struct Split
{
    cvar_t* old;
    cvar_t* measured;
    cvar_t* tweak;
};
// (Addresses of the cvars: made at compile time.)
constexpr za::Array<Split, 7>            splitList{{
    {&vr_body_upper_arm, &vr_bodycal_upper_arm, &vr_body_tweak_upper_arm},
    {&vr_body_forearm, &vr_bodycal_forearm, &vr_body_tweak_forearm},
    {&vr_body_shoulders_back, &vr_bodycal_shoulders_back, &vr_body_tweak_shoulders_back},
    {&vr_body_shoulders_up, &vr_bodycal_shoulders_up, &vr_body_tweak_shoulders_up},
    {&vr_body_shoulders_out, &vr_bodycal_shoulders_out, &vr_body_tweak_shoulders_out},
    {&vr_body_shoulder_up, &vr_bodycal_shoulder_rise, &vr_body_tweak_shoulder_rise},
    {&vr_body_shoulder_forward, &vr_bodycal_shoulder_swing, &vr_body_tweak_shoulder_swing},
}};
[[nodiscard]] const za::Array<Split, 7>& splits()
{
    return splitList;
}

// The default body's value of each (the shoulders'), under the tweak when uncalibrated.
[[nodiscard]] float defaultOf(int i)
{
    const float d[7]{0.f, 0.f, defaultShoulders.x, defaultShoulders.y, defaultShoulders.z, defaultRise, defaultSwing};
    return d[i];
}

[[nodiscard]] za::String number(float v)
{
    return va("%.6g", v);
}

// A round 21 shoulder place (vr_body_shoulders_*, metres): past shoulderOffsetLimit it can only have been typed in
// centimetres (10: 0.1 m; vrarms2, his vr_bodycal_shoulders_back 10), so it is read as those; then at most the limit.
[[nodiscard]] float oldShoulderMetres(float v)
{
    const float m = za::fabs(v) > shoulderOffsetLimit ? v * 0.01f : v;
    return CLAMP(-shoulderOffsetLimit, m, shoulderOffsetLimit);
}

// Round 21's values (`old`, NaN: not given) as measurements and tweaks with the same look: a length set is measured.
// The shoulders' values are measured only from round 21's Apply, which wrote every one of them, the lengths among them
// (a config's lines, both lengths given); one given alone (typed, or an old menu row's) is where the shoulders are to
// be: a tweak on what is there now (the measurement kept, or the default body), the sum within the limits. `measured`
// and `tweak` come in as the settings are and go out changed where `old` gives a value.
void split(const float (&old)[7], float (&measured)[7], float (&tweak)[7])
{
    const bool applied = !ZA_ISNAN(old[0]) && !ZA_ISNAN(old[1]) && old[0] > 0.f && old[1] > 0.f;
    for (int i = 0; i < 2; i++)
    {
        if (!ZA_ISNAN(old[i]))
        {
            measured[i] = za::max(0.f, old[i]);
            tweak[i]    = 0.f;
        }
    }
    const bool cal = measured[0] > 0.f && measured[1] > 0.f;
    for (int i = 2; i < 7; i++)
    {
        if (ZA_ISNAN(old[i]))
        {
            continue;
        }
        const bool  place = i <= 4;
        const float v     = place ? oldShoulderMetres(old[i]) : old[i];
        if (applied)
        {
            measured[i] = place ? CLAMP(-measuredShoulderLimit, v, measuredShoulderLimit) : v;
            tweak[i]    = 0.f;
            continue;
        }
        // The base under the tweak, as shoulderOffset and shoulderRise/Swing take it.
        const float base = cal && (!place || measuredShoulderOk(measured[i])) ? measured[i] : defaultOf(i);
        tweak[i]         = v - base;
    }
}

} // namespace

bool calibrated()
{
    return vr_bodycal_upper_arm.value > 0.f && vr_bodycal_forearm.value > 0.f;
}

namespace
{

// A bone's measured length as the setting has it (flat-screen play or not: the Arms page's text).
[[nodiscard]] float settingArmCm(int bone)
{
    const float v = bone == 0 ? vr_bodycal_upper_arm.value : vr_bodycal_forearm.value;
    return v > 0.f ? CLAMP(10.f, v, 60.f) : 0.f;
}

} // namespace

float measuredArmCm(int bone)
{
    return flatDefaults() ? 0.f : settingArmCm(bone);
}

float armTweakCm(int bone)
{
    if (flatDefaults())
    {
        return 0.f;
    }
    return bone == 0 ? vr_body_tweak_upper_arm.value : vr_body_tweak_forearm.value;
}

glm::vec3 shoulderOffset()
{
    if (flatDefaults())
    {
        return defaultShoulders;
    }
    const glm::vec3 base = posedCalibrated() ? measuredShoulders() : defaultShoulders;
    const glm::vec3 sum  = base + glm::vec3{vr_body_tweak_shoulders_back.value,
                                            vr_body_tweak_shoulders_up.value,
                                            vr_body_tweak_shoulders_out.value};
    return glm::clamp(sum, glm::vec3{-shoulderOffsetLimit}, glm::vec3{shoulderOffsetLimit});
}

float shoulderRise()
{
    if (flatDefaults())
    {
        return defaultRise;
    }
    return (posedCalibrated() ? vr_bodycal_shoulder_rise.value : defaultRise) + vr_body_tweak_shoulder_rise.value;
}

Arms ownArms()
{
    Arms a;
    a.measuredCm[0]  = measuredArmCm(0);
    a.measuredCm[1]  = measuredArmCm(1);
    a.tweakCm[0]     = armTweakCm(0);
    a.tweakCm[1]     = armTweakCm(1);
    a.shoulderOffset = shoulderOffset();
    a.rise           = shoulderRise();
    a.swing          = shoulderSwing();
    return a;
}

Arms defaultArms()
{
    Arms a;
    a.shoulderOffset = defaultShoulders;
    a.rise           = defaultRise;
    a.swing          = defaultSwing;
    return a;
}

float shoulderSwing()
{
    if (flatDefaults())
    {
        return defaultSwing;
    }
    return (posedCalibrated() ? vr_bodycal_shoulder_swing.value : defaultSwing) + vr_body_tweak_shoulder_swing.value;
}

bool tweaked()
{
    for (const Split& sp : splits())
    {
        if (sp.tweak->value != 0.f)
        {
            return true;
        }
    }
    return false;
}

void resetTweaks()
{
    for (const Split& sp : splits())
    {
        Cvar_SetQuick(sp.tweak, "0");
    }
    Con_Printf("Body: the arm and shoulder tweaks are 0 (%s)\n", calibrated() ? "as measured" : "the default body");
    bump();
    saveConfigNow();
}

const char* measuredLine(int i)
{
    za::String(&lines)[4] = readouts.measured;
    int n                 = 0;
    if (!calibrated())
    {
        lines[n++] = "Not calibrated: the tweaks below";
        lines[n++] = "go on the default body's arms.";
    }
    else
    {
        lines[n++]             = va("Measured: upper arm %.1f cm,", settingArmCm(0));
        lines[n++]             = va("forearm %.1f cm; shoulders (m)", settingArmCm(1));
        const bool shouldersOk = measuredShoulderOk(vr_bodycal_shoulders_back.value) &&
                                 measuredShoulderOk(vr_bodycal_shoulders_up.value) &&
                                 measuredShoulderOk(vr_bodycal_shoulders_out.value);
        lines[n++] = va(shouldersOk ? "%.3f back, %.3f up, %.3f out;" : "%.2f back, %.2f up, %.2f out: unused;",
                        vr_bodycal_shoulders_back.value,
                        vr_bodycal_shoulders_up.value,
                        vr_bodycal_shoulders_out.value);
        lines[n++] = va("rise %.0f, swing %.0f deg. Tweaks add on.",
                        vr_bodycal_shoulder_rise.value,
                        vr_bodycal_shoulder_swing.value);
    }
    return i >= 0 && i < n ? lines[i].cStr() : nullptr;
}

void migrate()
{
    warnMeasuredShoulders(); // (each frame and at the config's load, as the round 21 settings below)
    bool  any = false;
    float old[7], measured[7], tweak[7];
    for (int i = 0; i < 7; i++)
    {
        const Split& sp = splits()[i];
        any             = any || sp.old->string[0] != 0;
        old[i]          = sp.old->string[0] != 0 ? static_cast<float>(atof(sp.old->string)) : ZA_FLOAT_NAN;
        measured[i]     = sp.measured->value;
        tweak[i]        = sp.tweak->value;
    }
    if (!any)
    {
        return;
    }
    split(old, measured, tweak);
    for (int i = 0; i < 7; i++)
    {
        const Split& sp = splits()[i];
        if (!ZA_ISNAN(old[i]))
        {
            Con_DPrintf("VR: %s %s is now %s %s, %s %s\n",
                        sp.old->name,
                        sp.old->string,
                        sp.measured->name,
                        number(measured[i]).cStr(),
                        sp.tweak->name,
                        number(tweak[i]).cStr());
            Cvar_SetQuick(sp.measured, number(measured[i]).cStr());
            Cvar_SetQuick(sp.tweak, number(tweak[i]).cStr());
            Cvar_SetQuick(sp.old, "");
        }
    }
    bump();
}

} // namespace qvr::bodycal
