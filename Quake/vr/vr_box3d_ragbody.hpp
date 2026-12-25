// vr_box3d_ragbody.hpp -- a player's body against a living ragdoll's (the server's side of vr_ragbody.hpp).

#pragma once

namespace qvr::ragbody
{
struct Shape;
}

namespace box3d
{

// Edict `num`'s living ragdoll as it stands in a player's way (after the last step); null: none.
[[nodiscard]] const qvr::ragbody::Shape* ragBodyShape(int num);
// Whether player `player` (1..) meets it: alive, not in his own hands, not just thrown by them, he not sliding.
[[nodiscard]] bool ragBodyMeets(int player, int num);

} // namespace box3d
