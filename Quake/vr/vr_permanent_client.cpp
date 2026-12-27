#include "vr_setup_hosted.hpp"
#include "vr_api_host.h"
#include "vr_permanent_labels.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_permanent.hpp"
#include <stdio.h>

#include "q_stdinc.h"
#include "q_limits.h"
#include "cvar.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "draw.h"
#include "vid.h"
#include "render.h"
#include "client.h"
#include "glquake.h"
#include "host.h"
#include "vr_api_client.h"
#include "vr_climbrope.hpp"
#include "vr_flatplay.hpp"
#include "vr_hands.hpp"
#include "vr_text3d.hpp"
#include "vr_toolgun.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strcpy.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

namespace qvr::permanent
{
namespace
{
seat::PerSeat<int, seat::Lifetime::Client, seat::Replication::Local> labelsPerSeat{"permanent labels"};
constexpr glm::vec3                                                  labelTint{1.f, 0.82f, 0.3f};
} // namespace
int labelCountImpl()
{
    return labelsPerSeat.get(seat::currentCtx({}));
}
bool drawnAtImpl(int num, const glm::vec3& at, bool rope)
{
    if (rope)
    {
        glm::vec3 top{};
        return climbrope::clientPoints(num, top) >= 2 && glm::length(top - at) < 16.f;
    }
    const auto ctx = seat::currentCtx({});
    if (num <= 0 || num >= ctx.client().num_entities || !ctx.entities())
        return false;
    const auto* ce = &ctx.entities()[num];
    for (int i = 0; i < ctx.visibleCount(); ++i)
        if (ctx.visible(i) == ce && ce->model)
            return glm::length(glm::vec3{ce->origin[0], ce->origin[1], ce->origin[2]} - at) < 4.f;
    return false;
}
void labels(const hands::State& s)
{
    if (!s.valid || !VR_IsActive() || flatplay::active())
    {
        return;
    }
    const auto ctx          = seat::currentCtx({});
    auto&      labelsQueued = labelsPerSeat.get(ctx);
    labelsQueued            = 0;
    if (toolgun::heldHand() < 0)
        return;
    mapui::labels(ctx,
                  [&s, &labelsQueued](const glm::vec3& p, int id)
    {
        labelsQueued++;
        const glm::vec3 to   = p - s.head;
        const float     dist = za::max(glm::length(to), 1.f);
        const glm::vec3 facing{glm::degrees(-za::asin(za::clamp(to.z / dist, -1.f, 1.f))),
                               glm::degrees(za::atan2(to.y, to.x)),
                               0.f};
        const float     scale = za::clamp(dist * 0.0035f, 0.08f, 4.f); // (about the same size in view near or far)
        text3d::queueOverlay(va("permanent %d", id), p, facing, scale, {}, 0.45f, &labelTint);
    });
}

void drawFlat(const SeatCtx& ctx)
{
    if (VR_IsActive() && !flatplay::active())
    {
        return;
    }
    glm::vec3       fwd, right, up;
    const glm::vec3 org{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    hands::angleVectors(glm::vec3{r_refdef.viewangles[0], r_refdef.viewangles[1], r_refdef.viewangles[2]}, fwd, right, up);
    const float tanX = za::tan(glm::radians(za::clamp(r_refdef.fov_x, 1.f, 179.f) * 0.5f));
    const float tanY = za::tan(glm::radians(za::clamp(r_refdef.fov_y, 1.f, 179.f) * 0.5f));
    // The view's rectangle in the canvas (the gui's pixels; r_refdef.vrect is in GL pixels), as the coop markers'.
    const float kx = static_cast<float>(vid.guiwidth) / static_cast<float>(za::max(1, glwidth));
    const float ky = static_cast<float>(vid.guiheight) / static_cast<float>(za::max(1, glheight));
    const float x0 = r_refdef.vrect.x * kx, y0 = r_refdef.vrect.y * ky;
    const float hw = r_refdef.vrect.width * kx * 0.5f, hh = r_refdef.vrect.height * ky * 0.5f;
    const float cs     = 8.f * za::max(1.f, za::floor(hh * 4.f / 540.f) * 0.5f);
    bool        canvas = false;
    if (toolgun::heldHand() < 0)
        return;
    mapui::labels(ctx,
                  [&](const glm::vec3& p, int id)
    {
        const glm::vec3 d     = p - org;
        const float     depth = glm::dot(d, fwd);
        if (depth < 4.f)
        {
            return;
        }
        const glm::vec2 n{glm::dot(d, right) / (depth * tanX), glm::dot(d, up) / (depth * tanY)};
        if (n.x < -1.f || n.x > 1.f || n.y < -1.f || n.y > 1.f)
        {
            return;
        }
        if (!canvas)
        {
            Draw_SetCanvas(CANVAS_DEFAULT);
            canvas = true;
        }
        const char* text = va("permanent %d", id);
        const float w    = static_cast<float>(ZA_STRLEN(text)) * cs;
        const float x = x0 + hw + n.x * hw - w * 0.5f, y = y0 + hh - n.y * hh - cs;
        const float black[3]{0.f, 0.f, 0.f};
        Draw_FillEx(x - 2.f, y - 2.f, w + 4.f, cs + 4.f, black, 0.4f);
        Draw_PushCanvasColor(labelTint.r, labelTint.g, labelTint.b, 1.f);
        Draw_StringEx(x, y, cs, text);
        Draw_PopCanvasColor();
    });
}


} // namespace qvr::permanent
// gl_screen.c, the seat's 2D pass with the coop markers (flat screen): the labels.
extern "C" void VR_PermanentLabelsDraw(void)
{
    qvr::seat::withLocalSeat(CL_SeatIndex(), [](const qvr::SeatCtx& ctx) { qvr::permanent::drawFlat(ctx); });
}
