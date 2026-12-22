#include "vr_actor_tools.hpp"
#include "vr_pose_hosts.hpp"
// vr_posestudio.cpp -- the Pose Studio: see vr_posestudio.hpp.

#include "vr_posestudio.hpp"
#include "vr_posepages.hpp"
#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "keys.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_agarms.hpp"
#include "vr_posing.hpp"
#include "vr_rigpose.hpp"
#include "vr_rigstudio.hpp"
#include "vr_aggrip.hpp"
#include "vr_aglegs.hpp"
#include "vr_agpose.hpp"
#include "vr_agoffgrip.hpp"
#include "vr_backend.hpp"
#include "vr_bladeedit.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "vr_files.hpp"
#include "vr_hands.hpp"
#include "vr_holstersetup.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_poselive.hpp"
#include "vr_seat_observations.hpp"
#include "vr_seat.hpp"
#include "vr_text3d.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_geom.hpp"
#include "vr_toolpanel.hpp"


#include <stdio.h>
#include <time.h>

namespace qvr::rigstudio::detail
{
void snapshotsChanged(); // (vr_rigstudio_qol.cpp: its Snapshots window reads the file again)
}

namespace qvr::posestudio
{
namespace
{

using rigpose::Rigid;

enum PartId : int
{
    PWeaponR,
    PWeaponL,
    PHandR,
    PHandL,
    PElbowR,
    PElbowL,
    PChest,
    // The legs (the Pickup's kneel, vr_aglegs: shown in the Pickup pose only; their key agpose::legCode)
    PPelvis,
    PFootPlant,
    PKneeKneel,
    PFootKneel,
    PKneePlant,
    // The off hand with a single gun (agent/offhand; the Rig Studio's Pose Keys only: shown when its pose is the desk's):
    // on the gun, its grip offset (the key's GripPos/GripTurn, the gun's frame); off it, the free hand (LPos/LTurn)
    PGripL,
    PFreeL,
    PCount
};

// (the first six as stage 1 numbered them: the mock's posebutton indices)
enum ButtonId : int
{
    BtnScope,
    BtnUndo,
    BtnReset,
    BtnFrozen,
    BtnCancel,
    BtnDone,
    BtnPosePrev,
    BtnPlay,
    BtnPoseNext,
    BtnKeyPrev,
    BtnResetPose,
    BtnKeyNext,
    BtnWeaponMode,
    BtnCopy,
    BtnGrabSet,
    // Live (vr_poselive.hpp): its own row, and in Live the rows of the poses' and keys' steps
    BtnLive,
    BtnLoop,
    BtnSpeed,
    BtnBack,
    BtnPause,
    BtnFwd,
    BtnFramePrev,
    BtnGlitch,
    BtnFrameNext,
    // The handle bar on its top edge (shown folded too): Fold / Unfold, the handle (grip it: the panel moves with the
    // hand, where it is let go it stays), Recentre
    BtnFold,
    BtnHandle,
    BtnRecentre,
    // In the Pickup pose (agent/sharedpickup): the class's own Pickup or the shared one (its own row under the rest)
    BtnPickupOverride,
    // The panel's pages (posepar: the flat Rig Studio's Pose Studio Data, Layers and Edit menu in VR; parity table
    // docs/vr-port/POSE_PARITY.md). The bottom row on every page: Page (cycles), Print, Redo.
    BtnPage,
    BtnPrint,
    BtnRedo,
    // Grips (the Pose Studio Data window's Grips tab): the hand, the scope, Reset; six rows of [-] [value] [+]
    BtnGripHand,
    BtnGripScope,
    BtnGripReset,
    BtnGripMinus, // 6 each: Place x y z, Angles x y z (a value's press: its step)
    BtnGripValue = BtnGripMinus + 6,
    BtnGripPlus  = BtnGripValue + 6,
    // Keys (its Pose Keys tab): the part, three rows of [-] [value] [+], IK Stretch, Off Hand, Reset Part, Key >,
    // < Pose, Make Override, Pose >
    BtnKeyPartPrev = BtnGripPlus + 6,
    BtnKeyPart,
    BtnKeyPartNext,
    BtnKeyMinus, // 3 each: x y z
    BtnKeyValue     = BtnKeyMinus + 3,
    BtnKeyPlus      = BtnKeyValue + 3,
    BtnStretchMinus = BtnKeyPlus + 3,
    BtnStretch,
    BtnStretchPlus,
    BtnOffHand,
    BtnKeyPartReset,
    BtnKeyPhase,
    BtnKeyPosePrev,
    BtnKeyOverride,
    BtnKeyPoseNext,
    // View (the Tools window's Layers: the game's procedural layers on the drawn model; put back on leaving)
    BtnLayer, // 5: Arms on Weapons, Legs, Upper Body Held, Smoothing, Hit Reactions
    BtnViewFrozen = BtnLayer + 5,
    // Snapshots (the Rig Studio's Snapshots window: every pose key, grip and IK stretch under a name, its file
    // quakevr/rigstudio_snapshots.txt): Save New, < Newer, Older >; six rows of [name] [Restore] [Forget], the newest first
    BtnSnapSave,
    BtnSnapNewer,
    BtnSnapOlder,
    BtnSnapName,
    BtnSnapRestore = BtnSnapName + 6,
    BtnSnapForget  = BtnSnapRestore + 6,
    // The pages after Snapshots (posepar2, vr_posepages.cpp: Subject, Aim, Strike, Helpers): pages::SLOTS each
    BtnExtra = BtnSnapForget + 6,
    BtnCount = BtnExtra + pages::NumPages * pages::SLOTS
};

// The panel's pages (the legacy buttons above BtnPage are the Pose page's; the handle bar and the bottom row every page's)
enum PageId : int
{
    PagePose,
    PageGrips,
    PageKeys,
    PageView,
    PageSnaps,
    PageExtra, // (then pages::Page's)
    PageCount = PageExtra + pages::NumPages
};
constexpr const char* pageNames[PageExtra] = {"Pose", "Grips", "Keys", "View", "Snapshots"};

[[nodiscard]] const char* pageName(int p)
{
    return p < PageExtra ? pageNames[p] : pages::name(p - PageExtra);
}
constexpr int LAYER_COUNT = 5;

// Each button's place on the panel: column (-1, 0, 1), row (0 the top: the handle bar)
struct Place
{
    int col, row;
};
constexpr Place buttonPlace[BtnPickupOverride + 1] = {
    {0, 3},  // Scope
    {0, 4},  // Undo
    {1, 3},  // Reset Grips
    {1, 4},  // Frozen
    {0, 5},  // Cancel
    {1, 5},  // Done
    {-1, 1}, // < Pose
    {0, 1},  // Play
    {1, 1},  // Pose >
    {-1, 2}, // < Key
    {0, 2},  // Reset Pose
    {1, 2},  // Key >
    {-1, 3}, // Weapon: Pose / Grip
    {-1, 4}, // Copy to the other kind
    {-1, 5}, // Grab: Everything / Weapons / Limbs
    {-1, 6}, // Live: On / Off
    {0, 6},  // Loop: All / ...
    {1, 6},  // Speed
    {-1, 1}, // (Live) < 0.5 s
    {0, 1},  // (Live) Pause / Play
    {1, 1},  // (Live) 0.5 s >
    {-1, 2}, // (Live) < Frame
    {0, 2},  // (Live) Next Glitch
    {1, 2},  // (Live) Frame >
    {-1, 0}, // Fold / Unfold
    {0, 0},  // the handle: grip to move
    {1, 0},  // Recentre
    {0, 7},  // (Pickup) Make Override / Use Shared
};
constexpr int PANEL_ROWS = 9; // (row 8: Page, Print, Redo)

// A button's place: the table's, else the pages' (their rows 1..7; row 8 the bottom row)
[[nodiscard]] Place placeOf(int b)
{
    if (b <= BtnPickupOverride)
    {
        return buttonPlace[b];
    }
    if (b >= BtnPage && b <= BtnRedo)
    {
        return Place{b - BtnPage - 1, 8};
    }
    if (b >= BtnGripHand && b <= BtnGripReset)
    {
        return Place{b - BtnGripHand - 1, 1};
    }
    if (b >= BtnGripMinus && b < BtnKeyPartPrev)
    {
        return Place{(b - BtnGripMinus) / 6 - 1, 2 + (b - BtnGripMinus) % 6};
    }
    if (b >= BtnKeyPartPrev && b <= BtnKeyPartNext)
    {
        return Place{b - BtnKeyPartPrev - 1, 1};
    }
    if (b >= BtnKeyMinus && b < BtnStretchMinus)
    {
        return Place{(b - BtnKeyMinus) / 3 - 1, 2 + (b - BtnKeyMinus) % 3};
    }
    if (b >= BtnStretchMinus && b <= BtnKeyPoseNext)
    {
        return Place{(b - BtnStretchMinus) % 3 - 1, 5 + (b - BtnStretchMinus) / 3};
    }
    if (b >= BtnLayer && b <= BtnViewFrozen)
    {
        return Place{(b - BtnLayer) % 3 - 1, 1 + (b - BtnLayer) / 3};
    }
    if (b >= BtnSnapSave && b <= BtnSnapOlder)
    {
        return Place{b - BtnSnapSave - 1, 1};
    }
    if (b >= BtnSnapName && b < BtnExtra)
    {
        return Place{(b - BtnSnapName) / 6 - 1, 2 + (b - BtnSnapName) % 6};
    }
    if (b >= BtnExtra && b < BtnCount)
    {
        const int slot = (b - BtnExtra) % pages::SLOTS;
        return Place{slot % 3 - 1, 1 + slot / 3};
    }
    return Place{0, 0};
}

// The page a button is on (-1: every page)
[[nodiscard]] int pageOf(int b)
{
    return b >= BtnFold && b <= BtnRecentre             ? -1
           : b <= BtnPickupOverride                     ? PagePose
           : b >= BtnPage && b <= BtnRedo               ? -1
           : b >= BtnGripHand && b < BtnKeyPartPrev     ? PageGrips
           : b >= BtnKeyPartPrev && b <= BtnKeyPoseNext ? PageKeys
           : b >= BtnLayer && b <= BtnViewFrozen        ? PageView
           : b >= BtnExtra                              ? PageExtra + (b - BtnExtra) / pages::SLOTS
                                                        : PageSnaps;
}

// The steps a value's [-] [+] take (a value's press: the next): places (units), turns (degrees)
constexpr float placeSteps[4] = {0.05f, 0.25f, 1.f, 5.f};
constexpr float turnSteps[4]  = {0.25f, 1.f, 5.f, 15.f};
constexpr float STRETCH_STEP  = 0.05f;

constexpr int   grabStartPart  = 99;    // partPoint's: the controller where the grab began
constexpr float PANEL_DISTANCE = 0.55f; // metres from the eyes...
constexpr float PANEL_SIDE = 45.f; // ... this many degrees to the off hand's side of the view (the subject ahead stays clear)
constexpr float PANEL_DROP       = 0.33f; // metres below the eyes
constexpr float PANEL_FOLLOW     = 1.0f;  // metres: the head this far from where the panel was placed brings it along
constexpr float BUTTON_WIDTH     = 0.17f; // metres
constexpr float BUTTON_HEIGHT    = 0.055f;
constexpr float BUTTON_GAP       = 0.015f;
constexpr float BUTTON_DEPTH     = 0.08f;  // a hand this near the panel's plane (metres) is at a button
constexpr float HAND_REACH       = 0.07f;  // metres: a controller this near a hand's grip point is at it
constexpr float WEAPON_REACH     = 0.05f;  // metres: ... this near a weapon's box (or in it) is at it
constexpr float WEAPON_BIAS      = 0.03f;  // metres: a hand near enough beats the weapon round it
constexpr float CHEST_BIAS       = 0.045f; // ... and the chest's box (the hands, elbows and weapons before it)
constexpr float HAND_BOX         = 2.f;    // units (the monster's): half a hand's box
constexpr float ELBOW_BOX        = 1.4f;   // ... an elbow's
constexpr float LEG_BOX          = 1.6f;   // ... a foot's (round its ankle), a knee's
constexpr float PELVIS_TURN_MOST = 60.f;   // degrees: the pelvis key's turn, each axis
constexpr float WEAPON_PAD       = 1.2f;   // units: a weapon's box round its points
constexpr float TICK_UNITS       = 1.f;    // a haptic tick each unit (or TICK_DEG) a held part moves
constexpr float TICK_DEG         = 5.f;
constexpr int   UNDO_MAX         = 64;

struct Grab
{
    int       part{-1};
    int       hand{-1}; // the player's hand holding it
    int       ent{0};   // the monster's (locked while held)
    int       kind{0};
    int       slotKey{-1}; // the entry: aggrip::allWeapons or the weapon's slot
    int       gripHand{0}; // aggrip::Main / Off / Second
    Rigid     rel;         // the part's world frame in the controller's frame at the grab
    Rigid     handHeld;    // a weapon's drag: its hand's grip frame held there (model space)
    Rigid     weaponHeld;  // a hand's drag on the second grip: the right weapon's frame (model space)
    Rigid     hotspot;     // ... the second grip's place on it (secondAt less its offset)
    Rigid     own, glob;   // the entry's weapon's own and global offsets at the grab (the total is glob * own)
    Rigid     total0;      // the total at the grab
    Rigid     total;       // ... now
    Rigid     weaponNow;   // a weapon's drag: its frame now (model space; adjust draws it there)
    glm::vec3 startPos{0.f};
    glm::vec3 tickPos{0.f};
    glm::quat tickRot{1.f, 0.f, 0.f, 0.f};
    // A pose key's drag (vr_agpose.hpp): the key, as it was and now; the part's frame and the controller's at the grab
    // (model space), the arm's shoulder and wrist, the torso's turn and the elbow's pole as sent, the waist.
    bool        pose{false};
    int         code{-1};
    agpose::Key key0, keyNow;
    Rigid       part0, ctrl0;
    // rigsolve: the off hand's drag (PGripL its grip offset, PFreeL the free hand's place). `asDrawn`: it starts from
    // where the hand is drawn and ends there (fillPoseGrab, offTrack, offSettle). The key and the Targets' offsets as
    // the pose was laid at the grab; the key that puts the hand's goal where it was last drawn while held off it
    // (`offTrim`), the last key its second grip held with, whether it has let go since.
    bool        asDrawn{true};
    agpose::Key keyLaid0, offTrimKey, offHeldKey;
    Rigid       gripOff0, freeOff0;
    bool        offTrim{false}, offHeld{false}, offLetGo{false};
    float       offBy{0.f};
    glm::vec3   shoulder{0.f}, wrist{0.f}, waist{0.f};
    glm::vec3   torso0{0.f}, pole0{0.f};
    glm::vec3 elbowDir0{0.f}; // an elbow's: its drawn way off its shoulder-to-wrist line at the grab (chest space, unit)
    bool legMirror{false}; // a leg part's: the kneel mirrored (a left hand's take: the key's y, yaw and roll flipped)
    // Live, paused (vr_poselive.hpp): the key weighing most at that frame, its share there, whether it is mirrored there
    bool  live{false};
    float liveW{1.f};
    float liveWRaw{1.f}; // (its share there, unclamped)
    bool  liveMirror{false};
    // A weapon's or a fist's pose drag: its target as sent at the grab (model space): the key moves the target to where
    // the hand holds the part (not by the hand's move from where it was drawn: no snap back by what held it off its goal)
    Rigid target0;
    // A desk drag (the Rig Studio's Pose Handles: deskBegin): no controller; the chest turned by its rings (model space)
    bool      desk{false};
    glm::quat deskTurn{1.f, 0.f, 0.f, 0.f};
    bool      torsoClamped{false}; // a chest's drag asked past the torso's most
    double    overSince{-1.0};     // held off where the hand puts it since (realtime; -1: not)
};

// What held a part off where the hand put it (named by the readout; its box orange): while held and a moment after.
struct Limited
{
    int        part{-1};
    za::String why;
    double     until{0.0};
};

// The kind and weapon class QC tells of each armed humanoid (qcHold), the last few.
struct ClassNote
{
    int ent{0};
    int kind{0};
    int klass{-1};
};
constexpr int CLASS_NOTES = 32;

// Everything the studio edits, as one undo step (and Cancel's): the grips, the pose keys, the IK stretch, the take's
// chest bends.
struct Snap
{
    za::String grips, poses, stretch, offGrips;
    float      bend{0.f}, bendKneel{0.f};
    double     at{0.0}; // (when it was taken: the Helpers page's Undo History; not compared)
    int        rig{0};  // the bone pages' document's undo depth (rigstudio::vrUndoDepth: taken back to it, posepar4)

