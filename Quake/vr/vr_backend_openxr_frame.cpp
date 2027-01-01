// vr_backend_openxr_frame.cpp -- the frame loop and the swapchains (vr_backend_openxr.cpp): xrWaitFrame/xrBeginFrame,
// the views and the head, the eye images, xrEndFrame and its layers, the calls timed, the hidden area, the swapchains
// made and their images.

#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "console.h"
#include "client.h"
#include "glquake.h"
#include "host.h"
#include "SDL_video.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_api_fs.h"
#include "vr_backend.hpp"
#include "vr_backend_place.hpp"
#include "vr_main.hpp"
#include "vr_profile.hpp"
#include "vr_tracy.h"
#include "vr_xr_runtime.hpp"
#include "vr_xr_stall.hpp"
#include "vr_mirrorcap.hpp"
#include "vr_backend_openxr_internal.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_xr.hpp"
#include "vr_perfrec.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#ifdef QVR_HAVE_OPENXR

namespace qvr::oxr
{

namespace
{

// vr_debug_head_pose (C5d): the rendered head level at vr_debug_head_pitch and 1.65 m over the floor, its yaw and its
// place on the floor kept, the eyes moved with it; vr_debug_hands_front: the hands in front of it at the waist. A
// headset lying on a table draws a worn view's work this way (the layers keep the runtime's poses: views[]).
void debugPose(TrackingState& tracking, FrameState& frame)
{
    if (vr_debug_head_pose.value == 0.f || !tracking.head.valid)
    {
        return;
    }
    // 2 is for repeatable eye captures. Suppress desk tracking drift only in
    // the rendered pose, retaining the actual eye offsets and layer poses.
    const bool      fixed   = vr_debug_head_pose.value >= 2.f;
    const Pose      head    = tracking.head;
    const glm::vec3 forward = head.orientation * glm::vec3{0.f, 0.f, -1.f};
    const glm::quat yaw     = glm::angleAxis(fixed ? 0.f : za::atan2(-forward.x, -forward.z), glm::vec3{0.f, 1.f, 0.f});
    const glm::quat posed   = yaw * glm::angleAxis(-glm::radians(vr_debug_head_pitch.value), glm::vec3{1.f, 0.f, 0.f});
    const glm::vec3 place{fixed ? 0.f : head.position.x, vr_debug_head_height.value, fixed ? 0.f : head.position.z};
    const glm::quat turn = posed * glm::inverse(head.orientation);
    for (auto& eye : frame.eyes)
    {
        eye.pose.position    = place + turn * (eye.pose.position - head.position);
        eye.pose.orientation = turn * eye.pose.orientation;
    }
    tracking.head.position      = place;
    tracking.head.orientation   = posed;
    tracking.head.velocityValid = false;
    if (vr_debug_hands_front.value == 0.f)
    {
        return;
    }
    if (fixed && vr_fixed_frames.value != 0.f)
    {
        // Only the synthetic hands in a fixed-frame benchmark follow game
        // time. Keep displayTime and all OpenXR operations on the XR clock.
        tracking.time = realtime;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const float side       = h == HAND_MAIN ? 1.f : -1.f;
        Pose&       hand       = tracking.hands[h];
        hand.position          = place + yaw * glm::vec3{0.2f * side, -0.55f, -0.35f};
        hand.orientation       = yaw * glm::angleAxis(glm::radians(-20.f), glm::vec3{1.f, 0.f, 0.f});
        hand.valid             = true;
        hand.velocityValid     = false;
        hand.gripVelocityValid = false;
    }
}

// A pose the runtime doesn't track now (a controller asleep or switched off, a lost base station) has nothing in it
// (OpenXR: not to be read without its valid bits; usually the tracking space's origin, on the floor): it stays where it
// was last seen, at rest and still marked invalid, instead of the hand or the head jumping there and back.
void keepLost(Pose& pose, Pose& last)
{
    if (pose.valid)
    {
        last = pose;
        return;
    }
    if (last.valid)
    {
        pose.position    = last.position;
        pose.orientation = last.orientation;
    }
}

constexpr bool validStereo(za::U32 count, XrViewStateFlags flags)
{
    constexpr auto needed = XR_VIEW_STATE_ORIENTATION_VALID_BIT | XR_VIEW_STATE_POSITION_VALID_BIT;
    return count == 2 && (flags & needed) == needed;
}

static_assert(!validStereo(2, XR_VIEW_STATE_ORIENTATION_VALID_BIT));
static_assert(!validStereo(2, XR_VIEW_STATE_POSITION_VALID_BIT));
static_assert(!validStereo(1, XR_VIEW_STATE_ORIENTATION_VALID_BIT | XR_VIEW_STATE_POSITION_VALID_BIT));
static_assert(validStereo(2, XR_VIEW_STATE_ORIENTATION_VALID_BIT | XR_VIEW_STATE_POSITION_VALID_BIT));

} // namespace

bool OpenXrBackend::beginFrame(TrackingState& tracking, FrameState& frame)
{
    // Every early return, including throttled loads, publishes neutral input.
    // Only a successful sync with the headset worn may replace it.
    tracking.input     = {};
    frame.shouldRender = false;
    frame.hold         = false;

    collectFrame(); // (first: the events, the swapchains and xrWaitFrame come after the last frame's end)
    if (frameBegun)
    {
        // The previous frame was not rendered, nor finished after its panel's copy (vr_panel.cpp): the screen not
        // drawn (a load, scr_disabled_for_loading).
        timing.endedLate++;
        endFrame(false);
        collectFrame();
    }
    if (lostByResult) // (the last xrEndFrame's)
    {
        return false;
    }

    double     t0     = Sys_DoubleTime();
    const bool polled = pollEvents();
    timeCall(CallPoll, t0);
    if (!polled)
    {
        return false;
    }

    frame.eyes[0] = lastEyes[0];
    frame.eyes[1] = lastEyes[1];
    if (!sessionRunning && sessionState == XR_SESSION_STATE_READY)
    {
        beginSession(); // the first attempt (on the READY event) failed: retry
    }
    if (!sessionRunning)
    {
        paceUnwaited();
        return true;
    }

    for (int eye = 0; eye < 2; eye++)
    {
        if (hiddenStale[eye])
        {
            fetchHiddenArea(eye);
        }
    }
    // (both eyes are swapchains[0]'s layers; its foveation set once, as both "eyes")
    const XrSwapchain eyeHandles[2] = {swapchains[0].handle, arrayEyes ? swapchains[0].handle : swapchains[1].handle};
    quest.apply(session, eyeHandles); // (Android: the refresh rate, CPU/GPU levels, foveation when changed)
    if (vr_xr_eye_scale.value != eyeScaleMade || arrayEyesWanted() != arrayEyes)
    {
        quest.wantNewEyes = true;
    }
    if (quest.wantNewEyes)
    {
        // vr_xr_foveation changed mid-game (C4p): the runtime crashed in xrEndFrame after updating swapchains in use,
        // so new eye swapchains (no image of theirs acquired yet; every frame attaches its image anew) take the level.
        quest.wantNewEyes = false;
        xrruntime::note("OpenXR: new eye swapchains for vr_xr_foveation %g, vr_xr_eye_scale %g\n",
                        static_cast<double>(vr_xr_foveation.value),
                        static_cast<double>(vr_xr_eye_scale.value));
        if (!createEyeSwapchains())
        {
            // (no eye swapchains now: a frame would submit none; VR stops, sessionEnded, rather than limp on)
            xrruntime::warn("OpenXR: the new eye swapchains could not be made: VR stops\n");
            return false;
        }
        const XrSwapchain freshHandles[2] = {swapchains[0].handle, arrayEyes ? swapchains[0].handle : swapchains[1].handle};
        quest.apply(session, freshHandles);
    }

    if (loadThrottled())
    {
        if (throttledFrames++ == 0)
        {
            xrruntime::note("OpenXR: xrWaitFrame blocked %.0f ms during a load: the load goes on between waits\n",
                            lastWaitMs);
        }
        paceUnwaited();
        return true;
    }
    if (throttledFrames > 0 && cls.signon >= SIGNONS)
    {
        xrruntime::note("OpenXR: the load ended; %d host frames ran between throttled waits\n", throttledFrames);
        throttledFrames = 0;
    }

    XrFrameWaitInfo waitInfo{XR_TYPE_FRAME_WAIT_INFO};
    frameState = XrFrameState{XR_TYPE_FRAME_STATE};
    traceFrame("xrWaitFrame");
    profile::begin("xrWaitFrame", false); // the runtime's pacing alone (vr_memstats_log)
    t0                    = Sys_DoubleTime();
    const XrResult waited = xrWaitFrame(session, &waitInfo, &frameState);
    frameWaitMs           = timeCall(CallWait, t0);
    lastWaitMs            = frameWaitMs;
    lastWaitEnd           = Sys_DoubleTime();
    profile::end();
    if (!checkFrameCall(waited, "xrWaitFrame"))
    {
        if (lostBy(waited, "xrWaitFrame"))
        {
            return false;
        }
        paceUnwaited();
        return true;
    }
    profile::noteDisplayPeriod(static_cast<double>(frameState.predictedDisplayPeriod) * 1e-6);
    noteWaited();

    XrFrameBeginInfo beginInfo{XR_TYPE_FRAME_BEGIN_INFO};
    traceFrame("xrBeginFrame", frameState.shouldRender ? "" : " (shouldRender false)");
    profile::begin("xrBeginFrame", false);
    t0                   = Sys_DoubleTime();
    const XrResult begun = besideGraphicsQueue([&] { return xrBeginFrame(session, &beginInfo); });
    timeCall(CallBegin, t0);
    profile::end();
    if (!check(begun, "xrBeginFrame"))
    {
        return !lostBy(begun, "xrBeginFrame");
    }
    frameBegun       = true;
    failedEyeRelease = false;
    QVR_PROFILE("tracking"); // the actions' sync, the views, the controllers

    t0 = Sys_DoubleTime();
    const XrActiveActionSet active{actionSet, XR_NULL_PATH};
    XrActionsSyncInfo       syncInfo{XR_TYPE_ACTIONS_SYNC_INFO};
    syncInfo.countActiveActionSets = 1;
    syncInfo.activeActionSets      = &active;
    traceFrame("xrSyncActions, xrLocateViews, the controllers");
    XrResult synced = XR_SUCCESS;
    QVR_TRACY_CALL("xrSyncActions", synced = xrSyncActions(session, &syncInfo));
    timeCall(CallSync, t0);

    const XrTime time    = frameState.predictedDisplayTime;
    tracking.time        = static_cast<double>(time) * 1e-9;
    tracking.displayTime = tracking.time;

    XrViewLocateInfo locateInfo{XR_TYPE_VIEW_LOCATE_INFO};
    locateInfo.viewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
    locateInfo.displayTime           = time;
    locateInfo.space                 = worldSpace;

    XrViewState viewState{XR_TYPE_VIEW_STATE};
    za::U32     viewCount = 0;
    for (XrView& v : views)
    {
        v = XrView{XR_TYPE_VIEW};
    }
    XrResult located = XR_SUCCESS;
    QVR_TRACY_CALL("xrLocateViews", located = xrLocateViews(session, &locateInfo, &viewState, 2, &viewCount, views));
    const bool viewsOk = check(located, "xrLocateViews") && validStereo(viewCount, viewState.viewStateFlags);

    // The runtime's fields of view, once a session (questvis: what the eyes are drawn at, beside the images' size)
    if (viewsOk && !fovLogged)
    {
        fovLogged = true;
        for (int eye = 0; eye < 2; eye++)
        {
            const XrFovf& f = views[eye].fov;
            Con_Printf("VR: eye %d field of view (the runtime's): left %.2f right %.2f up %.2f down %.2f degrees (%.1f x %.1f)\n",
                       eye,
                       static_cast<double>(glm::degrees(f.angleLeft)),
                       static_cast<double>(glm::degrees(f.angleRight)),
                       static_cast<double>(glm::degrees(f.angleUp)),
                       static_cast<double>(glm::degrees(f.angleDown)),
                       static_cast<double>(glm::degrees(f.angleRight - f.angleLeft)),
                       static_cast<double>(glm::degrees(f.angleUp - f.angleDown)));
        }
    }
    // vr_fov_reduce: the views drawn and submitted narrower (each edge's tangent scaled; the eyes' size with it)
    if (viewsOk && fovReduceFactor() < 1.f)
    {
        for (XrView& v : views)
        {
            v.fov.angleLeft  = reducedFovAngle(v.fov.angleLeft);
            v.fov.angleRight = reducedFovAngle(v.fov.angleRight);
            v.fov.angleUp    = reducedFovAngle(v.fov.angleUp);
            v.fov.angleDown  = reducedFovAngle(v.fov.angleDown);
        }
    }
    for (int eye = 0; viewsOk && eye < 2; eye++)
    {
        frame.eyes[eye].pose = toPose(views[eye].pose, true);
        frame.eyes[eye].fov =
            {views[eye].fov.angleLeft, views[eye].fov.angleRight, views[eye].fov.angleUp, views[eye].fov.angleDown};
        lastEyes[eye] = frame.eyes[eye];
    }

    if (synced == XR_SUCCESS && userPresent())
        readInput(tracking.input);
    frame.gaze = gazeSpace != XR_NULL_HANDLE ? locateGaze(time) : Pose{}; // (vr_foveated_gaze)

    tracking.head = locate(viewSpace, time);
    keepLost(tracking.head, lastHead);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const int side    = handSide(h);
        tracking.hands[h] = locate(handSpaces[side], time);
        tracking.hands[h] = toLegacyPose(tracking.hands[h], side);
        keepLost(tracking.hands[h], lastHands[side]);
        tracking.gripInHand[h] = GripInRaw{};
        if ((tracking.hands[h].valid || lastHands[side].valid) && controller[side] != Controller::Other)
        {
            tracking.gripInHand[h] = legacyGripInRaw(controller[side] == Controller::Touch, side);
        }
    }
    // The tracked body, as the hands (vr_bodytrack_xr.cpp: its tracker made at the first focus, restarted when asked).
    bodytrack::xr::frame(instance, systemId, session, sessionState == XR_SESSION_STATE_FOCUSED);
    bodytrack::xr::locate(worldSpace, time);
    debugPose(tracking, frame); // (vr_debug_head_pose: unworn GPU tests)

