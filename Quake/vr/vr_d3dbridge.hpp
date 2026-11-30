#pragma once

// The D3D11 bridge (docs/vr-port/TEMPORAL.md 9a.2): a Direct3D 11 device on the GL context's NVIDIA GPU, shared with GL
// through WGL_NV_DX_interop2, and a DXGI flip-model swapchain on the game's window. While it runs, the window presents
// through the swapchain: GL draws the frame as always (its window back buffer, never swapped), which is blitted into a
// registered D3D11 texture, copied into the swapchain's back buffer and presented. NVIDIA Reflex needs this (NVAPI's
// sleep mode and markers take the D3D device that presents: vr_reflex.cpp); DLSS will take its D3D11 device too.
// Windows only; elsewhere it never starts. Once started it runs to the end of the session (a window that had a flip
// swapchain is not handed back to GL's own present).

namespace qvr::d3dbridge
{

// The cheap checks, without starting anything (GL context current): nullptr when the bridge can run as far as they go,
// else the reason: not an NVIDIA graphics card, no WGL_NV_DX_interop2 (vr_nvidia_force_unavailable 1, 2 force these).
[[nodiscard]] const char* probe();

// Starts the bridge on the window (GL context current, the main thread); false when it can't (failure() says why).
[[nodiscard]] bool start();
[[nodiscard]] bool running();
[[nodiscard]] const char* failure(); // the last start's or present's failure (nullptr: none)

// The bridge's ID3D11Device (nullptr while not running).
[[nodiscard]] void* device();

// The window's GL back buffer copied into the swapchain and presented, `interval` the vsync interval (0: none, tearing
// allowed when the system has it). False when not running or it failed (the caller presents through GL instead).
[[nodiscard]] bool present(int interval);

// The next present compares the D3D image it presents with GL's window back buffer (vr_d3dbridge_check, the tests):
// checked() true once done, differing() the pixels that differ (0: the same image).
void requestCheck();
[[nodiscard]] bool checked();
[[nodiscard]] int differing();

// Presents so far.
[[nodiscard]] unsigned presents();

void registerCommands();

} // namespace qvr::d3dbridge
