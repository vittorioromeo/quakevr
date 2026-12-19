// vr_hubmark.cpp -- see vr_hubmark.hpp.

#include "vr_hubmark.hpp"

#include "vr_api_content.h"
#include "vr_emissive.hpp"
#include "vr_engine_render.hpp"
#include "vr_fireparticles.hpp"
#include "vr_geom.hpp"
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
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::hubmark
{
namespace
{

enum class Look : int
{
    Flame,
    Ray,
};

constexpr float riseSeconds = 0.4f;  // the chosen pillar's, to its full size
constexpr float fallSeconds = 0.25f; // the last one's, dying down (gone before the new one is full: one at a time)

constexpr const char* flameModel = "progs/flame2.mdl"; // (the braziers': the server has it loaded for them)
constexpr int         flameFrame = 1;                  // its large flame
constexpr float       flameScale = 0.8f;
constexpr float       flameFoot  = -8.f;             // the large flame's foot under its origin (model units)
constexpr float       flameTop   = 20.f;             // where its tongues leave it, over its foot
constexpr glm::vec3   flameColor{1.f, 0.55f, 0.25f}; // the braziers' light's
constexpr float       flameReach = 150.f;

constexpr glm::vec3 rayColor{1.f, 0.8f, 0.45f};
constexpr float     rayLength = 230.f;
constexpr float     rayHalf   = 5.f;
constexpr float     rayLight  = 0.75f;
constexpr float     rayReach  = 130.f;

constexpr int lightKey = -0x5E00;  // - the mark's index
constexpr int torchClock = 0x8000; // + the mark's index: its tongues' clock (fireparticles::emitTorch), past every edict

struct Mark
{
    glm::vec3 foot{0.f}; // the pillar's top
    int       choice{-1};
    Look      look{Look::Flame};
    float     level{0.f}; // 0 out .. 1 burning, as time passes (grown: eased)
};

// Cleared as the client is (a map or a saved game loaded).
struct State
{
    bool             read{false};    // the map's marks read
    bool             settled{false}; // its first choice seen: shown at once, no growing in
    double           time{0.0};      // the client's time at the last frame
    za::Vector<Mark> marks;
    const entity_t*  flames[2]{}; // this frame's flame models (the chosen one's, the last one's) and their own scales
    float            scales[2]{};
    int              flameCount{0};
    int              forced{-1}; // vr_hub_mark flame | ray: every mark that Look (-1: the map's)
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

[[nodiscard]] Look lookOf(const State& st, const Mark& m)
{
    return st.forced >= 0 ? static_cast<Look>(st.forced) : m.look;
}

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
                ours   = true;
                m.look = !ZA_STRCMP(com_token, "ray") ? Look::Ray : Look::Flame;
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

// A fire's flicker, about 1 (the braziers' lights are baked: theirs is the model's own).
[[nodiscard]] float flicker(double time, int index)
{
    const float t = static_cast<float>(time) + static_cast<float>(index) * 1.7f;
    return 1.f + 0.07f * za::sin(t * 11.3f) + 0.05f * za::sin(t * 17.9f + 1.3f);
}

void burn(State& st, int index, const Mark& m, bool shared)
{
    const float size = flameScale * grown(m);
    if (size < 0.03f || st.flameCount >= 2)
    {
        return;
    }
    qmodel_t* const model = Mod_ForName(flameModel, false);
    entity_t* const ent   = model ? CL_NewTempEntity() : nullptr;
    if (ent)
    {
        geom::store(m.foot - glm::vec3{0.f, 0.f, flameFoot * size}, ent->origin);
        ent->model = model;
        ent->frame = flameFrame;
        // (Ironwail's scale, sixteenths, covers it for the culling box; its own in stretch: it grows smoothly)
        const int code             = za::clamp(static_cast<int>(za::ceil(size * ENTSCALE_DEFAULT)), 1, 255);
        ent->scale                 = static_cast<byte>(code);
        st.flames[st.flameCount]   = ent;
        st.scales[st.flameCount++] = size * ENTSCALE_DEFAULT / static_cast<float>(code);
    }
    const glm::vec3 top = m.foot + glm::vec3{0.f, 0.f, flameTop * size};
    if (shared && m.level > 0.3f)
    {
        fireparticles::emitTorch(torchClock + index, top, size);
    }
    emissive::powerupGlowLight(lightKey - index, top, grown(m) * flicker(st.time, index), flameReach, flameColor);
}

// vr_hub_mark [flame | ray | map]
void command_f()
{
    State&      st  = perView.get(seat::currentCtx({}));
    const char* arg = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(arg, "flame") || !ZA_STRCMP(arg, "ray"))
    {
        st.forced = static_cast<int>(!ZA_STRCMP(arg, "ray") ? Look::Ray : Look::Flame);
    }
    else if (!ZA_STRCMP(arg, "map"))
    {
        st.forced = -1;
    }
    Con_Printf("hub mark: %d pillars, chosen %d\n", static_cast<int>(st.marks.size()), chosen());
    for (const Mark& m : st.marks)
    {
        if (m.level > 0.f)
        {
            Con_Printf("hub mark: %s on pillar %d at %.0f %.0f %.0f, level %.2f\n",
                       lookOf(st, m) == Look::Ray ? "ray" : "flame",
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

void frame(const SeatCtx& ctx, bool shared)
{
    State& st     = perView.get(ctx);
    st.flameCount = 0;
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
        if (lookOf(st, m) == Look::Flame)
        {
            burn(st, i, m, shared);
        }
        else
        {
            emissive::powerupGlowLight(lightKey - i, m.foot + glm::vec3{0.f, 0.f, 12.f}, grown(m), rayReach, rayColor);
        }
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
        if (m.level > 0.f && lookOf(st, m) == Look::Ray)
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

bool stretch(const entity_s* e, glm::vec3& k)
{
    const State& st = perView.get(seat::currentCtx({}));
    for (int i = 0; i < st.flameCount; i++)
    {
        if (st.flames[i] == e)
        {
            k = glm::vec3{st.scales[i]};
            return true;
        }
    }
    return false;
}

} // namespace qvr::hubmark
