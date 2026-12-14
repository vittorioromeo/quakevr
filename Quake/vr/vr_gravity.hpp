// Shared gravity setting for the simulation and local visual effects.
// This header deliberately exposes no server world or movement entry points.
#pragma once
#include "cvar_type.h"

extern "C" cvar_t sv_gravity; // sv_phys.c
