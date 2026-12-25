// vr_framewatch.hpp -- the interactive host frame split into named steps, in every build: where a frame that stood
// still stood still (docs/vr-port/archive/ROUND29.md, "perfopt_c").
//
// The profiler's scopes cover what is known to be dear; what lies between them (Reflex's sleep, the polls at the
// frame's end) had no name, and a stop of seconds there could not be told apart. Each step ends where the next begins,
// so nothing of the frame is left out. A step costs one read of the clock.

#pragma once

namespace qvr::framewatch
{

// The time since the last step ended belongs to `name` (a string literal: known by its address).
void step(const char* name);
void registerCommands(); // vr_frame_steps

} // namespace qvr::framewatch
