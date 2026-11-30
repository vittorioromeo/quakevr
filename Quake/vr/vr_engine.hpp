// vr_engine.hpp -- all of the engine for the C++ VR module: glm, every engine header (quakedef.h) and the engine
// symbols no engine header declares (vr_engine_*.hpp).
//
// An umbrella: a VR file includes the engine headers it uses (each carries its own extern "C") and the vr_engine_*.hpp
// part it needs instead (includes-3, docs/vr-port/BUILD_SPEED.md "Includes"); this one is for the precompiled header
// (vr_pch.hpp). The vr_engine_*.hpp files list what a port to another engine must provide besides the engine headers
// (docs/vr-port/PORTING.md): vr_engine_render (renderer, models, textures), vr_engine_draw (2D drawing, menu),
// vr_engine_console (console, commands, keys, scoreboard), vr_engine_server (physics, world, progs), vr_engine_sound,
// vr_engine_zone (memory statistics).

#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#include "quakedef.h"
#include "Zancle/Base/SizeT.hpp"

#include "vr_engine_console.hpp"
#include "vr_engine_draw.hpp"
#include "vr_engine_render.hpp"
#include "vr_engine_server.hpp"
#include "vr_engine_sound.hpp"
#include "vr_engine_zone.hpp"
