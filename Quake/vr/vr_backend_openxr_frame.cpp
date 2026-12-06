// vr_backend_openxr_frame.cpp -- the frame loop and the swapchains (vr_backend_openxr.cpp): xrWaitFrame/xrBeginFrame,
// the views and the head, the eye images, xrEndFrame and its layers, the calls timed, the hidden area, the swapchains
// made and their images.

#include "vr_bodytrack_xr.hpp"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cvar.h"
#include "q_gl.h"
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
#include "vr_backend_openxr_internal.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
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
    const Pose      head    = tracking.head;
    const glm::vec3 forward = head.orientation * glm::vec3{0.f, 0.f, -1.f};
    const glm::quat yaw     = glm::angleAxis(za::atan2(-forward.x, -forward.z), glm::vec3{0.f, 1.f, 0.f});
    const glm::quat posed   = yaw * glm::angleAxis(-glm::radians(vr_debug_head_pitch.value), glm::vec3{1.f, 0.f, 0.f});
    const glm::vec3 place{head.position.x, vr_debug_head_height.value, head.position.z};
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

} // namespace

bool OpenXrBackend::beginFrame(TrackingState& tracking, FrameState& frame)
{
    frame.shouldRender = false;
    frame.hold         = false;

    if (frameBegun)
    {
        // The previous frame was not rendered, nor finished after its panel's copy (vr_panel.cpp): the screen not
        // drawn (a load, scr_disabled_for_loading).
        timing.endedLate++;
        endFrame(false);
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
    // (vr_xr_eye_array: both eyes are swapchains[0]'s layers; its foveation set once, as both "eyes")
    const XrSwapchain eyeHandles[2] = {swapchains[0].handle, arrayEyes ? swapchains[0].handle : swapchains[1].handle};
    // (Android: the refresh rate, CPU/GPU levels, foveation when changed; sfovdepth: the eyes' foveated runtime depth too)
    quest.apply(session, eyeHandles, arrayDepthMode == 1 ? arrayDepth.handle : XR_NULL_HANDLE);
    if (VR_Android() && (vr_xr_eye_scale.value != eyeScaleMade || arrayEyesWanted() != arrayEyes ||
                         (arrayEyes && arrayDepthWanted() != arrayDepthMode))) // qfov3: resized mid-game (A/Bs)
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
        quest.apply(session, freshHandles, arrayDepthMode == 1 ? arrayDepth.handle : XR_NULL_HANDLE);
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
    const XrResult begun = xrBeginFrame(session, &beginInfo);
    timeCall(CallBegin, t0);
    profile::end();
    if (!check(begun, "xrBeginFrame"))
    {
        return !lostBy(begun, "xrBeginFrame");
    }
    frameBegun = true;
    QVR_PROFILE("tracking"); // the actions' sync, the views, the controllers

    t0 = Sys_DoubleTime();
    const XrActiveActionSet active{actionSet, XR_NULL_PATH};
    XrActionsSyncInfo       syncInfo{XR_TYPE_ACTIONS_SYNC_INFO};
    syncInfo.countActiveActionSets = 1;
    syncInfo.activeActionSets      = &active;
    traceFrame("xrSyncActions, xrLocateViews, the controllers");
    QVR_TRACY_CALL("xrSyncActions", xrSyncActions(session, &syncInfo));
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
    const bool viewsOk = check(located, "xrLocateViews") && viewCount == 2 &&
                         (viewState.viewStateFlags & XR_VIEW_STATE_ORIENTATION_VALID_BIT);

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
    if (fovReduceFactor() < 1.f)
    {
        for (XrView& v : views)
        {
            v.fov.angleLeft  = reducedFovAngle(v.fov.angleLeft);
            v.fov.angleRight = reducedFovAngle(v.fov.angleRight);
            v.fov.angleUp    = reducedFovAngle(v.fov.angleUp);
            v.fov.angleDown  = reducedFovAngle(v.fov.angleDown);
        }
    }
    for (int eye = 0; eye < 2; eye++)
    {
        frame.eyes[eye].pose = toPose(views[eye].pose, viewsOk);
        frame.eyes[eye].fov =
            {views[eye].fov.angleLeft, views[eye].fov.angleRight, views[eye].fov.angleUp, views[eye].fov.angleDown};
    }

    readInput(tracking.input);
    if (!userPresent())
    {
        // The headset off (vr_xr_user_presence): the controllers left lying about press nothing (from PR #75).
        tracking.input = InputState{};
    }
    frame.gaze = gazeSpace != XR_NULL_HANDLE ? locateGaze(time) : Pose{}; // (vr_foveated_gaze)

    tracking.head = locate(viewSpace, time);
    if (tracking.head.valid)
    {
        lastHead = tracking.head;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const int side         = handSide(h);
        tracking.hands[h]      = locate(handSpaces[side], time);
        tracking.gripInHand[h] = GripInRaw{};
        if (vr_controller_legacy_pose.value)
        {
            tracking.hands[h] = toLegacyPose(tracking.hands[h], side);
            if (tracking.hands[h].valid && controller[side] != Controller::Other)
            {
                tracking.gripInHand[h] = legacyGripInRaw(controller[side] == Controller::Touch, side);
            }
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
    s.recommendedWidth  = static_cast<int>(configViews[0].recommendedImageRectWidth);
    s.recommendedHeight = static_cast<int>(configViews[0].recommendedImageRectHeight);
    s.maxWidth          = static_cast<int>(configViews[0].maxImageRectWidth);
    s.maxHeight         = static_cast<int>(configViews[0].maxImageRectHeight);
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
    // (-unattended before vr_debug_head_pose: such a run poses the head too, VR_Init, deepquest2)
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
    // (vr_xr_eye_array: the Quest's eyes as one swapchain of two-layer images while single-pass stereo is on, so its
    // multiview pass draws straight into them, foveated; questopt6e)
    return VR_Android() && vr_stereo_single.value != 0.f && vr_xr_eye_array.value != 0.f;
}

int OpenXrBackend::arrayDepthWanted() const
{
    // (sfovdepth: 1 foveated, 2 plain; none once refused this session)
    return arrayDepthRefused ? 0 : za::clamp(static_cast<int>(vr_xr_eye_depth_swapchain.value), 0, 2);
}

bool OpenXrBackend::createArrayDepth(za::I32 width, za::I32 height)
{
    // sfovdepth (perf_1207/singlepass.md S1): the two-layer image's depth made by the runtime, beside the image (the
    // same size, two layers, as many images), foveation-capable and given the image's profile at mode 1 (apply): the
    // driver refused every foveated depth texture of ours (0x8BFF, singlepass), the runtime's may be foveated its way.
    const int mode = arrayDepthWanted();
    if (mode == 0)
    {
        return false;
    }
    // (a depth with stencil, as the renderer's own: GL_DEPTH24_STENCIL8, else GL_DEPTH32F_STENCIL8)
    za::I64 format = 0;
    for (const za::I64 want : {static_cast<za::I64>(0x88F0), static_cast<za::I64>(0x8CAD)})
    {
        for (za::I64 f : offeredFormats)
        {
            format = !format && f == want ? want : format;
        }
    }
    arrayDepthMode = mode;
    const bool made = format != 0 &&
                      createSwapchain(arrayDepth,
                                      width,
                                      height,
                                      XR_SWAPCHAIN_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                                      mode == 1 ? "xrCreateSwapchain (eyes' depth, foveated)" : "xrCreateSwapchain (eyes' depth)",
                                      format,
                                      2);
    const za::SizeT images = arrayDepth.images.size(), colourImages = swapchains[0].images.size();
    if (!made || images != colourImages)
    {
        if (made) // (as many as the image's, or the framebuffers kept per pair run out)
        {
            retireSwapchain(arrayDepth);
        }
        arrayDepth        = Swapchain{};
        arrayDepthMode    = 0;
        arrayDepthRefused = true;
        Con_Warning(
            "VR: the eyes' depth swapchain (vr_xr_eye_depth_swapchain %d) not made (%s): single-pass keeps "
            "the game's own depth\n",
            mode,
            !format ? "no depth/stencil format offered"
            : !made
                ? "the runtime refused it"
                : va("%u images against the image's %u", static_cast<unsigned>(images), static_cast<unsigned>(colourImages)));
        return false;
    }
    Con_Printf("VR: the eyes' depth from the runtime: %dx%d, 2 layers, %s, %u images%s\n",
               width,
               height,
               glFormatName(format),
               static_cast<unsigned>(images),
               mode == 1 ? ", foveation-capable" : "");
    return true;
}

unsigned OpenXrBackend::acquireEyeImage(int eye)
{
    if (arrayEyes) // (one image for both eyes: acquired by the first ask of the frame)
    {
        if (!arrayHeld)
        {
            arrayImage = acquireImage(swapchains[0]);
            arrayHeld  = arrayImage != 0;
            // sfovdepth: the eyes' runtime depth with it (none this frame: the renderer's own depth)
            if (arrayHeld && arrayDepth.handle != XR_NULL_HANDLE && !arrayDepthHeld)
            {
                arrayDepthImage = acquireImage(arrayDepth);
                arrayDepthHeld  = arrayDepthImage != 0;
            }
        }
        return arrayHeld ? arrayImage : 0;
    }
    return acquireImage(swapchains[eye]);
}

void OpenXrBackend::releaseArrayDepth()
{
    if (arrayDepthHeld) // (sfovdepth: given back before the image it was drawn with)
    {
        releaseImage(arrayDepth);
        arrayDepthHeld = false;
    }
}

void OpenXrBackend::refuseEyeDepthImages()
{
    if (!arrayDepthRefused)
    {
        arrayDepthRefused = true;
        xrruntime::note("OpenXR: the eyes' runtime depth refused by the driver: new eye images without it\n");
    }
}

void OpenXrBackend::releaseEyeImage(int eye)
{
    if (arrayEyes && (eye == 0 || !arrayHeld)) // (released with the right eye's: both layers drawn)
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    if (arrayEyes)
    {
        releaseArrayDepth();
    }
    releaseImage(swapchains[arrayEyes ? 0 : eye]);
    arrayHeld = false;
    timeCall(CallRelease, t0);
}

void OpenXrBackend::endFrame(bool rendered)
{
    if (!frameBegun)
    {
        return;
    }
    frameBegun = false;
    releaseArrayDepth();
    if (arrayHeld) // (vr_xr_eye_array: the right eye not drawn: its image given back with what the left drew)
    {
        releaseImage(swapchains[0]);
        arrayHeld = false;
    }
    for (int eye = 0; eye < 2; eye++) // (SpaceWarp's images still acquired: given back, not shown)
    {
        if (spaceWarpAcquired[eye])
        {
            releaseSpaceWarpImages(eye);
            spaceWarpReleased[eye] = false;
        }
    }

    XrCompositionLayerProjectionView  projViews[2]{};
    XrCompositionLayerSpaceWarpInfoFB spaceWarpInfo[2]{};
    XrCompositionLayerProjection      layer{XR_TYPE_COMPOSITION_LAYER_PROJECTION};

    XrFrameEndInfo endInfo{XR_TYPE_FRAME_END_INFO};
    endInfo.displayTime          = frameState.predictedDisplayTime;
    endInfo.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;

    const XrCompositionLayerBaseHeader* submitted[2];
    za::U32                             count = 0;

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
            projViews[eye].subImage.imageArrayIndex = arrayEyes ? static_cast<za::U32>(eye) : 0u; // (vr_xr_eye_array)
            // (vr_eye_subimage: the eye drawn into the image's lower left part, the compositor scales it; the [?] of
            // GL's origin for imageRect on the Quest's runtime: C4 checks it)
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
                XrCompositionLayerSpaceWarpInfoFB& info = spaceWarpInfo[eye];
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

    XrCompositionLayerQuad quad{XR_TYPE_COMPOSITION_LAYER_QUAD};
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
    const double t0 = Sys_DoubleTime();
    xrstall::debugStall(); // (vr_debug_frame_stall_ms: as if the runtime held the frame)
    XrResult ended = XR_SUCCESS;
    QVR_TRACY_CALL("xrEndFrame", ended = xrEndFrame(session, &endInfo));
    if (!checkFrameCall(ended, "xrEndFrame"))
    {
        lostBy(ended, "xrEndFrame");
    }
    destroyRetired(false);
    spaceWarpReleased[0] = spaceWarpReleased[1] = false; // (the next frame's own)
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
    const double endMs = timeCall(CallEnd, t0);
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
    Retired* slot = nullptr;
    for (Retired& r : retired)
    {
        if (r.handle == XR_NULL_HANDLE)
        {
            slot = &r;
            break;
        }
    }
    if (!slot) // (all taken: the longest retired goes now)
    {
        slot = &retired[0];
        for (Retired& r : retired)
        {
            slot = r.frames > slot->frames ? &r : slot;
        }
        const XrSwapchain old = slot->handle;
        guarded("xrDestroySwapchain", [old] { return xrDestroySwapchain(old); });
    }
    slot->handle = sc.handle;
    slot->frames = 0;
    sc           = Swapchain{};
}

void OpenXrBackend::destroyRetired(bool all)
{
    for (Retired& r : retired)
    {
        if (r.handle != XR_NULL_HANDLE && (all || ++r.frames > retireFrames))
        {
            const XrSwapchain handle = r.handle;
            guarded("xrDestroySwapchain", [handle] { return xrDestroySwapchain(handle); });
            r = Retired{};
        }
    }
}

double OpenXrBackend::timeCall(Call call, double since)
{
    CallTime&    c  = timing.calls[call];
    const double ms = (Sys_DoubleTime() - since) * 1000.0;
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
        // (The swap interval as the driver reports it: 1 though the game set 0, the driver forces vsync.)
        line += va("; window %s, %d presents (swap %.2f/%.2f ms, interval %d), %d skipped",
                   windowUnfocused() ? "unfocused" : "focused",
                   m.presented,
                   m.presented ? m.swapMsSum / m.presented : 0.0,
                   m.swapMsMax,
                   SDL_GL_GetSwapInterval(),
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
    const za::I64                    fmt = format ? format : colorFormat;
    XrSwapchainCreateInfo            info{XR_TYPE_SWAPCHAIN_CREATE_INFO};
    XrSwapchainCreateInfoFoveationFB foveationInfo{XR_TYPE_SWAPCHAIN_CREATE_INFO_FOVEATION_FB};
    // (the eyes: foveation-capable, Quest; sfovdepth: the eyes' runtime depth at vr_xr_eye_depth_swapchain 1 too)
    info.next        = &sc == &swapchains[0] || &sc == &swapchains[1] || (&sc == &arrayDepth && arrayDepthMode == 1)
                           ? quest.swapchainNext(foveationInfo)
                           : nullptr;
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
                        glFormatName(fmt),
                        runtimeFaulted ? "the runtime crashed before"
                        : !offered     ? "a format the runtime doesn't offer"
                                       : va("a size outside 1..%ux%u", maxW, maxH));
        return false;
    }
    step("%s: requesting %dx%d %s (0x%llx), usage 0x%llx, %u sample, %u face, array %u, %u mip",
         what,
         width,
         height,
         glFormatName(fmt),
         static_cast<unsigned long long>(fmt),
         static_cast<unsigned long long>(usage),
         info.sampleCount,
         info.faceCount,
         info.arraySize,
         info.mipCount);
    if (vr_xr_test_drop_context.value != 0.f) // (the test of contextReady: no context current, once)
    {
        Cvar_SetValueQuick(&vr_xr_test_drop_context, 0.f);
    #ifdef _WIN32
        (void)qvr::plat::glMakeCurrent(nullptr, nullptr);
    #else
        xrgl::release();
    #endif
    }
    if (!contextReady(what))
    {
        return false;
    }
    // SteamVR checks glGetError after its own GL calls in here: an error the engine left
    // pending fails the swapchain ("SXR_GL_CHECK ... glGenTextures", GL_INVALID_VALUE).
    drainGlErrors();
    const XrSession s       = session;
    XrSwapchain     handle  = XR_NULL_HANDLE;
    const XrResult  created = guarded(what, [s, &info, &handle] { return xrCreateSwapchain(s, &info, &handle); });
    if (runtimeFaulted || !check(created, what) || handle == XR_NULL_HANDLE)
    {
        sc.handle = handle;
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
        guarded("xrDestroySwapchain", [made] { return xrDestroySwapchain(made); });
        sc = Swapchain{};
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
    sc.images.clear();
    sc.images.resize(imageCount, SwapchainImageGl{swapchainImageGlType});
    step("%s: xrEnumerateSwapchainImages (%u OpenGL images)", what, imageCount);
    if (!contextReady(what))
    {
        return failed();
    }
    XrSwapchainImageBaseHeader* images = reinterpret_cast<XrSwapchainImageBaseHeader*>(sc.images.data());
    za::U32                     filled = 0;
    const XrResult enumerated          = guarded("xrEnumerateSwapchainImages", [handle, imageCount, &filled, images] {
        return xrEnumerateSwapchainImages(handle, imageCount, &filled, images);
    });
    if (runtimeFaulted || !check(enumerated, "xrEnumerateSwapchainImages (the images)"))
    {
        return failed();
    }
    for (const SwapchainImageGl& image : sc.images)
    {
        if (image.image == 0)
        {
            xrruntime::warn("OpenXR: %s: the runtime gave %u images, one of them texture 0\n", what, filled);
            return failed();
        }
    }
    // Named for vr_vram_report (the runtime's textures, in our context; a name that is not ours: a GL error, cleared).
    for (const SwapchainImageGl& image : sc.images)
    {
        GL_ObjectLabelFunc(GL_TEXTURE, image.image, -1, va("xr swapchain %s", what));
    }
    drainGlErrors();
    xrruntime::logLine(
        va("%s OpenXR: %s: %dx%d %s, %u images, %u sample, usage 0x%llx\n",
           wallClock(),
           what,
           width,
           height,
           glFormatName(fmt),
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
    // Meta's GLES sample's formats: RGBA16F motion, 24-bit depth (with stencil where offered: the Meta guide's)
    constexpr za::I64 motionFormat = 0x881A; // GL_RGBA16F
    za::I64           depthFormat  = 0;
    for (const za::I64 want : {static_cast<za::I64>(0x88F0), static_cast<za::I64>(0x81A6), static_cast<za::I64>(0x8CAC)})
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
            if (sc->handle != XR_NULL_HANDLE)
            {
                const XrSwapchain handle = sc->handle;
                guarded("xrDestroySwapchain", [handle] { return xrDestroySwapchain(handle); });
            }
            *sc = Swapchain{};
        }
        Con_Warning("VR: SpaceWarp's motion and depth images could not be made (depth format %s): the game keeps the full rate\n",
                    depthFormat ? glFormatName(depthFormat) : "none offered");
        return false;
    }
    Con_Printf("VR: SpaceWarp on: motion vectors and depth %dx%d an eye (depth %s)\n", w, h, glFormatName(depthFormat));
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
    if (!out.motion)
    {
        return SpaceWarpImages{};
    }
    out.depth = acquireImage(spaceWarpDepth[eye]);
    if (!out.depth)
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

const char* OpenXrBackend::glFormatName(za::I64 format)
{
    switch (format)
    {
        case GL_SRGB8_ALPHA8:
            return "GL_SRGB8_ALPHA8";
        case GL_RGBA8:
            return "GL_RGBA8";
        case 0x8C41:
            return "GL_SRGB8";
        case 0x8051:
            return "GL_RGB8";
        case 0x881A:
            return "GL_RGBA16F";
        case 0x881B:
            return "GL_RGB16F";
        case 0x8059:
            return "GL_RGB10_A2";
        case 0x8C3A:
            return "GL_R11F_G11F_B10F";
        case 0x81A5:
            return "GL_DEPTH_COMPONENT16";
        case 0x81A6:
            return "GL_DEPTH_COMPONENT24";
        case 0x8CAC:
            return "GL_DEPTH_COMPONENT32F";
        case 0x88F0:
            return "GL_DEPTH24_STENCIL8";
        case 0x8CAD:
            return "GL_DEPTH32F_STENCIL8";
        default:
            return va("0x%llx", static_cast<unsigned long long>(format));
    }
}

unsigned OpenXrBackend::acquireImage(const Swapchain& sc)
{
    XrSwapchainImageAcquireInfo acquireInfo{XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO};
    za::U32                     index = 0;
    traceFrame("xrAcquireSwapchainImage, xrWaitSwapchainImage",
               &sc == &panel           ? " (the panel)"
               : &sc == &swapchains[0] ? " (the left eye)"
                                       : " (the right eye)");
    double   t0       = Sys_DoubleTime();
    XrResult acquired = XR_SUCCESS;
    QVR_TRACY_CALL("xrAcquireSwapchainImage", acquired = xrAcquireSwapchainImage(sc.handle, &acquireInfo, &index));
    timeCall(CallAcquire, t0);
    if (!check(acquired, "xrAcquireSwapchainImage"))
    {
        return 0;
    }

    XrSwapchainImageWaitInfo waitInfo{XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
    waitInfo.timeout = XR_INFINITE_DURATION;
    t0               = Sys_DoubleTime();
    XrResult waited  = XR_SUCCESS;
    QVR_TRACY_CALL("xrWaitSwapchainImage", waited = xrWaitSwapchainImage(sc.handle, &waitInfo));
    timeCall(CallWaitImage, t0);
    if (!check(waited, "xrWaitSwapchainImage"))
    {
        XrSwapchainImageReleaseInfo releaseInfo{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
        xrReleaseSwapchainImage(sc.handle, &releaseInfo);
        return 0;
    }
    return sc.images[index].image;
}

bool OpenXrBackend::releaseImage(const Swapchain& sc)
{
    traceFrame("xrReleaseSwapchainImage",
               &sc == &panel           ? " (the panel)"
               : &sc == &swapchains[0] ? " (the left eye)"
                                       : " (the right eye)");
    XrSwapchainImageReleaseInfo releaseInfo{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
    XrResult                    released = XR_SUCCESS;
    QVR_TRACY_CALL("xrReleaseSwapchainImage", released = xrReleaseSwapchainImage(sc.handle, &releaseInfo));
    return check(released, "xrReleaseSwapchainImage");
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
    xrEnumerateViewConfigurationViews(instance, systemId, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 0, &viewCount, nullptr);
    if (viewCount != 2)
    {
        Con_Warning("OpenXR: expected 2 views, got %u\n", viewCount);
        return false;
    }

    xrEnumerateViewConfigurationViews(instance, systemId, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 2, &viewCount, configViews);
    Con_Printf("OpenXR: recommended %ux%u per eye, largest %ux%u\n",
               configViews[0].recommendedImageRectWidth,
               configViews[0].recommendedImageRectHeight,
               configViews[0].maxImageRectWidth,
               configViews[0].maxImageRectHeight);
    xrruntime::logLine(
        va("OpenXR: eyes: recommended %ux%u (%.1f Mpx), largest %ux%u, %u samples recommended\n",
           configViews[0].recommendedImageRectWidth,
           configViews[0].recommendedImageRectHeight,
           configViews[0].recommendedImageRectWidth * configViews[0].recommendedImageRectHeight * 1e-6,
           configViews[0].maxImageRectWidth,
           configViews[0].maxImageRectHeight,
           configViews[0].recommendedSwapchainSampleCount));

    // Quake renders gamma-encoded colours: an sRGB swapchain written without sRGB
    // conversion hands them to the compositor unchanged.
    if (configViews[0].recommendedImageRectWidth == 0 || configViews[0].recommendedImageRectHeight == 0)
    {
        xrruntime::warn("OpenXR: the runtime recommends %ux%u eye images\n",
                        configViews[0].recommendedImageRectWidth,
                        configViews[0].recommendedImageRectHeight);
        return false;
    }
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

    za::I64    format = formats.empty() ? GL_RGBA8 : formats[0];
    za::String offered;
    for (za::I64 f : formats)
    {
        offered += va("%s%s", offered.empty() ? "" : " ", glFormatName(f));
    }
    xrruntime::logLine(va("OpenXR: swapchain formats offered (the runtime's order of preference): %s\n", offered.cStr()));
    for (za::I64 f : formats)
    {
        if (f == GL_SRGB8_ALPHA8)
        {
            format = f;
            break;
        }
        if (f == GL_RGBA8)
        {
            format = f;
        }
    }

    colorFormat = format;
    // Once: what the eyes are written into. Anything but sRGB makes the compositor take the colours for
    // linear ones, and the image looks brighter and washed out.
    const char* formatName = glFormatName(format);
    xrruntime::logLine(
        va("OpenXR: swapchain format chosen: %s (the game's colours are gamma-encoded: sRGB, which the "
           "compositor reads without a conversion of the game's own)\n",
           formatName));
    if (!formatLogged)
    {
        formatLogged = true;
        Con_Printf("OpenXR: swapchain format %s (0x%llx)\n", formatName, static_cast<unsigned long long>(format));
        if (format != GL_SRGB8_ALPHA8 && format != 0x8C41)
        {
            Con_Warning("OpenXR: the swapchain is not sRGB: the headset will show the game brighter and paler than it is\n");
        }
    }
    return createEyeSwapchains();
}

bool OpenXrBackend::createEyeSwapchains()
{
    ++eyeSwapchainsMade; // (the images' GL names may be reused by the new ones: vr_stereo.cpp's per-image framebuffers)
    const float scale = CLAMP(0.5f, vr_xr_eye_scale.value, 1.f);
    eyeScaleMade      = vr_xr_eye_scale.value;
    const auto scaled = [scale](za::U32 recommended, za::U32 largest)
    {
        const za::I32 size = static_cast<za::I32>(static_cast<float>(recommended) * scale + 0.5f);
        return za::min(za::max(size, za::I32{64}), static_cast<za::I32>(za::max(largest, recommended)));
    };
    const za::I32 w = scaled(configViews[0].recommendedImageRectWidth, configViews[0].maxImageRectWidth);
    const za::I32 h = scaled(configViews[0].recommendedImageRectHeight, configViews[0].maxImageRectHeight);
    haveLastViews = holding = false;
    if (scale != 1.f)
    {
        xrruntime::note("OpenXR: eye images %dx%d: %.2f of the runtime's recommended %ux%u (vr_xr_eye_scale)\n",
                        w,
                        h,
                        scale,
                        configViews[0].recommendedImageRectWidth,
                        configViews[0].recommendedImageRectHeight);
    }
    const auto destroyBoth = [this]
    {
        for (Swapchain& sc : swapchains)
        {
            retireSwapchain(sc); // (destroyed a few frames on: the last frames may still show them)
        }
        retireSwapchain(arrayDepth);
        arrayDepth     = Swapchain{};
        arrayDepthMode = 0;
    };
    const auto createBoth = [this, w, h, &destroyBoth]
    {
        destroyBoth();
        arrayHeld = arrayDepthHeld = false;
        // vr_xr_eye_array (questopt6e): one swapchain of two-layer images for both eyes (swapchains[1] none)
        arrayEyes = arrayEyesWanted();
        if (arrayEyes)
        {
            const bool made = createSwapchain(swapchains[0],
                                              w,
                                              h,
                                              XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT,
                                              "xrCreateSwapchain (both eyes' layers)",
                                              0,
                                              2);
            if (made)
            {
                (void)createArrayDepth(w, h); // (sfovdepth; refused: the renderer's own depth)
            }
            return made;
        }
        return createSwapchain(swapchains[0], w, h, XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT, "xrCreateSwapchain (left eye)") &&
               createSwapchain(swapchains[1], w, h, XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT, "xrCreateSwapchain (right eye)");
    };
    if (!createBoth())
    {
        // Once more in plain GL_RGBA8 (the colours paler: not sRGB) when the runtime offers it, after a failure or a
        // caught crash: the fresh swapchains are new objects in the runtime.
        bool rgba8 = false;
        for (za::I64 f : offeredFormats)
        {
            rgba8 = rgba8 || f == GL_RGBA8;
        }
        if (colorFormat == GL_RGBA8 || !rgba8)
        {
            return false;
        }
        xrruntime::warn("OpenXR: the eye swapchains failed in %s%s: once more in GL_RGBA8 (the headset's colours paler)\n",
                        glFormatName(colorFormat),
                        runtimeFaulted ? " (the runtime crashed, caught)" : "");
        const bool    faulted     = runtimeFaulted;
        const za::I64 firstFormat = colorFormat;
        runtimeFaulted            = false;
        colorFormat               = GL_RGBA8;
        if (!createBoth())
        {
            runtimeFaulted = runtimeFaulted || faulted;
            return false;
        }
        Con_Warning("OpenXR: the eye swapchains are GL_RGBA8 (%s failed%s): the headset shows the game paler than it is\n",
                    glFormatName(firstFormat),
                    faulted ? ": the runtime crashed in it, caught" : "");
    }
    Con_Printf("OpenXR: %dx%d per eye\n", w, h);
    xrruntime::logLine(
        va("OpenXR: eye images %dx%d (%.1f Mpx; vr_xr_eye_scale %g), rendered at vr_render_scale %g, "
           "vr_xr_late_acquire %g, vr_xr_unfocused %g\n",
           w,
           h,
           w * h * 1e-6,
           scale,
           vr_render_scale.value,
           vr_xr_late_acquire.value,
           vr_xr_unfocused.value));
    return true;
}

} // namespace qvr::oxr

#endif // QVR_HAVE_OPENXR