    frame.shouldRender = viewsOk && frameState.shouldRender;
    // The runtime's menu has the focus (SteamVR's dashboard...), or the headset is off (vr_xr_user_presence): its last
    // frame again, nothing rendered.
    holding = frameState.shouldRender && haveLastViews &&
              (sessionState == XR_SESSION_STATE_VISIBLE || (sessionRunning && !userPresent())) &&
              vr_xr_unfocused.value != 0.f;
    absentHeld += holding && userAbsent ? 1 : 0;
    frame.hold = holding;
    if (!frameState.shouldRender)
    {
        timing.noRender++;
    }
    return true;
}

bool OpenXrBackend::frameActive() const
{
    return frameBegun && sessionRunning;
}

void OpenXrBackend::eyeResolution(int& width, int& height) const
{
    width  = swapchains[0].width;
    height = swapchains[0].height;
}

EyeSizes OpenXrBackend::eyeSizes() const
{
    EyeSizes s;
    s.recommendedWidth  = static_cast<int>(commonView.recommendedImageRectWidth);
    s.recommendedHeight = static_cast<int>(commonView.recommendedImageRectHeight);
    s.maxWidth          = static_cast<int>(commonView.maxImageRectWidth);
    s.maxHeight         = static_cast<int>(commonView.maxImageRectHeight);
    s.width             = swapchains[0].width;
    s.height            = swapchains[0].height;
    return s;
}

const HiddenArea* OpenXrBackend::hiddenArea(int eye) const
{
    return getVisibilityMask ? &hidden[eye] : nullptr;
}

bool OpenXrBackend::runtimeMenuOpen() const
{
    return sessionRunning && sessionState == XR_SESSION_STATE_VISIBLE;
}

bool OpenXrBackend::userPresent() const
{
    return !userAbsent || presenceIgnored() != nullptr;
}

const char* OpenXrBackend::presenceIgnored() const
{
    // (An unmanned run on a headset lying on a desk, which the runtime may well report unworn, must never pause: the
    // player's setting stays as it is, these runs are told apart by what only they do. Only asked while the headset
    // is off: the command line's scan costs nothing then.)
    // (-unattended before vr_debug_head_pose: such a run poses the head too, VR_ClientInit, deepquest2)
    return vr_xr_user_presence.value == 0.f  ? "vr_xr_user_presence 0"
           : VR_Unattended() != 0            ? "-unattended, an unmanned run"
           : vr_debug_head_pose.value != 0.f ? "vr_debug_head_pose 1"
           : cls.timedemo                    ? "a timedemo"
           : vr_fixed_frames.value != 0.f    ? "a scripted run, vr_fixed_frames 1"
                                             : nullptr;
}

const char* OpenXrBackend::systemName() const
{
    return system;
}

bool OpenXrBackend::arrayEyesWanted()
{
    return qvk_device()->tiler || vr_multiview.value != 0.f;
}

