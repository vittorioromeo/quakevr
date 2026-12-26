// vr_glsl_wet.h -- the wet look on whatever rain can reach (vr_weather.hpp: a map's `wet` and `puddles`; the world's
// fragment shader, gl_shaders.h): any texture of the map, from the rain's height map (vr_rainmap.cpp). Tops get darker
// and glossier, walls less (those the wind blows at more), undersides and what is under a roof not at all. Water
// gathers in the low texels of the texture's own height (its normal map's alpha), so it lies between stones and in
// wood's seams. The map's own lights near you (its flames, its lanterns, the moon) lie on it in long streaks towards
// the eye: a highlight each, stretched along the way one looks. In whole world units, as Quake's texels. Behind AmbientLight.w,
// which is 0 on a map without it. Not in the ES shaders (the Quest): they have neither the block nor the code.
#pragma once

#define QVR_WET_UNIT   19 // (the rain's height map: vr_rainmap.cpp bind)
#define QVR_WET_BLOCK  6
#define QVR_WET_LIGHTS 16 // the most lights mirrored on it (vr_wetlights.hpp)

// The rain's height map and how to read it: the world's, the liquids', the grass's and the moss's shaders.
#define QVR_RAINMAP_GLSL "" // Quake/shaders/ambient/rainmap.glsl

#define QVR_WORLD_FS_WET_FUNCTIONS "" // in the files of the texts that name it

// After the normal map and the specular map, before the baked light's sheen (QVR_WORLD_FS_LIGHT): the texture darker,
// its bumps drowned where water stands, the sheen's lobe (SpecLobe) tighter and stronger, the sky and the lights on it.
#define QVR_WORLD_FS_WET "" // in the files of the texts that name it

// Once every light's sheen is in specular_light: water's grows the flatter one looks over it, so the lights far over the
// ground lie on it in long streaks and what is at one's feet stays dark; it has the light's colour, whatever the
// texture's own shine map says, and levels off at about 0.6 in that colour, so that no light on it goes white.
#define QVR_WORLD_FS_WET_SHEEN "" // in the files of the texts that name it