    [[nodiscard]] bool operator==(const Snap& o) const
    {
        return grips == o.grips && poses == o.poses && stretch == o.stretch && offGrips == o.offGrips &&
               bend == o.bend && bendKneel == o.bendKneel && rig == o.rig;
    }
};

struct Session
{
    bool             active{false};
    int              world{0};
    int              returnPage{-1};
    float            freezeWas{0.f};
    Snap             entry;      // on entering (Cancel)
    za::Vector<Snap> undo, redo; // (Redo: what Undo took back, until the next edit)
    // the pages (posepar): the one shown; Grips: the hand, a value's step; Keys: the part, its step; a run of presses
    // on one value made one undo step; View: the layers as they were on entering (put back on leaving if changed)
    int    page{PagePose};
    int    gripHand{0};
    int    gripStep[2]{2, 2}; // (placeSteps, turnSteps)
    int    keyPart{0};
    int    keyStep{2};
    int    lastStep{-1};
    double lastStepAt{-1.0};
    bool   layersTouched{false};
    float  layerWas[LAYER_COUNT]{};
    // the pose shown and edited (stage 2): the pose (agpose::Pose), a strike's phase, Play's count; a weapon's drag
    // moves its pose's place (else, Weapon: Grip, turns it in its hand: stage 1)
    int  pose{agpose::Carry};
    int  phase{0};
    int  playCount{0};
    bool weaponGrip{false};
    bool letGo{false}; // the Strike page's Let Go: the subject not held (the game's own) until a pose is picked
    int grabSet{0}; // what a grip takes: 0 everything, 1 the weapons only, 2 the limbs only (hands, elbows, chest, legs)
    ClassNote classes[CLASS_NOTES];
    int       nextClass{0};
    // the monsters noted: the nearest this frame (pending, filled while the relink runs) and the last complete
    int        noteFrame{-1};
    float      pendingDist{1e30f};
    Note       pending;
    bool       havePending{false};
    Note       subject;
    bool       haveSubject{false};
    int        subjectFrame{-1};
    Note       locked; // the held one's, while a part is held
    int        lockedFrame{-1};
    Grab       grab;
    int        hover[HAND_COUNT]{-1, -1};
    int        hoverButton[HAND_COUNT]{-1, -1};
    bool       eaten[HAND_COUNT][6]{};
    glm::vec3  panelAt{0.f}, panelRight{0.f, -1.f, 0.f}, panelUp{0.f, 0.f, 1.f}, panelNormal{-1.f, 0.f, 0.f};
    glm::vec3  panelHead{0.f};   // the head where it was placed
    glm::vec3  panelAngles{0.f}; // its texts' (Quake angles: the way it faces)
    int        panelHand{-1};    // the hand holding its handle (-1: none)
    Rigid      panelRel;         // ... the panel in that controller's frame at the grab
    int        scrubHand{-1};    // a grip held on nothing (Live paused: the sticks scrub)
    Limited    limited;
    za::String feedback;
    double     feedbackUntil{0.0};
    bool liveWanted{false}; // vr_posestudio_live with the studio off: started, Live on the first armed humanoid shown
    // (posepar3) the shown key as it was before its last edit (the Compare page's Ghost: Before Last Edit); the page
    // the Pages index was opened from (its Page button goes back)
    int         editCode{-1};
    agpose::Key editKey;
    int         pageBack{0};
};
Session ses;

// The Rig Studio's Pose Handles (deskBegin..deskEnd): its drag of a part, the pose it holds its subject in (the legs'
// parts shown in its Pickup, not the VR studio's pose: ses.pose untouched).
struct Desk
{
    int  pose{-1}; // -1: no desk drag's pose asked (ses.pose's)
    Grab g;
};
Desk       desk;
za::String deskSaidText; // seat-shared: the flat Rig Studio's last drag's word (deskSaid), one window

// --- frames --------------------------------------------------------------------------------------------------------

[[nodiscard]] Rigid compose(const Rigid& a, const Rigid& b)
{
    return Rigid{a.rot * b.rot, a.rot * b.pos + a.pos};
}

[[nodiscard]] Rigid inverse(const Rigid& a)
{
    Rigid r;
    r.rot = glm::inverse(a.rot);
    r.pos = -(r.rot * a.pos);
    return r;
}

[[nodiscard]] glm::quat yawQuat(float yawDeg)
{
    return glm::angleAxis(yawDeg * (3.14159265f / 180.f), glm::vec3{0.f, 0.f, 1.f});
}

[[nodiscard]] glm::vec3 toWorld(const Space& s, const glm::vec3& local)
{
    return s.origin + yawQuat(s.yawDeg) * (local * s.scale);
}

[[nodiscard]] Rigid toWorld(const Space& s, const Rigid& r)
{
    return Rigid{glm::normalize(yawQuat(s.yawDeg) * r.rot), toWorld(s, r.pos)};
}

[[nodiscard]] Rigid toModel(const Space& s, const Rigid& w)
{
    const glm::quat inv = glm::inverse(yawQuat(s.yawDeg));
    return Rigid{glm::normalize(inv * w.rot), inv * (w.pos - s.origin) / za::max(s.scale, 0.01f)};
}

// Where a controller takes parts: the hand before anything holds it out (the monster's body pushes the drawn hand off
// it, the controller goes on in), and its world frame (x forward, y left, z up).
[[nodiscard]] glm::vec3 grabber(const hands::State& s, int hand)
{
    return s.unresolvedPos[hand];
}

[[nodiscard]] Rigid controller(const hands::State& s, int hand)
{
    glm::vec3 f, r, u;
    hands::angleVectors(s.unresolvedRot[hand], f, r, u);
    return Rigid{glm::normalize(glm::quat_cast(glm::mat3{f, -r, u})), grabber(s, hand)};
}

[[nodiscard]] float angleDeg(const glm::quat& a, const glm::quat& b)
{
    const float d = za::fabs(glm::dot(glm::normalize(a), glm::normalize(b)));
    return 2.f * za::acos(za::min(1.f, d)) * (180.f / 3.14159265f);
}

// --- what is shown -------------------------------------------------------------------------------------------------

// The note the parts are drawn from: the held monster's while a part is held, else the nearest's.
[[nodiscard]] const Note* current()
{
    if (ses.grab.part >= 0)
    {
        return ses.lockedFrame >= host_framecount - 2 ? &ses.locked : nullptr;
    }
    return ses.haveSubject && ses.subjectFrame >= host_framecount - 2 ? &ses.subject : nullptr;
}

[[nodiscard]] bool heldR(const Note& n)
{
    return n.prop > 0 && n.placed.on[0];
}

[[nodiscard]] bool heldL(const Note& n)
{
    return n.propL > 0 && n.placed.on[1];
}

// A hand on no weapon: its own target (a fist, a free hand: its pose's key).
[[nodiscard]] bool freeHand(const Note& n, int side)
{
    return n.t.goal[side] == agarms::Goal::Point;
}

[[nodiscard]] bool isLeg(int p)
{
    return p >= PPelvis && p <= PKneePlant;
}

// The off hand's parts (agent/offhand): its weapon class's a single gun's (QC's note), the right hand holding it, and
// on it (its second grip held, or cupping the right hand) or hanging free.
[[nodiscard]] bool offHandOnGun(const Note& n)
{
    return n.prop > 0 && n.placed.on[0] && (n.placed.held2 || n.placed.cupped);
}
[[nodiscard]] bool offHandFree(const Note& n)
{
    return n.prop > 0 && n.placed.on[0] && n.propL <= 0 && n.t.goal[1] == agarms::Goal::None && !n.placed.held2 &&
           !n.placed.cupped;
}

// The subject's legs as solved now (model space), in the Pickup pose with its kneel up (vr_aglegs); else false.
[[nodiscard]] bool legsOf(const Note& n, aglegs::Placed& out)
{
    return (desk.pose >= 0 ? desk.pose : ses.pose) == agpose::Pickup && aglegs::enabled() &&
           aglegs::placed(n.ent, out) && out.on > 0.5f;
}

// A leg part's frame (model space): the pelvis's pivot (turned with it), a foot's ankle, a knee (unturned).
[[nodiscard]] Rigid legFrame(const aglegs::Placed& L, int p)
{
    const int kneel = L.kneel == 0 ? 0 : 1, plant = 1 - kneel;
    switch (p)
    {
        case PPelvis:
            return Rigid{glm::normalize(L.pelvis.rot), L.pelvis.pos};
        case PFootPlant:
            return Rigid{glm::quat{1.f, 0.f, 0.f, 0.f}, L.ankle[plant]};
        case PFootKneel:
            return Rigid{glm::quat{1.f, 0.f, 0.f, 0.f}, L.ankle[kneel]};
        case PKneeKneel:
            return Rigid{glm::quat{1.f, 0.f, 0.f, 0.f}, L.knee[kneel]};
        default:
            return Rigid{glm::quat{1.f, 0.f, 0.f, 0.f}, L.knee[plant]};
    }
}

// The leg key's part a leg part's drag moves (the pelvis: its place, its turn the next).
[[nodiscard]] int legKeyPart(int p)
{
    switch (p)
    {
        case PPelvis:
            return agpose::LegPelvis;
        case PFootPlant:
            return agpose::LegPlantFoot;
        case PKneeKneel:
            return agpose::LegKneelKnee;
        case PFootKneel:
            return agpose::LegKneelFoot;
        default:
            return agpose::LegPlantKnee;
    }
}

[[nodiscard]] int classOf(int ent);

// Whether part `p` can be taken.
[[nodiscard]] bool shown(const Note& n, int p)
{
    switch (p)
    {
        case PWeaponR:
            return heldR(n);
        case PWeaponL:
            return heldL(n);
        case PHandR:
            return heldR(n) || freeHand(n, 0);
        case PHandL:
            return heldL(n) || (heldR(n) && n.placed.held2) || freeHand(n, 1);
        case PElbowR:
        case PElbowL:
        case PChest:
            return true;
        case PGripL:
        case PFreeL:
            return desk.pose >= 0 && agpose::isGunCategory(classOf(n.ent)) &&
                   (p == PGripL ? offHandOnGun(n) : offHandFree(n));
        default:
        {
            aglegs::Placed L;
            return isLeg(p) && legsOf(n, L);
        }
    }
}

[[nodiscard]] int sideOf(int p)
{
    return p == PWeaponL || p == PHandL || p == PElbowL || p == PGripL || p == PFreeL ? 1 : 0;
}

// Whether a drag of part `p` edits its pose's key (else a grip: a hand on its weapon, a weapon with Weapon: Grip).
[[nodiscard]] bool editsPose(const Note& n, int p)
{
    switch (p)
    {
        case PWeaponR:
        case PWeaponL:
            return !ses.weaponGrip;
        case PHandR:
        case PHandL:
            return freeHand(n, sideOf(p));
        default:
            return true;
    }
}

// Whether part `p` is in the Grab set (the panel's Grab: Everything / Weapons / Limbs; a stick's click cycles it).
[[nodiscard]] bool inGrabSet(int p)
{
    const bool weapon = p == PWeaponR || p == PWeaponL;
    return ses.grabSet == 0 || (ses.grabSet == 1) == weapon;
}

// The kind and weapon class QC last told of `ent` (-1: none yet).
[[nodiscard]] int classOf(int ent)
{
    for (const ClassNote& c : ses.classes)
    {
        if (c.ent == ent && c.klass >= 0)
        {
            return c.klass;
        }
    }
    return -1;
}

// The poses the subject steps through; `ses.pose` one of them (else the first).
int subjectPoses(const Note* n, int* out)
{
    const int klass = n ? classOf(n->ent) : -1;
    if (klass < 0)
    {
        out[0] = agpose::Carry;
        return 1;
    }
    return agpose::posesOf(n->kind, klass, out, agpose::NumPoses);
}

[[nodiscard]] int poseIndex(const Note* n, int* count)
{
    int       poses[agpose::NumPoses];
    const int c = subjectPoses(n, poses);
    *count      = c;
    for (int i = 0; i < c; i++)
    {
        if (poses[i] == ses.pose)
        {
            return i;
        }
    }
    return -1;
}

[[nodiscard]] int keyCode(const Note& n)
{
    const int klass = classOf(n.ent);
    return klass < 0 ? -1 : agpose::code(n.kind, klass, ses.pose, agpose::isStrike(ses.pose) ? ses.phase : 0);
}

// The torso's turn (yaw, pitch, roll; degrees) as a rotation (hitreact's bodyTurn) and back.
[[nodiscard]] glm::quat torsoQuat(const glm::vec3& t)
{
    constexpr float d2r = 3.14159265f / 180.f;
    return glm::normalize(
        glm::angleAxis(t.x * d2r, glm::vec3{0.f, 0.f, 1.f}) * glm::angleAxis(t.y * d2r, glm::vec3{0.f, 1.f, 0.f}) *
        glm::angleAxis(t.z * d2r, glm::vec3{1.f, 0.f, 0.f}));
}

[[nodiscard]] glm::vec3 torsoOf(const glm::quat& q)
{
    const aggrip::Offset o = aggrip::fromRigid(Rigid{q, glm::vec3{0.f}});
    return glm::vec3{o.angles.y, o.angles.x, o.angles.z};
}

// A rotation vector (its axis, its length in degrees) and back.
[[nodiscard]] glm::quat rotQuat(const glm::vec3& r)
{
    const float a = glm::length(r);
    return a < 1e-5f ? glm::quat{1.f, 0.f, 0.f, 0.f} : glm::angleAxis(a * (3.14159265f / 180.f), r / a);
}

[[nodiscard]] glm::vec3 rotVec(glm::quat q)
{
    q = glm::normalize(q);
    if (q.w < 0.f)
    {
        q = -q;
    }
    const float a = 2.f * za::acos(za::min(1.f, q.w));
    const float s = za::sqrt(za::max(0.f, 1.f - q.w * q.w));
    return s < 1e-5f ? glm::vec3{0.f} : glm::vec3{q.x, q.y, q.z} / s * (a * (180.f / 3.14159265f));
}

// The chest's box: round its shoulders' middle, turned with it (model space)
[[nodiscard]] Rigid chestFrame(const Note& n)
{
    return Rigid{glm::normalize(n.placed.chest.rot), (n.placed.shoulder[0] + n.placed.shoulder[1]) * 0.5f};
}
constexpr glm::vec3 CHEST_LO{-3.5f, -5.5f, -11.f};
constexpr glm::vec3 CHEST_HI{3.5f, 5.5f, 1.5f};
// The pelvis's box: round its pivot (between the hips), turned with it
constexpr glm::vec3 PELVIS_LO{-3.f, -5.f, -3.f};
constexpr glm::vec3 PELVIS_HI{3.f, 5.f, 2.5f};

// A part's box that the hand's distance is taken from (else a point's: the hands, elbows, feet, knees).
[[nodiscard]] bool boxPart(int p, glm::vec3& lo, glm::vec3& hi)
{
    if (p == PChest)
    {
        lo = CHEST_LO;
        hi = CHEST_HI;
        return true;
    }
    if (p == PPelvis)
    {
        lo = PELVIS_LO;
        hi = PELVIS_HI;
        return true;
    }
    return false;
}

// The point the torso turns about (model space): as sent, else QC's VR_AGP_WAIST fitted to the kind.
[[nodiscard]] glm::vec3 waistOf(const Note& n)
{
    if (n.bodyFlag)
    {
        return n.waist;
    }
    return n.kind == 1 ? glm::vec3{-7.7f, 1.2f, 12.3f} : glm::vec3{-4.7f, 0.9f, 4.8f};
}

// The grip entry part `p` edits (aggrip's hand).
[[nodiscard]] int gripHandOf(const Note& n, int p)
{
    if (p == PWeaponL || (p == PHandL && heldL(n)))
    {
        return aggrip::Off;
    }
    return p == PHandL ? aggrip::Second : aggrip::Main;
}

[[nodiscard]] int posestudioSlotOf(const Note& n, int gripHand)
{
    return gripHand == aggrip::Off ? n.slotL : n.slot;
}

// The part's world frame: a weapon's (its entity's as placed), a hand's grip frame.
[[nodiscard]] Rigid partFrame(const Note& n, int p)
{
    switch (p)
    {
        case PWeaponR:
            return toWorld(n.space, n.placed.weapon[0]);
        case PWeaponL:
            return toWorld(n.space, n.placed.weapon[1]);
        case PHandR:
            return toWorld(n.space, n.placed.hand[0]);
        case PHandL:
        case PGripL:
        case PFreeL:
            return toWorld(n.space, n.placed.hand[1]);
        case PElbowR:
        case PElbowL:
            return toWorld(n.space, Rigid{glm::normalize(n.placed.chest.rot), n.placed.elbow[sideOf(p)]});
        case PChest:
            return toWorld(n.space, chestFrame(n));
        default:
        {
            aglegs::Placed L;
            return legsOf(n, L) ? toWorld(n.space, legFrame(L, p)) : toWorld(n.space, chestFrame(n));
        }
    }
}

// A weapon's box in its own frame (units of the model; round its butt, muzzle and second grip), else a small one.
void weaponBox(const Note& n, int p, glm::vec3& lo, glm::vec3& hi)
{
    const int num = p == PWeaponR ? n.prop : n.propL;
    lo            = glm::vec3{-4.f, -1.f, -1.f};
    hi            = glm::vec3{12.f, 1.f, 1.f};
    glm::vec3 muzzle, butt, second;
    int       secondType = 0;
    if (num > 0 && num < cl.num_entities && cl_entities[num].model &&
        view::weaponLocalGeometry(cl_entities[num].model, muzzle, butt, second, secondType))
    {
        lo = glm::min(glm::min(muzzle, butt), glm::vec3{0.f});
        hi = glm::max(glm::max(muzzle, butt), glm::vec3{0.f});
        if (secondType == 1)
        {
            lo = glm::min(lo, second);
            hi = glm::max(hi, second);
        }
    }
    lo -= glm::vec3{WEAPON_PAD};
    hi += glm::vec3{WEAPON_PAD};
}

// How far world point `q` is from part `p` (metres; a weapon's: from its box, biased so a hand near enough wins).
[[nodiscard]] float partDistance(const Note& n, int p, const glm::vec3& q)
{
    const float u2m = 1.f / units::metresToUnits();
    const Rigid f   = partFrame(n, p);
    glm::vec3   lo, hi;
    const bool  weapon = p == PWeaponR || p == PWeaponL;
    if (weapon || boxPart(p, lo, hi))
    {
        if (weapon)
        {
            weaponBox(n, p, lo, hi);
        }
        const glm::vec3 local = glm::inverse(f.rot) * (q - f.pos) / za::max(n.space.scale, 0.01f);
        const glm::vec3 out   = glm::max(glm::max(lo - local, local - hi), glm::vec3{0.f});
        return glm::length(out) * n.space.scale * u2m + (weapon ? WEAPON_BIAS : CHEST_BIAS);
    }
    return glm::length(q - f.pos) * u2m;
}

[[nodiscard]] float partReach(int p)
{
    return p == PWeaponR || p == PWeaponL ? WEAPON_REACH + WEAPON_BIAS
           : p == PChest || p == PPelvis  ? WEAPON_REACH + CHEST_BIAS
                                          : HAND_REACH;
}

// The point a mock hand goes to for part `p`: a box's middle (a weapon's, the chest's, the pelvis's), a hand's grip
// point, an elbow, a foot's ankle, a knee.
[[nodiscard]] glm::vec3 partGrabPoint(const Note& n, int p)
{
    const Rigid f = partFrame(n, p);
    glm::vec3   lo, hi;
    const bool  weapon = p == PWeaponR || p == PWeaponL;
    if (weapon || boxPart(p, lo, hi))
    {
        if (weapon)
        {
            weaponBox(n, p, lo, hi);
        }
        return f.pos + f.rot * ((lo + hi) * 0.5f * n.space.scale);
    }
    return f.pos;
}

[[nodiscard]] const char* partName(const Note& n, int p)
{
    switch (p)
    {
        case PWeaponR:
            return ses.weaponGrip ? "Weapon (right): its grip" : "Weapon (right): its place";
        case PWeaponL:
            return ses.weaponGrip ? "Weapon (left): its grip" : "Weapon (left): its place";
        case PHandR:
            return freeHand(n, 0) ? "Right fist" : "Right hand: its grip";
        case PHandL:
            return freeHand(n, 1) ? (classOf(n.ent) == agpose::Pole ? "Left hand (on shaft)"
                                                                    : (n.prop > 0 ? "Left hand (free)" : "Left fist"))
                   : heldL(n)     ? "Left hand: its grip"
                                  : "Left hand (second grip)";
        case PElbowR:
            return "Right elbow";
        case PElbowL:
            return "Left elbow";
        case PChest:
            return "Chest: the body's turn";
        case PPelvis:
            return "Pelvis: its height, place and turn";
        case PFootPlant:
            return "Planted foot";
        case PKneeKneel:
            return "Kneeling knee: its way";
        case PFootKneel:
            return "Kneeling foot";
        default:
            return "Planted knee: its way";
    }
}

[[nodiscard]] const char* slotLabel(int slot)
{
    const cvar_t* id = slot >= 0 && slot < weapons::numSlots ? weapons::cvar(slot, weapons::Key::ID) : nullptr;
    return id && id->string && id->string[0] ? COM_SkipPath(id->string) : "?";
}

// --- edits ---------------------------------------------------------------------------------------------------------

void posestudioSay(const za::String& text)
{
    toolpanel::say(ses.feedback, ses.feedbackUntil, "Pose Studio", text, 3.0);
}

[[nodiscard]] Snap snapNow()
{
    return Snap{za::String{vr_agrunt_grips.string},
                za::String{vr_agrunt_poses.string},
                za::String{vr_agrunt_ik_stretch.string},
                za::String{vr_agrunt_offgrips.string},
                vr_agrunt_take_bend.value,
                vr_agrunt_take_bend_kneel.value,
                realtime,
                rigstudio::vrUndoDepth()};
}

void applySnap(const Snap& s)
{
    rigstudio::vrUndoTo(s.rig); // (the bone pages' edits: the document's own undo, in this stack's order)
    Cvar_SetQuick(&vr_agrunt_grips, s.grips.cStr());
    Cvar_SetQuick(&vr_agrunt_poses, s.poses.cStr());
    Cvar_SetQuick(&vr_agrunt_ik_stretch, s.stretch.cStr());
    Cvar_SetQuick(&vr_agrunt_offgrips, s.offGrips.cStr());
    Cvar_SetValueQuick(&vr_agrunt_take_bend, s.bend);
    Cvar_SetValueQuick(&vr_agrunt_take_bend_kneel, s.bendKneel);
}

[[nodiscard]] const Note* current();
[[nodiscard]] int         keyCode(const Note& n);

void pushUndo()
{
    toolpanel::pushUndo(ses.undo, UNDO_MAX, snapNow());
    ses.redo.clear();
    // (the shown key as it is before this edit: the Ghost's Before Last Edit)
    if (const Note* n = current(); n && keyCode(*n) >= 0)
    {
        ses.editCode = agpose::editTarget(keyCode(*n));
        ses.editKey  = agpose::value(ses.editCode);
    }
}

// The last snapshot dropped if nothing changed since.
void dropUnchangedUndo()
{
    if (!ses.undo.empty() && ses.undo.back() == snapNow())
    {
        ses.undo.popBack();
    }
}

[[nodiscard]] bool scopeAll()
{
    return vr_agrunt_grip_scope.value == 0.f;
}

// An elbow at `at` (model space): its way off grab g's shoulder-to-wrist line, in the chest's space at the grab (unit);
// `none` when it lies on the line.
[[nodiscard]] glm::vec3 elbowWay(const Grab& g, const glm::vec3& at, const glm::vec3& none)
{
    const glm::vec3 d = glm::normalize(g.wrist - g.shoulder);
    glm::vec3       e = at - g.shoulder;
    e -= d * glm::dot(e, d);
    return glm::length(e) > 0.5f ? glm::inverse(torsoQuat(g.torso0)) * glm::normalize(e) : none;
}

// A pose key's grab of part `p` (its key g.code set), held by `c` (world): the key, the part's and the holder's frames
// and what the drag's mapping (poseDrag) measures from, as the note has them now.
// ---- rigsolve: the off hand's key never ahead of the hand ----
// A drag of the off hand's grip offset (or of the free hand) moved its key by the handle's move from where the hand was
// DRAWN. A hand held off its goal (slid back along the gun at its arm's reach, its wrist brought in) stayed put while
// the key took the whole drag, and the next drag began at the same drawn hand: every try added to the key (his
// enforcer's Sprayer Run: Left Grip Place 25.87 forward, the hand "out of reach" whatever he did). Now a drag begins
// with the key that puts the goal on the drawn hand, and ends so.
constexpr float offDrawnUnits = 0.25f; // the hand this far from its goal is held off it (less: the solve's own slack)
constexpr float offDrawnDeg   = 3.f;

// Key `laid` (the one the note's pose was laid with) with the grip offset that puts the off hand's goal on its second
// grip where the hand is drawn; false: not held there, or drawn on its goal. `by`: how far off it was (units).
[[nodiscard]] bool gripAsDrawn(const Note& n, const agpose::Key& laid, agpose::Key& out, float& by)
{
    const agarms::Placed& P = n.placed;
    if (!n.t.second || !P.held2 || !P.grip2GoalOn)
    {
        return false;
    }
    const Rigid& D    = P.hand[1];
    const Rigid& G    = P.grip2Goal;
    const float  dPos = glm::length(D.pos - G.pos), dAng = angleDeg(D.rot, G.rot);
    if (dPos < offDrawnUnits && dAng < offDrawnDeg)
    {
        return false;
    }
    // (the grip frame on the weapon, agarms' `at`: asked, and the one whose hand frame is the drawn one)
    Rigid at0 = n.t.secondAt;
    if (n.t.offKeyed)
    {
        at0.pos += n.t.gripOff.pos;
        at0.rot = glm::normalize(n.t.gripOff.rot * at0.rot);
    }
    const Rigid& W   = P.weapon[0];
    const Rigid  at1 = compose(compose(compose(compose(inverse(W), D), inverse(G)), W), at0);
    out              = laid;
    by               = dPos;
    if (dPos >= offDrawnUnits)
    {
        out.v[agpose::GripPos] = laid.v[agpose::GripPos] + (at1.pos - at0.pos);
    }
    if (dAng >= offDrawnDeg)
    {
        const glm::quat dR      = glm::normalize(at1.rot * glm::inverse(at0.rot));
        out.v[agpose::GripTurn] = rotVec(dR * rotQuat(laid.v[agpose::GripTurn]));
        out.v[agpose::GripPos]  = laid.v[agpose::GripPos] + (at1.pos - at0.pos); // (turned about its point: both)
    }
    return true;
}

// The free off hand's drawn place from its goal (model space): its wrist brought in by its arm's reach.
[[nodiscard]] glm::vec3 freeHeldBack(const Note& n)
{
    const agarms::Placed& P   = n.placed;
    const glm::vec3       out = P.wristAt[1] - P.shoulder[1];
    return P.reach[1] >= offDrawnUnits && glm::length(out) > 1e-3f ? -glm::normalize(out) * P.reach[1] : glm::vec3{0.f};
}

// A drag's frame: what the note (laid with an earlier frame's key) says of the hand against its goal.
void offTrack(Grab& g, const Note& n)
{
    if (!g.asDrawn || (g.part != PGripL && g.part != PFreeL))
    {
        return;
    }
    agpose::Key laid = g.keyNow;
    if (g.part == PFreeL)
    {
        // (the key the note was laid with: the grab's, moved as the Targets' offset moved since)
        const glm::vec3 moved = n.t.freeOff.pos - g.freeOff0.pos;
        const glm::vec3 back  = freeHeldBack(n);
        laid.v[agpose::LPos]  = g.keyLaid0.v[agpose::LPos] + moved;
        g.offTrim             = glm::length(moved) > 1e-4f && back != glm::vec3{0.f};
        if (g.offTrim)
        {
            g.offTrimKey = laid;
            g.offTrimKey.v[agpose::LPos] += back;
            g.offBy = glm::length(back);
        }
        return;
    }
    const glm::vec3 moved    = n.t.gripOff.pos - g.gripOff0.pos;
    const glm::quat turned   = glm::normalize(n.t.gripOff.rot * glm::inverse(g.gripOff0.rot));
    const bool      dragged  = glm::length(moved) > 1e-4f || angleDeg(n.t.gripOff.rot, g.gripOff0.rot) > 0.01f;
    laid.v[agpose::GripPos]  = g.keyLaid0.v[agpose::GripPos] + moved;
    laid.v[agpose::GripTurn] = rotVec(turned * rotQuat(g.keyLaid0.v[agpose::GripTurn]));
    // (rigsolve: a drag ends on a key the hand takes anew: not one it holds by a held grip's slack alone, which a
    // hand coming to the key without the grip would not take)
    const bool holds = n.placed.held2 && n.placed.grip2Fresh;
    g.offLetGo       = n.t.second && !holds && !n.placed.cupped;
    agpose::Key k;
    float       by = 0.f;
    g.offTrim      = dragged && gripAsDrawn(n, laid, k, by);
    if (g.offTrim)
    {
        g.offTrimKey = k;
        g.offBy      = by;
    }
    if (holds)
    {
        g.offHeld    = true;
        g.offHeldKey = g.offTrim ? k : laid;
    }
}

// The drag let go: the key taken back to where the hand was drawn. What to tell him ("": nothing held it).
[[nodiscard]] za::String offSettle(Grab& g)
{
    if (!g.asDrawn)
    {
        return za::String{};
    }
    if (g.part == PFreeL && g.offTrim)
    {
        g.keyNow.v[agpose::LPos] = g.offTrimKey.v[agpose::LPos];
        return za::String{
            va("the off hand was %.1f past its arm's reach: its place kept where the hand is (Data: IK "
               "Stretch gives the arm more)",
               static_cast<double>(g.offBy))};
    }
    if (g.part != PGripL)
    {
        return za::String{};
    }
    if (g.offLetGo && g.offHeld)
    {
        g.keyNow.v[agpose::GripPos]  = g.offHeldKey.v[agpose::GripPos];
        g.keyNow.v[agpose::GripTurn] = g.offHeldKey.v[agpose::GripTurn];
        return za::String{
            "the off hand cannot hold the gun there (past its arm's reach, it lets go): its grip kept at "
            "the last place it held (Data: IK Stretch gives the arm more; Off-Hand Grip: another hotspot)"};
    }
    if (g.offTrim)
    {
        g.keyNow.v[agpose::GripPos]  = g.offTrimKey.v[agpose::GripPos];
        g.keyNow.v[agpose::GripTurn] = g.offTrimKey.v[agpose::GripTurn];
        return za::String{
            va("the off hand was held %.1f back by its arm's reach: its grip offset kept where the hand is "
               "(Data: IK Stretch gives the arm more)",
               static_cast<double>(g.offBy))};
    }
    return za::String{};
}

void fillPoseGrab(Grab& g, const Note& n, int p, const Rigid& c)
{
    const int side = sideOf(p);
    g.pose         = true;
    g.key0         = agpose::value(g.code);
    g.keyLaid0     = g.key0;
    g.gripOff0     = n.t.gripOff;
    g.freeOff0     = n.t.freeOff;
    if (g.asDrawn && p == PGripL)
    {
        // (rigsolve: from where the hand is drawn, not from a goal its arm never reached)
        agpose::Key k;
        float       by = 0.f;
        if (gripAsDrawn(n, g.key0, k, by))
        {
            g.key0 = k;
        }
    }
    else if (g.asDrawn && p == PFreeL)
    {
        g.key0.v[agpose::LPos] += freeHeldBack(n);
    }
    g.keyNow    = g.key0;
    g.rel       = compose(inverse(c), partFrame(n, p));
    g.part0     = toModel(n.space, partFrame(n, p));
    g.ctrl0     = toModel(n.space, c);
    g.weaponNow = p == PWeaponL ? n.placed.weapon[1] : n.placed.weapon[0];
    g.target0   = n.t.weapon[side]; // (a fist's: .pos its point)
    g.shoulder  = n.placed.shoulder[side];
    g.wrist     = n.placed.hand[side].pos;
    g.waist     = waistOf(n);
    g.torso0    = n.torso;
    g.pole0     = n.elbowPole[side];
    g.elbowDir0 = elbowWay(g, g.part0.pos, g.pole0);
}

void grab(int hand, int p)
{
    const Note* np = current();
    if (!np || !shown(*np, p))
    {
        return;
    }
    const Note&         n = *np;
    const hands::State& s = hands::current();
    Grab                g;
    g.part = p;
    g.hand = hand;
    g.ent  = n.ent;
    g.kind = n.kind;
    if (editsPose(n, p))
    {
        // A pose key: the pose held as picked on the panel (frozen), its key moved from where it is (a leg's: the
        // Pickup's legs' own key, mirrored for a left hand's take)
        g.code = keyCode(n);
        if (isLeg(p))
        {
            aglegs::Placed L;
            g.code      = legsOf(n, L) ? agpose::legCode(n.kind, agpose::Pickup) : -1;
            g.legMirror = L.kneel == 0;
        }
        if (poselive::on())
        {
            // (Live: the key weighing most at the paused frame)
            if (!poselive::paused())
            {
                posestudioSay("Live: Pause first, then grip a part at that frame");
                return;
            }
            if (isLeg(p))
            {
                posestudioSay("the legs' key: in Frozen mode (Live: Off)");
                return;
            }
            float w      = 0.f;
            bool  mirror = false;
            g.code       = poselive::dominant(w, mirror);
            if (g.code < 0)
            {
                posestudioSay("no pose key weighs at this frame: step to another");
                return;
            }
            g.live       = true;
            g.liveWRaw   = w;
            g.liveW      = vr_posestudio_live_follow.value != 0.f ? za::max(w, 0.2f) : 1.f;
            g.liveMirror = mirror;
        }
        else if (g.code < 0 || vr_agrunt_freeze.value == 0.f)
        {
            posestudioSay(g.code < 0 ? "its pose isn't known yet: wait a moment" : "a pose is edited held: Frozen On first");
            return;
        }
        const Rigid c = controller(s, hand);
        fillPoseGrab(g, n, p, c);
        g.startPos = grabber(s, hand);
        g.tickPos  = grabber(s, hand);
        g.tickRot  = c.rot;
        pushUndo();
        ses.grab        = g;
        ses.locked      = n;
        ses.lockedFrame = host_framecount;
        haptics::pulse(hand, 0.03f, 0.6f);
        return;
    }
    g.gripHand     = gripHandOf(n, p);
    const int slot = posestudioSlotOf(n, g.gripHand);
    if (slot < 0)
    {
        posestudioSay("its weapon has no Weapon Offsets slot: nothing to set");
        return;
    }
    g.slotKey     = scopeAll() ? aggrip::allWeapons : slot;
    g.glob        = aggrip::toRigid(aggrip::global(n.kind, g.gripHand));
    g.own         = aggrip::toRigid(aggrip::offset(n.kind, slot, g.gripHand));
    g.total0      = compose(g.glob, g.own);
    g.total       = g.total0;
    const Rigid c = controller(s, hand);
    g.rel         = compose(inverse(c), partFrame(n, p));
    g.handHeld    = n.placed.hand[p == PWeaponL ? 1 : 0];
    g.weaponHeld  = n.placed.weapon[0];
    g.hotspot   = compose(n.t.secondAt, inverse(g.total0)); // (Second: secondAt = its point on the weapon * the offset)
    g.weaponNow = p == PWeaponL ? n.placed.weapon[1] : n.placed.weapon[0];
    g.startPos  = grabber(s, hand);
    g.tickPos   = grabber(s, hand);
    g.tickRot   = c.rot;
    pushUndo();
    ses.grab        = g;
    ses.locked      = n;
    ses.lockedFrame = host_framecount;
    haptics::pulse(hand, 0.03f, 0.6f);
}

// The chest's turn a drag asks for now: turned about its waist as the hand carries the box round it, and twisted as the
// controller twists (yaw).
[[nodiscard]] glm::vec3 chestTurnNow(const Grab& g, const Note& n, const Rigid& c)
{
    const glm::vec3 a = g.ctrl0.pos - g.waist, b = toModel(n.space, c).pos - g.waist;
    glm::quat       arc{1.f, 0.f, 0.f, 0.f};
    if (glm::length(a) > 2.f && glm::length(b) > 2.f)
    {
        const glm::vec3 an = glm::normalize(a), bn = glm::normalize(b), ax = glm::cross(an, bn);
        if (glm::length(ax) > 1e-5f)
        {
            arc = glm::angleAxis(za::acos(za::clamp(glm::dot(an, bn), -1.f, 1.f)), glm::normalize(ax));
        }
    }
    const glm::vec3 f = glm::normalize(toModel(n.space, c).rot * glm::inverse(g.ctrl0.rot)) * glm::vec3{1.f, 0.f, 0.f};
    const float     twist = glm::length(glm::vec2{f.x, f.y}) > 0.2f ? za::atan2(f.y, f.x) : 0.f;
    const glm::quat R     = glm::angleAxis(twist, glm::vec3{0.f, 0.f, 1.f}) * arc;
    return torsoOf(R * torsoQuat(g.torso0));
}

// A pose key's drag at a paused Live frame (vr_poselive.hpp): the key weighing most there moved by the part's move over
// its share there (vr_posestudio_live_follow: the part follows the hand at this frame), mirrored back for a key laid on
// mirrored (a left hook's), previewed (the tape's frames solved again with it).
void poseDragLive(Grab& g, const Note& n, const Rigid& c, const Rigid& partNow)
{
    agpose::Key d;
    const float sc   = 1.f / za::max(g.liveW, 0.05f);
    const int   side = sideOf(g.part);
    const int   pp   = side ? agpose::LPos : agpose::RPos;
    switch (g.part)
    {
        case PWeaponR:
        case PWeaponL:
            // (from its target at the grab: where it is let go is where it is asked for, as far as its arm allows)
            g.weaponNow = partNow;
            d.v[pp]     = (partNow.pos - g.target0.pos) * sc;
            d.v[pp + 1] = rotVec(glm::normalize(partNow.rot * glm::inverse(g.target0.rot))) * sc;
            break;
        case PHandR:
        case PHandL:
            d.v[pp] = (partNow.pos - g.target0.pos) * sc;
            break;
        case PElbowR:
        case PElbowL:
        {
            // (the held way's change from the drawn elbow's at the grab, as poseDrag's)
            const glm::vec3 want = elbowWay(g, partNow.pos, glm::vec3{0.f});
            if (glm::length(want) > 0.5f && glm::length(g.elbowDir0) > 0.5f)
            {
                d.v[side ? agpose::ElbowL : agpose::ElbowR] = (want - g.elbowDir0) * sc;
            }
            break;
        }
        case PChest:
        {
            const glm::vec3 now = chestTurnNow(g, n, c);
            for (int i = 0; i < 3; i++)
            {
                d.v[agpose::Torso][i] = geom::wrap180(now[i] - g.torso0[i]) * sc;
            }
            break;
        }
        default:
            break;
    }
    if (g.liveMirror)
    {
        // (laid on mirrored: the hands swapped, places' y and turns' x and z the other way)
        const agpose::Key m     = d;
        const auto        place = [](glm::vec3 v)
        {
            v.y = -v.y;
            return v;
        };
        const auto turn     = [](const glm::vec3& v) { return glm::vec3{-v.x, v.y, -v.z}; };
        d.v[agpose::RPos]   = place(m.v[agpose::LPos]);
        d.v[agpose::LPos]   = place(m.v[agpose::RPos]);
        d.v[agpose::RTurn]  = turn(m.v[agpose::LTurn]);
        d.v[agpose::LTurn]  = turn(m.v[agpose::RTurn]);
        d.v[agpose::ElbowR] = place(m.v[agpose::ElbowL]);
        d.v[agpose::ElbowL] = place(m.v[agpose::ElbowR]);
        d.v[agpose::Torso]  = turn(m.v[agpose::Torso]);
    }
    agpose::Key k = g.key0;
    for (int p = 0; p < agpose::NumParts; p++)
    {
        k.v[p] += d.v[p];
    }
    g.torsoClamped = false;
    for (int i = 0; i < 3; i++)
    {
        const float most      = i == 0 ? 70.f : 50.f;
        const float ask       = k.v[agpose::Torso][i];
        k.v[agpose::Torso][i] = za::clamp(ask, -most, most);
        g.torsoClamped        = g.torsoClamped || (g.part == PChest && k.v[agpose::Torso][i] != ask);
    }
    g.keyNow = k;
    agpose::setPreview(g.code, k);
}

// A pose key's drag: the key the part's place now asks for (model space: its body's), previewed (QC lays it on next
// frame; a weapon drawn at the controller meanwhile).
void poseDrag(Grab& g, const Note& n, const Rigid& c, const Rigid& partNow)
{
    if (g.live)
    {
        poseDragLive(g, n, c, partNow);
        return;
    }
    agpose::Key k    = g.key0;
    const int   side = sideOf(g.part);
    const int   pp   = side ? agpose::LPos : agpose::RPos;
    switch (g.part)
    {
        case PWeaponR:
        case PWeaponL:
        {
            // (its place and turn where the controller holds it: the key's on top of the pose's, from its target at the
            // grab, not from where it was drawn: what held it off its goal then no longer snaps it back when let go)
            g.weaponNow        = partNow;
            k.v[pp]            = g.key0.v[pp] + (partNow.pos - g.target0.pos);
            const glm::quat dR = glm::normalize(partNow.rot * glm::inverse(g.target0.rot));
            k.v[pp + 1]        = rotVec(dR * rotQuat(g.key0.v[pp + 1]));
            break;
        }
        case PHandR:
        case PHandL:
            k.v[pp] = g.key0.v[pp] + (partNow.pos - g.target0.pos);
            break;
        case PGripL:
        {
            // (the off hand's grip on the gun: its move and turn from where it was drawn at the grab, in the gun's
            // frame then: agarms lays them on its grip target there, a second grip's or a cup's)
            const glm::quat W     = glm::normalize(g.weaponNow.rot);
            k.v[agpose::GripPos]  = g.key0.v[agpose::GripPos] + glm::inverse(W) * (partNow.pos - g.part0.pos);
            const glm::quat dR    = glm::normalize(partNow.rot * glm::inverse(g.part0.rot));
            k.v[agpose::GripTurn] = rotVec(glm::inverse(W) * dR * W * rotQuat(g.key0.v[agpose::GripTurn]));
            offTrack(g, n);
            break;
        }
        case PFreeL:
        {
            // (the free off hand: its move and turn from where it was drawn at the grab, model space: its body's)
            k.v[agpose::LPos]  = g.key0.v[agpose::LPos] + (partNow.pos - g.part0.pos);
            const glm::quat dR = glm::normalize(partNow.rot * glm::inverse(g.part0.rot));
            k.v[agpose::LTurn] = rotVec(dR * rotQuat(g.key0.v[agpose::LTurn]));
            offTrack(g, n);
            break;
        }
        case PElbowR:
        case PElbowL:
        {
            // (its pole: the way from its shoulder-to-wrist line to where the elbow is held, in its chest's space; the
            // arm's IK takes it as its elbow's way, its wrist's comfort and its limits still weighed. The key moves by
            // the held way's change from where the elbow was drawn at the grab, not to it: an elbow its wrist's comfort
            // holds off its pole (Aim's, 33 deg) kept that offset, so a drag down turned the pole down instead of
            // snapping it to the drawn elbow's side: ROUND26 "godfallout")
            const int       pe   = side ? agpose::ElbowL : agpose::ElbowR;
            const glm::vec3 want = elbowWay(g, partNow.pos, glm::vec3{0.f});
            if (glm::length(want) > 0.5f && glm::length(g.elbowDir0) > 0.5f)
            {
                k.v[pe] = g.key0.v[pe] + (want - g.elbowDir0);
            }
            break;
        }
        case PChest:
        {
            // The chest: the turn's change added to the key (a desk drag's: its rings' turn about the waist).
            const glm::vec3 now = g.desk ? torsoOf(g.deskTurn * torsoQuat(g.torso0)) : chestTurnNow(g, n, c);
            glm::vec3       t   = g.key0.v[agpose::Torso];
            g.torsoClamped      = false;
            for (int i = 0; i < 3; i++)
            {
                const float most = i == 0 ? 70.f : 50.f;
                const float ask  = t[i] + geom::wrap180(now[i] - g.torso0[i]);
                t[i]             = za::clamp(ask, -most, most);
                g.torsoClamped   = g.torsoClamped || t[i] != ask;
            }
            k.v[agpose::Torso] = t;
            break;
        }
        default:
            break; // (the legs: below)
    }
    if (isLeg(g.part))
    {
        // A leg part: its key moved as the controller moved it (model space = the key's; the kneel's own at its lowest,
        // where the studio holds it): the pelvis's place and turn, a foot's ankle, a knee's pole (the knee goes as far
        // towards it as its leg allows).
        k           = g.key0;
        glm::vec3 d = partNow.pos - g.part0.pos;
        if (g.legMirror)
        {
            d.y = -d.y;
        }
        const int lp = legKeyPart(g.part);
        k.v[lp]      = g.key0.v[lp] + d;
        if (g.part == PPelvis)
        {
            const glm::vec3 t0 = torsoOf(g.part0.rot), t1 = torsoOf(partNow.rot);
            glm::vec3       dt{geom::wrap180(t1.x - t0.x), geom::wrap180(t1.y - t0.y), geom::wrap180(t1.z - t0.z)};
            if (g.legMirror)
            {
                dt.x = -dt.x;
                dt.z = -dt.z;
            }
            for (int i = 0; i < 3; i++)
            {
                k.v[agpose::LegPelvisTurn][i] = za::clamp(g.key0.v[agpose::LegPelvisTurn][i] + dt[i],
                                                          -PELVIS_TURN_MOST,
                                                          PELVIS_TURN_MOST);
            }
        }
    }
    g.keyNow = k;
    agpose::setPreview(g.code, k);
}

// What holds the held part off where the hand puts it now (empty: nothing): its box turns orange, the readout names it.
[[nodiscard]] za::String limitOf(const Grab& g, const Note& n, const Rigid& partNow)
{
    const int             side   = sideOf(g.part);
    const agarms::Placed& P      = n.placed;
    const auto            armWhy = [&]() -> za::String
    {
        if (P.pushed[side] > 0.25f)
        {
            return za::String{va("inside its body: pushed out %.1f units", static_cast<double>(P.pushed[side]))};
        }
        if (P.reach[side] > 0.25f)
        {
            return za::String{va("out of its arm's reach by %.1f units", static_cast<double>(P.reach[side]))};
        }
        if (P.wrist[side] > 1.f)
        {
            return za::String{va("wrist limit: turned back %.0f deg (vr_agarms_wrist_most %g)",
                                 static_cast<double>(P.wrist[side]),
                                 static_cast<double>(vr_agarms_wrist_most.value))};
        }
        return za::String{};
    };
    if (g.live && g.liveWRaw < 0.2f && g.pose)
    {
        return za::String{va("this key weighs only %.0f%% at this frame: step to where it weighs more",
                             static_cast<double>(g.liveWRaw * 100.f))};
    }
    switch (g.part)
    {
        case PWeaponR:
        case PWeaponL:
        {
            const Rigid& w = P.weapon[side];
            if (glm::length(w.pos - partNow.pos) > 1.f || angleDeg(w.rot, partNow.rot) > 6.f)
            {
                za::String why = armWhy();
                return why.empty() && glm::length(w.pos - partNow.pos) > 3.f ? za::String{"its arm's solve"} : why;
            }
            return za::String{};
        }
        case PHandR:
        case PHandL:
            return glm::length(P.hand[side].pos - partNow.pos) > 1.f ? armWhy() : za::String{};
        case PElbowR:
        case PElbowL:
        {
            if (P.poleOff[side] <= 12.f)
            {
                return za::String{};
            }
            constexpr const char* whys[] = {"",
                                            "its wrist's comfort (the hand's turn)",
                                            "inside its body (the proxies)",
                                            "up past its shoulder / in across its chest",
                                            "still swinging there (vr_agarms_elbow_rate)",
                                            "its shoulder's cone and twist"};
            return za::String{
                va("elbow %.0f deg off: %s", static_cast<double>(P.poleOff[side]), whys[za::clamp(P.poleWhy[side], 0, 5)])};
        }
        case PChest:
            return g.torsoClamped ? za::String{"torso turn limit (yaw 70, pitch and roll 50 deg)"} : za::String{};
        default:
            return za::String{};
    }
}

// The held part to the controller now: the entry's offset previewed (the drawing follows next frame).
void dragFrame(const hands::State& s)
{
    Grab&       g  = ses.grab;
    const Note* np = current();
    if (g.part < 0 || !np)
    {
        return;
    }
    const Note& n       = *np;
    const Rigid c       = controller(s, g.hand);
    const Rigid partNow = toModel(n.space, compose(c, g.rel));
    if (g.pose)
    {
        poseDrag(g, n, c, partNow);
    }
    else
        switch (g.part)
        {
            case PWeaponR:
            case PWeaponL:
                // (the weapon turned in the hand: the hand held where it was; adjust() draws the weapon here meanwhile)
                g.weaponNow = partNow;
                g.total     = compose(inverse(g.handHeld), partNow);
                break;
            case PHandR:
                g.total = compose(inverse(partNow), n.t.weapon[0]);
                break;
            default:
                if (g.gripHand == aggrip::Off)
                {
                    g.total = compose(inverse(partNow), n.t.weapon[1]);
                }
                else
                {
                    // (the second grip's: the hand's frame there on the right weapon, less the grip's point)
                    g.total = compose(inverse(g.hotspot), compose(inverse(g.weaponHeld), partNow));
                }
                break;
        }
    if (!g.pose)
    {
        const Rigid entry = g.slotKey == aggrip::allWeapons ? compose(g.total, inverse(g.own))
                                                            : compose(inverse(g.glob), g.total);
        aggrip::setPreview(g.kind, g.slotKey, g.gripHand, aggrip::fromRigid(entry));
    }
    // (held off where the hand puts it for a moment, not a frame's lag: named, its box orange, and a while after letting go)
    const za::String why = isLeg(g.part) ? za::String{} : limitOf(g, n, partNow);
    if (why.empty())
    {
        g.overSince = -1.0;
        if (ses.limited.part == g.part)
        {
            ses.limited = Limited{};
        }
    }
    else
    {
        g.overSince = g.overSince < 0.0 ? realtime : g.overSince;
        if (realtime - g.overSince >= 0.15)
        {
            if (ses.limited.part != g.part)
            {
                haptics::pulse(g.hand, 0.04f, 0.5f); // (a bump: it stops here)
            }
            ses.limited.part  = g.part;
            ses.limited.why   = why;
            ses.limited.until = realtime + 3.0;
        }
    }
    if (glm::length(grabber(s, g.hand) - g.tickPos) >= TICK_UNITS || angleDeg(c.rot, g.tickRot) >= TICK_DEG)
    {
        g.tickPos = grabber(s, g.hand);
        g.tickRot = c.rot;
        haptics::pulse(g.hand, 0.01f, 0.2f);
    }
}

void release()
{
    Grab& g = ses.grab;
    if (g.part < 0)
    {
        return;
    }
    if (g.pose)
    {
        agpose::clearPreview();
        if (const za::String held = offSettle(g); !held.empty())
        {
            posestudioSay(held);
        }
        agpose::set(g.code, g.keyNow);
        const glm::vec3 d     = g.keyNow.v[agpose::RPos] - g.key0.v[agpose::RPos] + g.keyNow.v[agpose::LPos] -
                                g.key0.v[agpose::LPos];
        const float     turn  = glm::length(g.keyNow.v[agpose::RTurn] - g.key0.v[agpose::RTurn]) +
                                glm::length(g.keyNow.v[agpose::LTurn] - g.key0.v[agpose::LTurn]);
        const int       klass = agpose::classOf(g.code), pose = agpose::poseOf(g.code);
        const char*     what = va("%s, %s%s%s",
                                  agpose::poseName(klass, pose),
                                  agpose::isStrike(pose) ? agpose::phaseName(pose, g.code % 10) : "",
                                  agpose::isStrike(pose) ? ", " : "",
                                  agpose::kindsName(g.kind));
        za::String      text{what};
        if (isLeg(g.part))
        {
            const int       lp = legKeyPart(g.part);
            const glm::vec3 v = g.keyNow.v[lp], m = g.keyNow.v[lp] - g.key0.v[lp];
            const glm::vec3 t = g.keyNow.v[agpose::LegPelvisTurn];
            posestudioSay(
                g.part == PPelvis
                    ? va("pelvis: moved %.2f units, its key %.2f %.2f %.2f, turned %.1f %.1f %.1f (the pickup's legs, %s)",
                         static_cast<double>(glm::length(m)),
                         static_cast<double>(v.x),
                         static_cast<double>(v.y),
                         static_cast<double>(v.z),
                         static_cast<double>(t.x),
                         static_cast<double>(t.y),
                         static_cast<double>(t.z),
                         agpose::kindsName(g.kind))
                    : va("%s: moved %.2f units, its key %.2f %.2f %.2f (the pickup's legs, %s)",
                         partName(ses.locked, g.part),
                         static_cast<double>(glm::length(m)),
                         static_cast<double>(v.x),
                         static_cast<double>(v.y),
                         static_cast<double>(v.z),
                         agpose::kindsName(g.kind)));
        }
        else if (g.part == PChest)
        {
            const glm::vec3 t = g.keyNow.v[agpose::Torso];
            posestudioSay(va("chest turned: yaw %.1f pitch %.1f roll %.1f (%s)",
                             static_cast<double>(t.x),
                             static_cast<double>(t.y),
                             static_cast<double>(t.z),
                             text.cStr()));
        }
        else if (g.part == PElbowR || g.part == PElbowL)
        {
            const glm::vec3 e = g.keyNow.v[g.part == PElbowR ? agpose::ElbowR : agpose::ElbowL];
            posestudioSay(va("elbow's pole %.2f %.2f %.2f (%s)",
                             static_cast<double>(e.x),
                             static_cast<double>(e.y),
                             static_cast<double>(e.z),
                             text.cStr()));
        }
        else
        {
            posestudioSay(va("%s: moved %.2f units, turned %.1f deg (%s)",
                             g.part == PWeaponR || g.part == PWeaponL ? "weapon" : "hand",
                             static_cast<double>(glm::length(d)),
                             static_cast<double>(turn),
                             text.cStr()));
        }
        haptics::pulse(g.hand, 0.02f, 0.3f);
        g = Grab{};
        dropUnchangedUndo();
        return;
    }
    const Rigid entry = g.slotKey == aggrip::allWeapons ? compose(g.total, inverse(g.own)) : compose(inverse(g.glob), g.total);
    aggrip::clearPreview();
    aggrip::set(g.kind, g.slotKey, g.gripHand, aggrip::fromRigid(entry));
    const glm::vec3 d = g.total.pos - g.total0.pos;
    posestudioSay(va("%s: moved %.2f units, turned %.1f deg in the hand (%s, %s)",
                     g.part == PWeaponR || g.part == PWeaponL ? "weapon" : "hand",
                     static_cast<double>(glm::length(d)),
                     static_cast<double>(angleDeg(g.total.rot, g.total0.rot)),
                     g.slotKey == aggrip::allWeapons ? "every weapon" : slotLabel(g.slotKey),
                     g.gripHand == aggrip::Main  ? "main hand"
                     : g.gripHand == aggrip::Off ? "off hand"
                                                 : "second grip"));
    haptics::pulse(g.hand, 0.02f, 0.3f);
    g = Grab{};
    dropUnchangedUndo(); // (nothing changed)
}

void undo()
{
    if (ses.grab.part >= 0)
    {
        return; // (let go first)
    }
    if (ses.undo.empty())
    {
        posestudioSay("nothing to undo");
        return;
    }
    toolpanel::pushUndo(ses.redo, UNDO_MAX, snapNow());
    applySnap(ses.undo.back());
    ses.undo.popBack();
    ses.lastStep = -1;
    posestudioSay("undone");
}

// Redo (the Rig Studio's Edit > Redo): what Undo took back, again.
void redo()
{
    if (ses.grab.part >= 0)
    {
        return;
    }
    if (ses.redo.empty())
    {
        posestudioSay("nothing to redo");
        return;
    }
    toolpanel::pushUndo(ses.undo, UNDO_MAX, snapNow());
    applySnap(ses.redo.back());
    ses.redo.popBack();
    ses.lastStep = -1;
    posestudioSay("redone");
}

// The subject's pose's keys back to the shipped ones (every phase of a strike).
void resetPose()
{
    const Note* n     = current();
    const int   klass = n ? classOf(n->ent) : -1;
    if (!n || klass < 0)
    {
        posestudioSay("no armed humanoid near: walk up to one");
        return;
    }
    pushUndo();
    agpose::resetPose(n->kind, klass, ses.pose);
    if (ses.pose == agpose::Pickup)
    {
        agpose::resetLegs(n->kind); // (its legs' key too)
    }
    dropUnchangedUndo();
    posestudioSay(va("%s: %s back to the shipped pose (%s)",
                     agpose::kindsName(n->kind),
                     agpose::poseName(klass, ses.pose),
                     agpose::className(klass)));
}

// The Pickup's Make Override / Remove Override: the subject's class's own Pickup (starting as the shared key), or back
// on its kind's shared one.
void togglePickupOverride()
{
    const Note* n     = current();
    const int   klass = n ? classOf(n->ent) : -1;
    if (!n || klass < 0)
    {
        posestudioSay("no armed humanoid near: walk up to one");
        return;
    }
    pushUndo();
    const bool had = agpose::hasOverride(n->kind, klass, ses.pose);
    if (had)
    {
        agpose::removeOverride(n->kind, klass, ses.pose);
    }
    else
    {
        agpose::makeOverride(n->kind, klass, ses.pose);
    }
    dropUnchangedUndo();
    const char* pn = agpose::poseName(klass, ses.pose);
    posestudioSay(had ? va("%s with %s: the shared %s again", agpose::kindsName(n->kind), agpose::className(klass), pn)
                      : va("%s with %s: a %s of its own (an override; edits stay on this class)",
                           agpose::kindsName(n->kind),
                           agpose::className(klass),
                           pn));
}

// The subject's kind's pose keys and grips laid on the other kind (scaled by their fits).
void copyKind()
{
    const Note* n = current();
    if (!n)
    {
        posestudioSay("no armed humanoid near: walk up to one");
        return;
    }
    const int to = (n->kind + 1) % agpose::numKinds; // (the next kind)
    pushUndo();
    const int keys  = agpose::copyKind(n->kind, to);
    const int grips = aggrip::copyKind(n->kind, to);
    dropUnchangedUndo();
    posestudioSay(va("the %s' edits copied to the %s: %d pose keys, %d grips (Undo puts theirs back)",
                     agpose::kindsName(n->kind),
                     agpose::kindsName(to),
                     keys,
                     grips));
}

// < Pose >, < Key >: the pose the subject is held in.
void stepPose(int by)
{
    const Note* n     = current();
    int         count = 0;
    const int   i     = poseIndex(n, &count);
    int         poses[agpose::NumPoses];
    subjectPoses(n, poses);
    ses.pose = poses[((i < 0 ? 0 : i + by) % count + count) % count];
    if (vr_agrunt_freeze.value == 0.f)
    {
        Cvar_SetValueQuick(&vr_agrunt_freeze, 1.f); // (a pose is shown held)
    }
    posestudioSay(va("pose: %s%s",
                     n ? agpose::poseTitle(n->kind, za::max(0, classOf(n->ent)), ses.pose) : agpose::poseName(0, ses.pose),
                     ses.pose == agpose::Pickup && aglegs::enabled() ? " (its legs too: pelvis, feet, knees)" : ""));
}

void stepKey(int by)
{
    if (!agpose::isStrike(ses.pose))
    {
        posestudioSay("a stance has one key: pick a strike to step through its wind-up, blow and follow-through");
        return;
    }
    ses.phase = ((ses.phase + by) % agpose::numPhases + agpose::numPhases) % agpose::numPhases;
    posestudioSay(va("key: %s", agpose::phaseName(ses.pose, ses.phase)));
}

void cycleGrabSet()
{
    ses.grabSet = (ses.grabSet + 1) % 3;
    posestudioSay(ses.grabSet == 1   ? "grab: the weapons only"
                  : ses.grabSet == 2 ? "grab: the limbs only (hands, elbows, chest, legs)"
                                     : "grab: everything (a hand inside a weapon's box first)");
}

void play()
{
    if (!agpose::isStrike(ses.pose))
    {
        posestudioSay("Play: pick a strike first (< Pose >)");
        return;
    }
    ses.playCount++;
    posestudioSay("playing the strike in place (no blow dealt)");
}

void resetGrips()
{
    const Note* n = current();
    if (!n)
    {
        posestudioSay("no armed humanoid near: walk up to one");
        return;
    }
    pushUndo();
    if (scopeAll())
    {
        aggrip::resetEntries(n->kind, aggrip::allWeapons);
        posestudioSay(va("%s: every weapon's grips back to the defaults", agpose::kindsName(n->kind)));
    }
    else
    {
        for (const int slot : {n->slot, n->slotL})
        {
            if (slot >= 0)
            {
                aggrip::resetEntries(n->kind, slot);
            }
        }
        posestudioSay(va("%s: %s's own grips back to the defaults", agpose::kindsName(n->kind), slotLabel(n->slot)));
    }
}

void dumpDone()
{
    za::String text;
    aggrip::dumpText(text);
    Con_Printf("%s", text.cStr());
    const time_t     now = time(nullptr);
    const za::String dir = za::String{com_gamedir} + "/proposed_defaults";
    files::createDirectories(dir.cStr());
    za::String path = dir + "/agrunt_poses_" + files::timestamp(now) + ".txt";
    for (int i = 2; files::exists(path.cStr()); i++)
    {
        path = va("%s/agrunt_poses_%s_%d.txt", dir.cStr(), files::timestamp(now).cStr(), i);
    }
    za::String poses;
    localpose::host().actors.dumpText(poses);
    (void)agoffgrip::dumpText(poses); // (riggrip: the off hand's hotspots)
    Con_Printf("%s", poses.cStr());
    za::String file =
        "// Quake VR: the Pose Studio's grips (Done), rows for Quake/vr/vr_aggrip.cpp's defaults (the Every Weapon\n"
        "// ones for globalDefaults, the others for defaults); kept meanwhile in vr_agrunt_grips.\n";
    file += text;
    file += "\n// The pose keys, kept meanwhile in vr_agrunt_poses:\n";
    file += poses;
    if (files::writeText(path.cStr(), file.toStringView()))
    {
        Con_Printf("Pose Studio: written to %s\n", path.cStr());
    }
}

// Live: On / Off (vr_poselive.hpp): the subject shown runs its real loops in place, the others still frozen.
[[nodiscard]] bool folded();
void               placePanel(const hands::State& s);

void toggleLive()
{
    if (poselive::on())
    {
        poselive::stop();
        posestudioSay("Live off: frozen again, held in the pose picked");
        return;
    }
    const Note* n = current();
    if (!n)
    {
        posestudioSay("walk up to an armed grunt or enforcer first");
        return;
    }
    if (ses.grab.part >= 0)
    {
        release();
    }
    Cvar_SetValueQuick(&vr_agrunt_freeze, 1.f); // (the others held still)
    (void)poselive::start(n->ent);
}

// --- the pages (posepar: the flat Rig Studio's Pose Studio Data, Layers and Redo on the VR panel) ----------------------

void                      press(int b);
[[nodiscard]] const char* buttonLabel(int b);

// The View page's layers (the Rig Studio's Tools > Layers): the game's procedural layers on the drawn model.
constexpr const char* layerNames[LAYER_COUNT] = {"Arms on Weapons", "Legs (kneel)", "Upper Body Held", "Smoothing", "Hit Reactions"};

[[nodiscard]] float layerValue(int i)
{
    switch (i)
    {
        case 0:
            return vr_agrunt_ik.value;
        case 1:
            return vr_aglegs.value;
        case 2:
            return vr_agrunt_upper.value;
        case 3:
            return Cvar_VariableValue("r_lerpmodels");
        default:
            return vr_hit_react.value;
    }
}

void setLayer(int i, float v)
{
    switch (i)
    {
        case 0:
            Cvar_SetValueQuick(&vr_agrunt_ik, v);
            break;
        case 1:
            Cvar_SetValueQuick(&vr_aglegs, v);
            break;
        case 2:
            Cvar_SetValueQuick(&vr_agrunt_upper, v);
            break;
        case 3:
            Cvar_SetValue("r_lerpmodels", v);
            break;
        default:
            Cvar_SetValueQuick(&vr_hit_react, v);
            break;
    }
}

[[nodiscard]] bool layerOn(int i)
{
    return i == 3 ? layerValue(i) >= 3.f : layerValue(i) != 0.f;
}

void toggleLayer(int i)
{
    const bool on     = !layerOn(i);
    ses.layersTouched = true;
    setLayer(i, i == 3 ? (on ? 3.f : 1.f) : (on ? 1.f : 0.f)); // (smoothing: r_lerpmodels 3 or 1, as the Rig Studio's)
    posestudioSay(va("%s: %s (put back when you leave)", layerNames[i], on ? "on" : "off"));
}

// A run of presses on one value is one undo step (a press within 2 s of the last on the same button).
void stepUndo(int b)
{
    const bool fresh = ses.lastStep != b || realtime - ses.lastStepAt > 2.0 || ses.undo.empty();
    if (fresh)
    {
        pushUndo();
    }
    else
    {
        ses.redo.clear();
    }
    ses.lastStep   = b;
    ses.lastStepAt = realtime;
}

constexpr const char* gripHandNames[aggrip::NumHands] = {"Main", "Off (dual)", "Second"};
constexpr const char* gripAxisNames[6]                = {"Place X", "Place Y", "Place Z", "Pitch", "Yaw", "Roll"};

// The Grips page's entry (the Pose Studio Data window's Grips tab): the subject's kind, the slot its scope and hand
// edit (aggrip::allWeapons: Every Weapon, the kind's global) and the offset there. False: no subject, or (This Weapon)
// no weapon in that hand.
[[nodiscard]] bool gripEntry(const Note*& n, int& slot, aggrip::Offset& o)
{
    n = current();
    if (!n)
    {
        return false;
    }
    slot = scopeAll() ? aggrip::allWeapons : (ses.gripHand == aggrip::Off ? n->slotL : n->slot);
    if (slot == -1)
    {
        return false;
    }
    o = slot == aggrip::allWeapons ? aggrip::global(n->kind, ses.gripHand) : aggrip::offset(n->kind, slot, ses.gripHand);
    return true;
}

[[nodiscard]] float& gripField(aggrip::Offset& o, int axis)
{
    return axis < 3 ? o.pos[axis] : o.angles[axis - 3];
}

[[nodiscard]] float gripStepOf(int axis)
{
    return axis < 3 ? placeSteps[ses.gripStep[0]] : turnSteps[ses.gripStep[1]];
}

void gripRefused(const Note* n)
{
    posestudioSay(n ? "the subject holds no weapon in that hand (or pick Every Weapon)"
                    : "no armed humanoid near: walk up to one");
}

void stepGrip(int axis, float sign, int b)
{
    const Note*    n    = nullptr;
    int            slot = -1;
    aggrip::Offset o;
    if (!gripEntry(n, slot, o))
    {
        gripRefused(n);
        return;
    }
    const bool turn = axis >= 3;
    float&     f    = gripField(o, axis);
    f               = za::clamp(f + sign * gripStepOf(axis), turn ? -180.f : -40.f, turn ? 180.f : 40.f);
    stepUndo(b);
    aggrip::set(n->kind, slot, ses.gripHand, o);
    dropUnchangedUndo();
    posestudioSay(va("%s grip (%s): %s %.2f",
                     gripHandNames[ses.gripHand],
                     slot == aggrip::allWeapons ? "every weapon" : slotLabel(slot),
                     gripAxisNames[axis],
                     static_cast<double>(f)));
}

void resetGripEntry()
{
    const Note*    n    = nullptr;
    int            slot = -1;
    aggrip::Offset o;
    if (!gripEntry(n, slot, o))
    {
        gripRefused(n);
        return;
    }
    pushUndo();
    aggrip::resetEntries(n->kind, slot);
    dropUnchangedUndo();
    posestudioSay(va("%s: %s grips back to the defaults",
                     agpose::kindsName(n->kind),
                     slot == aggrip::allWeapons ? "every weapon's" : slotLabel(slot)));
}

// The Keys page's fields (the Pose Studio Data window's Pose Keys tab): the subject's pose key's parts (the off hand's
// grip on a gun; the Dazzle Shield's extra), in Pickup the legs' key and the take's chest bends.
struct KeyField
{
    int what{0}; // 0 the pose key's part, 1 the legs' key's (Pickup), 2 the chest bends (x standing, y kneeling)
    int part{0};
    const char* name{""};
    bool        turn{false};
};
constexpr const char* keyPartNames[agpose::numOldParts] =
    {"Right Place", "Right Turn", "Left Place", "Left Turn", "R Elbow Pole", "L Elbow Pole", "Torso Turn"};
constexpr const char* legPartNames[6] =
    {"Pelvis Place", "Pelvis Turn", "Planted Foot", "Kneel Knee Pole", "Kneeling Foot", "Planted Knee Pole"};
constexpr int         KEY_FIELDS_MOST                   = 20;
constexpr const char* offHandShort[agpose::NumOffModes] = {"Off Hand: Auto", "Off Hand: On Gun", "Off Hand: Free"};

[[nodiscard]] int keyFields(int klass, KeyField* out)
{
    int        c      = 0;
    const bool dazzle = ses.pose == agpose::Dazzle;
    for (int p = 0; p < agpose::numOldParts; p++)
    {
        out[c++] = KeyField{0, p, keyPartNames[p], p == agpose::RTurn || p == agpose::LTurn || p == agpose::Torso};
    }
    if (dazzle)
    {
        out[c++] = KeyField{0, agpose::DazzleExtra, "Shield Extra", false};
    }
    else if (agpose::isGunCategory(klass))
    {
        out[c++] = KeyField{0, agpose::GripPos, "Left Grip Place", false};
        out[c++] = KeyField{0, agpose::GripTurn, "Left Grip Turn", true};
    }
    if (ses.pose == agpose::Pickup)
    {
        for (int p = 0; p < 6; p++)
        {
            out[c++] = KeyField{1, p, legPartNames[p], p == agpose::LegPelvisTurn};
        }
        out[c++] = KeyField{2, 0, "Chest Bend", true};
    }
    return c;
}

// The subject, its class and the Keys page's field now. False: no subject.
[[nodiscard]] bool keyField(const Note*& n, int& klass, KeyField& f)
{
    n     = current();
    klass = n ? classOf(n->ent) : -1;
    if (!n || klass < 0)
    {
        return false;
    }
    KeyField  all[KEY_FIELDS_MOST];
    const int count = keyFields(klass, all);
    ses.keyPart     = ((ses.keyPart % count) + count) % count;
    f               = all[ses.keyPart];
    return true;
}

[[nodiscard]] int keyCodeOf(const Note& n, int klass, const KeyField& f)
{
    return f.what == 1 ? agpose::legCode(n.kind, agpose::Pickup)
                       : agpose::code(n.kind, klass, ses.pose, agpose::isStrike(ses.pose) ? ses.phase : 0);
}

[[nodiscard]] glm::vec3 keyFieldValue(const Note& n, int klass, const KeyField& f)
{
    return f.what == 2 ? glm::vec3{vr_agrunt_take_bend.value, vr_agrunt_take_bend_kneel.value, 0.f}
                       : agpose::value(keyCodeOf(n, klass, f)).v[f.part];
}

void stepKeyField(int axis, float sign, int b)
{
    const Note* n     = nullptr;
    int         klass = -1;
    KeyField    f;
    if (!keyField(n, klass, f))
    {
        posestudioSay("no armed humanoid near: walk up to one");
        return;
    }
    if (f.what == 2 && axis == 2)
    {
        posestudioSay("Chest Bend: X standing, Y kneeling (degrees at the take's lowest)");
        return;
    }
    const float step = f.turn ? turnSteps[ses.keyStep] : placeSteps[ses.keyStep];
    stepUndo(b);
    float v = 0.f;
    if (f.what == 2)
    {
        cvar_t& cv = axis == 0 ? vr_agrunt_take_bend : vr_agrunt_take_bend_kneel;
        v          = za::clamp(cv.value + sign * step, 0.f, 90.f);
        Cvar_SetValueQuick(&cv, v);
    }
    else
    {
        const int   code = keyCodeOf(*n, klass, f);
        agpose::Key k    = agpose::value(code);
        k.v[f.part][axis] += sign * step;
        v = k.v[f.part][axis];
        agpose::set(code, k);
    }
    dropUnchangedUndo();
    posestudioSay(
        va("%s %c: %.2f (%s)", f.name, 'X' + axis, static_cast<double>(v), agpose::poseTitle(n->kind, klass, ses.pose)));
}

void resetKeyField()
{
    const Note* n     = nullptr;
    int         klass = -1;
    KeyField    f;
    if (!keyField(n, klass, f))
    {
        posestudioSay("no armed humanoid near: walk up to one");
        return;
    }
    pushUndo();
    if (f.what == 2)
    {
        Cvar_SetQuick(&vr_agrunt_take_bend, vr_agrunt_take_bend.default_string);
        Cvar_SetQuick(&vr_agrunt_take_bend_kneel, vr_agrunt_take_bend_kneel.default_string);
    }
    else
    {
        const int   code = keyCodeOf(*n, klass, f);
        agpose::Key k    = agpose::value(code);
        k.v[f.part]      = agpose::shippedValue(code).v[f.part];
        agpose::set(code, k);
    }
    dropUnchangedUndo();
    posestudioSay(va("%s back to the shipped value", f.name));
}

void stepStretch(float sign, int b)
{
    const Note* n     = current();
    const int   klass = n ? classOf(n->ent) : -1;
    if (!n || klass < 0)
    {
        posestudioSay("no armed humanoid near: walk up to one");
        return;
    }
    stepUndo(b);
    const float by = za::clamp(agpose::stretch(n->kind, klass) + sign * STRETCH_STEP, 1.f, agpose::stretchMost);
    agpose::setStretch(n->kind, klass, by);
    dropUnchangedUndo();
    posestudioSay(va("IK stretch (%s, %s): %.2f; used now %.2f (R) %.2f (L)",
                     agpose::kindsName(n->kind),
                     agpose::className(klass),
                     static_cast<double>(agpose::stretch(n->kind, klass)),
                     static_cast<double>(n->placed.stretch[0]),
                     static_cast<double>(n->placed.stretch[1])));
}

void cycleOffHand()
{
    const Note* n     = current();
    const int   klass = n ? classOf(n->ent) : -1;
    if (!n || klass < 0 || !agpose::isGunCategory(klass) || ses.pose == agpose::Dazzle)
    {
        posestudioSay("Off Hand: a single gun's poses only");
        return;
    }
    const int   code = agpose::code(n->kind, klass, ses.pose, agpose::isStrike(ses.pose) ? ses.phase : 0);
    agpose::Key k    = agpose::value(code);
    const int   mode = (agpose::offModeOf(k.v[agpose::OffHand]) + 1) % agpose::NumOffModes;
    pushUndo();
    k.v[agpose::OffHand] = glm::vec3{static_cast<float>(mode), 0.f, 0.f};
    agpose::set(code, k);
    dropUnchangedUndo();
    posestudioSay(va("off hand in %s: %s", agpose::poseTitle(n->kind, klass, ses.pose), agpose::offModeName(mode)));
}

[[nodiscard]] bool keyOffHandShown()
{
    const Note* n = current();
    return n && agpose::isGunCategory(classOf(n->ent)) && ses.pose != agpose::Dazzle;
}

void printAll()
{
    Cbuf_AddText("vr_agrunt_pose_dump\nvr_agrunt_grip_dump\n");
    posestudioSay("the pose keys and grips printed as code (the console)");
}

void readSnaps();

void setPage(int p)
{
    ses.page     = ((p % PageCount) + PageCount) % PageCount;
    ses.lastStep = -1;
    if (ses.page >= PageExtra)
    {
        pages::entered(ses.page - PageExtra);
        posestudioSay(pages::hint(ses.page - PageExtra));
        return;
    }
    constexpr const char* hints[PageExtra] =
        {"Pose: grip a box and move it; step the poses and keys",
         "Grips: the hand's grip offset on its weapon ([-] [+]; touch a value: its step)",
         "Keys: the pose key's numbers, part by part ([-] [+]; touch a value: its step)",
         "View: the game's layers on the drawn model (put back when you leave)",
         "Snapshots: every pose key, grip and IK stretch saved, put back at once (the Rig Studio's too)"};
    if (ses.page == PageSnaps)
    {
        readSnaps();
    }
    posestudioSay(hints[ses.page]);
}

// The Snapshots page: the Rig Studio's named snapshots (quakevr/rigstudio_snapshots.txt, a line each: name, poses,
// grips, stretch, tab-separated), read on each change; a VR save is named by its time.
struct NamedSnap
{
    za::String name, poses, grips, stretch, offGrips;
};
struct SnapList
{
    za::Vector<NamedSnap> list;
    int                   first{0}; // the page's first row (0: the newest)
};
SnapList snapList; // seat-shared: the file's lines

[[nodiscard]] const char* snapsPath()
{
    return va("%s/rigstudio_snapshots.txt", com_gamedir);
}

void readSnaps()
{
    snapList.first = 0;
    snapList.list.clear();
    za::String text;
    if (!files::readText(snapsPath(), text))
    {
        return;
    }
    files::forLines(za::StringView{text.cStr()},
                    [](za::StringView line)
    {
        NamedSnap s;
        int       field = 0;
        files::forPieces(line,
                         '\t',
                         [&](za::StringView piece)
        {
            if (field == 0)
            {
                s.name = za::String{piece};
            }
            else if (field == 1)
            {
                s.poses = za::String{piece};
            }
            else if (field == 2)
            {
                s.grips = za::String{piece};
            }
            else if (field == 3)
            {
                s.stretch = za::String{piece};
            }
            else if (field == 4)
            {
                s.offGrips = za::String{piece};
            }
            field++;
        });
        if (field >= 1 && !s.name.empty())
        {
            snapList.list.pushBack(s);
        }
    });
}

void writeSnaps()
{
    za::String text;
    for (const NamedSnap& s : snapList.list)
    {
        text += s.name + "\t" + s.poses + "\t" + s.grips + "\t" + s.stretch;
        if (!s.offGrips.empty())
        {
            text += "\t" + s.offGrips;
        }
        text += "\n";
    }
    if (!files::writeText(snapsPath(), za::StringView{text.cStr()}))
    {
        posestudioSay("snapshots: could not write the file");
    }
    rigstudio::detail::snapshotsChanged(); // (the Rig Studio reads them again)
}

// Row `r`'s snapshot (the newest first), else -1.
[[nodiscard]] int snapAt(int r)
{
    const int i = static_cast<int>(snapList.list.size()) - 1 - (snapList.first + r);
    return i >= 0 ? i : -1;
}

void saveSnap()
{
    readSnaps();
    const za::String stamp = files::timestamp(time(nullptr), "VR %m-%d %H:%M:%S");
    za::String       name  = stamp;
    for (int n = 2;; n++)
    {
        bool taken = false;
        for (const NamedSnap& s : snapList.list)
        {
            taken = taken || s.name == name;
        }
        if (!taken)
        {
            break;
        }
        name = va("%s (%d)", stamp.cStr(), n);
    }
    snapList.list.pushBack(NamedSnap{name,
                                     za::String{vr_agrunt_poses.string},
                                     za::String{vr_agrunt_grips.string},
                                     za::String{vr_agrunt_ik_stretch.string},
                                     za::String{vr_agrunt_offgrips.string}});
    snapList.first = 0;
    writeSnaps();
    posestudioSay(va("snapshot \"%s\" saved", name.cStr()));
}

void restoreSnap(int r)
{
    const int i = snapAt(r);
    if (i < 0)
    {
        return;
    }
    const NamedSnap s = snapList.list[static_cast<za::SizeT>(i)];
    pushUndo();
    Cvar_SetQuick(&vr_agrunt_poses, s.poses.cStr());
    Cvar_SetQuick(&vr_agrunt_grips, s.grips.cStr());
    Cvar_SetQuick(&vr_agrunt_ik_stretch, s.stretch.cStr());
    Cvar_SetQuick(&vr_agrunt_offgrips, s.offGrips.cStr());
    dropUnchangedUndo();
    posestudioSay(va("snapshot \"%s\" restored (Undo: back)", s.name.cStr()));
}

void forgetSnap(int r)
{
    const int i = snapAt(r);
    if (i < 0)
    {
        return;
    }
    const za::String name = snapList.list[static_cast<za::SizeT>(i)].name;
    snapList.list.erase(snapList.list.begin() + static_cast<za::PtrDiffT>(i));
    writeSnaps();
    posestudioSay(va("snapshot \"%s\" forgotten", name.cStr()));
}

void pressPage(int b)
{
    if (b >= BtnExtra && b < BtnCount)
    {
        pages::press((b - BtnExtra) / pages::SLOTS, (b - BtnExtra) % pages::SLOTS);
        return;
    }
    if (b >= BtnSnapName && b < BtnSnapRestore)
    {
        const int i = snapAt(b - BtnSnapName);
        posestudioSay(i >= 0 ? va("%s: Restore puts it back", snapList.list[static_cast<za::SizeT>(i)].name.cStr()) : "");
    }
    else if (b >= BtnSnapRestore && b < BtnSnapForget)
    {
        restoreSnap(b - BtnSnapRestore);
    }
    else if (b >= BtnSnapForget && b < BtnExtra)
    {
        forgetSnap(b - BtnSnapForget);
    }
    else if (b == BtnSnapSave)
    {
        saveSnap();
    }
    else if (b == BtnSnapNewer || b == BtnSnapOlder)
    {
        const int most = za::max(0, static_cast<int>(snapList.list.size()) - 6);
        snapList.first = za::clamp(snapList.first + (b == BtnSnapOlder ? 6 : -6), 0, most);
    }
    if (b >= BtnGripMinus && b < BtnGripValue)
    {
        stepGrip(b - BtnGripMinus, -1.f, b);
    }
    else if (b >= BtnGripValue && b < BtnGripPlus)
    {
        const int axis = b - BtnGripValue, t = axis < 3 ? 0 : 1;
        ses.gripStep[t] = (ses.gripStep[t] + 1) % 4;
        posestudioSay(va("%s step: %g", t ? "turn" : "place", static_cast<double>(gripStepOf(axis))));
    }
    else if (b >= BtnGripPlus && b < BtnKeyPartPrev)
    {
        stepGrip(b - BtnGripPlus, 1.f, b);
    }
    else if (b >= BtnKeyMinus && b < BtnKeyValue)
    {
        stepKeyField(b - BtnKeyMinus, -1.f, b);
    }
    else if (b >= BtnKeyValue && b < BtnKeyPlus)
    {
        ses.keyStep = (ses.keyStep + 1) % 4;
        posestudioSay(va("step: %g units, %g degrees",
                         static_cast<double>(placeSteps[ses.keyStep]),
                         static_cast<double>(turnSteps[ses.keyStep])));
    }
    else if (b >= BtnKeyPlus && b < BtnStretchMinus)
    {
        stepKeyField(b - BtnKeyPlus, 1.f, b);
    }
    else if (b >= BtnLayer && b < BtnLayer + LAYER_COUNT)
    {
        toggleLayer(b - BtnLayer);
    }
    switch (b)
    {
        case BtnPage:
            // (the Pages index: every page by name; from it, back to the page it was opened from)
            if (ses.page == static_cast<int>(PageExtra) + static_cast<int>(pages::Pages))
            {
                setPage(ses.pageBack);
            }
            else
            {
                ses.pageBack = ses.page;
                setPage(static_cast<int>(PageExtra) + static_cast<int>(pages::Pages));
            }
            break;
        case BtnPrint:
            printAll();
            break;
        case BtnRedo:
            redo();
            break;
        case BtnGripHand:
            ses.gripHand = (ses.gripHand + 1) % aggrip::NumHands;
            posestudioSay(va("grips: the %s hand's", gripHandNames[ses.gripHand]));
            break;
        case BtnGripScope:
            press(BtnScope);
            break;
        case BtnGripReset:
            resetGripEntry();
            break;
        case BtnKeyPartPrev:
        case BtnKeyPartNext:
        case BtnKeyPart:
        {
            ses.keyPart += b == BtnKeyPartPrev ? -1 : 1;
            ses.lastStep      = -1;
            const Note* n     = nullptr;
            int         klass = -1;
            KeyField    f;
            if (keyField(n, klass, f))
            {
                posestudioSay(va("part: %s", f.name));
            }
            break;
        }
        case BtnStretchMinus:
            stepStretch(-1.f, b);
            break;
        case BtnStretchPlus:
            stepStretch(1.f, b);
            break;
        case BtnStretch:
            stepStretch(0.f, b); // (says the stretch and what the arms use now)
            break;
        case BtnOffHand:
            cycleOffHand();
            break;
        case BtnKeyPartReset:
            resetKeyField();
            break;
        case BtnKeyPhase:
            stepKey(1);
            break;
        case BtnKeyPosePrev:
            stepPose(-1);
            break;
        case BtnKeyOverride:
            togglePickupOverride();
            break;
        case BtnKeyPoseNext:
            stepPose(1);
            break;
        case BtnViewFrozen:
            press(BtnFrozen);
            break;
        default:
            break;
    }
}

[[nodiscard]] const char* pageLabel(int b)
{
    if (b >= BtnExtra && b < BtnCount)
    {
        return pages::label((b - BtnExtra) / pages::SLOTS, (b - BtnExtra) % pages::SLOTS);
    }
    if (b >= BtnSnapName && b < BtnSnapRestore)
    {
        const int i = snapAt(b - BtnSnapName);
        return i >= 0 ? snapList.list[static_cast<za::SizeT>(i)].name.cStr() : "-";
    }
    if (b >= BtnSnapRestore && b < BtnExtra)
    {
        return b < BtnSnapForget ? "Restore" : "Forget";
    }
    if (b >= BtnGripMinus && b < BtnGripValue)
    {
        return va("- %g", static_cast<double>(gripStepOf(b - BtnGripMinus)));
    }
    if (b >= BtnGripPlus && b < BtnKeyPartPrev)
    {
        return va("+ %g", static_cast<double>(gripStepOf(b - BtnGripPlus)));
    }
    if (b >= BtnGripValue && b < BtnGripPlus)
    {
        const Note*    n    = nullptr;
        int            slot = -1;
        aggrip::Offset o;
        const int      axis = b - BtnGripValue;
        return gripEntry(n, slot, o) ? va("%s %.2f", gripAxisNames[axis], static_cast<double>(gripField(o, axis)))
                                     : gripAxisNames[axis];
    }
    if ((b >= BtnKeyMinus && b < BtnKeyValue) || (b >= BtnKeyPlus && b < BtnStretchMinus))
    {
        const Note* n     = nullptr;
        int         klass = -1;
        KeyField    f;
        const bool  turn = keyField(n, klass, f) && f.turn;
        return va("%c %g",
                  b < BtnKeyValue ? '-' : '+',
                  static_cast<double>(turn ? turnSteps[ses.keyStep] : placeSteps[ses.keyStep]));
    }
    if (b >= BtnKeyValue && b < BtnKeyPlus)
    {
        const Note* n     = nullptr;
        int         klass = -1;
        KeyField    f;
        const int   axis = b - BtnKeyValue;
        if (!keyField(n, klass, f))
        {
            return va("%c", 'X' + axis);
        }
        return va("%c %.2f", 'X' + axis, static_cast<double>(keyFieldValue(*n, klass, f)[axis]));
    }
    if (b >= BtnLayer && b < BtnLayer + LAYER_COUNT)
    {
        return va("%s: %s", layerNames[b - BtnLayer], layerOn(b - BtnLayer) ? "On" : "Off");
    }
    const Note* n = current();
    switch (b)
    {
        case BtnPage:
            return ses.page == static_cast<int>(PageExtra) + static_cast<int>(pages::Pages)
                       ? va("Back: %s", pageName(ses.pageBack))
                       : va("Page: %s", pageName(ses.page));
        case BtnSnapSave:
            return "Save New";
        case BtnSnapNewer:
            return "< Newer";
        case BtnSnapOlder:
            return "Older >";
        case BtnPrint:
            return "Print";
        case BtnRedo:
            return "Redo";
        case BtnGripHand:
            return va("Hand: %s", gripHandNames[ses.gripHand]);
        case BtnGripScope:
            return scopeAll() ? "Every Weapon" : "This Weapon";
        case BtnGripReset:
            return "Reset Grip";
        case BtnKeyPartPrev:
            return "< Part";
        case BtnKeyPartNext:
            return "Part >";
        case BtnKeyPart:
        {
            int      klass = -1;
            KeyField f;
            return keyField(n, klass, f) ? f.name : "(walk up)";
        }
        case BtnStretchMinus:
            return va("- %g", static_cast<double>(STRETCH_STEP));
        case BtnStretchPlus:
            return va("+ %g", static_cast<double>(STRETCH_STEP));
        case BtnStretch:
        {
            const int klass = n ? classOf(n->ent) : -1;
            return n && klass >= 0 ? va("IK Stretch %.2f", static_cast<double>(agpose::stretch(n->kind, klass)))
                                   : "IK Stretch";
        }
        case BtnOffHand:
        {
            const int klass = n ? classOf(n->ent) : -1;
            if (!keyOffHandShown() || klass < 0)
            {
                return "Off Hand";
            }
            const int code = agpose::code(n->kind, klass, ses.pose, agpose::isStrike(ses.pose) ? ses.phase : 0);
            return offHandShort[agpose::offModeOf(agpose::value(code).v[agpose::OffHand])];
        }
        case BtnKeyPartReset:
            return "Reset Part";
        case BtnKeyPhase:
            return "Key >";
        case BtnKeyPosePrev:
            return "< Pose";
        case BtnKeyPoseNext:
            return "Pose >";
        case BtnKeyOverride:
            return buttonLabel(BtnPickupOverride);
        case BtnViewFrozen:
            return buttonLabel(BtnFrozen);
        default:
            return "";
    }
}

[[nodiscard]] bool pageLive(int b)
{
    if (b >= BtnExtra && b < BtnCount)
    {
        return pages::live((b - BtnExtra) / pages::SLOTS, (b - BtnExtra) % pages::SLOTS);
    }
    if (b >= BtnSnapName && b < BtnExtra)
    {
        return snapAt((b - BtnSnapName) % 6) >= 0;
    }
    if (b >= BtnSnapSave && b <= BtnSnapOlder)
    {
        return b == BtnSnapSave || (b == BtnSnapNewer ? snapList.first > 0 : snapAt(6) >= 0);
    }
    switch (b)
    {
        case BtnPage:
        case BtnPrint:
        case BtnGripHand:
        case BtnGripScope:
        case BtnViewFrozen:
            return true;
        case BtnRedo:
            return !ses.redo.empty();
        case BtnOffHand:
            return keyOffHandShown();
        case BtnKeyPhase:
            return agpose::isStrike(ses.pose);
        case BtnKeyOverride:
            return current() != nullptr && agpose::isSharedPose(ses.pose);
        default:
            break;
    }
    if (b >= BtnLayer && b < BtnLayer + LAYER_COUNT)
    {
        return true;
    }
    if (b >= BtnGripReset && b < BtnKeyPartPrev)
    {
        const Note*    n    = nullptr;
        int            slot = -1;
        aggrip::Offset o;
        return gripEntry(n, slot, o);
    }
    return current() != nullptr;
}

void press(int b)
{
    if (b >= BtnPage)
    {
        pressPage(b);
        return;
    }
    switch (b)
    {
        case BtnScope:
            Cvar_SetValueQuick(&vr_agrunt_grip_scope, scopeAll() ? 1.f : 0.f);
            posestudioSay(scopeAll() ? "edits move the grip for every weapon of this kind"
                                     : "edits nudge this weapon's own grip only");
            break;
        case BtnUndo:
            undo();
            break;
        case BtnReset:
            resetGrips();
            break;
        case BtnFrozen:
            Cvar_SetValueQuick(&vr_agrunt_freeze, vr_agrunt_freeze.value != 0.f ? 0.f : 1.f);
            posestudioSay(vr_agrunt_freeze.value != 0.f ? "frozen: they hold still"
                                                        : "unfrozen: watch them move (they may attack)");
            break;
        case BtnCancel:
            finish(false);
            break;
        case BtnDone:
            finish(true);
            break;
        case BtnPosePrev:
            stepPose(-1);
            break;
        case BtnPoseNext:
            stepPose(1);
            break;
        case BtnKeyPrev:
            stepKey(-1);
            break;
        case BtnKeyNext:
            stepKey(1);
            break;
        case BtnPlay:
            play();
            break;
        case BtnResetPose:
            resetPose();
            break;
        case BtnWeaponMode:
            ses.weaponGrip = !ses.weaponGrip;
            posestudioSay(ses.weaponGrip ? "a weapon's drag turns it in its hand (its grip)"
                                         : "a weapon's drag moves it in this pose (the hand follows)");
            break;
        case BtnCopy:
            copyKind();
            break;
        case BtnGrabSet:
            cycleGrabSet();
            break;
        case BtnLive:
            toggleLive();
            break;
        case BtnLoop:
            poselive::cycleLoop();
            break;
        case BtnSpeed:
            poselive::cycleSpeed();
            break;
        case BtnBack:
            poselive::scrub(-0.5f);
            break;
        case BtnPause:
            poselive::togglePause();
            break;
        case BtnFwd:
            poselive::scrub(0.5f);
            break;
        case BtnFramePrev:
            poselive::step(-1);
            break;
        case BtnGlitch:
            poselive::nextGlitch();
            break;
        case BtnFrameNext:
            poselive::step(1);
            break;
        case BtnFold:
            Cvar_SetValueQuick(&vr_posestudio_panel_folded, folded() ? 0.f : 1.f);
            posestudioSay(folded() ? "folded: Unfold for the panel" : "unfolded");
            break;
        case BtnHandle:
            posestudioSay("grip the handle (hold the grip) and move the panel; let go where you want it");
            break;
        case BtnRecentre:
            Cvar_SetQuick(&vr_posestudio_panel, "");
            placePanel(hands::current());
            posestudioSay("the panel back at its place: ahead, low, to your off hand's side");
            break;
        case BtnPickupOverride:
            togglePickupOverride();
            break;
        default:
            break;
    }
}

[[nodiscard]] const char* buttonLabel(int b)
{
    if (b >= BtnPage)
    {
        return pageLabel(b);
    }
    const Note* n = current();
    switch (b)
    {
        case BtnScope:
            return scopeAll() ? "Every Weapon" : "This Weapon";
        case BtnUndo:
            return "Undo";
        case BtnReset:
            return "Reset Grips";
        case BtnFrozen:
            return vr_agrunt_freeze.value != 0.f ? "Frozen: On" : "Frozen: Off";
        case BtnCancel:
            return "Cancel";
        case BtnDone:
            return "Done";
        case BtnPosePrev:
            return "< Pose";
        case BtnPoseNext:
            return "Pose >";
        case BtnKeyPrev:
            return "< Key";
        case BtnKeyNext:
            return "Key >";
        case BtnPlay:
            return "Play";
        case BtnResetPose:
            return "Reset Pose";
        case BtnWeaponMode:
            return ses.weaponGrip ? "Weapon: Grip" : "Weapon: Pose";
        case BtnGrabSet:
            return ses.grabSet == 1 ? "Grab: Weapons" : ses.grabSet == 2 ? "Grab: Limbs" : "Grab: Everything";
        case BtnLive:
            return poselive::on() ? "Live: On" : "Live: Off";
        case BtnLoop:
        {
            constexpr const char* loops[poselive::NumLoops] =
                {"Loop: All", "Loop: Aim+Fire", "Loop: Reload", "Loop: Run", "Loop: Strikes", "Loop: Pickup"};
            return loops[poselive::loop()];
        }
        case BtnSpeed:
            return va("Speed: %gx", static_cast<double>(poselive::speed()));
        case BtnBack:
            return "< 0.5 s";
        case BtnPause:
            return poselive::paused() ? "Play" : "Pause";
        case BtnFwd:
            return "0.5 s >";
        case BtnFramePrev:
            return "< Frame";
        case BtnGlitch:
            return "Next Glitch";
        case BtnFrameNext:
            return "Frame >";
        case BtnFold:
            return folded() ? "Unfold" : "Fold";
        case BtnHandle:
            return ses.panelHand >= 0 ? "(moving)" : "Grip: Move";
        case BtnRecentre:
            return "Recentre";
        case BtnPickupOverride:
        {
            const int klass = n ? classOf(n->ent) : -1;
            return n && klass >= 0 && agpose::hasOverride(n->kind, klass, ses.pose) ? "Remove Override" : "Make Override";
        }
        default:
            return va("Copy > %s", agpose::kindTitle(n ? (n->kind + 1) % agpose::numKinds : 1));
    }
}

// Whether button `b` does anything now (else drawn dim).
[[nodiscard]] bool buttonLive(int b)
{
    if (b >= BtnPage)
    {
        return pageLive(b);
    }
    switch (b)
    {
        case BtnKeyPrev:
        case BtnKeyNext:
        case BtnPlay:
            return agpose::isStrike(ses.pose);
        case BtnCopy:
        case BtnPickupOverride:
        case BtnResetPose:
            return current() != nullptr;
        case BtnLoop:
        case BtnSpeed:
        case BtnPause:
        case BtnGlitch:
            return poselive::on();
        case BtnBack:
        case BtnFwd:
        case BtnFramePrev:
        case BtnFrameNext:
            return poselive::on();
        case BtnLive:
            return poselive::on() || current() != nullptr;
        default:
            return true;
    }
}

// Whether button `b` is on the panel now: in Live the poses' and keys' steps give their rows to the tape's.
[[nodiscard]] bool buttonShown(int b)
{
    const bool tapeRow = b >= BtnBack && b <= BtnFrameNext;
    const bool poseRow = b >= BtnPosePrev && b <= BtnKeyNext;
    if (b >= BtnFold && b <= BtnRecentre)
    {
        return true; // (the handle bar: folded too)
    }
    if (folded())
    {
        return false;
    }
    const int page = pageOf(b);
    if (page >= 0 && page != ses.page)
    {
        return false;
    }
    if (b == BtnPickupOverride)
    {
        return !poselive::on() && agpose::isSharedPose(ses.pose);
    }
    if (b >= BtnExtra)
    {
        return pageLabel(b)[0] != '\0'; // (a page's slot with no label: not on it)
    }
    if (b == BtnPrint || b == BtnRedo || b >= BtnGripHand)
    {
        return true;
    }
    return b == BtnPage || (poselive::on() ? !poseRow : !tapeRow);
}

// --- the panel -----------------------------------------------------------------------------------------------------

// The panel's buttons (toolpanel: their grid, the panel's frame).
constexpr toolpanel::Grid buttonGrid{BUTTON_WIDTH, BUTTON_HEIGHT, BUTTON_GAP, BUTTON_DEPTH};

[[nodiscard]] toolpanel::Frame buttonFrame()
{
    return toolpanel::Frame{ses.panelAt, ses.panelRight, ses.panelUp, ses.panelNormal};
}

[[nodiscard]] glm::vec3 buttonAt(int b)
{
    const Place at  = placeOf(b);
    const float col = static_cast<float>(at.col), row = static_cast<float>(at.row);
    return toolpanel::buttonCentre(buttonFrame(), buttonGrid, col, static_cast<float>(PANEL_ROWS - 1) * 0.5f - row);
}

[[nodiscard]] int buttonAtHand(const glm::vec3& p)
{
    return toolpanel::buttonUnder(buttonFrame(), buttonGrid, BtnCount, p, buttonAt, buttonShown);
}

// The panel's frame (world: x the way it faces, away from you; y its left; z its up), and set from one.
[[nodiscard]] Rigid panelFrame()
{
    const glm::vec3 fwd = -ses.panelNormal;
    return Rigid{glm::normalize(glm::quat_cast(glm::mat3{fwd, -ses.panelRight, ses.panelUp})), ses.panelAt};
}

void setPanel(const Rigid& p)
{
    const glm::vec3 fwd = p.rot * glm::vec3{1.f, 0.f, 0.f}, up = p.rot * glm::vec3{0.f, 0.f, 1.f};
    ses.panelAt     = p.pos;
    ses.panelRight  = -(p.rot * glm::vec3{0.f, 1.f, 0.f});
    ses.panelUp     = up;
    ses.panelNormal = -fwd;
    ses.panelAngles = hands::anglesFromVectors(fwd, up);
}

// The head's frame the panel is kept in (its place, its yaw: level).
[[nodiscard]] Rigid headFrame(const hands::State& s)
{
    return Rigid{yawQuat(s.headAngles.y), s.head};
}

// The panel where it was put (vr_posestudio_panel, from the head), else its default: ahead, to the off hand's side, low.
void placePanel(const hands::State& s)
{
    const float m2u = units::metresToUnits();
    float       v[6];
    if (sscanf(vr_posestudio_panel.string, "%f %f %f %f %f %f", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) == 6)
    {
        glm::vec3 f, r, u;
        hands::angleVectors(glm::vec3{v[3], v[4], v[5]}, f, r, u);
        const Rigid rel{glm::normalize(glm::quat_cast(glm::mat3{f, -r, u})), geom::vec(v) * m2u};
        setPanel(compose(headFrame(s), rel));
    }
    else
    {
        const float yaw = s.headAngles.y + PANEL_SIDE;
        glm::vec3   fwd, right, up;
        hands::angleVectors({0.f, yaw, 0.f}, fwd, right, up);
        setPanel(Rigid{yawQuat(yaw), s.head + fwd * (PANEL_DISTANCE * m2u) - up * (PANEL_DROP * m2u)});
    }
    ses.panelHead = s.head;
}

// The panel let go: its place from the head kept (vr_posestudio_panel, archived: the next session's too).
void savePanel(const hands::State& s)
{
    const float u2m = 1.f / za::max(units::metresToUnits(), 1e-3f);
    const Rigid rel = compose(inverse(headFrame(s)), panelFrame());
    const glm::vec3 a = hands::anglesFromVectors(rel.rot * glm::vec3{1.f, 0.f, 0.f}, rel.rot * glm::vec3{0.f, 0.f, 1.f});
    const glm::vec3 p = rel.pos * u2m;
    Cvar_SetQuick(&vr_posestudio_panel,
                  va("%.3f %.3f %.3f %.1f %.1f %.1f",
                     static_cast<double>(p.x),
                     static_cast<double>(p.y),
                     static_cast<double>(p.z),
                     static_cast<double>(a.x),
                     static_cast<double>(a.y),
                     static_cast<double>(a.z)));
    ses.panelHead = s.head;
}

[[nodiscard]] bool folded()
{
    return vr_posestudio_panel_folded.value != 0.f;
}

void drawPanel()
{
    const float     m2u    = units::metresToUnits();
    const glm::vec3 angles = ses.panelAngles;
    for (int b = 0; b < BtnCount; b++)
    {
        if (!buttonShown(b))
        {
            continue;
        }
        const glm::vec3 at      = buttonAt(b);
        const bool      hovered = ses.hoverButton[HAND_OFF] == b || ses.hoverButton[HAND_MAIN] == b ||
                                  (b == BtnHandle && ses.panelHand >= 0);
        const bool      live    = buttonLive(b);
        const glm::vec4 color   = b == BtnHandle && ses.panelHand >= 0 ? glm::vec4{0.2f, 1.f, 0.35f, 1.f}
                                  : hovered                            ? glm::vec4{1.f, 0.85f, 0.15f, 1.f}
                                  : b >= BtnFold ? glm::vec4{0.85f, 0.85f, 0.9f, 0.8f} // (the handle bar: white)
                                  : live ? ((b >= BtnPosePrev && b <= BtnKeyNext) || (b >= BtnBack && b <= BtnFrameNext)
                                                ? glm::vec4{0.45f, 1.f, 0.6f, 0.85f}
                                            : (b >= BtnLive && b <= BtnSpeed) || b == BtnPage
                                                ? glm::vec4{1.f, 0.55f, 0.35f, 0.85f}
                                                : glm::vec4{0.5f, 0.7f, 1.f, 0.8f})
                                         : glm::vec4{0.4f, 0.4f, 0.45f, 0.45f};
        const glm::vec3 r = ses.panelRight * (BUTTON_WIDTH * 0.5f * m2u), u = ses.panelUp * (BUTTON_HEIGHT * 0.5f * m2u);
        const glm::vec3 back = at - ses.panelNormal * 0.15f;
        const glm::vec4 face = hovered ? glm::vec4{0.35f, 0.3f, 0.05f, 0.85f} : glm::vec4{0.04f, 0.06f, 0.1f, 0.8f};
        lines::triangle(back - r - u, back + r - u, back + r + u, face);
        lines::triangle(back - r - u, back + r + u, back - r + u, face);
        const glm::vec3 c[4] = {at - r - u, at + r - u, at + r + u, at - r + u};
        for (int i = 0; i < 4; i++)
        {
            (hovered ? lines::glow : lines::line)(c[i], c[(i + 1) % 4], hovered ? 0.25f : 0.12f, color, color);
        }
        const char* label = buttonLabel(b);
        const float chars = za::max(12.f, static_cast<float>(ZA_STRLEN(label))); // ("Every Weapon")
        const float scale = za::min(BUTTON_WIDTH * 0.85f * m2u / (8.f * chars), BUTTON_HEIGHT * 0.55f * m2u / 8.f);
        text3d::queue(label, at, angles, text3d::Align::Centre, scale);
    }
    const float top = (static_cast<float>(PANEL_ROWS - 1) * 0.5f * (BUTTON_HEIGHT + BUTTON_GAP) + BUTTON_HEIGHT * 0.5f +
                       0.02f) *
                      m2u;
    if (folded())
    {
        // (folded: the handle bar alone, a word of feedback over it)
        if (realtime < ses.feedbackUntil)
        {
            text3d::queueOverlay(ses.feedback, ses.panelAt + ses.panelUp * (top + 0.4f), angles, 0.05f);
        }
        return;
    }
    za::String  text = va("%c%c%c%c %c%c%c%c%c%c",
                          'P' | 0x80,
                          'O' | 0x80,
                          'S' | 0x80,
                          'E' | 0x80,
                          'S' | 0x80,
                          'T' | 0x80,
                          'U' | 0x80,
                          'D' | 0x80,
                          'I' | 0x80,
                          'O' | 0x80);
    const Note* n    = current();
    if (n)
    {
        const int klass = classOf(n->ent);
        int       count = 0;
        const int i     = poseIndex(n, &count);
        text += va("\n%s with %s%s%s",
                   agpose::kindTitle(n->kind),
                   n->slot >= 0 ? slotLabel(n->slot) : "its fists",
                   n->slotL >= 0 ? " + " : "",
                   n->slotL >= 0 ? slotLabel(n->slotL) : "");
        if (poselive::on())
        {
            text += "\nLIVE: its real loops (the tape below)";
        }
        else
        {
            text += va("\n\x10%s\x11 pose %d of %d", agpose::poseTitle(n->kind, klass < 0 ? 0 : klass, ses.pose), i + 1, count);
        }
        if (!poselive::on() && agpose::isStrike(ses.pose))
        {
            // (its keys, the one shown bright: wind-up, blow, follow-through)
            text += "\nkey:";
            for (int ph = 0; ph < agpose::numPhases; ph++)
            {
                char name[32];
                q_strlcpy(name, agpose::phaseName(ses.pose, ph), sizeof(name));
                for (char* c = name; ph == ses.phase && *c; c++)
                {
                    *c = static_cast<char>(*c | 0x80);
                }
                text += va(" %s", name);
            }
        }
        if (vr_agrunt_freeze.value == 0.f && !poselive::on())
        {
            text += "\nunfrozen: live (pose edits need Frozen: On)";
        }
        if (ses.page == PageGrips)
        {
            const Note*    gn   = nullptr;
            int            slot = -1;
            aggrip::Offset o;
            text += gripEntry(gn, slot, o)
                        ? va("\ngrips: the %s hand's, %s",
                             gripHandNames[ses.gripHand],
                             slot == aggrip::allWeapons ? va("every weapon a %s holds", agpose::kindName(n->kind))
                                                        : va("%s's own (on the kind's)", slotLabel(slot)))
                        : va("\ngrips: the %s hand holds no weapon (Every Weapon edits the kind's)",
                             gripHandNames[ses.gripHand]);
        }
        else if (ses.page == PageKeys && klass >= 0)
        {
            const Note* kn = nullptr;
            int         kc = -1;
            KeyField    f;
            KeyField    all[KEY_FIELDS_MOST];
            if (keyField(kn, kc, f))
            {
                text += va("\nkey part %d of %d: %s%s",
                           ses.keyPart + 1,
                           keyFields(kc, all),
                           f.name,
                           f.what == 1   ? " (the legs' key)"
                           : f.what == 2 ? " (x standing, y kneeling)"
                                         : "");
            }
            text += va("\nstretch used: %.2f (R) %.2f (L)",
                       static_cast<double>(n->placed.stretch[0]),
                       static_cast<double>(n->placed.stretch[1]));
        }
        else if (ses.page == PagePose)
        {
            text += ses.weaponGrip
                        ? (scopeAll() ? va("\nweapon: its grip, every weapon a %s holds", n->kind == 0 ? "grunt" : "enforcer")
                                      : va("\nweapon: its grip, %s's own only", slotLabel(n->slot)))
                        : "\nweapon: where it is in this pose";
        }
    }
    else
    {
        text += "\nwalk up to an armed grunt or enforcer";
    }
    if (ses.page == PageGrips || ses.page == PageKeys)
    {
        text += "\n[-] [+]: step a value; touch the value: its step";
        text += "\nundo: B/Y (Redo below); Print: as code";
    }
    else if (ses.page == PageSnaps)
    {
        text += "\nsnapshots: the newest first (the Rig Studio's too)";
        text += "\nSave New: every key, grip and stretch now";
    }
    else if (ses.page == PageView)
    {
        text += "\nthe game's layers on the drawn model";
        text += "\n(each put back as it was when you leave)";
    }
    text += ses.page != PagePose ? "\nPage (bottom left): the next page" : "";
    text += ses.page != PagePose ? "" : "\ngrip a box, move and turn it, let go:";
    if (ses.page == PagePose)
    {
        text += "\n  weapon, fist, elbow, chest: this pose";
        text += "\n  a hand on a weapon: how it holds it";
        text += va("\nstick click: grab %s",
                   ses.grabSet == 1   ? "weapons only"
                   : ses.grabSet == 2 ? "limbs only"
                                      : "everything");
        text += "\nPage (bottom left): grips, key numbers, layers";
    }
    text += poselive::on() ? "\nLive: Pause, then grip a part: the key shown" : "";
    if (poselive::paused())
    {
        text += vr_posestudio_live_walk.value != 0.f
                    ? "\npaused: the sticks walk; to scrub, hold a grip on\n  nothing (or touch the panel) + stick left/right"
                    : "\nstick left/right: scrub the tape";
    }
    text += "\nbutton: touch it, pull the trigger";
    text += "\ntop bar: grip it to move the panel";
    if (ses.limited.part >= 0 && (ses.grab.part == ses.limited.part || realtime < ses.limited.until))
    {
        text += va("\n\x10held back\x11 %s", ses.limited.why.cStr());
    }
    text += "\nB/Y: undo     menu button: done";
    int lineCount = 1;
    for (const char* c = text.cStr(); *c; c++)
    {
        lineCount += *c == '\n' ? 1 : 0;
    }
    if (realtime < ses.feedbackUntil)
    {
        text += "\n" + ses.feedback;
        lineCount++;
    }
    constexpr float HINT_SCALE = 0.05f;
    const float     half       = 8.f * HINT_SCALE * (static_cast<float>(lineCount) * 0.5f + 0.4f);
    // Live (vr_poselive.hpp): the tape's readout right over the panel (the mode, the playhead, the key weighing most,
    // the finder's measures, each a bar: red when a glitch), the hint over it.
    float liveHeight = 0.f;
    if (poselive::on())
    {
        constexpr float LIVE_SCALE = 0.065f;
        za::String      live;
        int             measureLine = -1;
        poselive::describe(live, measureLine);
        int liveLines = 1;
        for (const char* c = live.cStr(); *c; c++)
        {
            liveLines += *c == '\n' ? 1 : 0;
        }
        text3d::OverlayBar bars[5];
        int                nBars = 0;
        for (int i = 0; i < 5 && measureLine >= 0; i++)
        {
            bool        bad = false;
            const float v   = poselive::measureShare(i, bad);
            bars[nBars++] = text3d::OverlayBar{measureLine + i,
                                               20.f,
                                               za::clamp(v, 0.f, 1.5f) * 10.f,
                                               15.f,
                                               bad ? glm::vec4{1.f, 0.15f, 0.1f, 0.9f} : glm::vec4{0.3f, 0.85f, 0.4f, 0.75f}};
        }
        liveHeight = 8.f * LIVE_SCALE * (static_cast<float>(liveLines) + 0.8f) + 0.01f * m2u;
        text3d::queueOverlay(live,
                             ses.panelAt + ses.panelUp * (top + liveHeight * 0.5f),
                             angles,
                             LIVE_SCALE,
                             za::Span<const text3d::OverlayBar>{bars, static_cast<za::SizeT>(nBars)},
                             0.75f);
    }
    text3d::queueOverlay(text, ses.panelAt + ses.panelUp * (top + liveHeight + half), angles, HINT_SCALE);
}

// --- the parts -----------------------------------------------------------------------------------------------------

void box(const Rigid& f, const glm::vec3& lo, const glm::vec3& hi, float scale, float width, const glm::vec4& col)
{
    glm::vec3 c[8];
    for (int i = 0; i < 8; i++)
    {
        const glm::vec3 l{(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z};
        c[i] = f.pos + f.rot * (l * scale);
    }
    for (int i = 0; i < 8; i++)
    {
        for (int bit = 1; bit < 8; bit <<= 1)
        {
            if (!(i & bit))
            {
                lines::line(c[i], c[i | bit], width, col, col);
            }
        }
    }
}

[[nodiscard]] glm::vec4 partColour(int p)
{
    switch (p)
    {
        case PWeaponR:
        case PWeaponL:
            return glm::vec4{0.3f, 0.85f, 1.f, 0.75f}; // cyan
        case PElbowR:
        case PElbowL:
            return glm::vec4{0.85f, 0.45f, 1.f, 0.8f}; // violet
        case PChest:
            return glm::vec4{0.55f, 0.9f, 0.45f, 0.55f}; // green, faint
        case PPelvis:
            return glm::vec4{0.95f, 0.8f, 0.45f, 0.6f}; // tan, faint
        case PFootPlant:
        case PFootKneel:
            return glm::vec4{1.f, 0.4f, 0.6f, 0.8f}; // pink: the feet
        case PKneeKneel:
        case PKneePlant:
            return glm::vec4{0.6f, 0.5f, 1.f, 0.8f}; // blue-violet: the knees
        default:
            return glm::vec4{1.f, 0.55f, 0.15f, 0.8f}; // orange: the hands
    }
}

void drawParts(const Note& n)
{
    const hands::State& s = hands::current();
    for (int p = 0; p < PCount; p++)
    {
        if (!shown(n, p))
        {
            continue;
        }
        const bool held     = ses.grab.part == p;
        const bool hovered  = !held && (ses.hover[HAND_OFF] == p || ses.hover[HAND_MAIN] == p);
        const bool takeable = inGrabSet(p);
        // (held back by a limit: orange, named over it, while held and a moment after letting go)
        const bool limited = ses.limited.part == p &&
                             ((held && ses.grab.overSince >= 0.0) || (!held && realtime < ses.limited.until));
        const glm::vec4 col = limited   ? glm::vec4{1.f, 0.45f, 0.05f, 1.f}
                              : held    ? glm::vec4{0.2f, 1.f, 0.35f, 1.f}
                              : hovered ? glm::vec4{1.f, 0.9f, 0.2f, 1.f}
                              : takeable ? partColour(p)
                                         : glm::vec4{0.55f, 0.55f, 0.6f, 0.25f}; // (not taken now: Grab: Weapons / Limbs)
        const float width = held || hovered || limited ? 0.3f : takeable ? 0.2f : 0.1f;
        const Rigid f     = partFrame(n, p);
        if (p == PWeaponR || p == PWeaponL)
        {
            glm::vec3 lo, hi;
            weaponBox(n, p, lo, hi);
            box(f, lo, hi, n.space.scale, width, col);
        }
        else if (p == PChest)
        {
            box(f, CHEST_LO, CHEST_HI, n.space.scale, width, col);
        }
        else if (p == PPelvis)
        {
            box(f, PELVIS_LO, PELVIS_HI, n.space.scale, width, col);
        }
        else if (isLeg(p))
        {
            box(f, glm::vec3{-LEG_BOX}, glm::vec3{LEG_BOX}, n.space.scale, width, col);
        }
        else if (p == PElbowR || p == PElbowL)
        {
            box(f, glm::vec3{-ELBOW_BOX}, glm::vec3{ELBOW_BOX}, n.space.scale, width, col);
        }
        else
        {
            box(f, glm::vec3{-HAND_BOX}, glm::vec3{HAND_BOX}, n.space.scale, width, col);
            // (its grip's axes: forward red, up blue: the way the weapon lies in it)
            lines::line(f.pos,
                        f.pos + f.rot * glm::vec3{3.f * n.space.scale, 0.f, 0.f},
                        0.15f,
                        glm::vec4{1.f, 0.3f, 0.3f, 0.8f},
                        glm::vec4{1.f, 0.3f, 0.3f, 0.8f});
            lines::line(f.pos,
                        f.pos + f.rot * glm::vec3{0.f, 0.f, 2.f * n.space.scale},
                        0.15f,
                        glm::vec4{0.3f, 0.5f, 1.f, 0.8f},
                        glm::vec4{0.3f, 0.5f, 1.f, 0.8f});
        }
        if (held || hovered || limited)
        {
            const glm::vec3 at = partGrabPoint(n, p) + glm::vec3{0.f, 0.f, 2.5f * n.space.scale};
            text3d::queueOverlay(limited ? za::String{va("%s: %s", partName(n, p), ses.limited.why.cStr())}
                                         : za::String{partName(n, p)},
                                 at,
                                 glm::vec3{0.f, s.headAngles.y, 0.f},
                                 0.05f);
        }
    }
    // The arms: shoulder, elbow, hand (dim lines)
    const glm::vec4 dim{0.6f, 0.6f, 0.65f, 0.35f};
    for (int side = 0; side < 2; side++)
    {
        const glm::vec3 sh = toWorld(n.space, n.placed.shoulder[side]), el = toWorld(n.space, n.placed.elbow[side]);
        lines::line(sh, el, 0.15f, dim, dim);
        lines::line(el, toWorld(n.space, n.placed.hand[side].pos), 0.15f, dim, dim);
    }
    // The legs (the Pickup's kneel): hip, knee, ankle, toe (dim lines), each knee's pole (a dot, a faint line to it)
    if (aglegs::Placed L; legsOf(n, L))
    {
        const glm::vec4 pole{0.6f, 0.5f, 1.f, 0.4f};
        for (int side = 0; side < 2; side++)
        {
            const glm::vec3 h = toWorld(n.space, L.hip[side]), k = toWorld(n.space, L.knee[side]);
            const glm::vec3 a = toWorld(n.space, L.ankle[side]), t = toWorld(n.space, L.toe[side]);
            lines::line(h, k, 0.15f, dim, dim);
            lines::line(k, a, 0.15f, dim, dim);
            lines::line(a, t, 0.15f, dim, dim);
            const glm::vec3 pw = toWorld(n.space, L.pole[side]);
            lines::line(k, pw, 0.05f, pole, pole);
            lines::point(pw, 0.4f, pole);
        }
    }
    // Each controller near a part: a thin line to it.
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (ses.hover[h] >= 0 && ses.grab.part < 0 && shown(n, ses.hover[h]))
        {
            const glm::vec4 c{1.f, 0.9f, 0.2f, 1.f};
            lines::line(grabber(s, h), partGrabPoint(n, ses.hover[h]), 0.05f, c, c);
            lines::point(grabber(s, h), 0.5f, c);
        }
        else if (ses.grab.hand != h)
        {
            lines::point(grabber(s, h), 0.3f, glm::vec4{1.f, 1.f, 1.f, 0.7f}); // (where it takes: the drawn hand may be held out)
        }
    }
}

void hoverFrame(const hands::State& s)
{
    const Note* n = current();
    for (int h = 0; h < HAND_COUNT; h++)
    {
        int   best  = -1;
        float bestD = 1e30f;
        // (the parts in the Grab set; within reach of more than one: a hand or an elbow before a weapon, a weapon
        // before the chest (a hand inside its weapon's box is taken), then the nearest)
        int bestTier = 3;
        for (int p = 0; p < PCount && n; p++)
        {
            if (!shown(*n, p) || !inGrabSet(p))
            {
                continue;
            }
            const float d    = partDistance(*n, p, grabber(s, h));
            const int   tier = p == PChest || p == PPelvis ? 2 : p == PWeaponR || p == PWeaponL ? 1 : 0;
            if (d <= partReach(p) && (tier < bestTier || (tier == bestTier && d < bestD)))
            {
                best     = p;
                bestD    = d;
                bestTier = tier;
            }
        }
        if (ses.grab.part >= 0)
        {
            best = ses.grab.hand == h ? ses.grab.part : -1;
        }
        if (best != ses.hover[h] && best >= 0)
        {
            haptics::pulse(h, 0.015f, 0.25f);
        }
        ses.hover[h] = best;
        const int b  = buttonAtHand(s.pos[h]);
        if (b != ses.hoverButton[h] && b >= 0)
        {
            haptics::pulse(h, 0.015f, 0.25f);
        }
        ses.hoverButton[h] = b;
    }
}

// --- commands ------------------------------------------------------------------------------------------------------

void start_f()
{
    start(-1);
}

void done_f()
{
    finish(true);
}

void cancel_f()
{
    finish(false);
}

void undo_f()
{
    undo();
}

// vr_posestudio_press <index>: presses panel button `index` (as a hand's trigger there).
void press_f()
{
    if (ses.active && Cmd_Argc() > 1)
    {
        press(Q_atoi(Cmd_Argv(1)));
    }
}

// vr_posestudio_live: Live On / Off (the panel's button) on the subject shown.
// vr_posestudio_page [pose|grips|keys|view|<n>]: the panel's page (none: the next), as its Page button.
void page_f()
{
    if (!ses.active)
    {
        return;
    }
    int p = ses.page + 1;
    for (int i = 0; Cmd_Argc() > 1 && i < PageCount; i++)
    {
        p = !q_strcasecmp(Cmd_Argv(1), pageName(i)) ? i : p;
    }
    if (Cmd_Argc() > 1 && Cmd_Argv(1)[0] >= '0' && Cmd_Argv(1)[0] <= '9')
    {
        p = Q_atoi(Cmd_Argv(1));
    }
    setPage(p);
}

// The pages' self-test (posepar): vr_posestudio_test_pages (the studio on, an armed humanoid with a single gun within
// reach: quakevr/scenarios/posestudio_pages.txt). Waits for the subject (a frame at a time, at most 600: a FAIL then),
// presses the pages' buttons as a hand's trigger would and checks the data they edit (the same grips, pose keys, IK
// stretch and chest bends the Rig Studio's Pose Studio Data window edits), then Cancel: everything back. Ends on
// "posestudio pages: N passed, M failed".
struct PagesTest
{
    int waited{0};
};
PagesTest pagesTest; // seat-shared: the self-test's

// The next page as a hand turns to it (posepar3): the Page button opens the Pages index, the next page's name there.
void pressNextPage()
{
    press(BtnPage);
    press(BtnExtra + static_cast<int>(pages::Pages) * pages::SLOTS + ses.pageBack + 1);
}

void testPages_f()
{
    constexpr const char* name = "posestudio pages";
    const Note*           cur  = active() ? current() : nullptr;
    if (!cur || classOf(cur->ent) < 0 || cur->slot < 0)
    {
        if (++pagesTest.waited > 600)
        {
            pagesTest.waited = 0;
            Con_Printf("%s: FAIL timed out (no Pose Studio, or no armed humanoid with a gun near)\n", name);
            testkit::verdict(name, 0, 1);
            return;
        }
        Cbuf_AddText("wait\nvr_posestudio_test_pages\n");
        return;
    }
    pagesTest.waited = 0;
    testkit::Tally t;
    const auto     check = [&](bool ok, const char* what)
    {
        (void)t.check(ok, name, what);
        if (ok)
        {
            Con_Printf("%s: PASS %s\n", name, what);
        }
    };
    const auto near = [](float a, float b) { return za::fabs(a - b) < 0.02f; };
    const auto same = [&](const aggrip::Offset& a, const aggrip::Offset& b)
    { return glm::distance(a.pos, b.pos) < 0.02f && glm::distance(a.angles, b.angles) < 0.02f; };
    const Note  n     = *cur;
    const int   klass = classOf(n.ent);
    const Snap  entry = snapNow();
    const float ikWas = vr_agrunt_ik.value;

    // The pages: each shows its own buttons, the handle bar and the bottom row
    setPage(PagePose);
    check(buttonShown(BtnScope) && buttonShown(BtnPage) && !buttonShown(BtnGripValue), "the Pose page: its own buttons");
    pressNextPage();
    check(ses.page == PageGrips && buttonShown(BtnGripValue) && buttonShown(BtnRedo) && !buttonShown(BtnScope),
          "Page: the Grips page");

    // Grips: This Weapon, the main hand (1 unit, 5 degrees a press)
    Cvar_SetValueQuick(&vr_agrunt_grip_scope, 1.f);
    ses.gripHand            = aggrip::Main;
    ses.gripStep[0]         = 2;
    ses.gripStep[1]         = 2;
    const aggrip::Offset o0 = aggrip::offset(n.kind, n.slot, aggrip::Main);
    const aggrip::Offset g0 = aggrip::global(n.kind, aggrip::Main);
    press(BtnGripPlus + 0);
    press(BtnGripPlus + 0);
    const aggrip::Offset o1 = aggrip::offset(n.kind, n.slot, aggrip::Main);
    check(near(o1.pos.x, o0.pos.x + 2.f) && near(o1.pos.y, o0.pos.y), "+ Place X twice: this weapon's grip 2 units on");
    press(BtnGripMinus + 5);
    const aggrip::Offset o2 = aggrip::offset(n.kind, n.slot, aggrip::Main);
    check(near(o2.angles.z, o0.angles.z - 5.f) && near(o2.pos.x, o1.pos.x), "- Roll: 5 degrees");
    check(same(aggrip::global(n.kind, aggrip::Main), g0), "This Weapon: the kind's every-weapon grip untouched");
    check(ZA_STRSTR(buttonLabel(BtnGripValue + 0), va("%.2f", static_cast<double>(o2.pos.x))) != nullptr,
          "the value's button shows it");
    undo();
    check(same(aggrip::offset(n.kind, n.slot, aggrip::Main), o1), "Undo: the roll back");
    undo();
    check(same(aggrip::offset(n.kind, n.slot, aggrip::Main), o0), "Undo: the two presses one step");
    redo();
    check(same(aggrip::offset(n.kind, n.slot, aggrip::Main), o1), "Redo: the presses again");
    press(BtnGripValue + 0);
    check(ses.gripStep[0] == 3 && ZA_STRSTR(buttonLabel(BtnGripPlus + 0), "5") != nullptr, "a value's press: its step (5)");
    press(BtnGripReset);
    check(same(aggrip::offset(n.kind, n.slot, aggrip::Main), aggrip::shipped(n.kind, n.slot, aggrip::Main)),
          "Reset Grip: the shipped grip");
    press(BtnGripScope);
    press(BtnGripPlus + 2);
    check(scopeAll() && near(aggrip::global(n.kind, aggrip::Main).pos.z, g0.pos.z + 5.f),
          "Every Weapon: + Place Z moves the kind's grip 5 units");
    press(BtnGripHand);
    check(ses.gripHand == aggrip::Off && ZA_STRSTR(buttonLabel(BtnGripHand), "Off") != nullptr, "Hand: the off hand next");
    ses.gripHand = aggrip::Main;

    // Keys: the Carry key's parts, the IK stretch, the off hand
    pressNextPage();
    check(ses.page == PageKeys && buttonShown(BtnStretch), "Page: the Keys page");
    ses.pose               = agpose::Carry;
    ses.keyPart            = 0;
    ses.keyStep            = 2;
    const int         code = agpose::code(n.kind, klass, agpose::Carry, 0);
    const agpose::Key k0   = agpose::value(code);
    press(BtnKeyPlus + 1);
    check(near(agpose::value(code).v[agpose::RPos].y, k0.v[agpose::RPos].y + 1.f), "+ Y: the right weapon's place 1 left");
    press(BtnKeyPartNext);
    press(BtnKeyMinus + 2);
    check(ses.keyPart == 1 && near(agpose::value(code).v[agpose::RTurn].z, k0.v[agpose::RTurn].z - 5.f),
          "Part >, - Z: the right turn 5 degrees");
    press(BtnKeyPartReset);
    check(glm::distance(agpose::value(code).v[agpose::RTurn], agpose::shippedValue(code).v[agpose::RTurn]) < 0.02f,
          "Reset Part: the shipped turn");
    const float s0 = agpose::stretch(n.kind, klass);
    press(BtnStretchPlus);
    check(near(agpose::stretch(n.kind, klass), za::min(s0 + STRETCH_STEP, agpose::stretchMost)), "+ IK Stretch: 0.05 more");
    if (agpose::isGunCategory(klass))
    {
        const int m0 = agpose::offModeOf(agpose::value(code).v[agpose::OffHand]);
        press(BtnOffHand);
        check(agpose::offModeOf(agpose::value(code).v[agpose::OffHand]) == (m0 + 1) % agpose::NumOffModes,
              "Off Hand: the next hold");
    }
    // ... in Pickup: the legs' key and the chest bends
    ses.pose = agpose::Pickup;
    KeyField  all[KEY_FIELDS_MOST];
    const int count = keyFields(klass, all);
    check(count >= agpose::numOldParts + 7 && all[count - 1].what == 2,
          "Pickup: the legs' parts and the chest bends listed");
    ses.keyPart      = count - 1;
    const float bend = vr_agrunt_take_bend_kneel.value;
    press(BtnKeyPlus + 1);
    check(near(vr_agrunt_take_bend_kneel.value, za::min(bend + 5.f, 90.f)), "Chest Bend + Y: kneeling 5 degrees more");
    ses.keyPart          = agpose::numOldParts + (agpose::isGunCategory(klass) ? 2 : 0); // (the pelvis's place)
    const int         lc = agpose::legCode(n.kind, agpose::Pickup);
    const agpose::Key l0 = agpose::value(lc);
    press(BtnKeyMinus + 2);
    check(near(agpose::value(lc).v[agpose::LegPelvis].z, l0.v[agpose::LegPelvis].z - 1.f), "Pelvis Place - Z: 1 down");
    ses.pose = agpose::Carry;

    // View: a layer toggled
    pressNextPage();
    press(BtnLayer + 0);
    check(ses.page == PageView && (vr_agrunt_ik.value != 0.f) != (ikWas != 0.f), "View: Arms on Weapons toggled");
    // Snapshots: saved, a grip moved, restored, forgotten (the Rig Studio's file)
    pressNextPage();
    const za::SizeT before = snapList.list.size();
    press(BtnSnapSave);
    check(ses.page == PageSnaps && snapList.list.size() == before + 1 && snapAt(0) == static_cast<int>(before),
          "Snapshots: Save New, the newest first");
    const aggrip::Offset sv    = aggrip::global(n.kind, aggrip::Main);
    aggrip::Offset       moved = sv;
    moved.pos.x += 3.f;
    aggrip::set(n.kind, aggrip::allWeapons, aggrip::Main, moved);
    press(BtnSnapRestore + 0);
    check(same(aggrip::global(n.kind, aggrip::Main), sv), "Snapshots: Restore, the grips as saved");
    press(BtnSnapForget + 0);
    readSnaps();
    check(snapList.list.size() == before, "Snapshots: Forget, the file as before");
    pressNextPage();
    check(ses.page == static_cast<int>(PageExtra) + static_cast<int>(pages::Subject),
          "Page: on to the Subject page (vr_posepages.cpp's)");
    setPage(PageCount); // (round to the first)
    check(ses.page == PagePose, "Page: round to the Pose page");
    press(BtnPrint);

    // Cancel: every edit and layer back
    finish(false);
    check(snapNow() == entry, "Cancel: the grips, keys, stretch and bends as on entering");
    check(vr_agrunt_ik.value == ikWas, "Cancel: the layer put back");
    t.verdict(name);
}

void live_f()
{
    if (active())
    {
        toggleLive();
        return;
    }
    if (start(-1))
    {
        ses.liveWanted = true; // (the Debug menu's row: Live once one is shown)
    }
}

// vr_posestudio_report: whether it runs, the subject, each part's place (world) and the grips it holds now.
void posestudioReport_f()
{
    const Note* n = current();
    Con_Printf("posestudio active %d subject %d grab %d hover %d %d undo %d scope %s grabset %d\n",
               ses.active ? 1 : 0,
               n ? n->ent : 0,
               ses.grab.part,
               ses.hover[HAND_OFF],
               ses.hover[HAND_MAIN],
               static_cast<int>(ses.undo.size()),
               scopeAll() ? "all" : "own",
               ses.grabSet);
    const glm::vec3 pa = ses.panelAt, pf = -ses.panelNormal;
    Con_Printf(
        "posestudio panel at %.1f %.1f %.1f facing %.2f %.2f %.2f folded %d held %d scrub %d sticks %d walk %g; "
        "limited %d \"%s\"\n",
        static_cast<double>(pa.x),
        static_cast<double>(pa.y),
        static_cast<double>(pa.z),
        static_cast<double>(pf.x),
        static_cast<double>(pf.y),
        static_cast<double>(pf.z),
        folded() ? 1 : 0,
        ses.panelHand,
        ses.scrubHand,
        poselive::sticksTaken() ? 1 : 0,
        seatobs::fixture().studioRate(),
        ses.limited.part,
        ses.limited.why.cStr());
    if (!n)
    {
        return;
    }
    Con_Printf("posestudio subject kind %d slot %d slotL %d pose \"%s\" held2 %d\n",
               n->kind,
               n->slot,
               n->slotL,
               n->pose,
               n->placed.held2 ? 1 : 0);
    {
        // (the pose held, its key, the torso and poles as sent, the elbows and the chest as solved)
        const int         klass = classOf(n->ent);
        const int         code  = keyCode(*n);
        const agpose::Key k     = agpose::value(code);
        Con_Printf("posestudio pose %d \"%s\" phase %d class %d code %d torso %.1f %.1f %.1f\n",
                   ses.pose,
                   agpose::poseName(klass < 0 ? 0 : klass, ses.pose),
                   ses.phase,
                   klass,
                   code,
                   static_cast<double>(n->torso.x),
                   static_cast<double>(n->torso.y),
                   static_cast<double>(n->torso.z));
        for (int i = 0; i < agpose::NumParts; i++)
        {
            Con_Printf("posestudio key %d %.2f %.2f %.2f\n",
                       i,
                       static_cast<double>(k.v[i].x),
                       static_cast<double>(k.v[i].y),
                       static_cast<double>(k.v[i].z));
        }
        for (int side = 0; side < 2; side++)
        {
            const glm::vec3 e = n->placed.elbow[side], w = n->placed.hand[side].pos, t = n->t.weapon[side].pos;
            Con_Printf("posestudio arm %d elbow %.2f %.2f %.2f hand %.2f %.2f %.2f target %.2f %.2f %.2f pole %.2f %.2f %.2f\n",
                       side,
                       static_cast<double>(e.x),
                       static_cast<double>(e.y),
                       static_cast<double>(e.z),
                       static_cast<double>(w.x),
                       static_cast<double>(w.y),
                       static_cast<double>(w.z),
                       static_cast<double>(t.x),
                       static_cast<double>(t.y),
                       static_cast<double>(t.z),
                       static_cast<double>(n->elbowPole[side].x),
                       static_cast<double>(n->elbowPole[side].y),
                       static_cast<double>(n->elbowPole[side].z));
        }
        if (aglegs::Placed L; legsOf(*n, L))
        {
            // (the Pickup's legs as solved, model space, and their key)
            const glm::vec3 pt = torsoOf(L.pelvis.rot);
            Con_Printf("posestudio legs on %.2f w %.2f kneel %d pelvis %.2f %.2f %.2f turn %.1f %.1f %.1f\n",
                       static_cast<double>(L.on),
                       static_cast<double>(L.w),
                       L.kneel,
                       static_cast<double>(L.pelvis.pos.x),
                       static_cast<double>(L.pelvis.pos.y),
                       static_cast<double>(L.pelvis.pos.z),
                       static_cast<double>(pt.x),
                       static_cast<double>(pt.y),
                       static_cast<double>(pt.z));
            for (int side = 0; side < 2; side++)
            {
                Con_Printf("posestudio leg %d knee %.2f %.2f %.2f ankle %.2f %.2f %.2f pole %.2f %.2f %.2f\n",
                           side,
                           static_cast<double>(L.knee[side].x),
                           static_cast<double>(L.knee[side].y),
                           static_cast<double>(L.knee[side].z),
                           static_cast<double>(L.ankle[side].x),
                           static_cast<double>(L.ankle[side].y),
                           static_cast<double>(L.ankle[side].z),
                           static_cast<double>(L.pole[side].x),
                           static_cast<double>(L.pole[side].y),
                           static_cast<double>(L.pole[side].z));
            }
            const agpose::Key lk = agpose::value(agpose::legCode(n->kind, agpose::Pickup));
            for (int i = 0; i <= agpose::LegPlantKnee; i++)
            {
                Con_Printf("posestudio legkey %d %.2f %.2f %.2f\n",
                           i,
                           static_cast<double>(lk.v[i].x),
                           static_cast<double>(lk.v[i].y),
                           static_cast<double>(lk.v[i].z));
            }
        }
        const glm::vec3 wf = n->t.weapon[0].rot * glm::vec3{1.f, 0.f, 0.f};
        Con_Printf("posestudio weapon0 forward %.3f %.3f %.3f\n",
                   static_cast<double>(wf.x),
                   static_cast<double>(wf.y),
                   static_cast<double>(wf.z));
    }
    for (int p = 0; p < PCount; p++)
    {
        if (!shown(*n, p))
        {
            continue;
        }
        const Rigid     f  = partFrame(*n, p);
        const glm::vec3 gp = partGrabPoint(*n, p);
        Con_Printf("posestudio part %d %s at %.2f %.2f %.2f grab %.2f %.2f %.2f\n",
                   p,
                   partName(*n, p),
                   static_cast<double>(f.pos.x),
                   static_cast<double>(f.pos.y),
                   static_cast<double>(f.pos.z),
                   static_cast<double>(gp.x),
                   static_cast<double>(gp.y),
                   static_cast<double>(gp.z));
    }
    // (each hand's total grip now: the weapon's frame in the hand's grip frame, as drawn; and as the offsets have it)
    for (const int gh : {static_cast<int>(aggrip::Main), static_cast<int>(aggrip::Off), static_cast<int>(aggrip::Second)})
    {
        const int slot = posestudioSlotOf(*n, gh);
        if (slot < 0 || (gh == aggrip::Off && !heldL(*n)) || (gh == aggrip::Second && !n->placed.held2))
        {
            continue;
        }
        const Rigid          T = compose(aggrip::toRigid(aggrip::global(n->kind, gh)),
                                         aggrip::toRigid(aggrip::offset(n->kind, slot, gh)));
        const aggrip::Offset o = aggrip::fromRigid(T);
        Con_Printf("posestudio grip %d total %.2f %.2f %.2f ang %.1f %.1f %.1f\n",
                   gh,
                   static_cast<double>(o.pos.x),
                   static_cast<double>(o.pos.y),
                   static_cast<double>(o.pos.z),
                   static_cast<double>(o.angles.x),
                   static_cast<double>(o.angles.y),
                   static_cast<double>(o.angles.z));
        if (gh != aggrip::Second)
        {
            const int   side  = gh == aggrip::Main ? 0 : 1;
            const Rigid drawn = compose(inverse(n->placed.hand[side]), n->placed.weapon[side]);
            Con_Printf("posestudio drawn %d weapon-in-hand %.2f %.2f %.2f, turned %.1f deg from the offsets'\n",
                       gh,
                       static_cast<double>(drawn.pos.x),
                       static_cast<double>(drawn.pos.y),
                       static_cast<double>(drawn.pos.z),
                       static_cast<double>(angleDeg(drawn.rot, T.rot)));
        }
    }
}

// Whether part `p` is one a desk drag moves (a pose key's: a weapon's place, a free hand's or a fist's, the elbows,
// the chest, the Pickup's legs; not a hand on its weapon: a grip).
[[nodiscard]] bool deskPose(const Note& n, int p)
{
    return p >= 0 && p < PCount && shown(n, p) && (p == PWeaponR || p == PWeaponL || editsPose(n, p));
}

} // namespace

bool deskPart(const Note& n, int part, int pose, Rigid& world)
{
    const int keep = desk.pose;
    desk.pose      = pose;
    const bool ok  = deskPose(n, part);
    world          = ok ? partFrame(n, part) : Rigid{};
    desk.pose      = desk.g.part >= 0 ? keep : -1;
    return ok;
}

glm::vec3 deskWaist(const Note& n)
{
    return toWorld(n.space, waistOf(n));
}

bool deskBegin(const Note& n, int part, int code, int pose, bool asDrawn)
{
    desk      = Desk{};
    desk.pose = pose;
    if (!deskPose(n, part) || code < 0)
    {
        desk.pose = -1;
        return false;
    }
    Grab g;
    g.part    = part;
    g.ent     = n.ent;
    g.kind    = n.kind;
    g.desk    = true;
    g.code    = code;
    g.asDrawn = asDrawn;
    if (isLeg(part))
    {
        aglegs::Placed L;
        (void)legsOf(n, L);
        g.code      = agpose::legCode(n.kind, agpose::Pickup);
        g.legMirror = L.kneel == 0;
    }
    fillPoseGrab(g, n, part, partFrame(n, part)); // (held where it is: its frame the holder's)
    desk.g = g;
    return true;
}

int deskCode()
{
    return desk.g.part >= 0 ? desk.g.code : -1;
}

void deskDrag(const Note& n, const Rigid& partWorld, const glm::quat& turn)
{
    Grab& g = desk.g;
    if (g.part < 0)
    {
        return;
    }
    g.deskTurn = turn;
    poseDrag(g, n, partWorld, toModel(n.space, partWorld));
}

void deskEnd(bool keep)
{
    if (desk.g.part >= 0)
    {
        agpose::clearPreview();
        if (keep)
        {
            deskSaidText = offSettle(desk.g);
            agpose::set(desk.g.code, desk.g.keyNow);
        }
    }
    desk = Desk{};
}

za::String deskSaid()
{
    za::String said = deskSaidText;
    deskSaidText    = za::String{};
    return said;
}

} // namespace qvr::posestudio