qvk_image OpenXrBackend::acquireEyeImage(int eye)
{
    if (arrayEyes) // (one image for both eyes: acquired by the first ask of the frame)
    {
        if (!arrayHeld)
        {
            arrayImage = acquireImage(swapchains[0]);
            arrayHeld  = arrayImage.id != 0;
        }
        return arrayHeld ? arrayImage : qvk_image{};
    }
    return acquireImage(swapchains[eye]);
}

qvk_image OpenXrBackend::eyeDensity(int eye) const
{
    const Swapchain& sc = swapchains[arrayEyes ? 0 : eye];
    return sc.acquired < sc.density.size() && eyeImagesFoveated() ? sc.density[sc.acquired] : qvk_image{};
}
void OpenXrBackend::releaseEyeImage(int eye)
{
    if (arrayEyes && (eye == 0 || !arrayHeld)) // (released with the right eye's: both layers drawn)
    {
        return;
    }
    releaseImage(swapchains[arrayEyes ? 0 : eye]);
    arrayHeld = false;
}

bool OpenXrBackend::holdEyes()
{
    holding = frameBegun && haveLastViews && frameState.shouldRender;
    return holding;
}

void OpenXrBackend::endFrame(bool rendered)
{
    if (!frameBegun)
    {
        return;
    }
    frameBegun = false;
    // An interrupted frame may hold a separate eye or panel too. Only ready images may be released.
    releaseImage(swapchains[0]);
    releaseImage(swapchains[1]);
    releaseImage(panel);
    arrayHeld = false;
    for (int eye = 0; eye < 2; eye++) // (SpaceWarp's images still acquired: given back, not shown)
    {
        if (spaceWarpAcquired[eye])
        {
            releaseSpaceWarpImages(eye);
            spaceWarpReleased[eye] = false;
        }
    }

    if (lateEnd || !endsLate())
    {
        collectFrame();
    }
    frameEnd        = FrameEnd{};
    auto& projViews = frameEnd.projViews;
    auto& layer     = frameEnd.layer;
    auto& endInfo   = frameEnd.info;
    auto& submitted = frameEnd.submitted;

    endInfo.displayTime          = frameState.predictedDisplayTime;
    endInfo.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;

    za::U32 count = 0;

    rendered        = rendered && !failedEyeRelease;
    const bool held = rendered && holding && haveLastViews;
    holding         = false;
    if (rendered && frameState.shouldRender)
    {
        for (int eye = 0; eye < 2; eye++)
        {
            if (held)
            {
                // The swapchains' last released images, with the poses they were rendered for (the spec: a
                // layer shows its swapchain's last released image).
                projViews[eye] = lastViews[eye];
                continue;
            }
            projViews[eye]      = XrCompositionLayerProjectionView{XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW};
            projViews[eye].pose = views[eye].pose;
            projViews[eye].fov  = views[eye].fov;
            projViews[eye].subImage.swapchain       = swapchains[arrayEyes ? 0 : eye].handle;
            projViews[eye].subImage.imageArrayIndex = arrayEyes ? static_cast<za::U32>(eye)
                                                                : 0u; // (the eyes' layers of one image)
            // The flipped Vulkan pass draws subimages from the top left, as OpenXR expects.
            const XrExtent2Di rect = eyeRects[eye];
            projViews[eye].subImage.imageRect.extent = rect.width > 0 && rect.height > 0
                                                           ? rect
                                                           : XrExtent2Di{swapchains[0].width, swapchains[0].height}; // (both eyes' size)
            projViews[eye].subImage.imageRect.offset = rect.width > 0 && rect.height > 0 ? eyeRectOrigins[eye]
                                                                                         : XrOffset2Di{0, 0};
            lastViews[eye] = projViews[eye]; // (no SpaceWarp chained: a held frame shows the colours alone)
        }
        haveLastViews = true;
        // SpaceWarp (vr_spacewarp.cpp): both eyes' motion vectors and depth released this frame
        if (!held && spaceWarpReleased[0] && spaceWarpReleased[1])
        {
            const Pose& d = spaceWarpFrame.appSpaceDelta;
            for (int eye = 0; eye < 2; eye++)
            {
                XrCompositionLayerSpaceWarpInfoFB& info = frameEnd.spaceWarp[eye];
                info            = XrCompositionLayerSpaceWarpInfoFB{XR_TYPE_COMPOSITION_LAYER_SPACE_WARP_INFO_FB};
                info.layerFlags = spaceWarpFrame.skip ? XR_COMPOSITION_LAYER_SPACE_WARP_INFO_FRAME_SKIP_BIT_FB : 0;
                info.motionVectorSubImage.swapchain = spaceWarpMotion[eye].handle;
                info.motionVectorSubImage.imageRect = {{0, 0}, {spaceWarpMotion[eye].width, spaceWarpMotion[eye].height}};
                info.appSpaceDeltaPose.orientation = {d.orientation.x, d.orientation.y, d.orientation.z, d.orientation.w};
                info.appSpaceDeltaPose.position = {d.position.x, d.position.y, d.position.z};
                info.depthSubImage.swapchain    = spaceWarpDepth[eye].handle;
                info.depthSubImage.imageRect    = {{0, 0}, {spaceWarpDepth[eye].width, spaceWarpDepth[eye].height}};
                info.minDepth                   = 0.f;
                info.maxDepth                   = 1.f;
                info.nearZ                      = spaceWarpFrame.nearZ;
                info.farZ                       = spaceWarpFrame.farZ;
                projViews[eye].next             = &info;
            }
            timing.spaceWarped++;
        }

        layer.space        = worldSpace;
        layer.viewCount    = 2;
        layer.views        = projViews;
        submitted[count++] = reinterpret_cast<const XrCompositionLayerBaseHeader*>(&layer);
        (held ? timing.held : timing.rendered)++;
    }
    else
    {
        timing.empty += panelPending ? 0 : 1;
    }

    XrCompositionLayerQuad& quad = frameEnd.quad;
    if (panelPending && frameState.shouldRender)
    {
        // Placed anew only after it was away for a while, not across a frame or two without
        // it (loading, a skipped 2D pass).
        if (!panelShown && realtime - panelLastShown > 1.0)
        {
            placePanel();
        }
        panelLastShown = realtime;

        quad.layerFlags                = XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT; // premultiplied
        quad.space                     = worldSpace;
        quad.eyeVisibility             = XR_EYE_VISIBILITY_BOTH;
        quad.subImage.swapchain        = panel.handle;
        quad.subImage.imageRect.extent = {panel.width, panel.height};
        quad.pose                      = panelPose;
        quad.size                      = {panelSize().x, panelSize().y};
        submitted[count++]             = reinterpret_cast<const XrCompositionLayerBaseHeader*>(&quad);
        timing.panels++;
    }
    panelShown   = panelPending && frameState.shouldRender;
    panelPending = false;

    endInfo.layerCount = count;
    endInfo.layers     = count ? submitted : nullptr;
    if (traceFramesLeft > 0)
    {
        const bool projected = count > 0 && submitted[0] == reinterpret_cast<const XrCompositionLayerBaseHeader*>(&layer);
        const bool quadSent = count > (projected ? 1u : 0u);
        traceFrame("xrEndFrame",
                   va(" (%u layer%s%s%s)",
                      count,
                      count == 1 ? "" : "s",
                      projected ? ": the eyes' projection" : "",
                      quadSent ? (projected ? " and the panel's quad" : ": the panel's quad") : ""));
    }
    frameEnd.held        = held;
    frameEnd.stallMs     = vr_debug_frame_stall_ms.value;
    spaceWarpReleased[0] = spaceWarpReleased[1] = false; // (the next frame's own)
    if (endsLate())
    {
        frameEnd.late       = true;
        const za::U64 place = qvk_queue_later([](void* backend) {
            static_cast<OpenXrBackend*>(backend)->callEndFrame();
        }, this);
        if (place)
        {
            latePlace = place;
            lateEnd   = true;
            return;
        }
        frameEnd.late = false;
    }
    // If posting xrEndFrame failed, wait for the releases and let the same
    // filter inspect their results before collectFrame clears the records.
    if (latePlace)
        qvk_queue_later_wait(latePlace);
    callEndFrame();
    collectFrame();
    frameEnded();
}

