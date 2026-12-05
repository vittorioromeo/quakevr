// vr_window.cpp -- the desktop window's view for recording (vr_window_view; vr_window.hpp).
//
// The steadied head: two first-order low-passes in a row on the head's tracking-space orientation (and, for the
// spectator camera, its position), each with half of vr_window_smooth's time constant: the same lag as one of them,
// and a steeper fall above it (a head's shake at 8 Hz is cut to a twentieth at 0.15 s, where one low-pass leaves a
// tenth). Their factors come from the frame's time (1 - exp(-dt / tau)): the same at any frame rate. They run in
// tracking space, and the view is put in the world as the eyes are (through the eye's own world turn), so a snap or
// smooth turn, a teleport or the body's walk carry it exactly with the eyes: only the head's own motion is steadied.
// A jump of the tracking (a recentre) starts them afresh. vr_window_level takes out that much of the roll.
//
// The smoothed mirror turns the shown eye's image (the left or the right), which is a pinhole view, to the steadied
// orientation: a pure turn is
// a homography, so the window's pixels map exactly into the eye's image (vr_stereo.cpp's window shader). The window
// shows a crop of the window's aspect ratio centred on the eye's forward axis, vr_window_zoom times narrower than the
// widest that fits, and the steadied view is kept within the image: when it would show past the edges (or into the
// lenses' hidden area), it is pulled back towards the eye, and the filters with it (a slow turn beyond the margin then
// follows the head at the margin's edge, and settles as soon as the head stops).

#include "client.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "host.h"
#include "vr_backend.hpp"
#include "vr_hands.hpp"
#include "vr_api_host.h"
#include "vr_window.hpp"

#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "bspfile.h"
#include "console.h"
#include "vr_trace.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "vr_geom.hpp"


