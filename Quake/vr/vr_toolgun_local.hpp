#pragma once
#include <glm/geometric.hpp>
#include "vr_toolgun.hpp"
#include "vr_toolgun_entries.hpp"
#include "vr_toolgun_geometry.hpp"
#include "vr_toolact.hpp"
#include "vr_hand.hpp"
#include "gl_model.h"
#include <glm/mat3x3.hpp>
namespace qvr::climbrope
{
struct Preview;
}
namespace qvr::toolgun::local
{
// ---------------------------------------------------------------------------------------------------------------------
// The toolgun's state (the main thread: the input, the host frame, the client's temp entities).

// What the spawn tool makes: a list entry, or what the picker shot (its class and look).
struct Selection
{
    bool  valid{false};
    int   entry{-1}; // the list's, -1: picked
    char  label[64]{};
    char  classname[64]{};
    char  model[64]{};
    char  key[16]{};
    float value{0.f};
    float lift{0.f};
    int   skin{0};
    int   frame{0};
    bool  setModel{false};
    bool  wall{false};           // hung on the wall aimed at (Spawnable::wall)
    float wallOff{wallStandoff}; // and this far out from it (Spawnable::wallOff)
    float weaponFlags{0.f};      // a weapon's flags (Spawnable::weaponFlags; a picked weapon's kept ones)
    // The Armed Humanoid page's choice (armed::choose): an armed monster of the table's row `kind`, its "weapon" in
    // `key`/`value` and its left hand's "weapon2" in `key2`/`value2`.
    bool  armed{false};
    int   kind{0};
    char  key2[16]{};
    float value2{0.f};
    bool  twoPoint{false}; // (tworope) Spawnable::twoPoint
};
// Where the gun points this frame.
struct Aim
{
    bool      valid{false};
    glm::vec3 from{0.f}, dir{0.f};
    glm::vec3 end{0.f};    // the world's hit (or the range's end)
    glm::vec3 normal{0.f}; // the world's surface there (zero: nothing hit)
    float     worldDistance{0.f};
    int       hitEntity{0}; // what that is (0: the world; a door, a lift, a box made with the Brush tool)
    int       target{0};    // the entity met first, before the world (0: none)
    float     targetDistance{0.f};
};

// The physgun's hold.
struct Drag
{
    int  num{0};
    bool prop{false}; // a rigid prop: pinned while held (its body follows)
    // A ragdoll: held by a spring on its part `part` the beam hit (box3d's
    // physgunRagdollGrab), its entity left alone; the sticks move it, nothing turns it. Else (0) its entity moved, as a
    // monster's (the old way: its body set where the entity is whenever it strays, a jump; tests).
    bool      ragdoll{false};
    int       part{-1};
    double    since{0.0};    // (tests) when it was taken (vr_toolgun_status: its time)
    float     distance{0.f}; // along the beam to the grab point
    float     along{0.f};    // a ragdoll's: its spring's target this far past the grab point (DragStart's result)
    glm::vec3 offset{0.f};   // the entity's origin from the grab point, as taken
    glm::vec3 angles{0.f};   // its angles as taken
    glm::vec3 slide{0.f};    // the sticks' moves since (right, up) and the turn (pitch, yaw, roll)
    glm::vec3 turn{0.f};
    glm::vec3 last{0.f}; // its origin last frame
    double clock{0.0};   // seconds dragged (dragFrame's): its swing's samples' clock (throwing::pointSample), its throw
    // Turned by the wrist (vr_toolgun_physgun_wrist): the gun hand's axes and its own as taken (held::axesFromAngles:
    // forward, left, up), the sticks' turn since (about the world's axes), and whether its model is a brush model (its
    // pitch not inverted).
    glm::mat3 hand0{1.f};
    glm::mat3 axes0{1.f};
    glm::mat3 stickTurn{1.f};
    bool      brush{false};
    float     handYaw{0.f};  // the hand's yaw last frame (a monster's or a pickup's turn)
    float     handTurn{0.f}; // and how far it has turned since taken, counted as it points level (handTurnWeight)
    // Snapped (X/A held): last frame's snap as a correction (onto the sticks' turn, wrist; and onto `turn`, Euler),
    // kept when X/A is let go, so the snapped angles stay rather than springing back.
    bool      snapped{false};
    glm::mat3 snapFix{1.f};
    glm::vec3 snapDelta{0.f};
};

// The scale tool's gizmo on a prop: its oriented box (as drawn: model_scale about model_scale_origin) and handles.
struct Gizmo : PropBox
{
    int       num{0};
    int       hover{-1};   // the handle aimed at: 0..5 faces (axis * 2 + side), 6..13 corners; -1 none
    int       held{-1};    // the handle the trigger holds
    glm::vec3 scale0{1.f}; // the prop's scale as the handle was taken (1 + model_scale)
    // The drag: the box's middle and the handle's way from it as it was taken, the handle's distance from the centre
    // along it then, and its distance from the gun (the aim's point that far along the beam is dragged: its way along
    // the handle's line scales the prop, whatever the box does meanwhile).
    glm::vec3 centre0{0.f}, way0{0.f};
    float     along0{0.f};
    float     reach0{0.f};
};

// The spawn tool's hold: its ghost driven by a hand rather than by a stick (docs/vr-port/TOOLGUN.md, "Spawn"). The
// other hand's A/X held moves it (`move`: the ghost's offsets, 1:1 with that hand's translation, along the gun's level
// way); the gun hand's A/X held turns it (`turn`: its yaw, from that hand's way). Neither hand's stick is taken: the
// player walks and turns as ever. `yaw`: that hand's yaw in the play space last frame (the turn is counted from it as
// it points, handTurnWeight: its way, not its twist, ghostTurnRate times over). While it turns the ghost stands where
// it stood at the press (`fixed`: the aimed point and the aim's way then), so the hand swinging the turn does not carry
// it off; let go, it follows the aim again, the turn kept.
struct GhostHold
{
    int       move{-1}; // the hand whose A/X moves the ghost (-1: none)
    int       turn{-1}; // and the hand whose A/X turns it
    float     yaw{0.f};
    bool      fixed{false};
    glm::vec3 point{0.f};         // (fixed) the aimed point at the press, before the offsets
    glm::vec3 dir{1.f, 0.f, 0.f}; // and the aim's way then
    glm::vec3 seen{0.f};          // (tests) what the follow integrated, units
};

// The ghost's turn for a degree of the gun hand's way (ghostHoldFrame).
constexpr float ghostTurnRate = 2.f;
constexpr int   swordKindBits = 3840; // AD support: QC QVR_WPNFLAG_SWORD_KIND (an AD melee weapon's kind)

// (review H2) A remote client's streamed action (DragMove, Scale: each where the beam has it now) at most one each
// remoteStreamGap: when it was last sent (realtime), the newest streamed (sent or held back) and whether it is held
// back (sent once the gap has passed, before its DragEnd, or as the scale handle is let go). The physgun's stream().
constexpr double remoteStreamGap = 1.0 / 20.0;
struct Stream
{
    double          sentAt{-1e9};
    toolact::Action last;
    bool            pending{false};
};

struct ToolgunState
{
    // Seat-owned text returned by the UI until the next call for this seat.
    char      screen[96]{}, state[192]{}, label[64]{};
    int       madeRope{}, madeCount{};
    Selection sel;
    double    nextRoster{}, nextPose{};
    bool      pendingArmed{};
    glm::vec3 offset{0.f};    // the ghost's: forward (the gun's way, level), right, up (units)
    glm::vec3 turn{0.f};      // and its turn: pitch, yaw (added to facing you), roll (degrees)
    bool      picking{false}; // the next shot picks the selection

