#pragma once
#include "cvar_type.h"

// The host's game setup, also used by the local menu and HUD.
#ifdef __cplusplus
extern "C"
{
#endif
    extern cvar_t teamplay;
    extern cvar_t skill;
    extern cvar_t deathmatch;
    extern cvar_t coop;
    extern cvar_t fraglimit;
    extern cvar_t timelimit;
#ifdef __cplusplus
}
#endif
