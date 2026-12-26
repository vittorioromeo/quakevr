// vr_backend.hpp -- abstraction over the XR runtime (OpenXR, or a desktop mock for testing).
//
// A backend reports tracking, paces frames and owns the images the eyes are rendered into.
// All game logic stays in the VR module, so that it can run without a headset (mock backend).

#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

#include "vk/qvk.h"
#include "vr_hand.hpp"


namespace qvr
{

// Tracking-space pose. Units are metres, in the runtime's convention: +X right, +Y up,
// -Z forward, origin on the play-space floor.
struct Pose
{
    glm::vec3 position{};
    glm::quat orientation{1.f, 0.f, 0.f, 0.f};
    bool      valid{false};

    // Velocities reported by the runtime (IMU-fused, far better than differencing positions):
    // metres per second and radians per second, in tracking space.
    glm::vec3 linearVelocity{};
    glm::vec3 angularVelocity{};
    bool      velocityValid{false};

    // Of the hand's grip (the palm) when the pose was moved off it (the legacy controller pose):
    // what a held object moves with. A wrist flick swings the controller's tip much faster.
    glm::vec3 gripVelocity{};
    bool      gripVelocityValid{false};
};

// (placeRuntimePanel, runtimePanelWidth: vr_backend_place.hpp, the backends' own)

// One controller's physical controls. What they do is up to the key bindings (vr_input.cpp).
struct HandInput
{
    bool      trigger{false};
    bool      grip{false};
    bool      primary{false};   // A / X
    bool      secondary{false}; // B / Y
    bool      stickClick{false};
    bool      menu{false};
    glm::vec2 stick{}; // x right, y forward

    // For the fingers (0 open .. 1 pressed): the index finger follows the trigger, the other
    // three the grip, the thumb whether it rests on a button, stick or thumb rest.
    float triggerValue{0.f};
    float gripValue{0.f};
    bool  thumbTouch{false};
    bool  triggerTouch{false}; // the index finger on the trigger (Touch, Index controllers; round 21)
};

// Controller input, [0] off hand, [1] main hand.
struct InputState
{
    HandInput hands[HAND_COUNT];
};

// The controller's grip in the raw pose (legacyGripInRaw, vr_backend_place.hpp: what it is).
struct GripInRaw
{
    glm::vec3 offset{};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
};

struct TrackingState
{
    Pose head;
    Pose hands[HAND_COUNT]; // grip poses (the backend's legacy controller pose), [0] off hand, [1] main hand
    // The runtime's grip pose (the controller's handle; OpenXR's grip/pose) in the frame of hands[]: the identity
    // unless the legacy controller pose moved hands[] off it (GripInRaw). The Show Controller preview is drawn there.
    GripInRaw  gripInHand[HAND_COUNT];
    InputState input;
    double     time{-1.0};    // seconds on the runtime's clock that the poses are for (< 0: unknown)
    double displayTime{-1.0}; // that time, from a backend whose clock is a display's own, apart from the game's (a real
                              // runtime's: vr_display_clock; < 0: none)
};

// Field of view of an eye, as tangent-space angles in radians (left and down negative).
struct Fov
{
    float left{-0.8f};
    float right{0.8f};
    float up{0.8f};
    float down{-0.8f};
};

struct EyeView
{
    Pose pose;
    Fov  fov;
};

struct FrameState
{
    bool shouldRender{false}; // the runtime wants this frame's eyes rendered
    // The runtime's own menu has the focus (vr_xr_unfocused): the eyes are not rendered, endFrame(true) shows the last
    // rendered frame again.
    bool    hold{false};
    EyeView eyes[2]; // [0] left, [1] right
    // The eyes' gaze (vr_foveated_gaze: XR_EXT_eye_gaze_interaction; the mock's vr_mock_gaze), in the eyes' space:
    // -Z its direction. Invalid without eye tracking, or while it is lost (a blink).
    Pose gaze;
};

// The part of an eye's image the lenses never show (XR_KHR_visibility_mask's hidden triangle
// mesh): triangles in the eye's tangent space (x = tan of the angle right, y = tan up, the plane
// z = -1 of the eye's view), mapped to the image by the eye's Fov.
struct HiddenArea
{
    za::Vector<glm::vec2> vertices;
    za::Vector<za::U32>   indices; // three per triangle
};

// Eye sizes: the runtime's recommended and largest, and the eye images' (the recommended; they
// keep it for the whole session: SteamVR's OpenGL path does not follow a swapchain created at
// another size mid-session, it crops or drops the new images).
struct EyeSizes
{
    int recommendedWidth{0}, recommendedHeight{0};
    int maxWidth{0}, maxHeight{0};
    int width{0}, height{0};
};

// The size the eyes are rendered at for an eye image size (vr_render_scale times it, within a
// largest size): resampled into the image when it differs (vr_stereo.cpp).
[[nodiscard]] int scaledEyeSize(int image, int max);

// vr_fov_reduce (questvis): the factor each edge's tangent of the rendered view is scaled by (1: the headset's own),
// and the eyes' drawn size with it (scaledEyeSize). The backends apply it to the views they locate.
[[nodiscard]] float fovReduceFactor();
// Each edge's angle (radians) with its tangent times fovReduceFactor().
[[nodiscard]] float reducedFovAngle(float angle);

// The headset's eye tracking for the foveation (vr_foveated_gaze; his ask, 2026-11-21: used when there, the lens centre
// when not, nothing to set or restart): what the runtime said at VR start. Whether the gaze is tracked this frame is
// FrameState::gaze.valid.
enum class EyeTracking
{
    NotOffered, // the runtime has no eye-gaze extension (XR_EXT_eye_gaze_interaction)
    NotAsked,   // offered, not asked for (vr_foveated_gaze 0 at VR start: no tracker started, no permission asked)
    NoTracker,  // asked for, but the system has no eye tracker (or does not share it, or it was refused)
    Ready,      // asked for and the system has it: the gaze when tracked
};

class Backend
{
public:
    virtual ~Backend() = default;

