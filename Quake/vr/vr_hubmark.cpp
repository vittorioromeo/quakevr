// vr_hubmark.cpp -- see vr_hubmark.hpp.

#include "vr_hubmark.hpp"

#include "vr_api_content.h"
#include "vr_emissive.hpp"
#include "vr_gfx.hpp"
#include "vr_lootbeams.hpp"
#include "vr_mem.hpp"
#include "vr_portals.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_svstatus.hpp"
#include "cvars/vr_cvars_misc_a.hpp"

#include "q_defs.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "render.h"

#include <glm/vec3.hpp>

#include <stdio.h>

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace qvr::hubmark
{
namespace
{

constexpr float riseSeconds = 0.4f;  // the chosen pillar's, to its full size
constexpr float fallSeconds = 0.25f; // the last one's, dying down (gone before the new one is full: one at a time)

constexpr glm::vec3 rayColor{1.f, 0.8f, 0.45f};
constexpr float     rayLength = 230.f;
constexpr float     rayHalf   = 5.f;
constexpr float     rayLight  = 0.75f;
constexpr float     rayReach  = 130.f;

constexpr int lightKey = -0x5E00; // - the mark's index

struct Mark
{
    glm::vec3 foot{0.f}; // the pillar's top
    int       choice{-1};
    float     level{0.f}; // 0 out .. 1 lit, as time passes (grown: eased)
};

// Cleared as the client is (a map or a saved game loaded).
struct State
{
    bool             read{false};    // the map's marks read
    bool             settled{false}; // its first choice seen: shown at once, no growing in
    double           time{0.0};      // the client's time at the last frame
    za::Vector<Mark> marks;
};
seat::PerSeat<State, seat::Lifetime::Client, seat::Replication::Local> perView{"hub marks"};

struct Scratch
{
    za::Vector<gfx::Vertex> triangles;
    auto                    members()
    {
        return mem::list(triangles);
    }
};
mem::Scratch<Scratch> hubmarkScratch{"hub marks"};

// A mark's size at its level: quick at first, then easing into its full size.
[[nodiscard]] float grown(const Mark& m)
{
    const float left = 1.f - m.level;
    return 1.f - left * left * left;
}

void readMarks(State& st, const qmodel_t* world)
{
    const char* data = world->entities;
    while (data)
    {
        data = COM_Parse(data);
        if (!data || com_token[0] != '{')
        {
            return;
        }
        Mark m;
        bool ours = false;
        for (;;)
        {
            data = COM_Parse(data);
            if (!data)
            {
                return;
            }
            if (com_token[0] == '}')
            {
                break;
            }
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            data = COM_Parse(data);
            if (!data)
            {
                return;
            }
            if (!ZA_STRCMP(key, "_vr_mark"))
            {
                ours = !ZA_STRCMP(com_token, "ray");
            }
            else if (!ZA_STRCMP(key, "_vr_choice"))
            {
                m.choice = Q_atoi(com_token);
            }
            else if (!ZA_STRCMP(key, "origin"))
            {
                glm::vec3 v{0.f};
                if (sscanf(com_token, "%f %f %f", &v.x, &v.y, &v.z) == 3)
                {
                    m.foot = v;
                }
            }
        }
        if (ours && m.choice >= 0)
        {
            st.marks.pushBack(m);
        }
    }
}

// vr_hub_mark: which pillars are lit, and how far (hub_mode_test.py, mp_hubmode).
void command_f()
{
    const State& st = perView.get(seat::currentCtx({}));
    Con_Printf("hub mark: %d pillars, chosen %d\n", static_cast<int>(st.marks.size()), chosen());
    for (const Mark& m : st.marks)
    {
        if (m.level > 0.f)
        {
            Con_Printf("hub mark: ray on pillar %d at %.0f %.0f %.0f, level %.2f\n",
                       m.choice,
                       m.foot.x,
                       m.foot.y,
                       m.foot.z,
                       m.level);
        }
    }
}

} // namespace

int chosen()
{
    if (svstatus::local().active)
    {
        return svstatus::local().onMap(VR_HubMap()) ? static_cast<int>(vr_activestartpaknameidx.value) : -1;
    }
    return seat::currentCtx({}).client().stats[protocol::STAT_QVR_HUBCHOICE] - 1;
}

void init()
{
    Cmd_AddCommand("vr_hub_mark", command_f);
}

void frame(const SeatCtx& ctx)
{
    State& st = perView.get(ctx);
    if (!ctx.signedOn())
    {
        return;
    }
    if (!st.read)
    {
        st.read = true;
        readMarks(st, ctx.client().worldmodel);
    }
    const float dt = static_cast<float>(za::clamp(ctx.client().time - st.time, 0.0, 0.1));
    st.time        = ctx.client().time;
    if (st.marks.empty())
    {
        return;
    }
    const int now = chosen();
    if (now < 0)
    {
        return;
    }
    QVR_PROFILE("hub marks");
    for (int i = 0; i < static_cast<int>(st.marks.size()); i++)
    {
        Mark&      m  = st.marks[i];
        const bool on = m.choice == now;
        if (!st.settled)
        {
            m.level = on ? 1.f : 0.f;
        }
        m.level = za::clamp(m.level + (on ? dt / riseSeconds : -dt / fallSeconds), 0.f, 1.f);
        if (m.level <= 0.f)
        {
            continue;
        }
        emissive::powerupGlowLight(lightKey - i, m.foot + glm::vec3{0.f, 0.f, 12.f}, grown(m), rayReach, rayColor);
    }
    st.settled = true;
}

void drawTranslucent()
{
    const State& st = perView.get(seat::currentCtx({}));
    if (st.marks.empty() || portals::viewing())
    {
        return;
    }
    za::Vector<gfx::Vertex>& out = hubmarkScratch.triangles;
    out.clear();
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    for (const Mark& m : st.marks)
    {
        if (m.level > 0.f)
        {
            lootbeams::appendPillar(out,
                                    {.base   = m.foot,
                                     .flare  = m.foot + glm::vec3{0.f, 0.f, 2.f},
                                     .color  = rayColor,
                                     .light  = rayLight * grown(m),
                                     .length = rayLength * grown(m),
                                     .half   = rayHalf},
                                    eye,
                                    right,
                                    up);
        }
    }
    if (!out.empty())
    {
        QVR_GPU_PROFILE("hub ray");
        gfx::draw(out,
                  gfx::sceneViewProjection(),
                  gfx::State{.shade = gfx::Shade::SoftEdge, .blend = gfx::Blend::Additive, .depthTest = true, .depthWrite = false});
    }
}

} // namespace qvr::hubmark