// The pages' side (vr_posepages.hpp)
namespace qvr::posestudio::detail
{

const Note* subject()
{
    return current();
}

int subjectClass()
{
    const Note* n = current();
    return n ? classOf(n->ent) : -1;
}

int pose()
{
    return ses.pose;
}

void setPose(int p)
{
    ses.pose  = p;
    ses.phase = 0;
    ses.letGo = false;
    if (vr_agrunt_freeze.value == 0.f)
    {
        Cvar_SetValueQuick(&vr_agrunt_freeze, 1.f); // (a pose is shown held)
    }
}

int phase()
{
    return ses.phase;
}

void setPhase(int p)
{
    ses.phase = p;
    ses.letGo = false;
}

void say(const za::String& text)
{
    posestudioSay(text);
}

void pushUndo()
{
    ::qvr::posestudio::pushUndo();
}

void dropUnchangedUndo()
{
    ::qvr::posestudio::dropUnchangedUndo();
}

int undoDepth()
{
    return static_cast<int>(ses.undo.size());
}

int redoDepth()
{
    return static_cast<int>(ses.redo.size());
}

void undo()
{
    ::qvr::posestudio::undo();
}

void redo()
{
    ::qvr::posestudio::redo();
}

const char* undoLabel(int i)
{
    if (i < 0 || i >= undoDepth())
    {
        return "";
    }
    const Snap& a     = ses.undo[static_cast<za::SizeT>(i)];
    const Snap  after = i + 1 < undoDepth() ? ses.undo[static_cast<za::SizeT>(i + 1)] : snapNow();
    const char* what  = a.rig != after.rig           ? "bones"
                        : a.poses != after.poses     ? "pose keys"
                        : a.grips != after.grips     ? "grips"
                        : a.stretch != after.stretch ? "IK stretch"
                        : a.bend != after.bend || a.bendKneel != after.bendKneel
                            ? "chest bends"
                            : "nothing";
    return va("%d: %s, %.0f s ago", i + 1, what, realtime - a.at);
}

Rigid controllerFrame(int hand)
{
    return controller(hands::current(), za::clamp(hand, 0, HAND_COUNT - 1));
}

glm::vec3 panelAngles()
{
    return ses.panelAngles;
}

void letGo()
{
    ses.letGo = true;
}

bool letGoNow()
{
    return ses.letGo;
}

void marker(const glm::vec3& at, float half, const glm::vec4& col)
{
    box(Rigid{glm::quat{1.f, 0.f, 0.f, 0.f}, at}, glm::vec3{-half}, glm::vec3{half}, 1.f, 1.5f, col);
}

void setPage(int page)
{
    ::qvr::posestudio::setPage(page);
}

int extraPage()
{
    return ses.page >= PageExtra ? ses.page - PageExtra : -1;
}

bool keyBeforeEdit(int code, agpose::Key& out)
{
    if (code < 0 || agpose::editTarget(code) != ses.editCode)
    {
        return false;
    }
    out = ses.editKey;
    return true;
}

int pageCount()
{
    return PageCount;
}

bool grabbing()
{
    return ses.grab.part >= 0;
}

const char* pageTitle(int page)
{
    return page >= 0 && page < PageCount ? pageName(page) : "";
}

} // namespace qvr::posestudio::detail

