#pragma once
#include "q_types.h"
void SaveQueue_Init (void (*writeSnapshot)(void), void (*idle)(void));
void SaveQueue_Submit (const char *path); // (the file the snapshot is for: Host_IsSavingTo)
qboolean SaveQueue_Shutdown (void);
