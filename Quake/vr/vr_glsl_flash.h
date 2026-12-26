// vr_glsl_flash.h -- lightning in the shaders (vr_lightning.hpp): the frame data's Flash and Bolt. All of it behind
// Flash[1].w (the sky) and Flash[0].w (the ground), 0 but for the moments of a strike.
#pragma once

#define QVR_BOLT_MAIN     16   // a bolt's pieces from the cloud to the ground
#define QVR_BOLT_BRANCHES 3    // ... its branches,
#define QVR_BOLT_BRANCH   5    // ... and the pieces of each
#define QVR_BOLT_SEGMENTS 31   // together
#define QVR_FLASH_TOP     0.8f // the most light a flash brings anything to (0.5: Quake's full light)

// The sky's colour `c` the way `d` (a unit vector, the world's): its clouds lit, most round the strike (light added to
// what is neither dark nor bright: the moon and the stars shine no more than they did), and the bolt on it, in squares
// as coarse as the sky's own texels. After FRAMEDATA_BUFFER.
#define QVR_FLASH_SKY_GLSL "" // Quake/shaders/sky/flash.glsl

// How much of the flash falls on p from the sky (after QVR_RAINMAP_GLSL; desktop GL's): 0 or 1 by the rain's cell there.
// And a liquid's answer to it: its colour brighter, the sky's flash on it at flat angles, the strike's own way of glints.
#define QVR_FLASH_OPEN_GLSL   "" // Quake/shaders/ambient/flash_open.glsl
#define QVR_FLASH_LIQUID_GLSL "" // Quake/shaders/world/flash_liquid.glsl

// The world's light (its fragment shader, after every other light, before the doubling): the clouds' from all over, more on
// what faces the strike; where the rain's map says the sky is open, thinning out at a roof's edge as the wet ground does.
#define QVR_WORLD_FS_FLASH "" // in the files of the texts that name it
// ... and the translucent liquids' through the world's shader, after their look.
#define QVR_WORLD_FS_FLASH_LIQUID "" // in the files of the texts that name it

// A plant's light (the grass's and the moss's vertex shaders) under the open sky at `where`.
#define QVR_FLASH_PLANT(where) "" // Quake/shaders/ambient/flash_plant.glsl

// What a liquid's own shader needs of it.
#define QVR_FLASH_LIQUID_FUNCTIONS "" // in the files of the texts that name it
