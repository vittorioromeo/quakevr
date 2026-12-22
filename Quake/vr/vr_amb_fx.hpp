// vr_amb_fx.hpp -- ambient life (ambfx, 2026-12-05): embers rising off lava, flames and burning bodies; steam puffing
// out of grates and vents and wisping off slime; drops falling from damp ceilings and ceilings over water, splashing
// where they land (a ripple on a liquid) with a quiet drip heard. All client side and cosmetic.
//
// Where: at a map's load (prepare, a prewarm step) the world's faces are scanned once (a few ms): lava tops (embers),
// floors with grate/vent textures and slime tops (steam), ceilings with damp textures or over water/slime (drips, one
// trace down each: where the drop lands, into what). Each kind's points sit on a world-aligned jittered grid hashed
// from the map's name, the kind, the face's plane and the cell, so every machine (every MP client) gets the same
// sources with no network traffic (vr_amb_fx_test checks the hash). The sources are bucketed in 256-unit cells; each
// frame only the cells round the view within the effect's distance are visited. Flames (the torches' flame models,
// static or not) and burning bodies (vr_smoulder.cpp) are read from the entities each frame.
//
// What: Quake VR's own particles (vr_particles.cpp: one draw for them all, soft against the scene, multiview and GLES
// safe): embers are tiny additive sparks, steam lit soft smoke, drops lit falling drops. Each effect has its row,
// Off/Low/Medium/High (vr_amb_embers, vr_amb_steam, vr_amb_drips: Options > Display and Graphics > Ambient): a level
// keeps a share of the sources (by each one's hash: Low's are Medium's too), scales their rates and distance. Fine
// tunables: Debug > Tunables > Graphics > Ambient. Tools and stats: Debug > Ambient.
#pragma once

#include <glm/vec3.hpp>

namespace qvr
{
class SeatCtx;
class WorldStep;
} // namespace qvr

namespace qvr::ambfx
{
// Once at startup: the commands (vr_amb_info, vr_amb_goto, vr_amb_fx_test).
void init();
// A map's load (VR_NewMap's prewarm): the sources scanned from the world's faces, the drip sounds loaded.
void prepare();
// Once a frame (the view's effects; `ctx`: the pass's seat): the particles due round every local player, the drops landing.
void frame(const WorldStep& step, const SeatCtx& ctx);
// vr_amb_fx_test's steps (VR_Frame).
void                      testFrame();
[[nodiscard]] const char* embersLine();
[[nodiscard]] const char* steamLine();
[[nodiscard]] const char* dripsLine();
[[nodiscard]] const char* scanLine();
} // namespace qvr::ambfx
