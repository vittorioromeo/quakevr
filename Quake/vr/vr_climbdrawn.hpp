// vr_climbdrawn.hpp -- vr_climb_debug_drawn: how deep the drawn hands, what they hold and their forearms are in the
// level while they hold a ledge and a moment after (his VR notes vrmantle 2026-12-12 23:27 and 23:28: Automatic
// Mantling's hands and weapons "very easily penetrate the geometry"). 1: one "climbdrawn:" line a hand once its climb
// is over (the deepest of each, the drawn hand's largest step in a frame against its controller, when it was back at
// its own place); 2: a "climbdrawnframe:" line a frame as well; 3: as 1 with
// the hands drawn as before (not rested on the top: vr_climb.cpp restStep off), the log's "before". Debug > Logs;
// Misc/quakevr/climb/mantledrawn_test.sh. docs/vr-port/archive/ROUND28.md, "vrfeel2".

#pragma once

namespace qvr::climbdrawn
{
void frame(); // once a client frame, after the view's hands are placed
} // namespace qvr::climbdrawn
