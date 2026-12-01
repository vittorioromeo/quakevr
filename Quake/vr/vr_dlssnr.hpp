#pragma once

// DLSS 5 Neural Rendering in flat-screen play through a player-installed injector (docs/vr-port/TEMPORAL.md 9c.4 (a),
// 9c.8): Quake VR ships no injector code and no NVIDIA DLL, and never loads or calls them. It finds a player's own
// OptiScaler_DLSSNR next to the exe (its proxy DLL and OptiScaler.ini with a [DlssNr] section; nvngx_dlssnr.dll; RenoDX's
// DLSS 5 add-on and ReShade for the status) and switches it through the ini: vr_flat_dlss_nr mirrors `[DlssNr] Enabled=`
// (read once, written on a change, the rest of the file kept byte for byte, a backup made the first time; it applies at
// the next start). Its strengths and masks stay in its overlay: OptiScaler documents no ini keys for them (9c.5).

namespace qvr::dlssnr
{

// Why the DLSS 5 row can't switch anything (the row dimmed with it; nullptr: an injector was found).
[[nodiscard]] const char* unavailableReason();

// The row's status line: what was found (the injector, its version when readable, loaded or not, nvngx_dlssnr.dll), and
// what stops DLSS 5 here (the card per NVIDIA's RTX 50 rule, Upscaling not DLSS), or that a change waits for a restart.
[[nodiscard]] const char* statusLine();

// vr_flat_dlss_nr's callback, vr_dlss_nr_status, vr_dlss_nr_test (from dlss::registerCommands).
void registerCommands();

} // namespace qvr::dlssnr