namespace qvr::posestudio
{

void init()
{
    Cmd_AddCommand("vr_posestudio", start_f);
    Cmd_AddCommand("vr_posestudio_done", done_f);
    Cmd_AddCommand("vr_posestudio_cancel", cancel_f);
    Cmd_AddCommand("vr_posestudio_undo", undo_f);
    Cmd_AddCommand("vr_posestudio_press", press_f);
    Cmd_AddCommand("vr_posestudio_report", posestudioReport_f);
    Cmd_AddCommand("vr_posestudio_live", live_f);
    Cmd_AddCommand("vr_posestudio_page", page_f);
    Cmd_AddCommand("vr_posestudio_test_pages", testPages_f);
    Cmd_AddCommand("vr_posestudio_test_pages2", pages::testStart);
    Cmd_AddCommand("vr_posestudio_test_pages3", compare::testStart);
    Cmd_AddCommand("vr_posestudio_test_motion", motion::testStart);
    Cmd_AddCommand("vr_posestudio_test_bones", bones::testStart);
    poselive::init();
}

glm::vec3 qcHoldImpl(int ent, int kind, int klass)
{
    // (its class noted: the subject's poses listed from it)
    ClassNote* slot = nullptr;
    for (ClassNote& c : ses.classes)
    {
        slot = c.ent == ent ? &c : slot;
    }
    if (!slot)
    {
        slot          = &ses.classes[ses.nextClass];
        ses.nextClass = (ses.nextClass + 1) % CLASS_NOTES;
    }
    *slot = ClassNote{ent, kind, klass};
    {
        const Note* sub = active() ? current() : nullptr;
        pages::qcHold(ent, sub && sub->ent == ent); // (the Aim and Subject pages' fields on it, or put back)
    }
    if (!active())
    {
        return glm::vec3{-1.f, 0.f, 0.f};
    }
    if (glm::vec3 grid; compare::hold(ent, kind, klass, grid))
    {
        return grid; // (the Compare page's grid, a Problems scan: held in the shown key or the scan's)
    }
    if (poselive::qcLoop(ent) >= 0)
    {
        // (Live: its loops played, QC VR_AGK_Live; z its restarts)
        return glm::vec3{static_cast<float>(100 + poselive::qcLoop(ent)), 0.f, static_cast<float>(poselive::restarts())};
    }
    const Note* n = current();
    if (!n || n->ent != ent || ses.letGo)
    {
        return glm::vec3{-1.f, 0.f, 0.f}; // (Let Go: the game's own)
    }
    int       poses[agpose::NumPoses];
    const int count = agpose::posesOf(n->kind, klass, poses, agpose::NumPoses);
    bool      ok    = false;
    for (int i = 0; i < count; i++)
    {
        ok = ok || poses[i] == ses.pose;
    }
    if (!ok)
    {
        ses.pose = agpose::Carry; // (another class walked up to: its first pose)
    }
    return glm::vec3{static_cast<float>(ses.pose),
                     static_cast<float>(agpose::isStrike(ses.pose) ? ses.phase : 0),
                     static_cast<float>(ses.playCount)};
}

bool active()
{
    return ses.active && ses.world == worldGeneration();
}

bool start(int returnPage)
{
    if (seat::devToolRefused("posestudio"))
    {
        return false;
    }
    const auto refuse = [](const char* why)
    {
        Con_Printf("Pose Studio: %s\n", why);
        return false;
    };
    if (ses.active)
    {
        return false;
    }
    if (!vrActive())
    {
        return refuse("it needs the headset (or vr_backend mock)");
    }
    if (cls.state != ca_connected || !cl.worldmodel || !hands::current().valid)
    {
        return refuse("start a map first");
    }
    if (bladeedit::active())
    {
        bladeedit::finish(true);
    }
    if (posing::active())
    {
        posing::stop(false);
    }
    if (holstersetup::active())
    {
        holstersetup::finish(true);
    }
    if (key_dest == key_menu)
    {
        menuui::backToGame(HAND_MAIN);
    }
    Cbuf_AddText("-attack\n-offhandattack\n");
    ses            = Session{};
    ses.active     = true;
    ses.world      = worldGeneration();
    ses.returnPage = returnPage;
    ses.entry      = snapNow();
    ses.freezeWas  = vr_agrunt_freeze.value;
    for (int i = 0; i < LAYER_COUNT; i++)
    {
        ses.layerWas[i] = layerValue(i);
    }
    Cvar_SetValueQuick(&vr_agrunt_freeze, 1.f);
    placePanel(hands::current());
    posestudioSay("walk up to an armed grunt or enforcer; grip a box to move it");
    qvr::menuui::uiSound(qvr::menuui::UiSound::Adjust);
    return true;
}

void finish(bool keep)
{
    if (!ses.active)
    {
        return;
    }
    if (ses.grab.part >= 0)
    {
        release();
    }
    poselive::holdScrub(false);
    poselive::stop();
    pages::stop();
    aggrip::clearPreview();
    agpose::clearPreview();
    if (ses.panelHand >= 0)
    {
        savePanel(hands::current());
        ses.panelHand = -1;
    }
    if (!keep)
    {
        applySnap(ses.entry);
    }
    if (ses.layersTouched)
    {
        for (int i = 0; i < LAYER_COUNT; i++)
        {
            setLayer(i, ses.layerWas[i]); // (the View page's layers back as they were, as the Rig Studio's)
        }
    }
    const bool changed = !(ses.entry == snapNow());
    const int  page    = ses.returnPage;
    ses.active         = false;
    ses.undo.clear();
    ses.redo.clear();
    // (only while still frozen: a scene that set it and put it back, or a map change that ended the scene, unfroze them
    // first: putting the studio's value back then froze the next scene's humanoids; his note of 2026-11-23 23:03:39)
    if (vr_agrunt_freeze.value != 0.f)
    {
        Cvar_SetValueQuick(&vr_agrunt_freeze, ses.freezeWas);
    }
    Con_Printf("Pose Studio: %s\n",
               keep ? (changed ? "done" : "done (nothing changed)") : "cancelled, the grips and poses put back");
    if (keep && changed)
    {
        dumpDone();
    }
    S_LocalSound(keep ? "misc/menu2.wav" : "misc/menu1.wav");
    if (page >= 0)
    {
        menu::reopen(page);
    }
}

bool button(int hand, posing::Button b, bool down)
{
    const int i = static_cast<int>(b);
    if (hand < 0 || hand >= HAND_COUNT || i < 0 || i >= 6)
    {
        return false;
    }
    if (!down)
    {
        const bool mine    = ses.eaten[hand][i];
        ses.eaten[hand][i] = false;
        if (mine && b == posing::Button::Grip && bones::grip(hand, false))
        {
            return true; // (a bone or the scrub bar let go)
        }
        if (mine && b == posing::Button::Trigger)
        {
            (void)bones::trigger(hand, false);
        }
        if (mine && b == posing::Button::Grip && ses.grab.hand == hand)
        {
            release();
        }
        if (b == posing::Button::Grip && ses.panelHand == hand)
        {
            ses.panelHand = -1;
            savePanel(hands::current());
            haptics::pulse(hand, 0.02f, 0.3f);
        }
        if (b == posing::Button::Grip && ses.scrubHand == hand)
        {
            ses.scrubHand = -1;
        }
        return mine;
    }
    if (!active() || key_dest != key_game)
    {
        return false;
    }
    // (the walk's buttons pass: A/X)
    if (b == posing::Button::Primary)
    {
        return false;
    }
    ses.eaten[hand][i] = true;
    switch (b)
    {
        case posing::Button::StickClick:
            haptics::pulse(hand, 0.03f, 0.5f);
            cycleGrabSet(); // (either stick's click: Grab: Everything / Weapons / Limbs)
            break;
        case posing::Button::Grip:
            if (ses.hoverButton[hand] == BtnHandle && ses.panelHand < 0)
            {
                // (the handle bar: the panel moves with this hand, where it is let go it stays)
                ses.panelHand = hand;
                ses.panelRel  = compose(inverse(controller(hands::current(), hand)), panelFrame());
                haptics::pulse(hand, 0.03f, 0.6f);
            }
            else if (ses.grab.part < 0 && ses.hoverButton[hand] < 0 && bones::grip(hand, true))
            {
                haptics::pulse(hand, 0.03f, 0.6f); // (a bone page: the bone at the hand, or the scrub bar)
            }
            else if (ses.grab.part < 0 && ses.hover[hand] >= 0)
            {
                grab(hand, ses.hover[hand]);
            }
            else if (ses.grab.part < 0)
            {
                ses.scrubHand = hand; // (on nothing: Live paused, the sticks scrub while it is held)
            }
            break;
        case posing::Button::Trigger:
            if (ses.hoverButton[hand] >= 0)
            {
                haptics::pulse(hand, 0.03f, 0.5f);
                press(ses.hoverButton[hand]);
            }
            else if (bones::trigger(hand, true))
            {
                haptics::pulse(hand, 0.02f, 0.4f); // (a bone page: the bone pointed at selected, or the brush)
            }
            break;
        case posing::Button::Secondary:
            undo();
            break;
        case posing::Button::Menu:
            finish(true);
            break;
        default:
            break;
    }
    return true;
}

void frame()
{
    if (!ses.active)
    {
        return;
    }
    // Leaving with the map, the game, the headset, the menu opened (the changes kept).
    if (ses.world != worldGeneration() || cls.state != ca_connected || !vrActive() || key_dest == key_menu)
    {
        ses.returnPage = -1;
        finish(true);
        return;
    }
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return;
    }
    // (the nearest noted, complete: the relink's last pass)
    if (ses.havePending && ses.noteFrame >= host_framecount - 1)
    {
        ses.subject      = ses.pending;
        ses.haveSubject  = true;
        ses.subjectFrame = ses.noteFrame;
    }
    const float m2u = units::metresToUnits();
    if (ses.panelHand >= 0)
    {
        setPanel(compose(controller(s, ses.panelHand), ses.panelRel)); // (held by its handle)
        ses.panelHead = s.head;
    }
    else if (glm::length(s.head - ses.panelHead) > PANEL_FOLLOW * m2u && ses.hoverButton[HAND_OFF] < 0 &&
             ses.hoverButton[HAND_MAIN] < 0)
    {
        placePanel(s); // (walking off: it comes along, where it was put from the head)
    }
    // Live paused: the sticks walk, but scrub while a grip is held on nothing or a hand is at the panel.
    poselive::holdScrub(ses.scrubHand >= 0 || ses.hoverButton[HAND_OFF] >= 0 || ses.hoverButton[HAND_MAIN] >= 0);
    if (ses.liveWanted && current() && !poselive::on())
    {
        ses.liveWanted = false;
        toggleLive();
    }
    poselive::frame();
    dragFrame(s);
    hoverFrame(s);
    if (const Note* n = current())
    {
        drawParts(*n);
    }
    pages::frame();
    drawPanel();
}