    int       hand{-1};               // the toolgun's hand this frame
    int       liquidKind{0};          // Tool::Liquid choice: 0 Water, 1 Slime, 2 Lava
    double    nextLiquidPour{0.0};    // next realtime pulse while holding trigger in Tool::Liquid
    bool      adjust{false};          // X/A held: the sticks are the tool's
    bool      trigger{false};         // the toolgun's trigger held
    bool      firePressed{false};     // pressed since the last frame
    bool      freezePressed{false};   // the other hand's trigger, while the physgun holds something
    glm::vec3 handRot{0.f};           // the toolgun's hand's angles this frame (the physgun's wrist)
    bool      taken[HAND_COUNT][6]{}; // presses taken (their releases are too)
    glm::vec2 stick[HAND_COUNT]{glm::vec2{0.f}, glm::vec2{0.f}};
    float flatPush{0.f}; // flatscreen play's mouse with the adjust key held since the last frame (flatNudge): units out
    float flatTurn{0.f}; // and degrees turned (the gun stick's x's way)
    glm::vec2 flatSlide{0.f}; // (systool) and with the slide key held: units to the side and up (flatSlide)

    Aim       aim;
    bool      ghost{false};
    glm::vec3 ghostOrigin{0.f}, ghostAngles{0.f};
    bool      ghostWall{false}; // (a ladder's ghost: against the wall aimed at, vr_ladders.cpp)
    // (tworope) A two-point tile's first point, once shot: the surface point and its way out (vr_toolgun_tworope.inc).
    bool            twoSet{false};
    glm::vec3       twoAt{0.f}, twoNormal{0.f};
    Drag            drag;
    Gizmo           gizmo;
    int             jointFirst{0};
    glm::vec3       jointLocal{0.f}; // the first point, in the first prop's frame (its origin and axes)
    int             glowNum{0};
    float           glow{0.f};
    int             glow2{0};
    const entity_t* ghostEnt{nullptr};     // the ghost's temp entity this frame (glowing as a hologram)
    const entity_t* ghostParts[2]{};       // and an armed monster's held weapons' (ArmedGhost)
    bool            ghostLooked{false};    // and it is drawn as its probe saw it (ghostVr: its scale and offsets)
    Tool            lastTool{Tool::Spawn}; // last frame's (the Brush tool's holds let go when it changes)
    // (toolsync) Seats 2-4's own tool and joint (seat 1's: vr_toolgun_tool, _joint); -1: not chosen yet (seat 1's).
    int tool{-1};
    int joint{-1};
    // (toolsync) The physgun's last move sent (DragMove only when it moved).
    glm::vec3 sentTo{0.f}, sentAngles{0.f}, sentPoint{0.f};
    // (review H2) A remote client's physgun moves and scale changes, at most 20 a second (Stream).
    Stream moveStream, scaleStream;
    // (toolsync2) vr_toolgun_test_aim: the seat's beam turned to this point (the sync tests'; a hand's aim otherwise).
    bool      testAim{false};
    glm::vec3 testAimAt{0.f};
    // (review H2/H3) vr_toolgun_test_aim wobble/dropout: the point swaying up and down this far (a hand never still),
    // and the aim lost for this many more frames (as a hand's tracking lost).
    float testWobble{0.f};
    int   testDropout{0};
};
// The ghost of an item as it will be once made (QC VR_SpawnLive_Finish: placed at once, a box shrunk to an object, a
// pickup scaled and floated; its model, its scale and offsets, where its origin ends up), from a probe: the choice made
// once where the ghost stands on a floor and removed at once (box3d::spawnClass's probe, probeLook). The probe
// precaches what its spawn function needs, so by the time it is placed the client has it all.
struct GhostLook
{
    int       entry{-2}; // the choice it is for (its entry and class)
    char      classname[64]{};
    int       tries{0}; // probes made for it (a few: one that fell out of the level is tried again elsewhere)
    bool      valid{false};
    char      model[64]{};
    int       skin{0};
    int       frame{0};
    glm::vec3 delta{0.f}; // its origin's move from where it was made (world axes: a box's middle is)
    glm::vec3 turn{0.f};  // its angles' change
    struct Transform
    {
        glm::vec3 scale{}, scaleOrigin{}, offset{};
    } vr; // its networked scale and offsets, as its client entity has them (render::networkData)
};
// The ghost's held weapons for a choice (QC VR_AM_UiGhost), the monster at the origin facing +x.
struct ArmedGhost
{
    int       generation{-1}; // the catalogue's it was made with
    int       kind{-1};
    float     code{0.f}, code2{0.f};
    int       count{0};
    char      model[2][64]{};
    glm::vec3 origin[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 angles[2]{glm::vec3{0.f}, glm::vec3{0.f}};
};

// A seat's toolgun ghosts: the one held and the one looked at (phase 4b)
struct Ghosts
{
    GhostHold  ghostHold;
    GhostLook  ghostLook;
    ArmedGhost armed;
};
struct EntityRead
{
    glm::vec3 origin{0.f}, angles{0.f};
    bool      brush{false}, prop{false}, ragdoll{false};
};
// The gun's level forward and right (the ghost's offsets are along them).
inline void levelAxes(const glm::vec3& dir, glm::vec3& fwd, glm::vec3& right)
{
    fwd   = glm::vec3{dir.x, dir.y, 0.f};
    fwd   = glm::length(fwd) > 1e-3f ? glm::normalize(fwd) : glm::vec3{1.f, 0.f, 0.f};
    right = glm::vec3{fwd.y, -fwd.x, 0.f};
}

// The Armed Humanoid page's armour, infection and elite, and the Monsters page's armour on a beast: the seat's choice,
// carried in its Spawn action (toolsync: the server reads none of the seat's settings).
struct ArmourChoice
{
    float armour{0.f}, pieces{0.f}, infected{0.f}, elite{0.f};
    float beastArmour{5.f}, beastPieces{0.f};
    bool  altAmmo{false}; // (altammo) its weapons loaded with their alternative ammo: the Spawn action's spawnAltAmmo
};

[[nodiscard]] ArmourChoice armourNow();
using FileAsk = za::FunctionRef<bool(const char* model)>; // whether a catalogue entry's file is on the search path
[[nodiscard]] bool        entryAvailable(const Spawnable&, FileAsk exists);
[[nodiscard]] bool        entryAvailable(const Spawnable&); // (asked of the disk)
[[nodiscard]] const char* unavailableWhy(const Spawnable&);
void                      buildChoice(int i, Selection& sel);
bool                      armedChoose(Selection& sel);
bool                      resetArmedChoice(Selection&);
void                      clearArmedChoice(Selection&);
struct SpawnView
{
    const char* (*look)(int num);
    const char* (*model)(int num, const char*);
    float (*scale)(int num);
    bool (*matches)(int i, const char*);
    const char* (*sound)(int i);
};
#ifndef QVR_SERVER_TU
ToolgunState&    tg();
Ghosts&          gh();
bool             firstSeat();
int              activeSeat();
Tool             currentTool();
bool             ghostShowing();
const glm::vec3& ghostDir();
bool             physgunHolds();
bool             adjustTakesSticks();
void             remoteAim(Aim&, const vec3_t, const vec3_t, float);
bool             replicaEntity(int, EntityRead&);
bool             replicaProp(int, PropRead&);
double           replicaTime();
int              signonStage();
bool             signedOn();
#endif
void            pollSpawnChecks();
void            twoPointTestFrame();
void            twoPointTest_f();
bool            isTwoPoint(int i);
toolact::Action spawnAction(const Selection&, const glm::vec3&, const glm::vec3&);
void            drawJoints(bool jointTool);
void            traceAim(int seat, Aim&);
void            forgetLocal(int num);
void            twoPointTestAim(Aim&);
bool            readEntity(int, EntityRead&);
bool            readProp(int, PropRead&);
glm::vec3       propScale(int);
void            spawnStep(bool fire, climbrope::Preview& preview);
void            cancelPoint(Tool tool);
glm::vec3       ghostPoint(const Aim&);
bool            probedChoice(const Selection&);

#ifndef QVR_SERVER_TU
void        testAngles(float pitch, float yaw);
const char* replicaLook(int num);
const char* replicaModel(int num, const char* fallback);
float       replicaScale(int num);
bool        modelMatches(int i, const char* name);
const char* soundName(int i);
void        testAim_f();
void        seen_f();
#endif
#ifdef QVR_SERVER_TU
int         resolved(int num);
int         partAt(int num, const glm::vec3& grab);
const char* entityName(int num);
double      hostedTime();
glm::vec3   jointNormal(const Aim&);
void        hostedAim(int seat, Aim&, vec3_t start, vec3_t end, float range);
bool        hostedEntity(int num, EntityRead&);
bool        hostedProp(int num, PropRead&);
void        hostedLook(int seat, const Selection&, const glm::vec3&, const glm::vec3&, GhostLook&);
void        hostedLadder(const glm::vec3&, const glm::vec3&, float, glm::vec3&, float&, bool&);
void        armedGhostRefresh(const Selection&, ArmedGhost&);
void        traceFrame(const SpawnView& view, int seat);
void        spawnTrace(const SpawnView& view, int selected);
void        checkSpawns(const SpawnView& view);
void        reportDrag(int seat, const Drag&);
bool        ropeTestIn(int seat);
const char* ropeTestMap();
void        removeTestRope(int seat, int num);
int         findTestRope(const char* klass, const glm::vec3& top, const glm::vec3& end, int* count);
bool        testRopeEnds(int num, bool& pole, glm::vec3& origin, glm::vec3& ropeEnd);
bool        testRopeGrab(const glm::vec3&, int);
#endif
} // namespace qvr::toolgun::local
