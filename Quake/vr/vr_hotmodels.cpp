#include "vr_hotmodels.hpp"
#include "q_types.h"
#include "common.h"
namespace qvr::hot
{
namespace
{
// The hot models by their file's name (id's, MG1's owned/mg1/progs/..., AD's): one table, the users' only list.
struct HotModel
{
    const char* file;
    Kind        kind;
};
constexpr HotModel HOT_MODELS[] = {
    {"flame.mdl", Kind::Flame},          // id's torches and braziers
    {"flame2.mdl", Kind::Flame},         // id's big flames; burning bodies and crates (vr_burning.cpp)
    {"flame3.mdl", Kind::Flame},         // MG1's
    {"vrtorch_fire.mdl", Kind::Flame},   // a wall torch's flame as drawn (on its wall: off the floor)
    {"misc_flame_big.mdl", Kind::Flame}, // AD's
    {"s_flametiny.spr", Kind::Flame},    // AD's flames (its hazards, the pyro's)
    {"s_flamesml.spr", Kind::Flame},
    {"s_flamemed.spr", Kind::Flame},
    {"fireball.mdl", Kind::Flame},
    {"lavaball.mdl", Kind::Flame},
    {"proj_balllava.mdl", Kind::Flame},
    {"s_burst_flame.spr", Kind::Spray}, // the flamethrower's (QC VR_ADGun_StreamFire)
    {"s_burst_flamedp.spr", Kind::Spray},
    {"vrtorch.mdl", Kind::Torch}, // a taken torch's stick: frames 1..16 alight (17: on its wall)
    {"vr_flare.mdl", Kind::Flare},
    {"lspike.mdl", Kind::Nail}, // a lava nail
};

[[nodiscard]] const char* fileOf(const char* name)
{
    const char* slash = Q_strrchr(name, '/');
    return slash ? slash + 1 : name;
}

} // namespace
Kind kindOf(const char* modelName)
{
    if (!modelName)
    {
        return Kind::None;
    }
    const char* file = fileOf(modelName);
    for (const HotModel& h : HOT_MODELS)
    {
        if (!q_strcasecmp(file, h.file))
        {
            return h.kind;
        }
    }
    return Kind::None;
}

const char* kindName(const Kind k)
{
    switch (k)
    {
        case Kind::Flame:
            return "flame";
        case Kind::Spray:
            return "flamethrower";
        case Kind::Torch:
            return "torch";
        case Kind::Flare:
            return "flare";
        case Kind::Nail:
            return "lava nail";
        default:
            return "none";
    }
}

} // namespace qvr::hot
