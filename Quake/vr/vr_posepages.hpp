#pragma once

// The VR Pose Studio's pages after Snapshots (posepar2, docs/vr-port/POSE_PARITY.md): the flat Rig Studio's Subject
// menu (Subject), its aim target and Align to Target (Aim), a strike's key times and in-between keys (Strike) and the
// posing helpers (Helpers: Problems, Undo History). Each page has SLOTS buttons, rows 1..7 of three (slot = row * 3 +
// column, from the top left); the panel (vr_posestudio.cpp) draws them, hit-tests them and asks these for their labels.

#include "vr_posestudio.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/String/String.hpp"

namespace qvr::posestudio::pages
{

inline constexpr int SLOTS = 21;

enum Page : int
{
    Subject,
    Aim,
    Strike,
    Helpers,
    NumPages
};

[[nodiscard]] const char* name(int page);
[[nodiscard]] const char* hint(int page);
// Slot `slot`'s label ("": not shown), whether it does anything now (else dim), its press.
[[nodiscard]] const char* label(int page, int slot);
[[nodiscard]] bool        live(int page, int slot);
void                      press(int page, int slot);
void                      entered(int page); // the page just shown
void                      frame();           // each frame the studio is on (the target followed, Align's steps, drawn)
void                      stop();            // the studio left (the subject's fields put back)
// QC's hold (posestudio::qcHold, the server's VM): armed humanoid `ent`'s fields the pages set (the aim target, the
// Dazzle Shield's hold, the bayonet); `subject`: it is the studio's subject now.
void qcHold(int ent, bool subject);

// The pages' self-test (vr_posestudio_test_pages2): a frame-driven run, its verdict "posestudio pages2: N passed, M failed".
void testFrame();
void testStart();

} // namespace qvr::posestudio::pages

// The studio's side, for the pages (vr_posestudio.cpp)
namespace qvr::posestudio::detail
{

[[nodiscard]] const Note* subject(); // the subject noted now (null: none)
[[nodiscard]] int         subjectClass();
[[nodiscard]] int         pose();
void                      setPose(int pose); // (shown held: Frozen on)
[[nodiscard]] int         phase();
void                      setPhase(int phase);
void                      say(const za::String& text);
void                      pushUndo(); // an edit's undo step (the grips, the pose keys, the stretch, the bends)
void                      dropUnchangedUndo();
[[nodiscard]] int         undoDepth();
[[nodiscard]] int         redoDepth();
void                      undo();
void                      redo();
[[nodiscard]] const char* undoLabel(int i); // undo step `i` (0 the oldest): what it changed, how long ago
[[nodiscard]] int         extraPage();      // the pages' page shown (-1: one of the studio's own)
void                      marker(const glm::vec3& at, float half, const glm::vec4& col); // a box (world, units)
void                      setPage(int page); // (the panel's page: PagePose.. then the pages' own)

} // namespace qvr::posestudio::detail
