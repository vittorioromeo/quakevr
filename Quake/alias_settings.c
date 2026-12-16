// Shared alias interpolation settings used by the renderer and authoritative pose sampling.
#include "vr/vr_model_lerp.h"
cvar_t	r_lerpmodels = {"r_lerpmodels", "3", CVAR_ARCHIVE}; // QVR: 3 (Smooth, vr/vr_animsmooth.cpp) by default (approved 2026-10-25; configVersion 204 moves configs at 1)
cvar_t	r_lerpmove = {"r_lerpmove", "1", CVAR_ARCHIVE};

// Shared Quake alias model directions for simulation, mesh processing and drawing.
#include "q_types.h"
#include "gl_model.h"

const float	r_avertexnormals[NUMVERTEXNORMALS][3] = {
#include "anorms.h"
};