void OpenXrBackend::callEndFrame()
{
    FrameEnd&    end = frameEnd;
    const double t0  = Sys_DoubleTime();
    xrstall::debugStall(end.stallMs); // (as if the runtime held the frame)
    if (!end.late)                    // (the PC's window: its own state, the main thread's)
    {
        mirrorcap::debugEndWait();
    }
    // An image that could not be given back: a frame without the panel or SpaceWarp's, as when they are not drawn.
    for (int i = 0; i < numLateReleases; i++)
    {
        const LateRelease& r = lateReleases[i];
        if (!XR_FAILED(r.result))
            continue;
        // Only inspect the immutable description of this submission on the
        // recording thread. Remove a failed eye pair but keep a good quad.
        for (za::U32 j = 0; j < end.info.layerCount; ++j)
        {
            const bool quad = end.submitted[j] == reinterpret_cast<const XrCompositionLayerBaseHeader*>(&end.quad);
            if (quad ? r.handle == end.quad.subImage.swapchain
                     : (r.handle == end.projViews[0].subImage.swapchain || r.handle == end.projViews[1].subImage.swapchain))
            {
                if (j + 1 < end.info.layerCount)
                    end.submitted[j] = end.submitted[j + 1];
                --end.info.layerCount;
                if (!end.info.layerCount)
                    end.info.layers = nullptr;
                break;
            }
        }
        for (const auto& warp : end.spaceWarp)
            if (r.handle == warp.motionVectorSubImage.swapchain || r.handle == warp.depthSubImage.swapchain)
                end.projViews[0].next = end.projViews[1].next = nullptr;
    }
    QVR_TRACY_CALL("xrEndFrame", end.result = onGraphicsQueue([&] { return xrEndFrame(session, &end.info); }));
    end.at = Sys_DoubleTime();
    end.ms = (end.at - t0) * 1000.0;
}

void OpenXrBackend::collectFrame()
{
    if (!latePlace)
    {
        return;
    }
    qvk_queue_later_wait(latePlace);
    // (all taken out first: a failure prints, and a print can draw the screen, which comes back here)
    XrResult   results[maxLateReleases];
    const int  count = numLateReleases;
    const bool ended = lateEnd;
    for (int i = 0; i < count; i++)
    {
        const LateRelease& r = lateReleases[i];
        results[i]           = r.result;
        addTime(CallRelease, r.ms);
        if (XR_FAILED(r.result) && (r.handle == swapchains[0].handle || r.handle == swapchains[1].handle))
        {
            failedEyeRelease = true;
            haveLastViews    = false;
        }
        if (!ended && XR_FAILED(r.result)) // (collected within the frame: its end goes without them)
        {
            panelPending = panelPending && r.handle != panel.handle;
            for (int eye = 0; eye < 2; eye++)
            {
                spaceWarpReleased[eye] = spaceWarpReleased[eye] && r.handle != spaceWarpMotion[eye].handle &&
                                         r.handle != spaceWarpDepth[eye].handle;
            }
        }
    }
    latePlace       = 0;
    numLateReleases = 0;
    lateEnd         = false;
    for (int i = 0; i < count; i++)
    {
        released(results[i]);
    }
    if (ended)
    {
        frameEnded();
    }
}

void OpenXrBackend::frameEnded()
{
    // (copies: a failure prints, as in collectFrame)
    const FrameEnd& end   = frameEnd;
    const XrResult  ended = end.result;
    const za::U32   count = end.info.layerCount;
    const bool eyes = count && end.submitted[0] == reinterpret_cast<const XrCompositionLayerBaseHeader*>(&end.layer);
    const XrExtent2Di size  = end.projViews[0].subImage.imageRect.extent;
    const bool        held  = end.held;
    const double      endMs = end.ms;
    const double      endAt = end.at;
    if (!checkFrameCall(ended, "xrEndFrame"))
    {
        lostBy(ended, "xrEndFrame");
    }
    // The startup trace may cover only loading quads. Record the first actual eye submission too.
    if (firstProjection && eyes && XR_SUCCEEDED(ended))
    {
        firstProjection = false;
        step("first eye projection submitted: %dx%d, %u layers, held %d, xrEndFrame %d",
             size.width,
             size.height,
             count,
             int(held),
             int(ended));
    }
    destroyRetired(false);
    if (traceFramesLeft > 0)
    {
        // The last traced frame says so: a later crash's "last OpenXR step" isn't this frame's.
        if (--traceFramesLeft == 0)
        {
            step("frame %d: xrEndFrame returned; the first %d frames were traced, the next ones aren't",
                 tracedFrame,
                 tracedFrames);
        }
        tracedFrame++;
    }
    addTime(CallEnd, endMs);
    mirrorcap::frameEnded(endMs, endAt); // (the driver's cap on a background window's presents can wait in here)
    timing.frames++;
    // Held frames (the runtime holding them, as at the 2026-10-17 drop): said once as they start and end.
    xrstall::frame(frameWaitMs, endMs, static_cast<double>(frameState.predictedDisplayPeriod) * 1e-6, stateName(sessionState));
    frameWaitMs = 0.0;
}

void OpenXrBackend::retireSwapchain(Swapchain& sc)
{
    if (sc.handle == XR_NULL_HANDLE)
    {
        return;
    }
    retired.pushBack(Retired{sc.handle, qvk_frame_number(), 0});
    forget(sc);
}

void OpenXrBackend::forget(Swapchain& sc)
{
    for (auto& image : sc.images)
    {
        qvk_image_unwrap(&image);
    }
    for (auto& map : sc.density)
    {
        qvk_image_unwrap(&map);
    }
    sc = Swapchain{};
}

void OpenXrBackend::destroyRetired(bool all)
{
    za::SizeT kept = 0;
    for (Retired& r : retired)
    {
        if (all || (++r.frames > retireFrames && r.frame <= qvk_native_completed_frame()))
        {
            const XrSwapchain handle = r.handle;
            onGraphicsQueue([&]
            { return guarded("xrDestroySwapchain", [handle] { return xrDestroySwapchain(handle); }); });
        }
        else
        {
            retired[kept++] = r;
        }
    }
    retired.resize(kept);
}

double OpenXrBackend::timeCall(Call call, double since)
{
    return addTime(call, (Sys_DoubleTime() - since) * 1000.0);
}

double OpenXrBackend::addTime(Call call, double ms)
{
    CallTime& c = timing.calls[call];
    c.sum += ms;
    c.max = za::max(c.max, ms);
    c.count++;
    return ms;
}

bool OpenXrBackend::checkFrameCall(XrResult result, const char* what) const
{
    if (XR_SUCCEEDED(result))
    {
        return true;
    }
    char text[XR_MAX_RESULT_STRING_SIZE] = "";
    resultText(instance, result, text);
    xrstall::callFailed(what, static_cast<int>(result), text);
    return false;
}

bool OpenXrBackend::lostBy(XrResult result, const char* call)
{
    if (result != XR_ERROR_SESSION_LOST && result != XR_ERROR_INSTANCE_LOST)
    {
        return false;
    }
    if (!lostByResult)
    {
        lostByResult             = true;
        endReason                = SessionEnd::Lost;
        const bool  instanceLost = result == XR_ERROR_INSTANCE_LOST;
        const char* code         = instanceLost ? "XR_ERROR_INSTANCE_LOST" : "XR_ERROR_SESSION_LOST";
        noteState(code);
        xrruntime::logLine(va("%s %s: %s: the %s is lost, no loss event came first (states: %s)\n",
                              wallClock(),
                              call,
                              code,
                              instanceLost ? "runtime" : "session",
                              stateTrailText));
    }
    return true;
}

bool OpenXrBackend::loadThrottled() const
{
    if (cls.state != ca_connected || cls.signon >= SIGNONS || lastWaitMs < throttleWaitMs)
    {
        return false;
    }
    return Sys_DoubleTime() - lastWaitEnd < throttleRetry;
}

void OpenXrBackend::paceUnwaited()
{
    const XrDuration period = frameState.predictedDisplayPeriod; // (the last wait's; 0 after a failed one)
    const double seconds = period > 0 ? za::clamp(static_cast<double>(period) * 1e-9, 1.0 / 240.0, 1.0 / 30.0) : 1.0 / 90.0;
    const double now  = Sys_DoubleTime();
    const double wake = unwaitedLast + seconds;
    if (now < wake)
    {
        Sys_Sleep(static_cast<unsigned long>((wake - now) * 1000.0 + 0.5));
    }
    unwaitedLast = za::max(now, wake);
}

