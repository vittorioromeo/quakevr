// vr_carvedtext_glsl.h -- the cut letters' shader (vr_carvedtext.cpp), spliced into gl_shaders.h. Macros only.
//
// A letter's square on the surface; CarveField: the distance field, in texels, positive inside the letter (its own, or a
// neighbour's: the outlines of two letters meet). The cut's
// depth follows it (a V: as deep as the nearest edge is far, to a floor; its brink rounded over Cut.z texels). The
// eye's ray is walked down it (Cut.y deep at most) and the hit refined once, so the far wall slides over the near one
// as the head moves. Out: how many times brighter or darker the surface is there (the blend: dst * (rgb + 1 - a)).

#pragma once

// clang-format off

#define CARVEDTEXT_UBO "" // Quake/shaders/ambient/carvedtext.glsl

#define CARVEDTEXT_VERTEX_MAIN "" // in the files of the texts that name it

#define CARVEDTEXT_FRAGMENT_MAIN "" // in the files of the texts that name it