namespace qvr::window
{
namespace
{

View currentView = View::Raw;
int  currentEye  = 0; // the eye shown (eye()): 0, 1, -1 both

// OpenXR tracking space (+x right, +y up, -z forward) to Quake axes (+x forward, +y left, +z up).
using geom::quakeFromTracking;

// A tracking-space orientation as a turn of Quake axes (columns: forward, left, up), in tracking space.
[[nodiscard]] glm::quat quakeTurn(const glm::quat& q)
{
    const glm::mat3 m{quakeFromTracking(q * glm::vec3{0.f, 0.f, -1.f}),
                      quakeFromTracking(q * glm::vec3{-1.f, 0.f, 0.f}),
                      quakeFromTracking(q * glm::vec3{0.f, 1.f, 0.f})};
    return glm::normalize(glm::quat_cast(m));
}

// Quake angles to a basis (columns: forward, left, up) and back.
[[nodiscard]] glm::vec3 anglesOf(const glm::mat3& b)
{
    return hands::anglesFromVectors(b[0], b[2]);
}

// vr_window_level of the roll taken out of a turn (tracking space's up is the world's).
[[nodiscard]] glm::quat leveled(const glm::quat& q)
{
    const float level = za::clamp(vr_window_level.value, 0.f, 1.f);
    if (level <= 0.f)
    {
        return q;
    }
    glm::vec3 a = anglesOf(glm::mat3_cast(q));
    a.z *= 1.f - level;
    return glm::normalize(glm::quat_cast(hands::basisOf(a)));
}

// The steadied head.
struct Filter
{
    bool      valid = false;
    double    time  = 0.0;
    glm::quat head{1.f, 0.f, 0.f, 0.f}; // this frame's (Quake axes in tracking space)
    glm::vec3 position{0.f};            // tracking space, metres
    glm::quat q1{1.f, 0.f, 0.f, 0.f}, q2{1.f, 0.f, 0.f, 0.f};
    glm::vec3 p1{0.f}, p2{0.f};
    glm::mat3 worldTurn{1.f}; // tracking space's Quake axes to the world's (the eyes' turn: a yaw)
    glm::vec3 worldHead{0.f};
    glm::vec3 headAngles{0.f}; // the eye's world angles
    int       eye = 0;         // the eye it follows (the smoothed mirror's; the spectator camera's the left)
};
Filter filter;
Camera camera;

[[nodiscard]] float factor(float dt, float tau)
{
    return tau > 0.f ? 1.f - za::exp(-dt / tau) : 1.f;
}

// Whether the crop `tx` by `ty` (tangents) turned by `m` (the eye's axes to the view's) lies within the eye's image.
[[nodiscard]] glm::mat3 mapFor(const glm::mat3& m, const Fov& fov, float tx, float ty)
{
    const float l = za::tan(fov.left), r = za::tan(fov.right), u = za::tan(fov.up), d = za::tan(fov.down);
    // Window (x, y, 1) to the view's ray in its Quake axes: forward 1, left -x tx, up y ty.
    glm::mat3 v{0.f};
    v[2][0] = 1.f;
    v[0][1] = -tx;
    v[1][2] = ty;
    // The eye's ray to its image (uv times the ray's forward, the ray's forward).
    glm::mat3 p{0.f};
    p[0][0] = -l / (r - l);
    p[1][0] = -1.f / (r - l);
    p[0][1] = -d / (u - d);
    p[2][1] = 1.f / (u - d);
    p[0][2] = 1.f;
    return p * m * v;
}

[[nodiscard]] bool insideTriangle(const glm::vec2& p, const glm::vec2& a, const glm::vec2& b, const glm::vec2& c)
{
    const auto side = [](const glm::vec2& p0, const glm::vec2& p1, const glm::vec2& p2)
    { return (p1.x - p0.x) * (p2.y - p0.y) - (p1.y - p0.y) * (p2.x - p0.x); };
    const float d1 = side(p, a, b), d2 = side(p, b, c), d3 = side(p, c, a);
    const bool  neg = d1 < 0.f || d2 < 0.f || d3 < 0.f;
    const bool  pos = d1 > 0.f || d2 > 0.f || d3 > 0.f;
    return !(neg && pos);
}

[[nodiscard]] bool fits(const glm::mat3& map, const Fov& fov, const HiddenArea* hidden)
{
    const float     l = za::tan(fov.left), r = za::tan(fov.right), u = za::tan(fov.up), d = za::tan(fov.down);
    constexpr float edge = 0.001f;
    // Its corners and the middles of its sides: a turn maps the crop's sides to straight lines, so within the image's
    // rectangle its corners suffice; the middles too for the hidden area, the lenses' rounded corners.
    constexpr glm::vec2 points[] =
        {{-1.f, -1.f}, {1.f, -1.f}, {1.f, 1.f}, {-1.f, 1.f}, {0.f, -1.f}, {1.f, 0.f}, {0.f, 1.f}, {-1.f, 0.f}};
    for (const glm::vec2& n : points)
    {
        const glm::vec3 h = map * glm::vec3{n, 1.f};
        if (h.z <= 1e-4f)
        {
            return false;
        }
        const glm::vec2 uv{h.x / h.z, h.y / h.z};
        if (uv.x < edge || uv.x > 1.f - edge || uv.y < edge || uv.y > 1.f - edge)
        {
            return false;
        }
        if (hidden)
        {
            const glm::vec2 t{l + uv.x * (r - l), d + uv.y * (u - d)};
            for (za::SizeT i = 0; i + 2 < hidden->indices.size(); i += 3)
            {
                if (insideTriangle(t,
                                   hidden->vertices[hidden->indices[i]],
                                   hidden->vertices[hidden->indices[i + 1]],
                                   hidden->vertices[hidden->indices[i + 2]]))
                {
                    return false;
                }
            }
        }
    }
    return true;
}

} // namespace

View view()
{
    return currentView;
}

int eye()
{
    return currentEye;
}

float spectatorScale()
{
    return za::clamp(vr_spectator_scale.value, 0.25f, 2.f);
}

void update(const FrameState& frame, const hands::State& s)
{
    // (VR_NoWindow: the Quest's immersive app has no window to show it; its mirror cost the Quest 3 ~2.6 ms of GPU a
    // frame, its UI over the mirrored eye more: QUEST_OPTIMISATIONS.md 6o)
    if (VR_NoWindow())
    {
        currentView = View::Off;
    }
    else if (CL_SeatDesk() > 0)
    {
        // mixedseats: the window is the desk seat's: its own flat view, drawn after the eyes (SCR_DrawDeskSeat), in
        // place of the mirror or the spectator camera (vr_mirror and vr_window_view are the headset player's recording
        // choices: they come back when the desk seat leaves)
        currentView = View::Desk;
        currentEye  = 0;
    }
    else if (vr_mirror.value <= 0.f)
    {
        currentView = View::Off;
    }
    else
    {
        switch (static_cast<ViewSetting>(static_cast<int>(vr_window_view.value)))
        {
            case ViewSetting::LeftSmoothed:
                currentView = View::Smoothed;
                currentEye  = 0;
                break;
            case ViewSetting::RightSmoothed:
                currentView = View::Smoothed;
                currentEye  = 1;
                break;
            case ViewSetting::Spectator:
                currentView = View::Spectator;
                currentEye  = 0;
                break;
            case ViewSetting::BothRaw:
                currentView = View::Raw;
                currentEye  = -1;
                break;
            case ViewSetting::RightRaw:
                currentView = View::Raw;
                currentEye  = 1;
                break;
            default:
                currentView = View::Raw;
                currentEye  = 0;
                break; // LeftRaw (and any other value)
        }
    }

    // The steadied head follows the shown eye (its own orientation: canted lenses turn the eyes apart).
    const int       e        = currentView == View::Smoothed ? currentEye : 0;
    const glm::quat head     = quakeTurn(frame.eyes[e].pose.orientation);
    const glm::vec3 position = 0.5f * (frame.eyes[0].pose.position + frame.eyes[1].pose.position);
    filter.headAngles        = s.eyeAngles[e];
    filter.worldTurn         = hands::basisOf(s.eyeAngles[e]) * glm::transpose(glm::mat3_cast(head));
    filter.worldHead         = 0.5f * (s.eyeOrigin[0] + s.eyeOrigin[1]);
    if ((currentView != View::Smoothed && currentView != View::Spectator) || filter.eye != e)
    {
        filter.valid = false; // (afresh on another eye)
        filter.eye   = e;
    }
    if (currentView != View::Smoothed && currentView != View::Spectator)
    {
        return;
    }

    // Afresh after a pause (a load, another view), or a jump of the tracking no head makes in a frame (a recentre).
    const double dt     = realtime - filter.time;
    const bool   jumped = filter.valid && (za::abs(glm::dot(head, filter.head)) < za::cos(glm::radians(15.f)) ||
                                           glm::distance(position, filter.position) > 0.3f);
    if (!filter.valid || dt <= 0.0 || dt > 0.25 || jumped)
    {
        filter.valid = true;
        filter.q1 = filter.q2 = head;
        filter.p1 = filter.p2 = position;
    }
    else
    {
        const float a = factor(static_cast<float>(dt), 0.5f * za::clamp(vr_window_smooth.value, 0.f, 0.5f));
        filter.q1     = glm::slerp(filter.q1, head, a);
        filter.q2     = glm::slerp(filter.q2, filter.q1, a);
        const float b = factor(static_cast<float>(dt), 0.5f * za::clamp(vr_spectator_pos_smooth.value, 0.f, 0.3f));
        filter.p1 += (position - filter.p1) * b;
        filter.p2 += (filter.p1 - filter.p2) * b;
    }
    filter.time     = realtime;
    filter.head     = head;
    filter.position = position;
}

namespace
{
// mirrorMap's widest crop and what it was made for (the main thread's drawing).
struct WidestCrop
{
    Fov               fov;
    float             aspect = 0.f;
    const HiddenArea* hidden = nullptr;
    za::SizeT         count  = 0;
    float             tx = 0.f, ty = 0.f;
};
WidestCrop widest;
} // namespace

glm::mat3 mirrorMap(const Fov& fov, float aspect, const HiddenArea* hidden)
{
    // The widest crop of the window's shape about the eye's forward axis: within the image and, with a hidden area,
    // within what the lenses show (made again only when the eye's field of view, the hidden area or the window's shape
    // change); narrowed by the zoom.
    const za::SizeT count = hidden ? hidden->indices.size() : 0;
    if (widest.aspect != aspect || widest.hidden != hidden || widest.count != count || widest.fov.left != fov.left ||
        widest.fov.right != fov.right || widest.fov.up != fov.up || widest.fov.down != fov.down)
    {
        float tx = za::min(za::tan(fov.right), -za::tan(fov.left));
        float ty = za::min(za::tan(fov.up), -za::tan(fov.down));
        if (tx / ty > aspect)
        {
            tx = ty * aspect;
        }
        else
        {
            ty = tx / aspect;
        }
        if (!fits(mapFor(glm::mat3{1.f}, fov, tx, ty), fov, hidden))
        {
            float lo = 0.2f, hi = 1.f;
            for (int i = 0; i < 16; i++)
            {
                const float mid                                                                = 0.5f * (lo + hi);
                (fits(mapFor(glm::mat3{1.f}, fov, tx * mid, ty * mid), fov, hidden) ? lo : hi) = mid;
            }
            tx *= lo;
            ty *= lo;
        }
        widest = {fov, aspect, hidden, count, tx, ty};
    }
    const float zoom = za::clamp(vr_window_zoom.value, 1.f, 2.f);
    const float tx   = widest.tx / zoom;
    const float ty   = widest.ty / zoom;

    const glm::quat target = leveled(filter.q2);
    const glm::mat3 eyeT   = glm::transpose(glm::mat3_cast(filter.head));
    const auto      mapAt  = [&](float t)
    { return mapFor(eyeT * glm::mat3_cast(glm::slerp(filter.head, target, t)), fov, tx, ty); };

    float     kept = 1.f;
    glm::mat3 map  = mapAt(1.f);
    if (!fits(map, fov, hidden))
    {
        float lo = 0.f, hi = 1.f;
        for (int i = 0; i < 12; i++)
        {
            const float mid                           = 0.5f * (lo + hi);
            (fits(mapAt(mid), fov, hidden) ? lo : hi) = mid;
        }
        kept      = lo;
        map       = mapAt(kept);
        filter.q1 = glm::slerp(filter.head, filter.q1, kept);
        filter.q2 = glm::slerp(filter.head, filter.q2, kept);
    }
    return map;
}

const Camera& spectatorCamera()
{
    return camera;
}

namespace
{

// Third person (vr_spectator_third; specthird, his note vrtesthall_2026-12-05_02-56-57: "the player would play VR in
// the normal VR view in first person, but the spectator camera on the computer would be in third person"). The
// steadied head (above) is the pivot; the camera stands off it behind (vr_spectator_third_dist, along the look's yaw
// and a share of its pitch), up (vr_spectator_third_height, the world's up) and to a shoulder
// (vr_spectator_third_side), looking the way the head looks (a share of its pitch, a tilt down, no roll). The pivot
// and the yaw follow the head in the world with vr_spectator_third_smooth's lag (a snap turn swings the camera round,
// a teleport jumps it). Its arm is swept from the head as the flat third-person camera's (vr_flattp.cpp): out to the
// shoulder and up, then back, a ball of vr_spectator_third_probe; pulled in to the first wall at once, eased back out
// (vr_spectator_third_ease_out), so the camera never shows the inside of a wall nor has one between it and you.
struct Third
{
    bool      valid = false;
    double    time  = 0.0;
    glm::vec3 pivot{0.f};    // the followed head (world), lagged
    float     yaw     = 0.f; // the followed look's yaw, lagged
    float     share   = 1.f; // how far out along the arm (0..1)
    float     allowed = 1.f; // the last sweep's
    glm::vec3 cam{0.f};
};
Third third; // seat-shared: the desktop window has one spectator camera (the headset player's)

constexpr float thirdJump = 128.f; // the head this far from the pivot in a step: a teleport (start afresh)

[[nodiscard]] bool solidAt(const glm::vec3& p)
{
    const int c = worldtrace::clientContents(p);
    return c == CONTENTS_SOLID || c == CONTENTS_SKY;
}

// How far from `from` towards `to` a ball of radius `r` gets (its middle line and four r off it), less r.
[[nodiscard]] float clearAlong(const glm::vec3& from, const glm::vec3& to, float r)
{
    const glm::vec3 d   = to - from;
    const float     len = glm::length(d);
    if (len < 0.01f)
    {
        return len;
    }
    const glm::vec3 dir        = d / len;
    const glm::vec3 across     = glm::cross(dir, glm::vec3{0.f, 0.f, 1.f});
    const glm::vec3 a          = glm::length(across) > 1e-3f ? glm::normalize(across) : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 b          = glm::cross(a, dir);
    const glm::vec3 offsets[5] = {glm::vec3{0.f}, a * r, -a * r, b * r, -b * r};
    const float     reach      = len + r;
    float           best       = len;
    for (int i = 0; i < (r > 0.f ? 5 : 1); i++)
    {
        const trace_t tr = worldtrace::world(from + offsets[i], from + dir * reach + offsets[i]);
        if (tr.startsolid || tr.allsolid)
        {
            if (i == 0)
            {
                return 0.f;
            }
            continue; // (a side line starting in a wall: the head is that near it; the middle line decides)
        }
        if (tr.fraction < 1.f)
        {
            best = za::min(best, tr.fraction * reach - r);
        }
    }
    return za::max(0.f, best);
}

void placeThird(float aspect)
{
    const glm::vec3 head = camera.origin;
    const glm::vec3 look = camera.angles;
    const float     dt   = third.valid ? static_cast<float>(realtime - third.time) : 0.f;
    if (!third.valid || dt <= 0.f || dt > 0.25f || glm::distance(head, third.pivot) > thirdJump)
    {
        third.valid = true;
        third.pivot = head;
        third.yaw   = look.y;
        third.share = -1.f; // (out as far as the sweep allows)
    }
    else
    {
        const float k = factor(dt, za::clamp(vr_spectator_third_smooth.value, 0.f, 1.f));
        third.pivot += (head - third.pivot) * k;
        third.yaw += za::remainder(look.y - third.yaw, 360.f) * k;
    }
    third.time = realtime;

    const float pitch = za::clamp(look.x * za::clamp(vr_spectator_third_pitch_follow.value, 0.f, 1.f) +
                                      za::clamp(vr_spectator_third_tilt.value, -60.f, 60.f),
                                  -80.f,
                                  80.f);
    glm::vec3   fwd{}, right{}, up{};
    hands::angleVectors({pitch, third.yaw, 0.f}, fwd, right, up);
    // The arm from the head: out to the shoulder and up (to the lagged pivot's spot), then back.
    const glm::vec3 shoulder = third.pivot - head + right * za::clamp(vr_spectator_third_side.value, -64.f, 64.f) +
                               glm::vec3{0.f, 0.f, za::clamp(vr_spectator_third_height.value, -48.f, 128.f)};
    const glm::vec3 back     = -fwd * za::clamp(vr_spectator_third_dist.value, 16.f, 300.f);
    const float     a        = glm::length(shoulder);
    const float     b        = glm::length(back);
    const float     probe    = za::clamp(vr_spectator_third_probe.value, 0.f, 32.f);
    const float     first    = a < 0.01f ? a : clearAlong(head, head + shoulder, probe);
    const float     total    = a + b;
    float           allowed  = total > 0.01f ? first / total : 1.f;
    if (first >= a - 0.01f && total > 0.01f)
    {
        allowed = (a + (b < 0.01f ? b : clearAlong(head + shoulder, head + shoulder + back, probe))) / total;
    }
    third.allowed   = allowed;
    const float tau = za::clamp(vr_spectator_third_ease_out.value, 0.f, 5.f);
    if (third.share < 0.f || allowed <= third.share || tau <= 0.f)
    {
        third.share = allowed; // (in at once)
    }
    else
    {
        third.share += (allowed - third.share) * factor(dt, tau);
    }
    const float d   = third.share * total;
    glm::vec3   cam = head + (d <= a ? (a > 0.f ? shoulder * (d / a) : glm::vec3{0.f})
                                     : shoulder + (b > 0.f ? back * ((d - a) / b) : glm::vec3{0.f}));
    for (int i = 0; i < 6 && solidAt(cam); i++)
    {
        cam = head + (cam - head) * 0.5f; // (a sliver the lines missed, or the sky's volume)
    }
    third.cam       = solidAt(cam) ? head : cam;
    camera.origin   = third.cam;
    camera.angles   = {pitch, third.yaw, 0.f};
    const float fov = vr_spectator_third_fov.value > 0.f ? vr_spectator_third_fov.value : vr_spectator_fov.value;
    camera.tanX     = za::tan(glm::radians(0.5f * za::clamp(fov, 40.f, 160.f)));
    camera.tanY     = camera.tanX / za::max(aspect, 0.1f);
}

} // namespace

const Camera& spectator(float aspect)
{
    const glm::mat3 turn = filter.worldTurn * glm::mat3_cast(leveled(filter.q2));
    camera.angles        = anglesOf(turn);
    camera.origin        = filter.worldHead +
                           filter.worldTurn * quakeFromTracking(filter.p2 - filter.position) * units::metresToUnits();
    camera.tanX          = za::tan(glm::radians(0.5f * za::clamp(vr_spectator_fov.value, 40.f, 160.f)));
    camera.tanY          = camera.tanX / za::max(aspect, 0.1f);
    if (vr_spectator_third.value != 0.f)
    {
        placeThird(aspect);
    }
    else
    {
        third.valid = false;
    }
    return camera;
}

void thirdReport()
{
    // (Two lines: the console wraps a long one.)
    Con_Printf("spectator third: %s, camera %.1f %.1f %.1f, angles %.1f %.1f %.1f\n",
               vr_spectator_third.value != 0.f && third.valid ? "on" : "off",
               camera.origin.x,
               camera.origin.y,
               camera.origin.z,
               camera.angles.x,
               camera.angles.y,
               camera.angles.z);
    Con_Printf("spectator third: off the head %.1f, out %.2f, the sweep allows %.2f, in a wall %d, fov %.1f\n",
               glm::distance(camera.origin, filter.worldHead),
               third.share,
               third.allowed,
               solidAt(camera.origin) ? 1 : 0,
               glm::degrees(2.f * za::atan(camera.tanX)));
}

} // namespace qvr::window
