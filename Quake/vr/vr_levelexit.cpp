// vr_levelexit.cpp -- see vr_levelexit.h.

#include "vr_levelexit.h"

#include "vr_progs.hpp"
#include "vr_svstatus.hpp"

#include "q_defs.h"
#include "progs.h"
extern "C"
{
#include "host_local.h"
}

// The single player alone: no one else's game waits for a view.
[[nodiscard]] static const host_local_t* aloneHere()
{
    return qvr::svstatus::local().singlePlayer() ? Host_LocalClient() : nullptr;
}

extern "C" void VR_LevelExitGuard(void)
{
    edict_t* const player = aloneHere() ? qvr::progs::loopbackPlayer(0) : nullptr;
    if (!player)
    {
        return;
    }
    // (until the next level's own player: a death in between would cost what he carries)
    player->v.flags = static_cast<float>(static_cast<int>(player->v.flags) | FL_GODMODE);
}

extern "C" float VR_LevelExitFade(void)
{
    const host_local_t* const local = aloneHere();
    const float               wait  = local ? local->leaveLevel() : 0.f;
    if (wait > 0.f)
    {
        VR_LevelExitGuard();
    }
    return wait;
}

extern "C" void VR_LevelExitButton(void)
{
    if (const host_local_t* const local = aloneHere())
    {
        local->buttonCommand();
    }
}
