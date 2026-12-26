// Numbers that C and the shaders share: shader_move.py --check compares them.
#pragma once
#define MAX_DLIGHTS 64 // Quake/client.h
#define MAX_LIGHTSTYLES 64 // Quake/q_limits.h
#define LIGHT_TILES_X 32 // Quake/glquake.h
#define LIGHT_TILES_Y 16 // Quake/glquake.h
#define LIGHT_TILES_Z 32 // Quake/glquake.h
#define MAX_BMODEL_INSTANCES 1024 // Quake/glquake.h
#define QVR_WORLD_LIT_SPHERES 16 // Quake/glquake.h
#define QVR_MARK_STILL 0x7fffffffu // Quake/glquake.h
#define WORLDSHADER_SOLID 0 // Quake/glquake.h
#define WORLDSHADER_ALPHATEST 1 // Quake/glquake.h
#define WORLDSHADER_WATER 2 // Quake/glquake.h
#define ALIASSHADER_DITHER 1 // Quake/glquake.h
#define ALIASSHADER_NOPERSP 2 // Quake/glquake.h
#define LINEAR_SPACE_OIT 0 // Quake/gl_shaders.h
#define SHOW_ACTIVE_LIGHT_CLUSTERS 0 // Quake/gl_shaders.h
#define SHOW_WORLD_NORMALS 0 // Quake/gl_shaders.h
#define MOSS_MAX_PUSHERS 24 // Quake/gl_shaders.h
#define MOSS_MAX_DLIGHTS 8 // Quake/gl_shaders.h
#define QVR_RETRO_LUT_UNIT_WORLD 10 // Quake/vr/vr_retro.h
#define QVR_RETRO_LUT_UNIT_ALIAS 3 // Quake/vr/vr_retro.h
#define QVR_RETRO_LUT_UNIT_GFX 2 // Quake/vr/vr_retro.h
#define QVR_RETRO_LUT_UNIT_SPRITE 3 // Quake/vr/vr_retro.h