void OpenXrBackend::noteWaited()
{
    const double now = Sys_DoubleTime();
    if (timing.lastWaited >= 0.0)
    {
        const double ms = (now - timing.lastWaited) * 1000.0;
        timing.period.sum += ms;
        timing.period.max = za::max(timing.period.max, ms);
        timing.period.count++;
    }
    timing.lastWaited       = now;
    const XrDuration period = frameState.predictedDisplayPeriod;
    timing.periodNs         = static_cast<int>(period);
    if (timing.lastDisplay != 0 && period > 0)
    {
        const XrTime steps = (frameState.predictedDisplayTime - timing.lastDisplay + period / 2) / period;
        timing.missed += steps > 1 ? static_cast<int>(steps - 1) : 0;
        perfrec::xrFrame(steps > 1 ? static_cast<int>(steps - 1) : 0, static_cast<double>(period) * 1e-6);
    }
    VR_TracyDisplay(static_cast<double>(period) * 1e-6, timing.missed);
    timing.lastDisplay = frameState.predictedDisplayTime;

    if (timing.since < 0.0)
    {
        timing.since = now;
    }
    if (now - timing.since < 1.0)
    {
        return;
    }
    if (vr_xr_log_timing.value != 0.f)
    {
        za::String line = va(
            "%s xr %.1fs: %d frames (%d rendered, %d with SpaceWarp, %d last again, %d panel, %d empty, %d ended by the next "
            "frame; shouldRender off %d), "
            "%d display periods missed (%.2f ms), period %.2f/%.2f ms; ms avg/max:",
            wallClock(),
            now - timing.since,
            timing.frames,
            timing.rendered,
            timing.spaceWarped,
            timing.held,
            timing.panels,
            timing.empty,
            timing.endedLate,
            timing.noRender,
            timing.missed,
            timing.periodNs * 1e-6,
            timing.period.count ? timing.period.sum / timing.period.count : 0.0,
            timing.period.max);
        static constexpr const char* names[CallCount] =
            {"poll", "wait", "begin", "sync", "acquire", "waitimage", "release", "end"};
        for (int i = 0; i < CallCount; i++)
        {
            const CallTime& c = timing.calls[i];
            line += va(" %s %.2f/%.2f", names[i], c.sum / za::max(timing.frames, 1), c.max);
        }
        // (The desktop window's focus too: a driver's cap on a background window's presents showed as xrEndFrame's
        // time, 10 fps, the session FOCUSED.)
        line += va("; %s", stateName(sessionState));
        // The mirror's presents (GitHub issue #79: a present the display paced held the headset's frames).
        const MirrorPresents m = takeMirrorPresents();
        line += va("; window %s, %d presents (swap %.2f/%.2f ms), %d skipped",
                   windowUnfocused() ? "unfocused" : "focused",
                   m.presented,
                   m.presented ? m.swapMsSum / m.presented : 0.0,
                   m.swapMsMax,
                   m.skipped);
        if (m.capHz > 0.0)
        {
            line += va(" (at most %.0f Hz)", m.capHz);
        }
        line += "\n";
        xrruntime::logLine(line.cStr());
    }
    const XrTime lastDisplay = timing.lastDisplay;
    timing                   = Timing{};
    timing.since = timing.lastWaited = now;
    timing.lastDisplay               = lastDisplay;
}

void OpenXrBackend::fetchHiddenArea(int eye)
{
    hiddenStale[eye] = false;
    if (!getVisibilityMask)
    {
        return;
    }
    HiddenArea& h = hidden[eye];
    h.vertices.clear();
    h.indices.clear();

    XrVisibilityMaskKHR mask{XR_TYPE_VISIBILITY_MASK_KHR};
    if (!check(getVisibilityMask(session,
                                 XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO,
                                 static_cast<za::U32>(eye),
                                 XR_VISIBILITY_MASK_TYPE_HIDDEN_TRIANGLE_MESH_KHR,
                                 &mask),
               "xrGetVisibilityMaskKHR") ||
        mask.vertexCountOutput == 0 || mask.indexCountOutput < 3)
    {
        return;
    }
    za::Vector<XrVector2f> vertices(mask.vertexCountOutput);
    h.indices.resize(mask.indexCountOutput);
    mask.vertexCapacityInput = mask.vertexCountOutput;
    mask.vertices            = vertices.data();
    mask.indexCapacityInput  = mask.indexCountOutput;
    mask.indices             = h.indices.data();
    if (!check(getVisibilityMask(session,
                                 XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO,
                                 static_cast<za::U32>(eye),
                                 XR_VISIBILITY_MASK_TYPE_HIDDEN_TRIANGLE_MESH_KHR,
                                 &mask),
               "xrGetVisibilityMaskKHR"))
    {
        h.indices.clear();
        return;
    }
    h.indices.resize(mask.indexCountOutput - mask.indexCountOutput % 3);
    for (za::U32& i : h.indices)
    {
        if (i >= mask.vertexCountOutput)
        {
            h.indices.clear(); // malformed: none rather than garbage
            return;
        }
    }
    h.vertices.reserve(mask.vertexCountOutput);
    for (za::U32 i = 0; i < mask.vertexCountOutput; i++)
    {
        h.vertices.emplaceBack(vertices[i].x, vertices[i].y);
    }
}

