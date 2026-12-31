// vr_bench.hpp -- the benchmark recorder (docs/vr-port/BENCHMARKS.md).
//
// vr_bench_begin <name> [frames | <seconds>s] records every frame from the next one on: its period (start to the next
// start), the host frame and the CPU's work in it (less the runtime's and the swap's waits), each always-on profiler
// phase's CPU time (vr_profile.hpp's Phase), each GPU phase's time as it is read back (the eyes, the shadow maps, the
// world, the models, the particles, the decals...) and each pass's by its name ("gpu_phase_ms" has both; "gpu_pass_ms"
// the passes and the named work outside them alone, which don't overlap: their sum and "between passes" are the
// frame's, "gpu_span_ms", in which the wait for the display and measured queue gaps are excluded), the frame's traces,
// draw calls and alias models, and the main thread's heap events; and every 16th frame what there is (edicts, monsters
// alive, Box3D bodies awake, particles, decals, lights). vr_bench_end (or the frame count, or the seconds, reached)
// writes it all to <gamedir>/profile/bench/<name>.json: means, medians, 95th and 99th percentiles, worst frames, hitch
// counts, the graphics settings and the counts at the start and end (scripts check the set-up was the same from run to
// run), and prints one "vr_bench: ..." line. vr_bench_seed <n> restarts the C library's random numbers (QuakeC's
// random()) before a scenario's set-up, as motion playback does. Recording costs a few stores a frame; nothing else
// changes. vr_bench_mark <label> splits the window at the next frame: the JSON's "marks" give each part's worst and
// mean frame (a scenario's events: the first cut of each monster, a crowd's blow). A map's load ending inside the
// window adds its stages and work (vr_startup_times' breakdown) and the worst frame of the second after it to the
// JSON's "loads".

#pragma once

#include "vr_profile.hpp"

#include "Zancle/Base/IntTypes.hpp"

namespace qvr::profile
{
struct GpuTimes; // vr_profile_view.hpp
}

namespace qvr::bench
{
const char* captureMapName();

// Recording (cheap: the profiler's hooks test it).
extern bool recording;

// vr_profile.cpp: a frame ended. Its period, its host frame and its work (ms), and each phase's CPU time (ns).
void frame(double periodMs, double hostMs, double busyMs, const za::I64 (&phaseNs)[profile::PhaseCount]);
// vr_main.cpp: this frame's pose sampled (the runtime's frame begun); vr_stereo.cpp: its frame submitted (xrEndFrame;
// on a headset of its own: given to the recording thread): the time between, the latency's proxy ("pose_to_submit_ms").
void poseSampled();
void submitted();
// vr_profile.cpp: a frame's GPU phases read back (ms; 0 for a phase it did not time).
void gpuFrame(const profile::GpuTimes& times);

// Connect benchmark capture and loading UI before the first startup mark.
void attachLoadView();

void registerCommands();

} // namespace qvr::bench
