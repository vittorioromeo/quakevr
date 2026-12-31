// vr_hotsources.cpp -- what is on fire or hot this frame (cutburn; vr_hotsources.hpp).

#include "vr_hotsources.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>

#include "q_types.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "common.h"
#include "render.h"

#include "vr_mem.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_walltorch.hpp"

namespace qvr::hot
{
namespace
{

constexpr int TORCH_LIT_MOST = 16; // the stick's frames 1..16: its fire's sixteenths (vr_walltorch.hpp)

struct Track
{
    glm::vec3 pos{0.f};
    double    seen{-1.0};       // cl.time last seen
    double    stillSince{-1.0}; // cl.time it came to rest (moved under 1 u since)
    bool      moved{false};     // it has moved since it was first seen
    int       round{0};         // State::round it was last gathered in (one player's entities, then the next's: once)
};

struct TestThing
{
    za::String name;
    glm::vec3  origin{0.f};
    int        frame{0};
};

struct State
{
    za::Vector<Source>    sources;
    za::Vector<Track>     tracks; // per client entity (cl_max_edicts)
    Track                 testTracks[8];
    za::Vector<TestThing> tests;
    int                   frame{-1}; // host_framecount gathered at
    int                   round{0};  // gatherings so far
    double                time{-1.0};
};
// seat-shared: one world's hot things (the seats see the same entities).
State st;

// One entity (seen, or a test's): its source, if it is hot.
void add(const qmodel_t*  model,
         const char*      name,
         const glm::vec3& origin,
         const int        frame,
         const float      scale,
         const int        ent,
         Track&           track,
         const double     now)
{
    const Kind kind = model ? modelmeta::get(model).hotKind : kindOf(name); // (kept: asked of all in sight each frame)
    if (kind == Kind::None || (kind == Kind::Torch && (frame < 1 || frame > TORCH_LIT_MOST)))
    {
        return;
    }
    Source s;
    s.kind = kind;
    // (its size: the model's bounds; a sprite's are its biggest frame's)
    const glm::vec3 mins = model ? glm::vec3{model->mins[0], model->mins[1], model->mins[2]} : glm::vec3{-8.f};
    const glm::vec3 maxs = model ? glm::vec3{model->maxs[0], model->maxs[1], model->maxs[2]} : glm::vec3{8.f};
    s.size               = za::clamp(za::max(maxs.x - mins.x, maxs.y - mins.y) * 0.5f * scale, 2.f, 48.f);
    s.at                 = origin + (mins + maxs) * (0.5f * scale);
    s.bottom             = origin.z + mins.z * scale;
    s.top                = origin.z + maxs.z * scale;
    if (kind == Kind::Torch)
    {
        // (its flame from foot to tip, where vr_walltorch.cpp drew it; round the stick's own place for a test's)
        glm::vec3 foot = origin - glm::vec3{0.f, 0.f, 6.f};
        glm::vec3 tip  = origin + glm::vec3{0.f, 0.f, 10.f};
        if (ent > 0)
        {
            (void)walltorch::flame(ent, foot, tip);
        }
        s.at     = (foot + tip) * 0.5f;
        s.size   = 6.f * (0.5f + 0.5f * static_cast<float>(frame) / TORCH_LIT_MOST);
        s.bottom = za::min(foot.z, tip.z);
        s.top    = za::max(foot.z, tip.z);
    }
    else if (kind == Kind::Flare || kind == Kind::Nail)
    {
        s.size   = za::max(s.size, 4.f);
        s.bottom = za::min(s.bottom, origin.z - 2.f);
    }
    // In flight or lying still (the track: last frame's place)
    const double dt    = track.seen >= 0.0 ? now - track.seen : 0.0;
    const float  moved = track.seen >= 0.0 ? glm::length(origin - track.pos) : 0.f;
    s.moving           = dt > 0.0 && dt < 0.5 && moved / static_cast<float>(dt) > MOVING;
    const bool fresh   = track.seen < 0.0 || dt > 2.0 || dt < 0.0;
    track.stillSince   = fresh || moved > 1.f ? now : track.stillSince;
    track.moved        = !fresh && (track.moved || moved > 1.f);
    s.standing         = kind == Kind::Flame && !track.moved;
    track.pos          = origin;
    track.seen         = now;
    if (kind == Kind::Torch || kind == Kind::Flare)
    {
        const float lying = static_cast<float>(now - track.stillSince);
        s.grow            = 1.f + (GROW_MOST - 1.f) * za::clamp(lying / GROW_TIME, 0.f, 1.f);
    }
    st.sources.pushBack(s);
}

// The hot things the current seat's client draws, those another's gave already left out.
void gatherSeen(const double now)
{
    if (!cl.worldmodel)
    {
        return;
    }
    const za::SizeT before = st.sources.size(); // (the other players')
    if (st.tracks.size() < static_cast<za::SizeT>(cl_max_edicts))
    {
        st.tracks.resize(static_cast<za::SizeT>(cl_max_edicts), Track{});
    }
    for (int i = 0; i < cl_numvisedicts; ++i)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || (e->model->type != mod_alias && e->model->type != mod_sprite) || walltorch::isTakenFlame(e))
        {
            continue; // (a taken torch's flame: its stick is the one fire, with its place and size)
        }
        const bool  isEnt = e >= cl_entities && e < cl_entities + cl_max_edicts;
        const int   num   = isEnt ? static_cast<int>(e - cl_entities) : -1;
        const float scale = e->scale ? ENTSCALE_DECODE(e->scale) : 1.f;
        Track       loose; // (a temporary entity: no track, never moving or lying)
        if (num >= 0)
        {
            Track& t = st.tracks[static_cast<za::SizeT>(num)];
            if (t.round == st.round)
            {
                continue;
            }
            t.round = st.round;
        }
        add(e->model,
            e->model->name,
            glm::vec3{e->origin[0], e->origin[1], e->origin[2]},
            e->frame,
            scale,
            num,
            num >= 0 ? st.tracks[static_cast<za::SizeT>(num)] : loose,
            now);
        for (za::SizeT k = 0; num < 0 && k < before && before < st.sources.size(); ++k)
        {
            // (each client has its own copy of a temporary entity, a map's flame: one is enough)
            if (st.sources[k].kind == st.sources.back().kind && glm::distance(st.sources[k].at, st.sources.back().at) < 1.f)
            {
                st.sources.popBack();
                break;
            }
        }
    }
}

