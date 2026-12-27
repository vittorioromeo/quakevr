// vr_achievements.hpp -- the Steam version of Quake's achievements and playtime while Quake VR runs (GitHub issue 94).
//
// The server's game code awards them where id's own does (Quake/game/vr_achieve.cpp: svc_achievement); this side lists
// what came in this session (the vr_achievements command) and passes it to Steam.
//
// Steam counts them for the player's account and they can't be taken back, so Steam is contacted (steam.c, Steam_Init:
// its library loaded from the player's own Quake) only when all of this holds, and otherwise the list is all there is:
//   - the Quake folder in use is Steam's own copy (or its rerelease folder), however it was found;
//   - a player sits at this run: no -nosteamapi, no test, script or background copy (startmode::automatedRun), no mock
//     headset (chosen later: Steam is let go for the rest of the run), no Android, no dedicated server.
// Nor is one sent from a test scene or a motion take's playback. Whatever fails, the game only plays without them.
#pragma once

namespace qvr::achievements
{

void registerCommands();

// The start's last command (VR_StartGame_f): every config has run (they may choose the mock), no VR runtime has
// started. Steam contacted, or not, once a run.
void start();

// Once a frame: the mock headset chosen since lets Steam go.
void frame();

} // namespace qvr::achievements
