#include "protocol.h"
#include "vr_api_core.h"
#include "vr_setup_hosted.hpp"
#include "vr_client.hpp"
#include "vr_seat_ctx.hpp"
#include "client.h"
#include "common.h"
#include "console.h"
#include "strl_fn.h"
#include "Zancle/Container/Vector.hpp"

namespace qvr::mapui
{
namespace
{
struct Maps
{
    bool               requested{};
    za::Vector<Button> buttons;
    za::Vector<Label>  labels;
};
seat::PerSeat<Maps, seat::Lifetime::Client, seat::Replication::Replicated> maps{"replicated map labels"};

const Maps& remote(const SeatCtx& ctx)
{
    auto& m = maps.get(ctx);
    if (!m.requested && ctx.signedOn() && (ctx.client().protocolflags & PRFL_QUAKEVR) && ctx.receivingLiveUpdates())
    {
        client::forwardCommand("vr_map_labels");
        m.requested = true;
    }
    return m;
}
} // namespace
void screens(const SeatCtx& ctx, Buttons draw)
{
    if (const auto* host = local())
        host->buttons(draw, -1);
    else
        for (const Button& b : remote(ctx).buttons)
            draw(b);
}
void labels(const SeatCtx& ctx, za::FunctionRef<void(const glm::vec3&, int)> draw)
{
    if (const auto* host = local())
    {
        host->labels([&](const Label& l) { draw(l.at, l.id); }, -1);
        return;
    }
    for (const Label& l : remote(ctx).labels)
    {
        glm::vec3 at = l.at;
        if (l.num < ctx.client().num_entities && ctx.entities())
        {
            const auto& ent = ctx.entities()[l.num];
            if (ent.model && ent.msgtime == ctx.client().mtime[0])
                at += glm::vec3{ent.origin[0], ent.origin[1], ent.origin[2]} - l.origin;
        }
        draw(at, l.id);
    }
}
void parse(const SeatCtx& ctx, bool buttons)
{
    auto&     m     = maps.get(ctx);
    const int reset = MSG_ReadByte();
    const int count = MSG_ReadByte();
    if (reset < 0 || reset > 1 || count < 0 || count > page)
    {
        msg_badread = true;
        return;
    }
    if (reset)
    {
        if (buttons)
            m.buttons.clear();
        else
            m.labels.clear();
    }
    if ((buttons ? m.buttons.size() : m.labels.size()) + count > MAX_EDICTS)
    {
        msg_badread = true;
        return;
    }
    const auto point = []() { return glm::vec3{MSG_ReadFloat(), MSG_ReadFloat(), MSG_ReadFloat()}; };
    for (int i = 0; i < count; i++)
    {
        if (buttons)
        {
            Button b;
            if (q_strlcpy(b.key, MSG_ReadString(), sizeof(b.key)) >= sizeof(b.key))
            {
                msg_badread = true;
                return;
            }
            b.at  = point();
            b.yaw = MSG_ReadFloat();
            if (msg_badread)
                return;
            m.buttons.pushBack(b);
        }
        else
        {
            Label l;
            l.num    = MSG_ReadShort();
            l.id     = MSG_ReadLong();
            l.at     = point();
            l.origin = point();
            if (msg_badread || l.num < 1 || l.num >= MAX_EDICTS)
            {
                msg_badread = true;
                return;
            }
            m.labels.pushBack(l);
        }
    }
    Con_DPrintf("map labels: %d boards, %d permanent\n",
                static_cast<int>(m.buttons.size()),
                static_cast<int>(m.labels.size()));
}
} // namespace qvr::mapui