void adjust(int ent, agarms::Targets& t)
{
    const Grab& g = ses.grab;
    if (!active() || g.part < 0 || g.ent != ent)
    {
        return;
    }
    if (g.part == PWeaponR || g.part == PWeaponL)
    {
        t.weapon[g.part == PWeaponR ? 0 : 1] = g.weaponNow; // (the weapon where the controller holds it)
    }
}

void note(const Note& n)
{
    if (!active() || poselive::warming())
    {
        return;
    }
    if (compare::isGrid(n.ent))
    {
        compare::note(n); // (the Compare grid's humanoids: never the subject)
        return;
    }
    if (n.ent == ses.grab.ent && ses.grab.part >= 0)
    {
        ses.locked      = n;
        ses.lockedFrame = host_framecount;
    }
    if (ses.noteFrame != host_framecount)
    {
        ses.noteFrame   = host_framecount;
        ses.pendingDist = 1e30f;
        ses.havePending = false;
    }
    const hands::State& s = hands::current();
    const bool  liveOne   = poselive::on() && n.ent == poselive::subject(); // (Live: its subject, wherever you are)
    const float d         = liveOne ? -1.f : glm::length(n.space.origin - s.head);
    if ((liveOne || d <= vr_posestudio_reach.value * units::metresToUnits()) && d < ses.pendingDist)
    {
        ses.pendingDist = d;
        ses.pending     = n;
        ses.havePending = true;
    }
}

bool partPoint(int hand, int index, const glm::vec3& offset, glm::vec3& out)
{
    if (!active() || hand < 0 || hand >= HAND_COUNT)
    {
        return false;
    }
    // (the mock moves the drawn hand by the way to the point: its push out of the body added, the controller lands on it)
    const hands::State& s    = hands::current();
    const glm::vec3     push = s.pos[hand] - grabber(s, hand);
    if (index == grabStartPart)
    {
        if (ses.grab.part < 0)
        {
            return false;
        }
        out = ses.grab.startPos + offset + push;
        return true;
    }
    const Note* n = current();
    if (!n || index < 0 || index >= PCount || !shown(*n, index))
    {
        return false;
    }
    out = partGrabPoint(*n, index) + offset + push;
    return true;
}

glm::quat torsoRotation(const glm::vec3& t)
{
    return torsoQuat(t);
}

bool buttonPoint(int index, glm::vec3& out)
{
    if (!active() || index < 0 || index >= BtnCount || !buttonShown(index))
    {
        return false;
    }
    out = buttonAt(index);
    return true;
}

} // namespace qvr::posestudio
