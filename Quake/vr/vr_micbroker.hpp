// vr_micbroker.hpp -- serializes SDL audio capture device open/close across vr_voicechat and vr_voicenotes.
// Guarantees COM initialization on worker threads and prevents concurrent WASAPI/ALSA open/close races.
// The one place that opens a microphone: none with -nomic (the harness).
// refused(): so asked for; before anything that comes before the opening (Android's question to the player).

#pragma once

#include "q_sdl.h"

namespace qvr::micbroker
{

[[nodiscard]] bool refused();
[[nodiscard]] SDL_AudioDeviceID openCapture(const char* device, const SDL_AudioSpec* want, SDL_AudioSpec* have, int allowedChanges);
void closeCapture(SDL_AudioDeviceID id);

} // namespace qvr::micbroker
