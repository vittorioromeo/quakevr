#pragma once
#include "Zancle/Base/IntTypes.hpp"
namespace qvr::hot
{
enum class Kind : za::U8
{
    None,  // not hot
    Flame, // a flame model or sprite, a fireball, a lava ball
    Spray, // the flamethrower's flames
    Torch, // a taken wall torch, alight
    Flare, // a flare gun's flare
    Nail,  // a lava nail
};

// The kind of a model by its file's name (the part after the last '/': id's, MG1's owned/mg1/progs/..., AD's);
// None: not hot.
[[nodiscard]] Kind        kindOf(const char* modelName);
[[nodiscard]] const char* kindName(Kind k);

} // namespace qvr::hot
