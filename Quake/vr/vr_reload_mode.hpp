#pragma once
namespace qvr
{
// The highest reloading mode of any gun: the global vr_reload_mode and the Per-Weapon Reload Overrides
// (vr_reload_mode_<gun>, -1 follows the global). 3 (Immersive) when any gun is loaded by hand.
[[nodiscard]] int reloadModeBest();
// Whether some guns reload and others don't (a gun's own mode Off, or the global one Off and a gun's own not).
[[nodiscard]] bool reloadSomeOff();
} // namespace qvr
