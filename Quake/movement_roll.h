// Shared movement math. Only camera roll uses the local seat's comfort preferences.
#pragma once
#include "mathlib.h"

float Movement_Roll (vec3_t angles, vec3_t velocity, float angle, float speed);
