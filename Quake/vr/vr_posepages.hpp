#pragma once

// The VR Pose Studio's pages after Snapshots (posepar2, docs/vr-port/POSE_PARITY.md): the flat Rig Studio's Subject
// menu (Subject), its aim target and Align to Target (Aim), a strike's key times and in-between keys (Strike) and the
// posing helpers (Helpers: Problems, Undo History). Each page has SLOTS buttons, rows 1..7 of three (slot = row * 3 +
// column, from the top left); the panel (vr_posestudio.cpp) draws them, hit-tests them and asks these for their labels.

#include "vr_posestudio.hpp"
#include "vr_agpose.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/String/String.hpp"

namespace qvr::posestudio::pages
{

inline constexpr int SLOTS = 21;
int                  editorSeat();

enum Page : int
{
    Subject,
    Aim,
    Strike,
    Helpers,
    Compare,  // (posepar3, vr_posecompare.cpp) the Compare grid, the Ghost, the IK ghosts, the onion skin
    Problems, // ... the Problems window's scans, its rows (Go), Auto-Fix This Key, Clear
    Motion,   // (vr_posemotion.cpp) Range of Motion: the subject drawn on its authored rig, a joint's pose and limits
    Timeline, // (posepar4, vr_posebones.cpp) the flat studio's Timeline: its source, play, frames, keys, the scrub bar
    Sequence, // ... its Sequence window: a new sequence's length, FPS, flags, base frame, events
    Bones,    // ... its Outliner (a bone picked by pointing at it, turned by a grip)
    Bone,     // ... its Properties: the bone's pose and rest values, Key (I), Clear, the pose clipboard
    Display,  // ... its Tools window: the display modes, Auto Key, the named poses
    Weights,  // ... its Weights tools (a derived rig's): selection, assign, the brush round the hand
    Pages,    // every page by name (the bottom row's Page button opens it; there, it goes back)
    NumPages
};

// The subject made again where it stands as toolgun kind `tk` holding `code` (right) and `code2` (left), as the Subject
// page's Respawn (its picks set to them). False: said why.
bool respawnAs(int tk, int code, int code2);
// The Aim page's target (world) when the subject aims at it (false: Aim off): the Compare grid aims there too.
[[nodiscard]] bool aimTarget(glm::vec3& at);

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
// The key `code` (its edit target) as it was before its last edit in the studio (false: not edited since entering).
[[nodiscard]] bool           keyBeforeEdit(int code, agpose::Key& out);
[[nodiscard]] bool           grabbing();                // a part held by a hand now
[[nodiscard]] int            pageCount();               // the panel's pages, the studio's own first
[[nodiscard]] const char*    pageTitle(int page);       // ... page `page`'s name
[[nodiscard]] rigpose::Rigid controllerFrame(int hand); // controller `hand`'s frame (world: x its pointing way)
[[nodiscard]] glm::vec3      panelAngles();             // the panel's texts' angles (facing you)
void letGo(); // the Strike page's Let Go: the subject no longer held in its strike (until the next pose picked)
[[nodiscard]] bool letGoNow();

} // namespace qvr::posestudio::detail

// The Compare and Problems pages and the Pages index (posepar3, vr_posecompare.cpp; `page` is pages::Page's)
namespace qvr::posestudio::compare
{

[[nodiscard]] const char* label(int page, int slot);
[[nodiscard]] bool        live(int page, int slot);
void                      press(int page, int slot);
void                      entered(int page);
void                      frame(); // (pages::frame: the grid spawned and removed, the scans' and ghosts' steps, drawn)
void                      stop();  // the studio left: the grid removed, a preview dropped
// The Compare grid's humanoids: never the subject (posestudio::note gives their notes here); their hold (the server's
// VM: the shown key, a scan's; false: not one of them).
[[nodiscard]] bool isGrid(int ent);
void               note(const Note& n);
bool               hold(int ent, int kind, int klass, glm::vec3& out);
// vr_posestudio_test_pages3 (frame-driven; ends on "posestudio pages3: N passed, M failed").
void testStart();
void testFrame();

} // namespace qvr::posestudio::compare

// The Motion page (posepar3, vr_posemotion.cpp): the flat Rig Studio's Range of Motion on the VR subject
namespace qvr::posestudio::motion
{

[[nodiscard]] const char* label(int slot);
[[nodiscard]] bool        live(int slot);
void                      press(int slot);
void                      frame(); // (pages::frame: the sweep, the subject drawn on the rig, its limits drawn)
void                      stop();
// vr_posestudio_test_motion (frame-driven; ends on "posestudio motion: N passed, M failed").
void testStart();
void testFrame();

} // namespace qvr::posestudio::motion

// The bone pages (posepar4, vr_posebones.cpp): the flat Rig Studio's Timeline, Sequence, Outliner, Properties and Tools
// on the VR subject (the flat studio's document bound to it: rigstudio::vrBind)
namespace qvr::posestudio::bones
{

[[nodiscard]] const char* label(int page, int slot);
[[nodiscard]] bool        live(int page, int slot);
void                      press(int page, int slot);
void                      entered(int page);
void                      frame(); // (pages::frame: bound on a bone page, the timeline played, the bones drawn)
void                      stop();
// The controllers on a bone page (vr_posestudio.cpp's button(), off the panel): a grip takes the bone at the hand (or
// the scrub bar), turned or moved with it until let go; a trigger selects the bone pointed at (Weights: paints while
// held). True: taken.
bool grip(int hand, bool down);
bool trigger(int hand, bool down);
// vr_posestudio_test_bones [shots] (frame-driven; ends on "posestudio bones: N passed, M failed").
void testStart();
void testFrame();

} // namespace qvr::posestudio::bones
