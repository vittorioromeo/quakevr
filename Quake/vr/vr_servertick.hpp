// vr_servertick.hpp -- the server tick's order and its audit (svthread1; docs/vr-port/SERVER_THREAD.md):
// vr_server_thread 2 runs the frame's last tick after the screen, on the main thread (the threaded order);
// vr_server_thread_check notes where a tick on a worker would race the main thread (vr_server_thread_report). The check
// points are vr_api_runtime.h's VR_SERVER_ACCESS / VR_MAIN_ACCESS (one int tested while off).

#pragma once

namespace qvr::servertick
{

void registerCommands(); // VR_Init: the cvars' callbacks, vr_server_thread_report

} // namespace qvr::servertick
