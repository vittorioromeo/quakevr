#pragma once

namespace qvr::climb
{
// Shared choice order for the server precache, voice processing and menu previews.
inline constexpr const char* mantleGrunts[] = {
    // (the menus' gruntChoices: the same order)
    "player/plyrjmp8.wav",         // 0 the jump's grunt
    "player/land2.wav",            // 1 a hard landing's "oof" (the default)
    "vr/derived/plyrjmp8_low.wav", // 2 the jump's, deeper and longer
    "vr/derived/land2_low.wav",    // 3 a hard landing's, deeper
    "player/pain2.wav",            // 4 a short low pain grunt
};

[[nodiscard]] const char* gruntSample(float choice);
} // namespace qvr::climb
