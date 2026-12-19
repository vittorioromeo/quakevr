// vr_hubmark.cpp -- see vr_hubmark.hpp.

#include "vr_hubmark.hpp"

#include "vr_api_content.h"
#include "vr_api_render.h"
#include "vr_emissive.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_portals.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_svstatus.hpp"
#include "vr_worldtext.hpp"
#include "cvars/vr_cvars_misc_a.hpp"

#include "q_defs.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "render.h"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include <stdio.h>

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::hubmark
{
namespace
{

constexpr float riseSeconds = 0.4f;  // the chosen pillar's, to its full size
constexpr float fallSeconds = 0.25f; // the last one's, dying down (gone before the new one is full: one at a time)

constexpr glm::vec3 rayColor{1.f, 0.8f, 0.45f};
constexpr float     rayLight = 0.85f; // its middle, at its brightest
constexpr float     rayReach = 130.f; // its light's

// The beam: one strip facing the eye, its colours alone soft (a bell across, no edge anywhere), so a pixel is drawn once.
constexpr float beamHalf = 17.f;   // to where it is gone; half as bright 4 units out
constexpr float beamFar  = 0.011f; // ... and from afar never narrower than this share of the distance
constexpr int   across   = 9;
constexpr float beamAt[across]{-1.f, -0.62f, -0.38f, -0.18f, 0.f, 0.18f, 0.38f, 0.62f, 1.f};
constexpr float beamBell[across]{0.f, 0.06f, 0.24f, 0.68f, 1.f, 0.68f, 0.24f, 0.06f, 0.f};
// Up it: heights in units, then shares of what is left to the sky; out before it gets there.
constexpr int   rows = 9;
constexpr float rowUnits[rows]{0.f, 14.f, 110.f, 260.f, 260.f, 260.f, 260.f, 260.f, 260.f};
constexpr float rowShare[rows]{0.f, 0.f, 0.f, 0.f, 0.2f, 0.4f, 0.6f, 0.8f, 0.97f};
constexpr float rowLight[rows]{0.35f, 1.f, 0.8f, 0.62f, 0.46f, 0.32f, 0.18f, 0.07f, 0.f};
// Fainter the nearer the eye: beside it (a headset's player can climb the pillar) it would fill the view.
constexpr float nearFrom = 20.f, nearTo = 700.f, nearLight = 0.5f;

// The glow round its foot: a disc facing the eye, a bell from its middle out, nothing under the pillar's top (so the
// stone cuts no line into it).
constexpr float glowRadius = 34.f;
constexpr float glowLift   = 9.f; // its middle over the top
constexpr float glowLight  = 0.42f;
constexpr int   glowSides  = 16;
constexpr int   glowRings  = 5;
constexpr float glowAt[glowRings]{0.f, 0.22f, 0.45f, 0.7f, 1.f};
constexpr float glowBell[glowRings]{1.f, 0.74f, 0.33f, 0.09f, 0.f};

// A button's label is 6 units before its middle and 15 above (buttons.cpp); the hub's buttons are 38 apart at least.
constexpr float labelAside = 14.f;
constexpr float labelAbove = 40.f;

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

// A hub button's embers-out texture (on its back), nullptr for any other brush entity.
[[nodiscard]] texture_t* offTexture(const qmodel_t& m)
{
    if (m.name[0] != '*')
    {
        return nullptr;
    }
    for (int i = m.texofs[0]; i < m.texofs[TEXTYPE_COUNT]; i++)
    {
        texture_t* t = m.textures[m.usedtextures[i]];
        if (t && !ZA_STRCMP(t->name, "hubstoneoff"))
        {
            return t;
        }
    }
    return nullptr;
}

[[nodiscard]] glm::vec3 buttonMiddle(const entity_t& e)
{
    const qmodel_t* m = e.model;
    return glm::vec3{e.origin[0] + (m->mins[0] + m->maxs[0]) * 0.5f,
                     e.origin[1] + (m->mins[1] + m->maxs[1]) * 0.5f,
                     e.origin[2] + (m->mins[2] + m->maxs[2]) * 0.5f};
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

void pushQuad(za::Vector<gfx::Vertex>& out, const glm::vec3 (&p)[4], const glm::vec4 (&c)[4])
{
    for (const int i : {0, 1, 2, 0, 2, 3})
    {
        out.pushBack(gfx::Vertex{.pos = p[i], .color = c[i]});
    }
}

// The ray on the pillar's top `foot`, `size` (0..1) grown, to the height `sky`, for the view at `eye`.
void appendRay(za::Vector<gfx::Vertex>& out,
               const glm::vec3&         foot,
               float                    size,
               float                    sky,
               const glm::vec3&         eye,
               const glm::vec3&         right,
               const glm::vec3&         up)
{
    const glm::vec3 toEye{eye.x - foot.x, eye.y - foot.y, 0.f};
    const float     away = glm::length(toEye);
    const glm::vec3 side = away > 0.01f ? glm::vec3{-toEye.y, toEye.x, 0.f} / away : right;
    const float     near = nearLight + (1.f - nearLight) * za::clamp((away - nearFrom) / (nearTo - nearFrom), 0.f, 1.f);
    const float     light = rayLight * size * near;
    const glm::vec3 w     = side * za::max(beamHalf, beamFar * away);
    const float     rest  = za::max(sky - foot.z - rowUnits[rows - 1], 0.f);
    const auto      point = [&](int row, int at)
    { return foot + glm::vec3{0.f, 0.f, (rowUnits[row] + rowShare[row] * rest) * size} + w * beamAt[at]; };
    for (int row = 0; row + 1 < rows; row++)
    {
        for (int at = 0; at + 1 < across; at++)
        {
            pushQuad(out,
                     {point(row, at), point(row + 1, at), point(row + 1, at + 1), point(row, at + 1)},
                     {glm::vec4{rayColor, light * rowLight[row] * beamBell[at]},
                      glm::vec4{rayColor, light * rowLight[row + 1] * beamBell[at]},
                      glm::vec4{rayColor, light * rowLight[row + 1] * beamBell[at + 1]},
                      glm::vec4{rayColor, light * rowLight[row] * beamBell[at + 1]}});
        }
    }
    const glm::vec3 middle = foot + glm::vec3{0.f, 0.f, glowLift};
    const auto      spot   = [&](int ring, int s)
    {
        const float a = 6.2831853f * static_cast<float>(s) / static_cast<float>(glowSides);
        return middle + (right * za::cos(a) + up * za::sin(a)) * (glowRadius * glowAt[ring]);
    };
    const auto shine = [&](const glm::vec3& p, int ring)
    {
        const float lift = za::clamp((p.z - foot.z) / glowLift, 0.f, 1.f);
        return glm::vec4{rayColor, glowLight * size * near * glowBell[ring] * lift};
    };
    for (int ring = 0; ring + 1 < glowRings; ring++)
    {
        for (int s = 0; s < glowSides; s++)
        {
            const glm::vec3 a = spot(ring, s), b = spot(ring + 1, s), c = spot(ring + 1, s + 1), d = spot(ring, s + 1);
            pushQuad(out, {a, b, c, d}, {shine(a, ring), shine(b, ring + 1), shine(c, ring + 1), shine(d, ring)});
        }
    }
}

// vr_hub_mark: which pillars are lit, and how far; which buttons are in, and which have their embers out
// (hub_mode_test.py, mp_hubmode).
void command_f()
{
    const SeatCtx ctx = seat::currentCtx({});
    const State&  st  = perView.get(ctx);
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
    if (!ctx.entities())
    {
        return;
    }
    for (int i = 1; i < ctx.client().num_entities; i++)
    {
        const entity_t& e = ctx.entities()[i];
        if (e.model && e.model->type == mod_brush && e.frame != 0 && offTexture(*e.model))
        {
            const glm::vec3 at = buttonMiddle(e);
            Con_Printf("hub mark: button in at %.0f %.1f %.0f\n", at.x, at.y, at.z);
        }
        if (e.model && e.model->type == mod_brush && VR_OffButtonTexture(&e))
        {
            const glm::vec3 at = buttonMiddle(e);
            Con_Printf("hub mark: embers out at %.0f %.0f %.0f\n", at.x, at.y, at.z);
        }
    }
}

} // namespace

int chosenHere()
{
    return svstatus::local().active && svstatus::local().onMap(VR_HubMap())
               ? static_cast<int>(vr_activestartpaknameidx.value)
               : -1;
}

int chosen()
{
    if (svstatus::local().active)
    {
        return chosenHere();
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
    const SeatCtx ctx = seat::currentCtx({});
    const State&  st  = perView.get(ctx);
    if (st.marks.empty() || portals::viewing())
    {
        return;
    }
    za::Vector<gfx::Vertex>& out = hubmarkScratch.triangles;
    out.clear();
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    const qmodel_t* world = ctx.client().worldmodel;
    const float     sky   = world ? world->maxs[2] : 0.f;
    for (const Mark& m : st.marks)
    {
        if (m.level > 0.f)
        {
            appendRay(out, m.foot, grown(m), sky, eye, right, up);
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

extern "C" int VR_OffButtons(void)
{
    for (const qvr::worldtext::WorldText& wt : qvr::worldtext::clientTexts())
    {
        if (wt.greyed)
        {
            return 1;
        }
    }
    return 0;
}

extern "C" texture_t* VR_OffButtonTexture(const entity_t* e)
{
    using namespace qvr;
    texture_t* off = hubmark::offTexture(*e->model); // (no other brush entity goes further)
    if (!off)
    {
        return nullptr;
    }
    const glm::vec3 at = hubmark::buttonMiddle(*e);
    for (const worldtext::WorldText& wt : worldtext::clientTexts())
    {
        const glm::vec3 d = wt.pos - at;
        if (wt.greyed && d.x * d.x + d.y * d.y < hubmark::labelAside * hubmark::labelAside && d.z > 0.f &&
            d.z < hubmark::labelAbove)
        {
            return off;
        }
    }
    return nullptr;
}
