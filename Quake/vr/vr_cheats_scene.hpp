#pragma once
namespace qvr::cheats
{
// What vr_scene_clean takes: the server's parts (QC VR_SCENE_*, vr_cheats.qc), then the client's.
enum : int
{
    Gibs        = 1,
    Corpses     = 2,
    Props       = 4,
    Fires       = 8,
    ServerParts = Gibs | Corpses | Props | Fires,
    Decals      = 16,
    Wounds      = 32,
    Effects     = 64,
    All         = 127
};

struct Status
{
    bool god{}, noclip{}, notarget{}, fly{};
};
Status hostedStatus(int seat);
void   clientParts(int bits, bool clear);
} // namespace qvr::cheats
