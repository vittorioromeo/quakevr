// vr_studiowalk.hpp -- walking about under a desktop tool's ImGui window (vr_texstudio, vr_weatherstudio): the right
// mouse button held turns the view, W A S D walk (key commands of their own numbers, let go when the window shuts).
#pragma once

namespace qvr::studiowalk
{

struct Keys
{
    bool down[4]{}; // W A S D: walking now
};

void frame(Keys& keys); // inside an ImGui frame
void stop(Keys& keys);

} // namespace qvr::studiowalk
