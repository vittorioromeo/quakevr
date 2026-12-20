#pragma once
namespace qvr::toolgun::local
{
constexpr float wallStandoff = 10.f;
// A crucified zombie's origin: on its wall's face (id's QUAKED note: its box 12 units back into the wall).
constexpr float crucifiedWallOff = 0.f;

// ---------------------------------------------------------------------------------------------------------------------
// The spawn list (the panel's Spawn grid): what is made, how it looks as a ghost, how high above the floor
// its origin stands (the box's bottom below it), and a float field set before its spawn function.

struct Spawnable
{
    const char* section{};
    const char* label{};
    const char* classname{};
    const char* model{};
    float       lift{};
    const char* key{};
    float       value{};
    int         skin{};
    bool        setModel{};       // the model is given to its spawn function (a rock's, a brick's)
    bool        adOnly{false};    // AD support
    bool        rulesOnly{false}; // AD support
    int         debugChoice{-1};  // AD support
    bool        wall{false};      // hung on the wall it is aimed at, facing out of it (a wall torch: ghostPoint)
    int needs{0}; // 1: made only while its model is there (an expansion's); 2: AD's (its lights): while AD's data is
                  // mounted, in any game;
                  // 3: only in Dawn of the Machine's campaign (its upgrades: vr_toolgun_packs.inc)
    const char* probe{nullptr};   // the file `needs` 1 looks for (nullptr: the model)
    const char* pack{nullptr};    // the pack's group on the panel, from a fresh page (nullptr: id's and Quake VR's own)
    int         frame{0};         // the ghost's frame (a placed corpse's)
    float       weaponFlags{0.f}; // func_weapon_grabbable's "weaponflags" (AD support: an AD melee weapon's kind)
    float       wallOff{wallStandoff}; // `wall`: its origin this far out from the wall (a crucified zombie's on it: 0)
    bool twoPoint{false}; // (tworope) a rope or a pole strung between two points shot in turn (vr_toolgun_tworope.inc)
};

extern const Spawnable spawnables[];
extern const int       spawnableTotal;
} // namespace qvr::toolgun::local
