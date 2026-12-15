#pragma once
namespace qvr
{
// The highest reloading mode of any gun: the global vr_reload_mode and the Per-Weapon Reload Overrides
// (vr_reload_mode_<gun>, -1 follows the global). 3 (Immersive) when any gun is loaded by hand.
[[nodiscard]] int reloadModeBest();
} // namespace qvr
