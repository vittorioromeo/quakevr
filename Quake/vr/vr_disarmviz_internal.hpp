#pragma once
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
namespace qvr::disarmviz
{
// The QC's kinds (vr_disarmviz.qc VR_DV_*: keep in step).
enum DisarmvizKind : int
{
    // (The volumes: hulls of what is drawn, vr_disarmhull.hpp; radius: the units each is grown by. A hand's: num the
    // humanoid, a.x its side.)
    WeaponHit  = 1, // the held weapon's strike volume (vr_agrunt_vol_strike), and its line a..b (the parry's)
    WeaponShot = 2, // ... its shot volume (vr_agrunt_vol_shot_weapon)
    WeaponNear = 3, // ... a near miss's (half counts: vr_agrunt_shotdisarm_near more)
    HandShot   = 4, // the hand holding it and its forearm: their shot volume (vr_agrunt_vol_shot_hand)
    HandNear   = 5, // ... a near miss's
    GripBlow   = 6, // the weapon's body blow volume (VR_AG_Hit: vr_agrunt_vol_blow)
    LimbBlow   = 7, // ... the hand's
    RagPart    = 8, // the ragdoll limb the weapon rides (num: the humanoid; radius: the part)
    PlayerStrike = 9, // a player's hand: the line a strike on the weapon is measured from (its hand to its weapon's muzzle)
    PlayerSweep = 10, // ... its blow's line, the parry's sweep (grip to far end)
    Tug         = 11, // a tug over the weapon: a the hand, b the grip, radius its progress (0..1)
    DirYours    = 12, // the directional parry (QC vr_dirparry.qc): your weapon's parry line (radius 1: it parried)
    DirBlade    = 13, // ... its blade's line where they met
    DirWay      = 14, // ... its blade's way there
    HandHit     = 20, // the hand holding it: its strike volume (vr_agrunt_vol_strike)
    // (bots4) A player's held weapon (a bot's, a human's; num the player): capsules a..b grown by radius.
    PlayerGrab  = 21, // another player's grab (VR_PDG_Gap: its line, vr_player_disarm_reach)
    PlayerSpot  = 22, // ... a hotspot of it (a = b)
    PlayerShotW = 23, // a shot on it (VR_PD_Meet: its line)
    PlayerShotH = 24, // ... on the hand holding it (a = b)
};

// (bots4) The game code's radii round a weapon's line and a hand (plain numbers in Quake/game/vr_armedgrunt_shot.cpp:
// keep in step), for a client's rebuild of another player's shot volumes.
constexpr float shotWeaponRadius = 3.f;
constexpr float shotHandRadius   = 3.5f;

// The notes' kinds (debugdisarmnote): 0 a state; the hits.
constexpr za::Array<const char*, 7> noteNames{"state", "parry", "disarm", "body blow", "shot", "blocked", "tug"};
constexpr int                       tugNote = 6;

struct Shape
{
    int       num{0};
    int       kind{0};
    glm::vec3 a{0.f}, b{0.f};
    float     radius{0.f};
};

struct Label
{
    int       num{0};
    glm::vec3 at{0.f};
    char      text[512]{}; // (a tug's readout: several lines)
};

// A tug's verdict and its last readout (debugdisarmnote 6), kept tugShown s over where it ended.
struct Verdict
{
    glm::vec3 at{0.f};
    char      text[640]{};
    double    time{-1.0};
};

struct Hover
{
    int       weapon{0};                  // the nearest weapon measured (0: none within a quarter metre)
    float     gap{0.f}, allowed{0.f};     // units
    bool      takes{false}, swept{false}; // a grip takes it now (only by the sweep over its last places)
    glm::vec3 from{0.f}, to{0.f};         // the fist's nearest sphere's middle, its surface's nearest point
};

constexpr int    maxShapes   = 384;
constexpr int    maxLabels   = 32;
constexpr double shownFresh  = 0.25; // s: a frame's shapes older than this are gone (turned off, a map change)
constexpr double hitShown    = 2.0;  // s: the last hit's mark
constexpr double tugShown    = 4.0;  // s: a tug's verdict
constexpr int    maxVerdicts = 4;

struct Viz
{
    double                          time{-1.0}; // the server frame of the QC's shapes and labels
    za::Array<Shape, maxShapes>     shapes{};
    int                             shapeCount{0};
    za::Array<Label, maxLabels>     labels{};
    int                             labelCount{0};
    int                             hitNum{0}, hitWhat{0};
    glm::vec3                       hitAt{0.f};
    char                            hitText[128]{};
    double                          hitTime{-1.0};
    za::Array<Verdict, maxVerdicts> verdicts{};
    int                             nextVerdict{0};
};
struct Fists
{
    za::Vector<glm::vec4> fist[2]; // each hand's fist spheres (world), as the grab tests them
    Hover                 hover[2]{};
    int                   printed[2]{}; // vr_debug_disarm 2: the hover last printed (its weapon, negative: near only)
    double                fistTime{-1.0};
};
const Viz&   world();
const Fists& fistsFor(int seatIndex);
void         weaponHull(int num, float grow, const glm::vec4& colour, float width);
void         handHull(const Shape& s, const glm::vec4& colour, float width);
void         limb(const Shape& s, const glm::vec4& colour, float width);
struct Tools
{
    decltype(world)&      world;
    decltype(fistsFor)&   fistsFor;
    decltype(weaponHull)& weaponHull;
    decltype(handHull)&   handHull;
    decltype(limb)&       limb;
};
} // namespace qvr::disarmviz
