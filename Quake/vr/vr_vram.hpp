#pragma once

// vr_vram.hpp -- vr_vram_report: what the game holds in the GPU's memory, every image and buffer of the renderer's core
// with the bytes that it takes, grouped by what it is (by the name it was made with: the engine's textures carry
// theirs, the VR module's targets theirs), next to what Windows counts for the process and for every other program on
// the GPU (vrcompositor, Virtual Desktop, browsers...).
//
//   vr_vram_report          the categories, the largest objects, the other programs
//   vr_vram_report diff     also what was made and freed since the last report, by group (a leak: a group that grows)
//   vr_vram_report csv      also every object to quakevr/profile/vram_<date>.csv
//   vr_vram_report all      every group, not just the largest
//
// A one-off, never per frame: Windows' counters take tens of ms.

namespace qvr::vram
{

void report_f();

} // namespace qvr::vram