    [[nodiscard]] virtual const char* name() const = 0;

    // The runtime behind it, with its version (OpenXR's runtimeName), or the backend's name.
    [[nodiscard]] virtual const char* runtimeName() const
    {
        return name();
    }

    // Creates the runtime session. Called with the engine's GL context current.
    [[nodiscard]] virtual bool start() = 0;
    virtual void               stop()  = 0;

    // Once per host frame: pumps runtime events, waits for the next frame and updates
    // tracking. Returns false if the session ended (sessionEnd says why).
    [[nodiscard]] virtual bool beginFrame(TrackingState& tracking, FrameState& frame) = 0;

    // Why beginFrame returned false. Exit: the runtime asked the game to exit (OpenXR's EXITING: the player quit it
    // from SteamVR's dashboard, Virtual Desktop's or Meta's menu): the game quits (vr_xr_exit_quits 1). Lost: the
    // runtime or the headset went away (LOSS_PENDING, the instance's loss): the game plays on, flat.
    enum class SessionEnd
    {
        Lost,
        Exit
    };
    [[nodiscard]] virtual SessionEnd sessionEnd() const
    {
        return SessionEnd::Lost;
    }

    // The session's last states as the runtime gave them, oldest first ("FOCUSED > VISIBLE > ... > EXITING"), for the
    // log line saying why the session ended; "" if the backend has none.
    [[nodiscard]] virtual const char* sessionStates() const
    {
        return "";
    }

    // Whether a frame begun by beginFrame is waiting to be finished (eyes may be rendered).
    [[nodiscard]] virtual bool frameActive() const
    {
        return true;
    }

    // Size of each eye's image (what acquireEyeImage returns).
    virtual void eyeResolution(int& width, int& height) const = 0;

    // The runtime's recommended and largest eye sizes, and the images'.
    [[nodiscard]] virtual EyeSizes eyeSizes() const
    {
        EyeSizes s;
        eyeResolution(s.width, s.height);
        s.recommendedWidth = s.maxWidth = s.width;
        s.recommendedHeight = s.maxHeight = s.height;
        return s;
    }

    // The eye's hidden area (the lenses' blind corners): null if the runtime has none to give
    // (no XR_KHR_visibility_mask); an empty mesh if it gave none for this eye.
    [[nodiscard]] virtual const HiddenArea* hiddenArea(int /* eye */) const
    {
        return nullptr;
    }

    // The part of the eye's image the layer shows this frame, scaled to the view by the compositor (vr_eye_subimage:
    // eyes drawn smaller than the image, no resample of ours); 0 x 0: the whole image. x, y: its upper left corner, in
    // the image's own rows (XrSwapchainSubImage's: the first row is the picture's top); the eyes' always lies at 0, 0,
    // whatever its size. False if the backend can't show a part (the eye then fills its image).
    virtual bool setEyeImageRect(int /* eye */, int /* width */, int /* height */, int /* x */ = 0, int /* y */ = 0)
    {
        return false;
    }

