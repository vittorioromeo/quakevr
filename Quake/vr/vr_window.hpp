// vr_window.hpp -- what the desktop window shows while in VR, for recording (vr_window_view): both eyes, or the left
// or the right eye, as they are; an eye's smoothed mirror (its image turned to a steadied head and cropped to the
// window); or the spectator camera (the scene rendered a third time for the window from the head, steadied).
// archive/ROUND21.md, "Recording: smoothed mirror and spectator camera".

#pragma once

#include "vr_backend.hpp"
#include "vr_hands.hpp"

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>

namespace qvr::window
{

enum class View
{
    Off,       // vr_mirror 0
    Raw,       // an eye (or both) as it is
    Smoothed,  // an eye's smoothed mirror
    Spectator, // the spectator camera
    Desk,      // mixedseats: the desk seat's own flat view (SPLITSCREEN.md section 44; gl_screen.c's SCR_DrawDeskSeat)
};

// vr_window_view's values (the Recording page's Window View; 0..2 as before the both and right eye views).
enum class ViewSetting
{
    LeftRaw       = 0,
    LeftSmoothed  = 1,
    Spectator     = 2,
    BothRaw       = 3,
    RightRaw      = 4,
    RightSmoothed = 5,
};

// This frame's (set by update).
[[nodiscard]] View view();

// The eye the window shows this frame (Raw, Smoothed): 0 the left, 1 the right, -1 both side by side (Raw only).
[[nodiscard]] int eye();

// Once a frame, before the eyes: this frame's view and the steadied head (its filters run in tracking space, so
// the player's turns and moves carry it exactly as they carry the eyes; only the head's own motion is smoothed).
void update(const FrameState& frame, const hands::State& s);

// The smoothed mirror: the map from the window's normalized coordinates (-1..1, x right, y up) to the shown eye's image
// (uv, homogeneous: divide by z) for a window of aspect ratio `aspect` (width / height), of the eye whose image is
// `fov` wide and hides `hidden` (null: nothing). The steadied view keeps within the image (the crop's margin): a
// steadying that would show past its edges is pulled back towards the eye (and the filter with it).
[[nodiscard]] glm::mat3 mirrorMap(const Fov& fov, float aspect, const HiddenArea* hidden);

// The spectator camera for a window of aspect ratio `aspect`: where it is, its Quake angles, the tangents of its
// half fields of view.
struct Camera
{
    glm::vec3 origin{0.f};
    glm::vec3 angles{0.f};
    float     tanX = 1.f;
    float     tanY = 1.f;
};
[[nodiscard]] const Camera& spectator(float aspect);
[[nodiscard]] const Camera& spectatorCamera(); // as spectator() last made it
// vr_spectator_third_report: the third-person spectator camera as last made (vr_spectator_third; tests).
void thirdReport();

// The spectator camera's resolution scale (vr_spectator_scale, clamped).
[[nodiscard]] float spectatorScale();

} // namespace qvr::window
