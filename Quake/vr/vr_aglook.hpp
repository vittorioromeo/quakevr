// vr_aglook.hpp -- where an armed humanoid's head looks (ROUND29.md "agpose"): the server's, as it sent its last pose
// (vr_builtins_held.inc PF_agposesend). Read by the views of the machine the game runs on (bodyview::local): not in the
// pose's message, whose format stays the released one's (QVR_NET_VERSION). A joined player's humanoids have none.

#pragma once

namespace qvr::aglook
{

// `ent`'s look: degrees to its left of its body's front, degrees up. False: none now (its frames').
[[nodiscard]] bool of(int ent, float& yaw, float& pitch);

} // namespace qvr::aglook