    // The image to render an eye into, between acquire and release (0: none). Its format is one that the finished picture
    // goes into as it is: QVK_RGBA8 or QVK_BGRA8, or RGBA8_SRGB drawn through a UNORM view (then the image says RGBA8);
    // its use QVK_DRAWN | QVK_COPIED (vr_eyeshot, the eyes' check) | QVK_TILE_READ (the direct path's finish reads it in
    // the tile). Its first row is the picture's top: every pass into it is `flipped`. Whoever draws the eyes
    // (VR_RenderView) acquires left, then right, records QVK_EYES, submits it, and only then releases left, then right.
    [[nodiscard]] virtual qvk_image acquireEyeImage(int eye) = 0;
    virtual void                    releaseEyeImage(int eye) = 0;
    // The eyes' images are of our own making, no runtime's: qvk_read gives their rows as they lie, the picture's top
    // first (of a runtime's image it gives GL's).
    [[nodiscard]] virtual bool eyeImagesOurs() const
    {
        return false;
    }
    // Changes whenever the eye images are new (new swapchains: an id acquireEyeImage gave before may now be another
    // image).
    [[nodiscard]] virtual unsigned eyeImagesSerial() const
    {
        return 0;
    }
    // Density map paired with the currently held eye image (both layers for array swapchains).
    [[nodiscard]] virtual qvk_image eyeDensity(int /*eye*/) const
    {
        return {};
    }

    // True while this frame's eye images carry the runtime's fixed foveation (the Quest's vr_xr_foveation, a level over
    // 0). Settled when the frame begins: a level changed later in the frame (the menu, the console) reaches the images
    // only with the next frame's new swapchains, so the eyes' path follows this, not the cvar (qfovcrash).
    [[nodiscard]] virtual bool eyeImagesFoveated() const
    {
        return false;
    }
    // 2 while the eyes share one swapchain of two-layer images: always on a tiler (the Quest, -vkmobile), whatever
    // vr_stereo_single says, and elsewhere while vr_stereo_single is on. acquireEyeImage then gives both eyes the same
    // image, eye N its layer N, acquired by the first ask and released with the second release; an eye a pass draws
    // into its own layer. 1: an image of one layer an eye. It changes between frames alone, eyeImagesSerial with it.
    [[nodiscard]] virtual int eyeImageLayers() const
    {
        return 1;
    }

    // Application SpaceWarp (XR_FB_space_warp; vr_spacewarp.cpp): each eye's motion vectors and depth go to the runtime
    // with its colour, and the runtime shows a made-up frame between the game's (the game drawn at half the display's
    // rate). Offered: the runtime has it (the size its motion vector images are made at). The images: acquired for the
    // eye (0s: none this frame), released with the frame's information (setSpaceWarpFrame, before endFrame); the frame
    // carries them only when both eyes' were released.
    struct SpaceWarpImages
    {
        qvk_image motion{}; // RGBA16F: xyz this frame's NDC minus the last frame's
        qvk_image depth{};  // the eye's depth: OpenGL's form, near plane nearZ, the far one infinite (vr_spacewarp.cpp)
        int       width{0};
        int       height{0};
    };
    struct SpaceWarpFrame
    {
        Pose  appSpaceDelta; // the play space's own motion in the world since the last frame (Inv(prev) * current)
        float nearZ{0.f};    // metres at depth 0 and 1 (farZ infinite: Meta's sample's)
        float farZ{0.f};
        bool  skip{false}; // a jump (teleport, snap turn, a new map): nothing made up from this frame
    };
    [[nodiscard]] virtual bool spaceWarpOffered(int& /* width */, int& /* height */) const
    {
        return false;
    }
    [[nodiscard]] virtual SpaceWarpImages acquireSpaceWarpImages(int /* eye */)
    {
        return {};
    }
    virtual void releaseSpaceWarpImages(int /* eye */)
    {
    }
    virtual void setSpaceWarpFrame(const SpaceWarpFrame& /* frame */)
    {
    }

    // The frame begun shows the last rendered eyes again, where they were in the room (endFrame(true), as with
    // FrameState::hold): a load's panel before what covers it. False: there are none, or the backend can't.
    [[nodiscard]] virtual bool holdEyes()
    {
        return false;
    }

