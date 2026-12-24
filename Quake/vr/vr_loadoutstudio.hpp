// vr_loadoutstudio.hpp -- the Loadout Rules window (vr_loadoutstudio; flat screen): an ImGui window over play with a
// tab for each armed humanoid's rules (vr_loadouts.hpp), each in plain words, and what they come to on each skill.
// Nothing is written without Save.
#pragma once

namespace qvr::loadoutstudio
{

void               init();               // vr_loadoutstudio [open|close|toggle|<kind> [rule]|test]
void               frame(bool signedOn); // once a host frame, before the other ImGui tools' (it closes when one opens)
void               shutdown();           // the window closed, the input given back
[[nodiscard]] bool open();

} // namespace qvr::loadoutstudio
