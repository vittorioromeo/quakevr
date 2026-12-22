// GetEdictFieldValueByName of the fields the server asks of every entity every frame ("alpha", "scale", "gravity"):
// their places are known since the progs were loaded (qcvm->extfields), not found by name each time. Defined in
// pr_edict.c. A header of its own: progs.h reaches two thirds of the sources, and three of them ask this.
#pragma once

#include "progs.h"

eval_t *GetEdictAlpha (edict_t *ed);
eval_t *GetEdictScale (edict_t *ed);
eval_t *GetEdictGravity (edict_t *ed);
