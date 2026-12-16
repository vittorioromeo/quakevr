#pragma once
namespace qvr::twohand
{
// Weapons held anywhere (vr_weapon_grab_anywhere; archive/ROUND21.md, "Weapons held anywhere"): the empty hand gripping
// the other hand's weapon away from its handle and hotspots holds it there, as a prop is held. On a weapon held by its
// handle it steers the aim as a foregrip, supports it only, or holds it rigidly with the other hand
// (vr_weapon_anygrip_mode, the weapon's Other Hand Anywhere); on one carried off its handle (the hand-off, a hotspot, a
// free grip) both hands hold it as a prop held in both (carry2h's solve). Letting go of the holding (or carrying) hand
// leaves it carried by the other, where it holds it (the hand-off, QC VRTryHandOff with weaponanygrip 2).
enum FreeMode : int
{
    FREE_FOREGRIP = 0, // the aim from the holding hand through where the other hand holds it
    FREE_SUPPORT  = 1, // the aim stays the holding hand's
    FREE_RIGID    = 2, // both hands hold it rigidly (the weapon turns as a prop held in both)
    // A pole grip (a weapon's own Other Hand Anywhere only, dwellwpn2: Dwell's Crystal Lance; any long weapon may use
    // it): a foregrip that slides along the weapon's long axis (its Two-Handed Pitch/Yaw line through where it took
    // hold, between its butt, Blade Near behind the hand, and its tip), the aim from the holding hand through it
    // wherever the hand is along it, in front of the holding hand or behind it. In VR its hotspots never take the other
    // hand (any place on it is a pole grip); flat play keeps them (its fixed two-handed hold).
    FREE_POLE = 3,
};

[[nodiscard]] bool twoHandsForbidden(int slot);
[[nodiscard]] int  freeModeFor(int slot);
// The weapon of `slot` is a pole weapon (its own Other Hand Anywhere is FREE_POLE: the Crystal Lance held like a
// spear), in any mode of play: flat play poses it as a spear (vr_flat_pole_*; lancespear).
[[nodiscard]] bool poleWeapon(int slot);
} // namespace qvr::twohand