// Every local player's (a fire only the second one sees burns what is beside it too).
void gather(const double now)
{
    st.sources.clear();
    st.time = now;
    st.round++;
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        const seat::Scope scope{ctx.mutableSeat()};
        gatherSeen(now);
    });
    for (za::SizeT i = 0; i < st.tests.size() && i < 8; ++i)
    {
        const TestThing& t = st.tests[i];
        const qmodel_t*  m = Mod_ForName(t.name.cStr(), false);
        add(m, t.name.cStr(), t.origin, t.frame, 1.f, -1, st.testTracks[i], now);
    }
}

void reset()
{
    st.sources.clear();
    st.tracks.clear();
    st.tests.clear();
    for (Track& t : st.testTracks)
    {
        t = Track{};
    }
    st.frame = -1;
    st.time  = -1.0;
}
// seat-shared: a registration, not state.
mem::Reset hotClientStateReset{"hotsources", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &reset};

} // namespace

za::Span<const Source> sources()
{
    if (st.frame != host_framecount)
    {
        st.frame = host_framecount;
        gather(cl.time);
    }
    return za::Span<const Source>{static_cast<const Source*>(st.sources.data()), st.sources.size()};
}

void testAdd(const char* model, const glm::vec3& origin, const int frame)
{
    st.tests.pushBack(TestThing{za::String{model}, origin, frame});
    st.frame = -1; // (gathered again at the next ask)
}

void testClear()
{
    st.tests.clear();
    for (Track& t : st.testTracks)
    {
        t = Track{};
    }
    st.frame = -1;
}

za::Span<const Source> gatherAt(const double now)
{
    gather(now);
    st.frame = host_framecount;
    return za::Span<const Source>{static_cast<const Source*>(st.sources.data()), st.sources.size()};
}

} // namespace qvr::hot
