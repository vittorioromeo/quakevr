#pragma once
#include "q_types.h"
void SaveQueue_Init (void (*writeSnapshot)(void), void (*idle)(void));
void SaveQueue_Submit (void);
qboolean SaveQueue_Shutdown (void);
