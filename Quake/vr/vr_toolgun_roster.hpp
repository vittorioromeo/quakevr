#pragma once
#include "Zancle/Container/InPlaceVector.hpp"
namespace qvr::toolgun::local
{
constexpr int   armedMaxKinds   = 8;
constexpr int   armedMaxWeapons = 96;
constexpr int   armedMaxInfect  = 16;
constexpr int   armedCodeTop    = 128;  // the "weapon" keys asked: 1..127 (QC VR_AG_Decode's codes; 120 the last now)
constexpr float armedLift       = 24.f; // (the armed entries' lift: a monster's)

struct ArmedKind
{
    char name[32]{};
    char spawn[48]{}; // its spawn function (monster_vr_grunt)
    char model[64]{}; // its gunless model
    int  frame{0};    // its stand frame (the ghost's)
};

struct ArmedWeapon
{
    int  code{0};
    int  fits[armedMaxKinds]{}; // QC VR_AM_UiWeapon's for each kind: 0 not; 1 + 2 one-handed + 4 * its class
    char name[40]{};
};

struct ArmedRoster
{
    bool                                            valid{false};
    int                                             generation{0}; // counts the rebuilds (the panel's lists follow)
    int                                             kindCount{0};
    ArmedKind                                       kinds[armedMaxKinds];
    za::InPlaceVector<ArmedWeapon, armedMaxWeapons> weapons; // by class (melee first), then code
    int                                             infectCount{0};
    char                                            infect[armedMaxInfect][24]{}; // QC's VR_INFECT_ROWS' names
};


// A single published snapshot of the map's menu. Only the server VM
// and the receiver of a complete remote snapshot may replace it.
const ArmedRoster& roster();
void               publishRoster(const ArmedRoster& src);
void               armedDefaults();
} // namespace qvr::toolgun::local
