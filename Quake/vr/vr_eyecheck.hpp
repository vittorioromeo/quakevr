// vr_eyecheck.hpp -- is there a picture in the headset's eyes? (quest2black, 2026-12-23: a Quest 2 whose game went on,
// sound and input, with a black view; nobody here has one.) See vr_eyecheck.cpp.
#pragma once

#include "vr_eyecheck.h"
#include "vk/qvk.h"

struct qmodel_s;

namespace qvr::eyecheck
{

// The ways the eyes are drawn, each what one suspicion stands for, the simpler after the faster.
enum class Way
{
    Usual,       // as the settings say
    PlainImages, // the runtime's foveation off: plain eye images, through the post-process, no pass reading its own pixels
    WholeShaders, // plain images and full world and model shaders from the Vulkan pack
    Count
};

struct Ladder
{
    Way  way      = Way::Usual;
    int  black    = 0;
    bool triedAll = false; // no way gave a picture: the ladder is not climbed again
    bool known    = false; // this map's answer is known
};

// What is read of an eye's finished image: copies made with the frame, there a few frames later.
struct Strips
{
    static constexpr int count = 4; // spread over the height
    static constexpr int rows  = 6; // of one

    uint32_t tickets[count]{}; // qvk_read_later's
    int      pixels = 0;       // of one
};

struct State
{
    Ladder          ladder;
    Strips          strips[2];   // the look under way (no tickets: none is)
    char            chip[256]{}; // the device | its driver
    const qmodel_s* world    = nullptr;
    double          nextLook = 0.0;
    float           eyes[2]{};       // this look's shares
    float           expected  = 0.f; // ... and what they should be at least
    bool            looking   = false;
    bool            usable    = false;
    bool            read      = false; // this map's first look is done
    bool            test      = false; // vr_eyecheck_test live
    Way             testUntil = Way::Usual;
};

// The headset's one pair of eyes. vr_glsafe.cpp owns this state.
[[nodiscard]] State& state();

[[nodiscard]] Way way();

// vr_xr_foveation as this run takes it (0 from Way::PlainImages on).
[[nodiscard]] float foveation();

// An eye's finished image (VR_RenderView: before the submit that draws it, at x, y, width x height of its layer; no
// pass of the eyes' stream is open). On the Quest, a few looks after each map is up, then nothing until the next one.
void lookAt(int eye, qvk_image image, int layer, int x, int y, int width, int height, bool runtime);

// VR_BeginFrame, before the backend's: a look whose copies are there is judged (it may change the way of drawing).
void frame();

} // namespace qvr::eyecheck
