#pragma once
#include "Zancle/String/String.hpp"
#include "Zancle/Container/Vector.hpp"
namespace qvr::prepare
{
struct Precached
{
    int models{0}; // models precached (not the map's already)
    int limbs{0};  // limb models precached
};
bool      hullKey(char (&key)[24]);
Precached precache(const za::Vector<za::String>& names, bool all);
} // namespace qvr::prepare
