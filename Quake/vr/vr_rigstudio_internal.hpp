#pragma once

// vr_rigstudio_internal.hpp -- what the Rig Studio's files share (vr_rigstudio.cpp: the mode, the scene, the camera, the
// edits and the commands; vr_rigstudio_view.cpp: the viewport, its drawing, picking and handles; vr_rigstudio_ui.cpp:
// the windows; vr_rigstudio_rom.cpp, vr_rigstudio_typetest.cpp). Internal: included by those alone. All of it the main thread's.

#include "vr_rigstudio.hpp"
#include "vr_aggrip.hpp"
#include "vr_agpose.hpp"
#include "q_defs.h"
#include "gl_model.h"
#include "vr_gizmo.hpp"
#include "vr_posestudio.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigdata.hpp"
#include "vr_rigpose.hpp"
#include "vr_rig2.hpp"
#include "vr_meleetell.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/gtc/quaternion.hpp>

struct ImDrawList;

namespace qvr::rigstudio::detail
{

inline constexpr int maxBones  = ragdoll::maxBones;
inline constexpr int maxGroups = 64;
inline constexpr int maxUndo   = 200;

enum class Source : int
{
    Rest = 0, // the rest pose, posed by hand (a named pose's place)
    Anim = 1, // one of the model's own animations, with its override tracks
    Seq  = 2, // a new sequence of keys
};

enum class Tool : int
{
    Select  = 0,
    Rotate  = 1,  // the bones turned (FK)
    Move    = 2,  // ... moved
    IK      = 3,  // a limb's end dragged, its two bones solved
    Rest    = 4,  // the rest pose's joints and ends moved (the rig's)
    Weights = 5,  // vertices selected (click, box), assigned, set
    Paint   = 6,  // weights painted with a brush
    PoseKeys = 7, // the Pose Studio Data's key dragged by handles on the arms' targets, elbows, torso, the Pickup's legs
};
inline constexpr int toolCount = 8;

enum class MeshMode : int
{
    Game   = 0, // the game's own drawing of it (every procedural layer)
    Shaded = 1, // the studio's skinned mesh, lit flat (its weights: the edits shown live)
    Wire   = 2, // the game's drawing and the studio mesh's edges over it
    Xray   = 3, // the studio mesh see-through, every edge
};

enum class Colors : int
{
    None   = 0,
    ByBone = 1, // each vertex its owning bone's colour
    Heat   = 2, // the selected bone's weights (blue 0 .. red 1)
};

enum class BoneLook : int
{
    Octahedral = 0,
    Stick      = 1,
    Off        = 2,
};

enum class Brush : int
{
    Add      = 0,
    Subtract = 1,
    Smooth   = 2,
};

// What an undo puts back: the model's whole working data and the pose under edit.
struct Snapshot
{
    rigdata::ModelData m;
    rigdata::Local     live[maxBones];
    int                seq{-1};
    za::String         what;
    // The Pose Studio's data edited from here (its own store: vr_agrunt_poses, vr_agrunt_grips): its value before
    int            poseCode{-1};
    agpose::Key    poseKey;
    int            gripKind{-1}, gripSlot{0}, gripHand{0};
    aggrip::Offset grip;
    int            stretchKind{-1}, stretchClass{0}; // ... the IK stretch of a kind and class (vr_agrunt_ik_stretch)
    float          stretchBy{1.f};
    bool           posesEntry{false}; // ... the whole of vr_agrunt_poses (a Pickup override made or removed, its Reset)
    za::String     posesText;
    bool           setEntry{false}; // ... every key, grip and stretch (a named snapshot restored: rigqol)
    za::String     gripsText, stretchText, offGripText; // (offGripText: riggrip, vr_agrunt_offgrips)
    // The aim target's place (studio-session state, never in a file): its place before
    bool      aimEntry{false};
    glm::vec3 aimAt{0.f};
    // The readable swing's keys (Swing Keys: vr_rigstudio_swing.cpp; meleetell::data, its data file): all of them before
    bool           swingEntry{false};
    meleetell::Set swingSet{};
    // Range of Motion (vr_rigstudio_rom.cpp): the authored rig's joints (pivots, limits) and the pose before
    bool       romEntry{false};
    int        romNumBones{0};
    rig2::Bone romBones[rig2::maxBones];
    rig2::Pose romPose;
};

// Range of Motion (vr_rigstudio_rom.cpp; archive/ROUND22.md, "Grunt rig rebuild, stage 1"): the authored rig's joints
// (vr_rig2.hpp) posed within their limits, by sliders or by dragging a limb, swept, randomised; the mesh drawn on the
// authored rig (its blended weights, Game and Shaded). Its pivots and limits edited live, undoable, saved to
// quakevr/rigs/<model>.rig2.txt.
struct Rom
{
    bool           on{false};
    int            joint{-1}; // the authored rig's bone picked
    rig2::Pose     pose;
    const void*    poseFor{nullptr}; // the rig the pose was made for
    rigpose::Rigid F[rig2::maxBones];
    bool           showLimits{true};
    int            sweepJoint{-1}; // a sweep playing (its joint) and how far (seconds)
    float          sweepT{0.f};
    za::U32        seed{20261027u};
    bool           dragging{false}; // a limb dragged by its end
    int            dragBone{-1};
    // The state as the frame began (an edit's undo)
    int        preNum{0};
    rig2::Bone preBones[rig2::maxBones];
    rig2::Pose prePose;
    bool       dirty{false};  // unsaved pivot or limit edits
    char       report[192]{}; // the pose's faults (vr_rig2_check's measures)
    rig2::Pose reportFor;
    bool       reportValid{false};
    // The held weapons placed on the authored rig's hands (rigstudio::authoredWeapon): each hand's entity, its grip
    // offset and the frame placed (the weapon test reads them back)
    int            wprop[2]{0, 0};
    rigpose::Rigid woffset[2];
    int            wframe[2]{-1, -1};
};
extern Rom rom;

// Where the subject aims (an armed humanoid's guns, its melee guard): a point in the room, as the game aims at an enemy
// standing there (QC VR_AGK_Hold: its Aim stance, its target's point). Studio-session state: kept across subject
// changes, not saved.
struct AimTarget
{
    bool      on{true};        // the subject aims at it (off: it carries its weapon, as before)
    bool      show{true};      // drawn, with its move handle
    bool      atCamera{false}; // it follows the studio camera
    bool      placed{false};   // its place set (else put ahead of the subject when it stands)
    bool      selected{false}; // picked (its handle drawn)
    glm::vec3 at{0.f};         // world
};
inline constexpr float aimAhead  = 200.f; // units: the default target ahead of the subject
inline constexpr float aimHeight = 12.f;  // ... above its origin (its chest: the guns' height, so the aim is level)

struct KeyRef
{
    int bone{0};
    int frame{0}; // (its key by its frame: whole frames)
};

// The subject's choice (what vr_rigstudio spawns).
struct Choice
{
    char spawn[64]{"monster_vr_grunt"};
    int  weapon{4};  // the armed list's code (vr_toolgun_armed_list; -1 fists, 0 random): the shotgun (2 is the axe)
    int  weapon2{0}; // its left hand's (0 none)
    // Its armour (Subject > Armour, vr_rigstudio_armour; an armed humanoid's): 0 none (never the skill's roll: a spawn's
    // own, VR_AgArmor_Spawn), 1 green, 2 yellow, 3 red; the pieces it wears (agarmor::Piece bits). Kept across subjects.
    int armour{0};
    int armourPieces{1023};
    // Its bayonet (Subject > Bayonet; dazzlerig: the Dazzle Studio's tick): 0 as it spawned, 1 on its one gun (where
    // one fits), 2 off. Kept across subjects.
    int bayonet{0};
};

struct Camera
{
    glm::vec3 focus{0.f};
    float     yaw{180.f};  // degrees: the camera looks along this (0: +x)
    float     pitch{12.f}; // degrees down
    float     dist{90.f};
    bool      look{false}; // right mouse: looking about from where it is
};

// The view of the last frame drawn (its projection, for the overlays and the picks; vr_gizmo.hpp's, shared with the
// Armour Studio's handle). x, y, w, h: the 3D view's rectangle in the window (pixels).
using View = gizmo::Projection;

struct Studio
{
    // Geometry and frame-group selections belong to the same editor document.
    rigdata::AnimGroup groups[maxGroups];
    int                groupCount{};

