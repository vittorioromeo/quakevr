// vr_studiowalk.cpp -- walking about under a desktop tool's window (vr_studiowalk.hpp).

#include "vr_studiowalk.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "cvar.h"
#include "mathlib.h"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include "thirdparty/imgui/imgui.h"

namespace qvr::studiowalk
{
namespace
{

constexpr const char* moves[4] = {"forward", "moveleft", "back", "moveright"};
constexpr ImGuiKey    codes[4] = {ImGuiKey_W, ImGuiKey_A, ImGuiKey_S, ImGuiKey_D};

void walk(Keys& keys, const int i, const bool down)
{
    if (down != keys.down[i])
    {
        Cbuf_AddText(va("%c%s %d\n", down ? '+' : '-', moves[i], 901 + i));
        keys.down[i] = down;
    }
}

} // namespace

void frame(Keys& keys)
{
    const ImGuiIO& io = ImGui::GetIO();
    if (!io.WantCaptureMouse && ImGui::IsMouseDown(ImGuiMouseButton_Right))
    {
        const float turn     = 0.022f * za::max(sensitivity.value, 1.f);
        cl.viewangles[YAW]   = anglemod(cl.viewangles[YAW] - io.MouseDelta.x * turn);
        cl.viewangles[PITCH] = za::clamp(cl.viewangles[PITCH] + io.MouseDelta.y * turn, -89.f, 89.f);
    }
    for (int i = 0; i < 4; ++i)
    {
        walk(keys, i, ImGui::IsKeyDown(codes[i]) && !io.WantTextInput && !io.KeyCtrl);
    }
}

void stop(Keys& keys)
{
    for (int i = 0; i < 4; ++i)
    {
        walk(keys, i, false);
    }
}

} // namespace qvr::studiowalk
