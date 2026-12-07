// vr_grassslide_test.hpp -- vr_grass_slide_test [noslide] (grassslide, 2026-12-07; Debug > Grass): flatscreen play
// (-flatscreenmode) in a game you host on a grassy map. From vr_grass_goto's grass sample, the longest grassy lane
// clear for the player (16 ways, at least 320 u); he runs along it and crouches at 96 u (a slide). The bend map is read
// 0.08 s behind him each frame, on his path's line and 11 u either side, while running and while sliding; the lane's
// points before the run (none crushed) and as the slide ends (most of the slid stretch crushed). Then the view turned
// back down the path, a screenshot and "vr_grass_slide_test: N passed, M failed". `noslide`: the same run without the
// crouch (the numbers alone, no slide checks). `old`: vr_grass_slide_width 0 for the run (the slide's crush before
// grassslide: its feet alone; the trail check fails), his value put back as it ends.
// vr_grass_trail_watch [player] [old] (mpslide, 2026-12-07; Debug > Grass): on any client, another player's next slide
// (none named: the nearest; a remote one's from his avatar's slide bit): his path as this client draws him, as the
// slide ends (more than half of it crushed) and a second later (a quarter still bent), then "vr_grass_trail_watch: N passed, M
// failed". `old`: vr_grass_slide_width 0 meanwhile (his feet alone, as before mpslide). mp_test.py mp_slide_grass.

#pragma once

namespace qvr::grass::slidetest
{

void init();  // grass::init
void frame(); // grass::testFrame, once a host frame

} // namespace qvr::grass::slidetest
