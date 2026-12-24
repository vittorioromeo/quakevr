#pragma once
namespace qvr::wavecatalog
{
constexpr int maxKinds  = 24;
constexpr int maxInfect = 16;
constexpr int armedRows = 7;   // (QC VR_AM_COUNT; 6 the ogre)
constexpr int codeTop   = 128; // the "weapon" keys asked: 1..127 (QC VR_AG_Decode's codes)

// The game's lists: asked of QC once a map. The weapons by each armed row, all of them whatever vr_agknight and
// vr_agdknight say (those are about what a map's knights become; the toolgun's list follows them, a preset names its kind).
struct Catalogue
{
    const void* progs{nullptr};
    char        map[64]{};
    int         kinds{0};
    char        kindName[maxKinds][24]{};
    int         kindRow[maxKinds]{}; // its armed row, -1 a plain monster
    int         infect{0};
    char        infectName[maxInfect][24]{};
    float       ad{-1.f};
    int         fits[armedRows][codeTop]{}; // QC VR_AM_UiWeapon's: 0 not; 1 + 2 one-handed + 4 * its class
    char        codeName[codeTop][40]{};
    int         codes[codeTop]{}; // those any row holds: by class (melee first), then code
    int         codeCount{0};
};


struct Playback
{
    float began;
    int   wave, waves;
};
#ifdef QVR_SERVER_TU
void     refresh(Catalogue& data);
Playback playback();
#endif
} // namespace qvr::wavecatalog
