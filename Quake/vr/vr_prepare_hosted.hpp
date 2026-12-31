#pragma once
#include "Zancle/String/String.hpp"
#include "Zancle/Container/Vector.hpp"
namespace qvr::box3d
{
struct GunPiecesCount;
}
namespace qvr::prepare
{
struct Precached
{
    int models{0}; // models precached (not the map's already)
    int limbs{0};  // limb models precached
};
// Installer-only, synchronous barriers. Each result describes the map that just finished loading.
struct CacheJobs
{
    void (&writeAllTrees)();
    void (&finishMap)();
    bool (&finishHulls)(char (&key)[24]);
    void (&prepareGuns)();
    box3d::GunPiecesCount (&gunPiecesCount)();
    Precached (&precache)(const za::Vector<za::String>& names, bool all);
};
#ifdef QVR_SERVER_TU
void registerCacheJobs();
#else
const CacheJobs& jobs();
#endif
#ifndef QVR_CLIENT_TU
void attach(const CacheJobs&);
#endif
} // namespace qvr::prepare