    int  ownerSeat{};
    bool open{false};
    bool wantMap{false};
    bool staged{false};
    bool flatChecked{false};
    // The scene
    glm::vec3 stage{0.f};
    float     stageYaw{0.f};
    glm::vec3 home{0.f};
    int       subject{0};
    double    spawnAt{-1.0};
    Choice    choice;
    Choice    made;
    // Settings put back on closing
    float keepFreeze{0.f}, keepViewsize{100.f}, keepCrosshair{0.f}, keepViewmodel{1.f};
    bool  keptSettings{false};
    // The model edited
    const qmodel_t*        model{nullptr};
    const ragdoll::Rig*    rig{nullptr};
    int                    numBones{0};
    rigdata::ModelData     doc;     // the working copy (published to the game on each edit)
    za::Vector<za::String> sharers; // the other models on its files (shared poses: rigdata::filesBase), by name
    bool                   dirtyRig{false};
    za::Vector<za::U8>     dirtySeq; // per sequence
    za::Vector<Snapshot>   undo, redo;
    Snapshot               preEdit; // the data as the frame began, no widget held: a widget's edit's undo (its first
                                    // frame's change already made when it reports itself activated)
    bool dragUndone{false};         // a drag's snapshot taken (one an edit, not one a frame)
    // The pose under edit: Rest: each bone's local; Anim, Seq: a delta after the keys (not keyed yet)
    rigdata::Local live[maxBones];
    // Selection
    za::U32            selBones{0};
    int                active{-1};
    za::U32            hidden{0};
    int                solo{-1};
    za::Vector<za::U8> selVerts;
    za::Vector<KeyRef> selKeys;
    // Tools
    Tool  tool{Tool::Rotate};
    bool  autoKey{true};
    bool  snap{false};
    Brush brush{Brush::Add};
    float brushRadius{40.f}; // pixels
    float brushStrength{0.5f};
    bool  mirror{false};
    float setWeight{1.f};
    // Timeline
    Source source{Source::Rest};
    int    group{0}; // Anim: the frame group
    int    seq{-1};  // Seq: its index
    float  frame{0.f};
    bool   playing{false};
    bool   loop{true};
    float  speed{1.f};
    bool   onion{false};
    int    onionSpan{1};
    // Display
    MeshMode mesh{MeshMode::Game};
    Colors   colors{Colors::None};
    BoneLook bones{BoneLook::Octahedral};
    bool     joints{true}, names{true}, proxies{false}, ikTargets{true}, grips{true}, limits{false};
    bool showOutliner{true}, showProps{true}, showTimeline{true}, showTools{true}, showPoseData{false}, showHelp{false},
        showPrefs{false}, showSequence{true};
    // Layers toggled (their cvars, put back on closing)
    bool   layerArms{true}, layerLegs{true}, layerUpper{true}, layerSmooth{true}, layerKicks{true};
    float  keepIk{1.f}, keepLegs{1.f}, keepUpper{1.f}, keepLerp{1.f}, keepKicks{1.f};
    bool   keptLayers{false};
    Camera cam;
    View   view;
    // Clipboards
    rigdata::Pose              poseClip;
    bool                       havePoseClip{false};
    za::Vector<rigdata::Track> keyClip; // (frames from the first copied)
    // The arms as solved (relinkSkinned's note)
    posestudio::Note note;
    int              noteFrame{-1};
    // The search box
    char search[64]{};
    char newSeqName[64]{"taunt"};
    char poseName[64]{"pose"};
    char eventName[64]{"fire"};
    char status[256]{};
    // The Pose Studio data window's choice
    int  pdKind{0}, pdClass{1}, pdPose{0}, pdPhase{0}, pdHand{0};
    bool pdGlobal{true};
    bool pdFollow{true};    // the key follows the subject: its kind, its weapon's class (the Pose Handles' default)
    int  pdPart{-1};        // the Pose Handles' part picked (posestudio's numbers: 0 the right weapon .. 11; -1 none)
    bool dazzleLive{false}; // the Dazzle Shield shown rising and falling over and over (else held at full; dazzlerig)
    int  subjKind{-1}, subjClass{-1}; // the subject's, as QC tells them (rigstudio::qcHold)
    // The data window's Swing: the subject's strike played once from its start (QC VR_AGK_Hold: Play's count), slowed
    struct Swing
    {
        bool  on{false};   // the subject held in the strike (pose, its kind and class) by Swing
        bool  want{false}; // a play asked, counted at the next hold query (QC plays a change of the count it saw held)
        bool  seen{false}; // the last hold query answered with a strike (QC holds it)
        int   pose{0}, kind{0}, klass{0};
        int   count{0};     // Play's count (z of the hold query)
        float speed{0.25f}; // its playback speed (strikeSpeedMin..strikeSpeedMax)
        // The strike timeline (agent/rigtools; vr_rigstudio_strike.cpp): while the subject is held in an act (a strike,
        // the Cast) the studio tells QC its time into it each frame (VR_AGK_Hold: weapondrawnpose(g, -1, 19)); QC tells
        // back its phases' lengths (.vr_rs_times, .vr_rs_trec); its keys' times are agpose::keyTime's (agent/posekeys).
        float  t{0.f};     // seconds into the act (at 1x: the game's own times)
        float  sentT{0.f}; // the time QC was last given (the frame drawn now shows it)
        bool   playing{false};
        bool   loop{true};
        bool   parked{true}; // t follows the picked phase's key (else where it was scrubbed or stepped to)
        int    heldPose{-1}; // the act QC holds the subject in now (-1 none: no timeline)
        int    heldPhase{0};
        float  times[4]{}; // its phases' lengths (s): the wind-up, the strike, the hold, the recovery
        float  keys[agpose::maxStrikeKeys]{}; // its keys' times (s; by phase: 0..2 the named keys, 3..9 in-betweens)
        bool   has[agpose::maxStrikeKeys]{};  // ... which are there (the Cast: its one, phase 0)
        int    keyDrag{-1};      // the key whose diamond is being dragged on the scrubber (its phase; -1 none)
        bool   timed{false};     // times read for heldPose
        double lastServer{-1.0}; // the server time of the last advance
    } swing;
    Tool   lastTool{Tool::Rotate};
    double statusAt{0.0};
    // This frame's geometry (vr_rigstudio_view.cpp's)
    za::Vector<glm::vec3>            restVerts;  // pose 0 (model units)
    za::Vector<glm::vec3>            baseVerts;  // the frame under the pose
    za::Vector<glm::vec3>            posedVerts; // drawn (model units)
    za::Vector<glm::vec3>            worldVerts;
    za::Vector<glm::vec3>            normals;        // posed, per vertex
    za::Vector<int>                  tris;           // .mdl vertices, 3 a triangle
    za::Vector<int>                  edges;          // pairs
    za::Vector<za::Vector<int>>      nbrs;           // per vertex
    za::Vector<rigdata::VertWeights> weights;        // effective, per vertex
    za::Vector<glm::vec2>            screen;         // per vertex (pixels)
    za::Vector<float>                depth;          // per vertex (along the view; <= 0 behind)
    za::Vector<za::U8>               facing;         // per vertex: faces the camera
    bool                             geomFor{false}; // the geometry made for `model`
    int                              weightsGen{-1}, docGen{0};
    glm::vec3                        pivots[maxBones]{}, ends[maxBones]{};
    rigpose::Rigid                   P[maxBones];      // the frame under the pose (rest -> it)
    rigpose::Rigid                   F[maxBones];      // the bones as posed
    bool                             armsLayer{false}; // the pose's arms drive the game's arms
    int                              basePose1{0}, basePose2{0};
    float                            baseBlend{0.f};
    // Interaction
    bool      dragging{false};
    int       dragAxis{-1}; // the handle's part being dragged
    int       dragKind{0};  // 1 rotate, 2 move, 3 IK, 4 rest pivot, 5 rest end, 6 box select, 7 paint, 8 scrub, 9 keys
    glm::vec2 dragStart{0.f}, dragLast{0.f};
    float     dragAngle{0.f};
    int       ikChain{-1}; // the IK's lower bone
    glm::vec3 ikTarget{0.f};
    int       hoverBone{-1};
    int       hoverVert{-1};
    AimTarget aim;
    bool aimLines{true};   // Tools > Display > Aim Lines: each weapon's barrel, shot and target lines (with the aim on)
    bool alignMove{false}; // Align to Target's Also Move: the key's place moved too (the muzzle kept where it was)
};
extern Studio st;

// vr_rigstudio.cpp
[[nodiscard]] const aliashdr_t* hdrOf();
void                            say(const char* text);
void                            pushUndo(const char* what);
void                            keepPreEdit(); // the frame's start (no widget held): the data kept for pushPreEditUndo
void                            pushPreEditUndo(const char* what);
void                            pushPoseUndo(int code); // a Pose Studio key about to change
void swingPlay(); // the data window's Play: the subject held in its strike, played from its start (st.swing)

// vr_rigstudio_strike.cpp: the strike timeline, the ghosts (onion skin, the IK ghost), the fly camera's keys
inline constexpr float  strikeSpeedMin = 0.05f, strikeSpeedMax = 2.f;
[[nodiscard]] bool      timedPose(int pose);    // a pose the timeline plays: a strike, the Cast
[[nodiscard]] float     strikeLength();         // the held act's length (s; 0: no times yet)
void                    strikeSetTime(float t); // scrubbed or stepped there (paused)
void                    strikePark();           // back on the picked phase's key (paused)
void                    strikeServerFrame();    // the time advanced (playing), QC's times read
[[nodiscard]] glm::vec3 strikeQuery(int ent);   // QC's query: speed, time, 1 while the timeline drives it
void                    strikeTimelineUi();     // the Pose Studio Data window's timeline (a strike or the Cast picked)
void                    strikeKeysUi();    // ... its Key picker (in the act's order), the key's time, Add / Remove Key
void                    ghostsDisplayUi(); // Tools > Display's IK ghost options
void                    ghostNote();       // st.note just taken: the subject as solved, kept by its time (the onion's)
void                    drawGhosts(ImDrawList* dl); // the onion skin and the IK ghost (translucent, never picked)
// The fly camera (W A S D, Q E down and up, Shift faster): `move` (x forward, y right, z up; -1..1) for `dt` seconds.
void                    flyCamera(const glm::vec3& move, bool fast, float dt);
void                    strikeTestTick();                     // vr_rigstudio_test_strike's steps (each studio frame)
void                    strikeInit();                         // its commands
void                    pushStretchUndo(int kind, int klass); // ... a kind and class's IK stretch
void                    pushPosesUndo(const char* what);      // ... every pose key (vr_agrunt_poses as it is)
void                    pushGripUndo(int kind, int slot, int hand); // a grip about to change
void                    pushAimUndo();                              // the aim target about to move
void                    resetAim();   // the aim target ahead of the subject, level (undoable)
[[nodiscard]] glm::vec3 aimDefault(); // ... where that is
void                    undo();
void                    redo();
void                    touchedRig();        // the rig part changed (dirty, published)
void                    touchedSeq(int seq); // a sequence changed
void                    publish();
void                    save();
void                    revert();
void                    printDefaults();
void                    respawn();
// The subject's armour: the choice's type and pieces put on the subject standing now (live, no respawn), kept for the
// next subjects. An unarmed subject's: none.
void                                      setArmour(int type, int pieces);
void                                      close();
[[nodiscard]] int                         groupCount();
[[nodiscard]] const rigdata::AnimGroup&   groupAt(int i);
[[nodiscard]] float                       timelineLength(); // frames
[[nodiscard]] rigdata::Sequence*          curSeq();
[[nodiscard]] rigdata::AnimOverride*      curOverride(bool make);
[[nodiscard]] za::Vector<rigdata::Track>* curTracks(bool make);
[[nodiscard]] rigdata::Track*             trackOf(za::Vector<rigdata::Track>& tracks, int bone, bool make);
void              keySelected(); // a key at the frame for the selected bones (the live delta folded in)
void              keyBone(int bone);
void              clearLive();
void              setFrame(float f);
void              newSequence(const char* name, int frames, float fps, bool loop);
void              selectBone(int b, bool add);
[[nodiscard]] int boneByName(const char* name);
[[nodiscard]] int mirrorBone(int b);
// A world (model space) motion applied to bone `b` (about whatever it says), as an edit of the pose under edit.
void moveBone(int b, const rigpose::Rigid& world);
void applyPose(const rigdata::Pose& p, za::U32 bones);
void mirrorPose();
// The pose under edit evaluated at `frame` (the bones' F, the frame's P and drawn vertices' base).
void                        evaluate(float frame, rigpose::Rigid* F, rigpose::Rigid* P, bool withLive);
[[nodiscard]] rigdata::Pose currentPose(); // the bones' locals now (absolute)
// Weights
void                                ensureWeights();    // `weights` up to date with the doc
[[nodiscard]] rigdata::VertWeights& editWeights(int v); // the vertex's override (made from its effective weights)
void                                normalizeVert(rigdata::VertWeights& w);
void                                setVertWeight(int v, int bone, float value); // others rescaled to make 1
void                                assignSelected(int bone);
void                                normalizeSelected();
void                                selectByBone(int bone, bool add);
void                                growSelection(bool grow);
[[nodiscard]] int                   mirrorVert(int v);

// vr_rigstudio_view.cpp
void                    buildGeometry(); // the model's triangles, edges, rest vertices (once a model)
void                    poseGeometry();  // this frame's posed vertices, normals
void                    viewport();      // the 3D view's overlays, picks, handles, camera input
[[nodiscard]] glm::vec3 toWorld(const glm::vec3& p);
[[nodiscard]] glm::vec3 toModelDir(const glm::vec3& d);
bool                    project(const glm::vec3& world, glm::vec2& out, float* depth = nullptr);
void                    frameSelection();
void                    snapView(int which, bool flip);
void                    orbitView(float yawFromFront); // about the focus as it is
void                    cameraView(float* origin, float* angles);
// The Pose Keys tool's part `part` (posestudio's numbers) as the subject's note has it now (world; the chest's at its
// waist): false when not a pose key's part now.
[[nodiscard]] bool      posePart(int part, rigpose::Rigid& out);
[[nodiscard]] glm::quat bodyTurn(); // the subject's facing (its key space's axes in the world)
// The studio's mock mouse (the tests): a drag of a handle queued as the hand would make it, a frame a step (fed to
// ImGui before its frame: mockFeed). `owner` 1 the aim target, 2 the Pose Keys' part `part`; `axis` 0..2 an arrow
// (`amount` units along it), 20..22 a ring (`amount` degrees round it). False: no such handle shown now.
bool               mockDrag(int owner, int part, int axis, float amount);
bool               mockClick(const glm::vec3& world); // a left click on that point (false: not in view)
void               mockLine(const glm::vec2& from,
                            const glm::vec2& to); // pressed at `from`, dragged to `to`, let go (screen; equal: a click)
void               mockFeed();
[[nodiscard]] bool mockBusy();

// vr_rigstudio_view.cpp: the posed vertices' normals, screen places and facing (poseGeometry's end)
void finishGeometry();

// vr_rigstudio_rom.cpp
[[nodiscard]] rig2::Rig* romRig();                     // the subject's authored rig (none: nullptr)
[[nodiscard]] bool       romNew();                     // the window on and the subject on an authored rig
void                     romFrame();                   // each frame before the pose is evaluated
[[nodiscard]] bool       romGeometry();                // posedVerts on the authored rig (true), else the studio's own
[[nodiscard]] bool       romClick(const glm::vec2& m); // a click taken (a joint picked, a limb's drag begun)
void                     romDragTick(const glm::vec2& m);
void                     romDraw(ImDrawList* dl);
[[nodiscard]] bool       romColor(int v, glm::vec4& out);
void                     romWindow();
[[nodiscard]] bool       romSwap(Snapshot& s, Snapshot& back); // an undo entry of the Range of Motion's
void                     romInit();

// vr_rigstudio_typetest.cpp: vr_rigstudio_test_typing (SDL's key, text and mouse events typed into the windows' fields)
void typingProbe(int which); // after a field the test types in (1 the sequence's FPS, 2 the Outliner's search): its place
void typingTestTick();       // each studio frame, after the windows
void testTyping_f();

// vr_rigstudio_animtest.cpp: vr_rigstudio_test_rig2anim (the Timeline's keys on the subject's rig, saved, read back)
void animTestTick();
void testAnim_f();

// vr_rigstudio_aimline.cpp: the aim lines and Align to Target (RIGSTUDIO.md, "Aim lines and Align to Target")
struct AimLineReading
{
    bool      ok{false};
    glm::vec3 muzzle{0.f}, origin{0.f};     // world, as drawn: its muzzle, its entity's origin (its grip)
    glm::vec3 barrel{1.f, 0.f, 0.f};        // the barrel's line: the drawn model's forward (x; unit)
    float     length{0.f};                  // how far the muzzle is ahead of its origin along it (units)
    glm::vec3 toTarget{1.f, 0.f, 0.f};      // the muzzle to the aim target (unit)
    float     dist{0.f};                    // ... how far
    float yaw{0.f}, pitch{0.f}, total{0.f}; // the barrel off it: yaw (+ left), pitch (+ up), the angle between (degrees)
    bool        shotOk{false};
    glm::vec3   shot{1.f, 0.f, 0.f}; // the game's shot's line from the muzzle (QC VR_AG_SetHand)
    const char* shotWhy{""};
    float       shotOff{0.f}; // ... off the barrel (degrees)
};
// Weapon `hand` (0 right, 1 left) of the subject as drawn now; false: none drawn.
bool              readAimLine(int hand, AimLineReading& out);
[[nodiscard]] int alignKeyCode();               // the current pose key Align turns (-1: none: no gun, the aim off)
void sharedWith(int code, char* out, int size); // "this key also aims: ..." (the key's category's other weapons)
bool alignStart(bool alsoMove);                 // false: said why (alignStatus)
bool alignStartFor(int code, bool alsoMove, bool vr); // (key `code`; vr: the VR Pose Studio's subject)
[[nodiscard]] bool        alignBusy();
[[nodiscard]] const char* alignStatus();
void                      alignCancel();
bool                      alignResult(float* errR, float* errL);
void                      drawAimLines(ImDrawList* dl);
void alignRow(int shownCode); // its button, Also Move, the readout (Tools: -1; the Pose Studio Data window: its key)
void aimLineFrame();          // each studio frame (after the windows): the align's steps, its test's
void aimLineInit();

// vr_rigstudio.cpp: the posed skeleton the game drew the subject with (Pose Keys: the overlays' bones; vr_animsmooth's
// rows, the arms' solved bones laid on). False: none drawn lately.
bool drawnSkeleton(rigpose::Rigid* F);
void pushSetUndo(const char* what); // every key, grip and stretch about to change (a named snapshot restored)

// vr_rigstudio_qol.cpp: the posing helpers (rigqol; RIGSTUDIO.md "Posing helpers")
bool                qolKeys();  // keyInput's (after the fields): the shortcuts, the modal's keys; true: taken
[[nodiscard]] bool  qolModal(); // a modal G / R running
bool                qolModalMouse(const glm::vec2& m); // viewport's: the modal's mouse (true: the clicks its)
bool                qolFrameKey();                     // F with a Pose Keys part picked: that part framed (true)
void                qolDraw(ImDrawList* dl); // the ghost, the grid's labels, the problems, the modal's readout
void                qolMenuItems();          // Window menu
void                qolViewMenuItems();      // View menu
void                qolWindows();
void                qolFrame();                                            // each studio frame (after the windows)
void                qolServerFrame();                                      // the Compare grid spawned and held
bool                qolHold(int ent, int kind, int klass, glm::vec3& out); // a grid humanoid's hold query
void                qolNote(const posestudio::Note& n);                    // ... its arms
[[nodiscard]] float qolCamDist(); // the camera's distance (the ortho view's from far off)
[[nodiscard]] float qolFov(float basefov);
// Weapons kind `kind` (the spawn list's row) holds in class `klass`: false when it has none (the fists: code -1).
bool weaponsForClass(int kind, int klass, int& code, int& code2);

// riggrip (vr_rigstudio_aimline.cpp; vr_agoffgrip.hpp): the subject's right weapon's two-handed hotspots as drawn now
// (world; a Cup's: the handle), the one its off hand holds in the Data window's pose (1..; 1 is Auto's), the weapon's
// pick (0 Auto) and the pose's own (posed), a pick the weapon no longer has (missing: Auto used).
struct GripSpots
{
    int       count{0}, slot{-1}, inEffect{1}, pick{0}, posePick{0};
    bool      posed{false}, missing{false}, drawn{false};
    glm::vec3 at[4]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    int       type[4]{0, 0, 0, 0};
};
[[nodiscard]] GripSpots gripSpots();
// The pick made (one undo step): `own` false the weapon's (0 Auto), true the pose's own (-1: none again).
void gripPick(int nth, bool own);
// rigsolve (vr_rigstudio_qol.cpp): the length from which pose key part `part` (agpose::Part) is far off (0: never
// marked); the Pose Studio Data window marks it beside its field with a Reset of that part alone.
[[nodiscard]] float farPartAt(int part);
void gripFrame(); // once a frame the subject is noted: the studios' key space told (agoffgrip::setStudio), the test
void qolPickClass(int klass); // the Pose Studio Data's Class: the subject given its most common weapon
void qolPickKind(int kind);   // ... its Kind: the subject made that kind
void qolClose();
void qolBeforeLoad();
void qolBeforeSave(); // the grid's humanoids gone before a save is written (never in one)
int  qolSweep();      // the studio's stand-ins left behind (a save's, a lost one) removed; how many
void qolAfterLoad();  // a save loaded: its stand-ins swept on the next server frame
void qolSweepTick();
void qolInit();
// (rigcopy) The Copy Pose window's stand-ins (vr_rigstudio_copy.cpp): humanoids of these kinds and classes beside the
// subject in place of the Compare window's row, in the list's order (none: `n` 0), held in qolStandInHold's key
// (`hold`; else the Pose Studio Data's, as Compare's). They go as the Compare grid's do (the studio closed, a map
// change, a load; never in a save). A scan takes the row while it runs.
struct StandIn
{
    int kind{0}, klass{0};
};
inline constexpr int standInMost = 8;
void                 qolStandIns(const StandIn* list, int n, bool hold);
void                 qolStandInHold(int pose, int phase);
// Stand-in `i`'s arms as solved this frame; null until it stands and QC has told its kind and class (the list's).
[[nodiscard]] const posestudio::Note* qolStandInNote(int i);
[[nodiscard]] bool                    qolStandInSpawned(int i); // (false: its kind holds no weapon of that class)
[[nodiscard]] bool                    qolBusy();                // a scan, Auto-Fix or a Go check under way
[[nodiscard]] int                     qolStandInCount();        // the studio's stand-ins in the map (the tests' count)
[[nodiscard]] float                   qolStandInGap();          // units between the stand-ins of the row
// vr_rigstudio_copy.cpp: the Copy Pose window (rigcopy; RIGSTUDIO.md "Copy Pose")
void copyWindow();
void copyMenuItem(); // Window menu
void copyOpen();     // the window opened, From what is on screen
bool copyKeys();     // Ctrl+C / Ctrl+V with the Pose Keys tool: the key on screen copied, pasted (true: taken)
void copyFrame();    // each studio frame: a copy under way
void copyClose();    // the studio closed, the map gone: a preview put back, nothing left running
void copyInit();     // its commands

// vr_rigstudio_swing.cpp (ROUND28 "swingstudio"): the readable swing's keys (meleetell: per weapon class and direction
// the guard, the chamber, the arc and the end) posed on the subject by handles, played OLD / NEW / alternating.
void               pushSwingUndo(const char* what); // the swing keys about to change
void               swingKeysUi();                   // the Pose Studio Data window's Swing Keys (a swing picked)
void               swingServerFrame();              // Play's trail samples
void               swingDraw(ImDrawList* dl);       // the keys' markers, the swing's arc, the blade tip's trails
bool               swingClick(const glm::vec2& m);  // a key's marker clicked: picked (true)
[[nodiscard]] bool swingHandle(glm::vec3& centre, bool& turns); // the picked key's handle (false: none shown)
void               swingDragBegin();
void               swingDragMove(const glm::vec3& world); // moved by this from where the drag began (world)
void               swingDragTurn(const glm::vec3& axisWorld, float radians); // its blade turned by this, about it
void               swingDragEnd();
void               swingUnpick(); // no key picked (another part picked)
void               swingSaved();  // the studio's Save: the swing keys' file too when edited
void               swingClose();  // the studio closing: the subject's forced side let go
void               swingTestTick();
void               swingInit();

// vr_rigstudio_ui.cpp
void                    windows();
[[nodiscard]] glm::vec4 boneColor(int b);
void                    helpMarker(const char* text); // a "(?)" on the line, its text as its tooltip

} // namespace qvr::rigstudio::detail