bool OpenXrBackend::createSwapchain(
    Swapchain&            sc,
    za::I32               width,
    za::I32               height,
    XrSwapchainUsageFlags usage,
    const char*           what,
    za::I64               format,
    za::U32               arraySize)
{
    const auto            fmt        = static_cast<VkFormat>(format ? format : colorFormat);
    const bool            eye        = &sc == &swapchains[0] || &sc == &swapchains[1];
    const bool            depth      = (usage & XR_SWAPCHAIN_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT) != 0;
    const bool            srgb       = fmt == VK_FORMAT_R8G8B8A8_SRGB || fmt == VK_FORMAT_B8G8R8A8_SRGB;
    const bool            input      = eye && (graphics.input || graphics.meta);
    const VkFormat        viewFormat = fmt == VK_FORMAT_R8G8B8A8_SRGB   ? VK_FORMAT_R8G8B8A8_UNORM
                                       : fmt == VK_FORMAT_B8G8R8A8_SRGB ? VK_FORMAT_B8G8R8A8_UNORM
                                                                        : fmt;
    XrSwapchainCreateInfo info{XR_TYPE_SWAPCHAIN_CREATE_INFO};
    const auto            chain = [&](auto& entry)
    {
        entry.next = const_cast<void*>(info.next);
        info.next  = &entry;
    };
    XrSwapchainCreateInfoFoveationFB foveationInfo{XR_TYPE_SWAPCHAIN_CREATE_INFO_FOVEATION_FB};
    const bool                       density = eye && quest.swapchainNext(foveationInfo);
    if (density)
    {
        chain(foveationInfo);
    }
    if (eye)
    {
        usage |= XR_SWAPCHAIN_USAGE_TRANSFER_SRC_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT;
        if (graphics.input)
        {
            usage |= XR_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_KHR;
        }
    }
    #ifdef XR_META_vulkan_swapchain_create_info
    XrVulkanSwapchainCreateInfoMETA more{XR_TYPE_VULKAN_SWAPCHAIN_CREATE_INFO_META};
    if (input && !graphics.input)
    {
        more.additionalUsageFlags = VK_IMAGE_USAGE_INPUT_ATTACHMENT_BIT;
        chain(more);
    }
    #endif
    const VkFormat                           views[] = {fmt, viewFormat};
    XrVulkanSwapchainFormatListCreateInfoKHR list{XR_TYPE_VULKAN_SWAPCHAIN_FORMAT_LIST_CREATE_INFO_KHR};
    if (srgb)
    {
        usage |= XR_SWAPCHAIN_USAGE_MUTABLE_FORMAT_BIT;
        if (graphics.lists)
        {
            list.viewFormatCount = 2;
            list.viewFormats     = views;
            chain(list);
        }
    }
    info.usageFlags  = usage;
    info.format      = fmt;
    info.sampleCount = 1;
    info.width       = static_cast<za::U32>(width);
    info.height      = static_cast<za::U32>(height);
    info.faceCount   = 1;
    info.arraySize   = arraySize;
    info.mipCount    = 1;
    bool offered     = offeredFormats.empty(); // (none listed: the runtime's word is all there is)
    for (za::I64 f : offeredFormats)
    {
        offered = offered || f == fmt;
    }
    const za::U32 maxW = maxImageWidth ? maxImageWidth : 16384u;
    const za::U32 maxH = maxImageHeight ? maxImageHeight : 16384u;
    if (!offered || width <= 0 || height <= 0 || info.width > maxW || info.height > maxH || runtimeFaulted)
    {
        xrruntime::warn("OpenXR: %s not requested: %dx%d %s (%s)\n",
                        what,
                        width,
                        height,
                        formatName(fmt),
                        runtimeFaulted ? "the runtime crashed before"
                        : !offered     ? "a format the runtime doesn't offer"
                                       : va("a size outside 1..%ux%u", maxW, maxH));
        return false;
    }
    step("%s: requesting %dx%d %s (0x%llx), usage 0x%llx, %u sample, %u face, array %u, %u mip",
         what,
         width,
         height,
         formatName(fmt),
         static_cast<unsigned long long>(fmt),
         static_cast<unsigned long long>(usage),
         info.sampleCount,
         info.faceCount,
         info.arraySize,
         info.mipCount);
    const XrSession s       = session;
    XrSwapchain     handle  = XR_NULL_HANDLE;
    const XrResult  created = onGraphicsQueue([&]
    { return guarded(what, [s, &info, &handle] { return xrCreateSwapchain(s, &info, &handle); }); });
    if (runtimeFaulted || !check(created, what) || handle == XR_NULL_HANDLE)
    {
        if (handle != XR_NULL_HANDLE)
        {
            onGraphicsQueue([&]
            { return guarded("xrDestroySwapchain", [handle] { return xrDestroySwapchain(handle); }); });
        }
        if (eye && !runtimeFaulted && (density || input))
        {
            if (density)
            {
                quest.foveation = false;
                xrruntime::warn("OpenXR: runtime refused a density map. Retrying without foveation.\n");
            }
            else
            {
                graphics.input = graphics.meta = false;
                xrruntime::warn("OpenXR: runtime refused input attachments. Retrying without tile reads.\n");
            }
            return createSwapchain(sc, width, height, usage & ~XR_SWAPCHAIN_USAGE_INPUT_ATTACHMENT_BIT_KHR, what, format, arraySize);
        }
        return false;
    }
    sc.handle = handle;
    sc.width  = width;
    sc.height = height;
    // A failure from here on destroys it and empties the record: a handle kept with no images or bad ones would be
    // taken for a made swapchain (the panel's, next frame: ensurePanelSwapchain), its images acquired and never released.
    const auto failed = [this, &sc]
    {
        const XrSwapchain made = sc.handle;
        onGraphicsQueue([&] { return guarded("xrDestroySwapchain", [made] { return xrDestroySwapchain(made); }); });
        forget(sc);
        return false;
    };

    za::U32 imageCount = 0;
    step("%s: xrEnumerateSwapchainImages (the count)", what);
    const XrResult counted = guarded("xrEnumerateSwapchainImages", [handle, &imageCount] {
        return xrEnumerateSwapchainImages(handle, 0, &imageCount, nullptr);
    });
    if (runtimeFaulted || !check(counted, "xrEnumerateSwapchainImages (the count)") || imageCount == 0 || imageCount > 64)
    {
        xrruntime::warn("OpenXR: %s: %u images\n", what, imageCount);
        return failed();
    }
    za::Vector<XrSwapchainImageVulkanKHR> supplied(imageCount, XrSwapchainImageVulkanKHR{XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR});
    za::Vector<XrSwapchainImageFoveationVulkanFB> maps;
    if (density)
    {
        maps.resize(imageCount, XrSwapchainImageFoveationVulkanFB{XR_TYPE_SWAPCHAIN_IMAGE_FOVEATION_VULKAN_FB});
        for (za::U32 i = 0; i < imageCount; ++i)
        {
            supplied[i].next = &maps[i];
        }
    }
    step("%s: xrEnumerateSwapchainImages (%u Vulkan images)", what, imageCount);
    auto*          images     = reinterpret_cast<XrSwapchainImageBaseHeader*>(supplied.data());
    za::U32        filled     = 0;
    const XrResult enumerated = guarded("xrEnumerateSwapchainImages", [handle, imageCount, &filled, images] {
        return xrEnumerateSwapchainImages(handle, imageCount, &filled, images);
    });
    if (runtimeFaulted || !check(enumerated, "xrEnumerateSwapchainImages (the images)") || filled != imageCount)
    {
        return failed();
    }
    for (const auto& image : supplied)
    {
        if (!image.image)
        {
            xrruntime::warn("OpenXR: %s: the runtime returned a null image\n", what);
            return failed();
        }
    }
    for (const auto& map : maps)
    {
        if (!map.image || !map.width || !map.height)
        {
            xrruntime::warn("OpenXR: %s: missing density map. Retrying without foveation.\n", what);
            failed();
            quest.foveation = false;
            return createSwapchain(sc, width, height, usage, what, format, arraySize);
        }
    }
    const qvk_format like = viewFormat == VK_FORMAT_R16G16B16A16_SFLOAT  ? QVK_RGBA16F
                            : viewFormat == VK_FORMAT_D24_UNORM_S8_UINT  ? QVK_D24_S8
                            : viewFormat == VK_FORMAT_D32_SFLOAT_S8_UINT ? QVK_D32F_S8
                            : viewFormat == VK_FORMAT_D32_SFLOAT         ? QVK_D32F
                            : viewFormat == VK_FORMAT_D16_UNORM          ? QVK_D16
                            : viewFormat == VK_FORMAT_B8G8R8A8_UNORM     ? QVK_BGRA8
                                                                         : QVK_RGBA8;
    const qvk_image_desc
        desc{.name   = what,
             .format = like,
             .kind   = arraySize > 1 ? QVK_2D_ARRAY : QVK_2D,
             .width  = width,
             .height = height,
             .layers = static_cast<int>(arraySize),
             .use = QVK_DRAWN | (input ? QVK_TILE_READ : 0u) |
                    ((usage & (XR_SWAPCHAIN_USAGE_TRANSFER_SRC_BIT | XR_SWAPCHAIN_USAGE_TRANSFER_DST_BIT)) ? QVK_COPIED : 0u)};
    const VkImageLayout layout = depth ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL
                                       : VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    for (const auto& image : supplied)
    {
        sc.images.pushBack(qvk_image_wrap(image.image, &desc, fmt, layout));
    }
    for (const auto& map : maps)
    {
        const qvk_image_desc rate{.name   = "OpenXR density",
                                  .format = QVK_RG8,
                                  .kind   = desc.kind,
                                  .width  = static_cast<int>(map.width),
                                  .height = static_cast<int>(map.height),
                                  .layers = desc.layers,
                                  .use    = QVK_RATE};
        sc.density.pushBack(
            qvk_image_wrap(map.image, &rate, VK_FORMAT_R8G8_UNORM, VK_IMAGE_LAYOUT_FRAGMENT_DENSITY_MAP_OPTIMAL_EXT));
    }
    xrruntime::logLine(
        va("%s OpenXR: %s: %dx%d %s, %u images, %u sample, usage 0x%llx\n",
           wallClock(),
           what,
           width,
           height,
           formatName(fmt),
           imageCount,
           info.sampleCount,
           static_cast<unsigned long long>(usage)));
    return true;
}

bool OpenXrBackend::ensureSpaceWarpSwapchains()
{
    if (spaceWarpFailed || !quest.spaceWarp)
    {
        return false;
    }
    if (spaceWarpMotion[1].handle != XR_NULL_HANDLE && spaceWarpDepth[1].handle != XR_NULL_HANDLE)
    {
        return true;
    }
    constexpr za::I64 motionFormat = VK_FORMAT_R16G16B16A16_SFLOAT;
    za::I64           depthFormat  = 0;
    for (const VkFormat want :
         {VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D16_UNORM})
    {
        for (za::I64 f : offeredFormats)
        {
            depthFormat = !depthFormat && f == want ? want : depthFormat;
        }
    }
    const int w = quest.spaceWarpWidth, h = quest.spaceWarpHeight;
    bool      made = depthFormat != 0;
    for (int eye = 0; eye < 2 && made; eye++)
    {
        made = createSwapchain(spaceWarpMotion[eye],
                               w,
                               h,
                               XR_SWAPCHAIN_USAGE_SAMPLED_BIT | XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT,
                               eye ? "SpaceWarp motion (right eye)" : "SpaceWarp motion (left eye)",
                               motionFormat) &&
               createSwapchain(spaceWarpDepth[eye],
                               w,
                               h,
                               XR_SWAPCHAIN_USAGE_SAMPLED_BIT | XR_SWAPCHAIN_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                               eye ? "SpaceWarp depth (right eye)" : "SpaceWarp depth (left eye)",
                               depthFormat);
    }
    if (!made)
    {
        spaceWarpFailed = true;
        for (Swapchain* sc : {&spaceWarpMotion[0], &spaceWarpMotion[1], &spaceWarpDepth[0], &spaceWarpDepth[1]})
        {
            retireSwapchain(*sc);
        }
        Con_Warning("VR: SpaceWarp's motion and depth images could not be made (depth format %s): the game keeps the full rate\n",
                    depthFormat ? formatName(depthFormat) : "none offered");
        return false;
    }
    Con_Printf("VR: SpaceWarp on: motion vectors and depth %dx%d an eye (depth %s)\n", w, h, formatName(depthFormat));
    return true;
}

Backend::SpaceWarpImages OpenXrBackend::acquireSpaceWarpImages(int eye)
{
    SpaceWarpImages out;
    if (!frameBegun || eye < 0 || eye > 1 || spaceWarpAcquired[eye] || !ensureSpaceWarpSwapchains())
    {
        return out;
    }
    out.motion = acquireImage(spaceWarpMotion[eye]);
    if (!out.motion.id)
    {
        return SpaceWarpImages{};
    }
    out.depth = acquireImage(spaceWarpDepth[eye]);
    if (!out.depth.id)
    {
        releaseImage(spaceWarpMotion[eye]);
        return SpaceWarpImages{};
    }
    out.width              = spaceWarpMotion[eye].width;
    out.height             = spaceWarpMotion[eye].height;
    spaceWarpAcquired[eye] = true;
    return out;
}

