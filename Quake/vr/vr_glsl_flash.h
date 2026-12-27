// Lightning geometry and brightness for vr_lightning.cpp and its tests. See shaders/sky/flash.glsl.
#pragma once

#define QVR_BOLT_MAIN     16   // a bolt's pieces from the cloud to the ground
#define QVR_BOLT_BRANCHES 3    // ... its branches,
#define QVR_BOLT_BRANCH   5    // ... and the pieces of each
#define QVR_BOLT_SEGMENTS 31   // together
#define QVR_FLASH_TOP     0.8f // the most light a flash brings anything to (0.5: Quake's full light)
