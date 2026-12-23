// vr_eyecheck.hpp -- is there a picture in the headset's eyes? (quest2black, 2026-12-23: a Quest 2 whose game went on,
// sound and input, with a black view; nobody here has one.) See vr_eyecheck.cpp.
#pragma once

#include "vr_eyecheck.h"
#include "q_gl.h"

struct qmodel_s;

namespace qvr::eyecheck
{

// The ways the eyes are drawn, each what one suspicion stands for, the simpler after the faster.
enum class Way
{
    Usual,       // as the settings say
    PlainImages, // the runtime's foveation off: plain eye images, through the post-process, no pass reading its own pixels
    WholeShaders, // that, and the world's and the models' shaders whole (no lite forms), made again from their sources
    Count
};

struct Ladder
{
    Way  way      = Way::Usual;
    int  black    = 0;
    bool triedAll = false; // no way gave a picture: the ladder is not climbed again
    bool known    = false; // this map's answer is known
};

struct SaidError
{
    char   where[96];
    GLenum error;
};

struct State
{
    Ladder          ladder;
    char            chip[256]{}; // GL_RENDERER | GL_VERSION
    const qmodel_s* world    = nullptr;
    double          nextLook = 0.0;
    double          nextAsk  = 0.0;   // whether OpenGL still answers
    int             silent   = 0;     // times in a row it did not
    float           eyes[2]{};        // this look's shares
    float           expected   = 0.f; // ... and what they should be at least
    bool            looking    = false;
    bool            usable     = false;
    bool            read       = false; // this map's first look is done
    bool            watching   = false; // GL errors by pass, a map's first seconds
    double          watchUntil = 0.0;
    char            pass[96]   = "the frame's start";
    SaidError       said[16]{};
    int             saidCount = 0;
    bool            test      = false; // vr_eyecheck_test live
    Way             testUntil = Way::Usual;
};

// The headset's one pair of eyes: a part of the GL safety's state (vr_glsafe.cpp has it).
[[nodiscard]] State& state();

[[nodiscard]] Way way();

// vr_xr_foveation as this run takes it (0 from Way::PlainImages on).
[[nodiscard]] float foveation();

// An eye's finished image in `fbo` (VR_RenderView: before the UI, at x, y, width x height). On the Quest, a few looks
// after each map is up, then nothing until the next one.
void lookAt(int eye, unsigned fbo, int x, int y, int width, int height);

} // namespace qvr::eyecheck