void OpenXrBackend::releaseSpaceWarpImages(int eye)
{
    if (eye < 0 || eye > 1 || !spaceWarpAcquired[eye])
    {
        return;
    }
    spaceWarpAcquired[eye] = false;
    const bool motion      = releaseImage(spaceWarpMotion[eye]);
    const bool depth       = releaseImage(spaceWarpDepth[eye]);
    spaceWarpReleased[eye] = motion && depth;
}

const char* OpenXrBackend::formatName(za::I64 format)
{
    switch (format)
    {
        case VK_FORMAT_R8G8B8A8_UNORM:
            return "VK_FORMAT_R8G8B8A8_UNORM";
        case VK_FORMAT_R8G8B8A8_SRGB:
            return "VK_FORMAT_R8G8B8A8_SRGB";
        case VK_FORMAT_B8G8R8A8_UNORM:
            return "VK_FORMAT_B8G8R8A8_UNORM";
        case VK_FORMAT_B8G8R8A8_SRGB:
            return "VK_FORMAT_B8G8R8A8_SRGB";
        case VK_FORMAT_R16G16B16A16_SFLOAT:
            return "VK_FORMAT_R16G16B16A16_SFLOAT";
        case VK_FORMAT_D16_UNORM:
            return "VK_FORMAT_D16_UNORM";
        case VK_FORMAT_D24_UNORM_S8_UINT:
            return "VK_FORMAT_D24_UNORM_S8_UINT";
        case VK_FORMAT_D32_SFLOAT:
            return "VK_FORMAT_D32_SFLOAT";
        case VK_FORMAT_D32_SFLOAT_S8_UINT:
            return "VK_FORMAT_D32_SFLOAT_S8_UINT";
        default:
            return va("format %lld", static_cast<long long>(format));
    }
}