    // Finishes the frame begun by beginFrame; `rendered` if the eye images were rendered (or, FrameState::hold, the
    // last rendered ones are to be shown again).
    virtual void endFrame(bool rendered) = 0;

    // A flat panel the runtime shows in front of the player while the world is not rendered
    // (menus before a map, the console, loading): the image to copy the 2D layer into, or
    // 0 without one. At most once per frame; shown with the frame endFrame finishes.
    [[nodiscard]] virtual qvk_image acquirePanelImage(int /* width */, int /* height */)
    {
        return {};
    }
    virtual void releasePanelImage()
    {
    }

    // Where that panel was shown with the last frame (tracking space: its centre, facing +z; `size` in metres), for
    // the menus' laser pointer on it (vr_menuui.cpp); false while it is not shown.
    [[nodiscard]] virtual bool runtimePanel(Pose& /* pose */, glm::vec2& /* size */) const
    {
        return false;
    }

    // Vibrates a controller.
    virtual void haptic(int /* hand */, float /* seconds */, float /* frequency */, float /* amplitude */)
    {
    }

    // The runtime's own menu has the focus (OpenXR: the session VISIBLE, not FOCUSED: SteamVR's dashboard, Virtual
    // Desktop's or Meta's menu): vr_xr_unfocused_pause pauses a single player game.
    [[nodiscard]] virtual bool runtimeMenuOpen() const
    {
        return false;
    }

    // The player wears the headset: false only when the runtime's sensor says it was taken off (OpenXR's
    // XR_EXT_user_presence, vr_xr_user_presence 1; from PR #75, by Kasper Olesen). Off, the game acts as with the
    // runtime's menu open (the frame held, a single player game paused) and the controllers press nothing.
    [[nodiscard]] virtual bool userPresent() const
    {
        return true;
    }

    // The headset's name as the runtime gives it (OpenXR's systemName; "" if none): its panel looked up by it for the
    // menu's status box (vr_main.cpp, panelSize).
    [[nodiscard]] virtual const char* systemName() const
    {
        return "";
    }

    // The interaction profile the runtime plays a hand's controller as (side 0 left, 1 right; OpenXR's full path,
    // "/interaction_profiles/oculus/touch_controller"; "" if none yet): the Controller Bindings screen's picture.
    [[nodiscard]] virtual const char* controllerProfile(int /*side*/) const
    {
        return "";
    }

    // The eye tracking found at VR start (the foveation's centre, the menu's line: foveated::gazeStatus).
    [[nodiscard]] virtual EyeTracking eyeTracking() const
    {
        return EyeTracking::NotOffered;
    }
};

[[nodiscard]] za::UniquePtr<Backend> makeMockBackend();
void                                 prepareOpenXr();
void                                 discardPreparedOpenXr();
[[nodiscard]] za::UniquePtr<Backend> makeOpenXrBackend(); // null if not built in

// A standing player holding both hands in front of the chest (what the mock backend reports).
[[nodiscard]] TrackingState standingPose();

// Console commands driving the mock backend's tracking and controllers: vr_mock_button,
// vr_mock_stick, vr_mock_hand, vr_mock_look.
void registerMockCommands();

// vr_test_reset (vr_testbatch.cpp): the mock backend's console-set state as at start-up (the poses, buttons, sticks,
// glides, plays, aims, walks, turns, camera, and the scripted moves' velocities): a batched test's next case.
void resetMockState();

// The glitch finder's eye cameras (vr_agglitch.cpp): each eye drawn from its own world point `at[eye]`, looking along
// world yaw `yawDeg[eye]` and `pitchDeg[eye]` (down positive), instead of from the head (which stays where it is); off:
// from the head again. The mock backend only.
void setMockEyeCameras(bool on, const glm::vec3* at = nullptr, const float* pitchDeg = nullptr, const float* yawDeg = nullptr);

} // namespace qvr

namespace qvr::haptics
{

// The canonical buzz on a controller (vr_main.cpp): `hand` HAND_OFF or HAND_MAIN for `seconds` at `amplitude` (0..1)
// and `hz`. Nothing with no headset (no backend), with vr_disablehaptics or for another hand number.
void pulse(int hand, float seconds, float amplitude, float hz = 160.f);

// The named buzzes (QC's: vr_haptics.qc). `meet`: both hands, as they meet on a held thing (held::meetFrame) or a hand
// presses on the other's weapon (the view's hands): 0.04 s at 120 Hz, 0.35.
void meet();

} // namespace qvr::haptics
