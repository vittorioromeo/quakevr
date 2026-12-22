// vr_texstudio.hpp -- the Texture Tweaks window (vr_texstudio; vr_texstudio_window.cpp, docs/vr-port/archive/ROUND28.md): a map
// texture's look, destruction, grass and moss set by hand, one texture or a family of them by name.
#pragma once

namespace qvr::texstudio
{

void               init();     // vr_texstudio [open|close|toggle|test|<texture>|paint <texture>]
void               frame();    // once a host frame, before the other ImGui tools' (it closes when one opens)
void               shutdown(); // the window closed, the input grab given back
[[nodiscard]] bool open();

} // namespace qvr::texstudio