qvk_image OpenXrBackend::acquireImage(Swapchain& sc)
{
    // A timeout or failed wait leaves the oldest acquisition pending. Retry
    // that wait before acquiring another image, even across frames.
    double t0{};
    collectFrame(); // (its last image is given back; a frame without eyes takes the panel's after its end)
    if (sc.state == Swapchain::State::Ready)
    {
        return {};
    }
    if (sc.state == Swapchain::State::Idle)
    {
        XrSwapchainImageAcquireInfo acquireInfo{XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO};
        traceFrame("xrAcquireSwapchainImage, xrWaitSwapchainImage",
                   &sc == &panel           ? " (the panel)"
                   : &sc == &swapchains[0] ? " (the left eye)"
                                           : " (the right eye)");
        t0                = Sys_DoubleTime();
        XrResult acquired = XR_SUCCESS;
        QVR_TRACY_CALL("xrAcquireSwapchainImage", acquired = besideGraphicsQueue([&] {
            return xrAcquireSwapchainImage(sc.handle, &acquireInfo, &sc.acquired);
        }));
        timeCall(CallAcquire, t0);
        if (!check(acquired, "xrAcquireSwapchainImage"))
        {
            lostBy(acquired, "xrAcquireSwapchainImage");
            return {};
        }
        sc.state = Swapchain::State::Waiting;
    }

    XrSwapchainImageWaitInfo waitInfo{XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
    waitInfo.timeout = XR_INFINITE_DURATION;
    t0               = Sys_DoubleTime();
    XrResult waited  = XR_SUCCESS;
    QVR_TRACY_CALL("xrWaitSwapchainImage", waited = xrWaitSwapchainImage(sc.handle, &waitInfo));
    timeCall(CallWaitImage, t0);
    if (waited == XR_TIMEOUT_EXPIRED || !check(waited, "xrWaitSwapchainImage"))
    {
        lostBy(waited, "xrWaitSwapchainImage");
        return {};
    }
    sc.state         = Swapchain::State::Ready;
    const auto index = sc.acquired;
    if (index >= sc.images.size())
    {
        xrruntime::warn("OpenXR: acquired image %u outside the swapchain\n", index);
        releaseImage(sc);
        return {};
    }
    return sc.images[index];
}

bool OpenXrBackend::releaseImage(Swapchain& sc)
{
    if (sc.state != Swapchain::State::Ready)
    {
        return false;
    }
    traceFrame("xrReleaseSwapchainImage",
               &sc == &panel           ? " (the panel)"
               : &sc == &swapchains[0] ? " (the left eye)"
                                       : " (the right eye)");
    // On either thread: this record alone.
    const auto release = [](void* record)
    {
        LateRelease&                r = *static_cast<LateRelease*>(record);
        XrSwapchainImageReleaseInfo info{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
        const double                t0 = Sys_DoubleTime();
        QVR_TRACY_CALL("xrReleaseSwapchainImage",
                       r.result = onGraphicsQueue([&] { return xrReleaseSwapchainImage(r.handle, &info); }));
        r.ms = (Sys_DoubleTime() - t0) * 1000.0;
    };
    sc.state = Swapchain::State::Idle;
    if (endsLate() && numLateReleases < maxLateReleases)
    {
        LateRelease& r = lateReleases[numLateReleases];
        r              = LateRelease{sc.handle};
        if (const za::U64 place = qvk_queue_later(release, &r))
        {
            latePlace = place;
            numLateReleases++;
            return true; // (a failure is said at the collection)
        }
    }
    LateRelease now{sc.handle};
    release(&now);
    addTime(CallRelease, now.ms);
    if (XR_FAILED(now.result) && (&sc == &swapchains[0] || &sc == &swapchains[1]))
    {
        failedEyeRelease = true;
        haveLastViews    = false;
    }
    return released(now.result);
}

bool OpenXrBackend::released(XrResult result)
{
    lostBy(result, "xrReleaseSwapchainImage");
    return check(result, "xrReleaseSwapchainImage");
}

Pose OpenXrBackend::toPose(const XrPosef& p, bool valid)
{
    Pose pose;
    pose.position    = {p.position.x, p.position.y, p.position.z};
    pose.orientation = glm::quat{p.orientation.w, p.orientation.x, p.orientation.y, p.orientation.z};
    pose.valid       = valid;
    return pose;
}

// The eyes' gaze (XR_EXT_eye_gaze_interaction): valid only while the eye tracker tracks it (not in a blink).
Pose OpenXrBackend::locateGaze(XrTime time) const
{
    XrSpaceLocation location{XR_TYPE_SPACE_LOCATION};
    if (!XR_SUCCEEDED(xrLocateSpace(gazeSpace, worldSpace, time, &location)))
    {
        return Pose{};
    }
    constexpr XrSpaceLocationFlags needed = XR_SPACE_LOCATION_ORIENTATION_VALID_BIT | XR_SPACE_LOCATION_ORIENTATION_TRACKED_BIT;
    return toPose(location.pose, (location.locationFlags & needed) == needed);
}

Pose OpenXrBackend::locate(XrSpace space, XrTime time) const
{
    XrSpaceVelocity velocity{XR_TYPE_SPACE_VELOCITY};
    XrSpaceLocation location{XR_TYPE_SPACE_LOCATION};
    location.next = &velocity;
    if (!XR_SUCCEEDED(xrLocateSpace(space, worldSpace, time, &location)))
    {
        return Pose{};
    }

    constexpr XrSpaceLocationFlags needed = XR_SPACE_LOCATION_POSITION_VALID_BIT | XR_SPACE_LOCATION_ORIENTATION_VALID_BIT;
    Pose pose = toPose(location.pose, (location.locationFlags & needed) == needed);

    constexpr XrSpaceVelocityFlags velNeeded = XR_SPACE_VELOCITY_LINEAR_VALID_BIT | XR_SPACE_VELOCITY_ANGULAR_VALID_BIT;
    if (pose.valid && (velocity.velocityFlags & velNeeded) == velNeeded)
    {
        pose.linearVelocity  = {velocity.linearVelocity.x, velocity.linearVelocity.y, velocity.linearVelocity.z};
        pose.angularVelocity = {velocity.angularVelocity.x, velocity.angularVelocity.y, velocity.angularVelocity.z};
        pose.velocityValid   = true;
    }
    return pose;
}

bool OpenXrBackend::createSwapchains()
{
    za::U32 viewCount = 0;
    if (!check(xrEnumerateViewConfigurationViews(instance, systemId, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 0, &viewCount, nullptr),
               "xrEnumerateViewConfigurationViews"))
        return false;
    if (viewCount != 2)
    {
        Con_Warning("OpenXR: expected 2 views, got %u\n", viewCount);
        return false;
    }

    XrViewConfigurationView configViews[2]{{XR_TYPE_VIEW_CONFIGURATION_VIEW}, {XR_TYPE_VIEW_CONFIGURATION_VIEW}};
    if (!check(xrEnumerateViewConfigurationViews(instance, systemId, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 2, &viewCount, configViews),
               "xrEnumerateViewConfigurationViews"))
        return false;
    const auto& left  = configViews[0];
    const auto& right = configViews[1];
    if (viewCount != 2 || !left.recommendedImageRectWidth || !left.recommendedImageRectHeight ||
        !right.recommendedImageRectWidth || !right.recommendedImageRectHeight)
    {
        xrruntime::warn("OpenXR: invalid stereo view sizes %ux%u and %ux%u\n",
                        left.recommendedImageRectWidth,
                        left.recommendedImageRectHeight,
                        right.recommendedImageRectWidth,
                        right.recommendedImageRectHeight);
        return false;
    }

    // Both the renderer and array swapchains use one extent. Cover both
    // recommendations where possible, within both eyes' limits.
    commonView            = left;
    const auto sharedAxis = [](za::U32 a, za::U32 b, za::U32 maxA, za::U32 maxB, za::U32& limit)
    {
        limit = za::min(maxA ? maxA : a, maxB ? maxB : b);
        return za::min(za::max(a, b), limit);
    };
    commonView.recommendedImageRectWidth  = sharedAxis(left.recommendedImageRectWidth,
                                                       right.recommendedImageRectWidth,
                                                       left.maxImageRectWidth,
                                                       right.maxImageRectWidth,
                                                       commonView.maxImageRectWidth);
    commonView.recommendedImageRectHeight = sharedAxis(left.recommendedImageRectHeight,
                                                       right.recommendedImageRectHeight,
                                                       left.maxImageRectHeight,
                                                       right.maxImageRectHeight,
                                                       commonView.maxImageRectHeight);
    Con_Printf("OpenXR: recommended %ux%u per eye, largest %ux%u\n",
               commonView.recommendedImageRectWidth,
               commonView.recommendedImageRectHeight,
               commonView.maxImageRectWidth,
               commonView.maxImageRectHeight);
    xrruntime::logLine(
        va("OpenXR: eyes: recommended %ux%u (%.1f Mpx), largest %ux%u, %u samples recommended\n",
           commonView.recommendedImageRectWidth,
           commonView.recommendedImageRectHeight,
           commonView.recommendedImageRectWidth * commonView.recommendedImageRectHeight * 1e-6,
           commonView.maxImageRectWidth,
           commonView.maxImageRectHeight,
           commonView.recommendedSwapchainSampleCount));

    // Quake renders gamma-encoded colours: an sRGB swapchain written without sRGB
    // conversion hands them to the compositor unchanged.
    step("xrEnumerateSwapchainFormats");
    za::U32 formatCount = 0;
    if (!check(xrEnumerateSwapchainFormats(session, 0, &formatCount, nullptr), "xrEnumerateSwapchainFormats"))
    {
        return false;
    }
    za::Vector<za::I64> formats(formatCount);
    if (formatCount && !check(xrEnumerateSwapchainFormats(session, formatCount, &formatCount, formats.data()),
                              "xrEnumerateSwapchainFormats"))
    {
        return false;
    }
    formats.resize(formatCount);
    offeredFormats = formats;

    za::String offered;
    for (za::I64 f : formats)
    {
        offered += va("%s%s", offered.empty() ? "" : " ", formatName(f));
    }
    xrruntime::logLine(va("OpenXR: swapchain formats offered (the runtime's order of preference): %s\n", offered.cStr()));
    // Horizon interprets UNORM as sRGB and keeps compression. Elsewhere render
    // gamma-encoded values to the UNORM view of a mutable sRGB swapchain.
    const auto has = [&](VkFormat wanted)
    {
        for (const auto offeredFormat : formats)
        {
            if (offeredFormat == wanted)
            {
                return true;
            }
        }
        return false;
    };
    if (VR_Android() && has(VK_FORMAT_R8G8B8A8_UNORM))
        colorFormat = VK_FORMAT_R8G8B8A8_UNORM;
    else if (has(VK_FORMAT_R8G8B8A8_SRGB))
        colorFormat = VK_FORMAT_R8G8B8A8_SRGB;
    else if (has(VK_FORMAT_B8G8R8A8_SRGB))
        colorFormat = VK_FORMAT_B8G8R8A8_SRGB;
    else if (has(VK_FORMAT_R8G8B8A8_UNORM))
        colorFormat = VK_FORMAT_R8G8B8A8_UNORM;
    else if (has(VK_FORMAT_B8G8R8A8_UNORM))
        colorFormat = VK_FORMAT_B8G8R8A8_UNORM;
    else
    {
        xrruntime::warn("OpenXR: no supported colour format in %s\n", offered.cStr());
        lastCheck = XR_ERROR_SWAPCHAIN_FORMAT_UNSUPPORTED;
        return false;
    }
    xrruntime::logLine(va("OpenXR: swapchain format chosen: %s\n", formatName(colorFormat)));
    Con_Printf("OpenXR: swapchain format %s (0x%llx)\n",
               formatName(colorFormat),
               static_cast<unsigned long long>(colorFormat));
    return createEyeSwapchains();
}

bool OpenXrBackend::createEyeSwapchains()
{
    const float scale = CLAMP(0.5f, vr_xr_eye_scale.value, 1.f);
    eyeScaleMade      = vr_xr_eye_scale.value;
    const auto scaled = [scale](za::U32 recommended, za::U32 largest)
    {
        const za::I32 size = static_cast<za::I32>(static_cast<float>(recommended) * scale + 0.5f);
        return za::min(za::max(size, za::I32{64}), static_cast<za::I32>(za::max(largest, recommended)));
    };
    const za::I32 w = scaled(commonView.recommendedImageRectWidth, commonView.maxImageRectWidth);
    const za::I32 h = scaled(commonView.recommendedImageRectHeight, commonView.maxImageRectHeight);
    clearTrackingHistory();
    if (scale != 1.f)
    {
        xrruntime::note("OpenXR: eye images %dx%d: %.2f of the runtime's recommended %ux%u (vr_xr_eye_scale)\n",
                        w,
                        h,
                        scale,
                        commonView.recommendedImageRectWidth,
                        commonView.recommendedImageRectHeight);
    }
    const auto destroyBoth = [this]
    {
        for (Swapchain& sc : swapchains)
        {
            retireSwapchain(sc); // (destroyed a few frames on: the last frames may still show them)
        }
    };
    const auto createBoth = [this, w, h, &destroyBoth]
    {
        destroyBoth();
        arrayHeld = false;
        // questopt6e: one swapchain of two-layer images for both eyes (swapchains[1] none)
        arrayEyes = arrayEyesWanted();
        if (arrayEyes)
        {
            return createSwapchain(swapchains[0],
                                   w,
                                   h,
                                   XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT,
                                   "xrCreateSwapchain (both eyes' layers)",
                                   0,
                                   2);
        }
        return createSwapchain(swapchains[0], w, h, XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT, "xrCreateSwapchain (left eye)") &&
               createSwapchain(swapchains[1], w, h, XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT, "xrCreateSwapchain (right eye)");
    };
    if (!createBoth())
    {
        // Once more in plain VK_FORMAT_R8G8B8A8_UNORM (the colours paler: not sRGB) when the runtime offers it, after a
        // failure or a caught crash: the fresh swapchains are new objects in the runtime.
        bool rgba8 = false;
        for (za::I64 f : offeredFormats)
        {
            rgba8 = rgba8 || f == VK_FORMAT_R8G8B8A8_UNORM;
        }
        if (colorFormat == VK_FORMAT_R8G8B8A8_UNORM || !rgba8)
        {
            return false;
        }
        xrruntime::warn("OpenXR: %s failed. Retrying VK_FORMAT_R8G8B8A8_UNORM.\n", formatName(colorFormat));
        const bool faulted = runtimeFaulted;
        runtimeFaulted     = false;
        colorFormat        = VK_FORMAT_R8G8B8A8_UNORM;
        lastCheck          = XR_SUCCESS;
        if (!createBoth())
        {
            runtimeFaulted = runtimeFaulted || faulted;
            return false;
        }
        Con_Warning("OpenXR: using VK_FORMAT_R8G8B8A8_UNORM. Headset colours may be paler.\n");
    }
    Con_Printf("OpenXR: %dx%d per eye\n", w, h);
    xrruntime::logLine(
        va("OpenXR: eye images %dx%d (%.1f Mpx; vr_xr_eye_scale %g), rendered at vr_render_scale %g, "
           "vr_xr_unfocused %g\n",
           w,
           h,
           w * h * 1e-6,
           scale,
           vr_render_scale.value,
           vr_xr_unfocused.value));
    return true;
}

} // namespace qvr::oxr

#endif // QVR_HAVE_OPENXR
