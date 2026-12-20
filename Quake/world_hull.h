#pragma once
#include "cvar_type.h"
struct qmodel_s;
extern cvar_t sv_fte_hulltrace;
void SV_CompareHulls (struct qmodel_s *world);
byte *SV_FatPVS (vec3_t org, struct qmodel_s *worldmodel);
