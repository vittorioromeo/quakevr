#pragma once
#include "q_limits.h"

#ifdef __cplusplus
extern "C"
{
#endif
    // Returns name, or the path to its current relit copy in the caller's storage.
    const char* VR_ModelFile(const char* name, char path[MAX_QPATH * 2]);
#ifdef __cplusplus
}
#endif
