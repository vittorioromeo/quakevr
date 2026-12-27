// vr_shadows.cpp -- soft blob shadows under the player, the hands (vr_player_shadows: 0 off,
// 1 hands, 2 body, 3 both) and the monsters and items (vr_entity_shadows). The old engine projected
// the models' shadows (r_shadows), which Ironwail does not have; a dark disc on the floor below
// serves the same purpose in VR: judging heights when jumping or reaching down, and seeing that
// things stand on the ground. A model's disc is pushed away from the light it is shaded from
// (vr_modellight). Built once per frame, drawn in each eye's scene pass, depth-tested.

#include "vr_modelmetadata.hpp"
#include "vr_gfx.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include "protocol.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_modellight.hpp"
#include "vr_shadows.hpp"
#include "vr_profile.hpp"
#include "vr_seat.hpp"
#include "vr_trace_client.hpp"
#include "vr_mem.hpp"
#include "glquake.h"

#include "Zancle/Base/Ctzll.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_render.h"


using namespace qvr;

namespace
{

za::Vector<gfx::Vertex> vertices; // uv -1..1 across the disc
int                     builtFrame = -1;
// seat-shared: the seat the discs were last built for (splitscreen phase 8: each drawn seat's pass builds its own)
int builtSeat = 0;

// questopt5-7: each model's line down through the world's geometry kept (by the entity, checked by the line itself: the
// same line meets the same world), the moving brush models' part made every frame (worldtrace::withBrushBoxes): the
// same trace as worldtrace::world. ~200 lines a frame in ad_sepulcher, most of them under things that stand still
// (candles, items, corpses). r_perf_off 1: every line traced anew.
struct FloorLine
{
    const entity_t* ent = nullptr;
    glm::vec3       from{0.f};
    float           down = 0.f;
    trace_t         tr{};
};
// Each group covers 64 successive boxes. Only a brush in both the X and Y
// band can meet a vertical line. The outer bands extend to infinity.
struct BrushBands
{
    za::U64 bits[2][64]{};
};

struct FloorLines
{
    za::Vector<FloorLine>            slots;   // a slot per entity (by its address), blobSlots of them once used
    za::Vector<worldtrace::BrushBox> brushes; // the moving brush models, gathered at each build()
    za::Vector<BrushBands>           bands;
    za::Vector<worldtrace::BrushBox> nearby;
    auto                             members()
    {
        return mem::list(slots, brushes, bands, nearby);
    }
};
mem::Cache<FloorLines> floorLines{"blob shadows",
                                  mem::MapChange}; // seat-shared: a memo of lines through the world (the same for every seat)
constexpr za::SizeT blobSlots = 1024;              // a power of two

int brushBand(float v)
{
    return static_cast<int>(za::clamp(v * (1.f / 128.f) + 32.f, 0.f, 63.f));
}

void indexBrushes(int visible)
{
    const auto& boxes = floorLines.brushes;
    auto&       bands = floorLines.bands;
    bands.clear();
    if (boxes.size() < 16 || visible < 16 || (r_perf_mask & 1))
    {
        return;
    }
    bands.assign((boxes.size() + 63) / 64, BrushBands{});
    for (za::SizeT i = 0; i < boxes.size(); ++i)
    {
        const auto&   box = boxes[i];
        const za::U64 bit = za::U64{1} << (i % 64);
        for (int axis = 0; axis < 2; ++axis)
        {
            if (!(box.mins[axis] <= box.maxs[axis]))
            {
                bands.clear();
                return;
            }
            const int last = brushBand(box.maxs[axis]);
            for (int b = brushBand(box.mins[axis]); b <= last; ++b)
            {
                bands[i / 64].bits[axis][b] |= bit;
            }
        }
    }
}

trace_t floorLine(const entity_t* key, const glm::vec3& from, float down)
{
    const glm::vec3 to = from - glm::vec3{0.f, 0.f, down};
    if (!key || (r_perf_mask & 1))
    {
        return worldtrace::world(from, to);
    }
    za::Vector<FloorLine>& slots = floorLines.slots;
    if (slots.size() != blobSlots)
    {
        slots.assign(blobSlots, FloorLine{});
    }
    const auto address = reinterpret_cast<unsigned long long>(key);
    FloorLine& slot    = slots[static_cast<za::SizeT>(((address >> 4) * 2654435761ull) >> 7) & (blobSlots - 1)];
    if (slot.ent != key || slot.from != from || slot.down != down)
    {
        slot.ent  = key;
        slot.from = from;
        slot.down = down;
        slot.tr   = worldtrace::worldOnly(from, to);
    }
    if (slot.tr.startsolid)
    {
        return slot.tr;
    }
    if (floorLines.bands.empty() || from.x != to.x || from.y != to.y)
    {
        return worldtrace::withBrushBoxes(slot.tr, from, to, floorLines.brushes);
    }

    // Keep brush order for equal hit fractions. The original box and hull
    // tests below still decide every hit, including on the band boundaries.
    auto&     nearby = floorLines.nearby;
    const int x      = brushBand(from.x);
    const int y      = brushBand(from.y);
    nearby.clear();
    za::SizeT base = 0;
    for (const BrushBands& group : floorLines.bands)
    {
        for (za::U64 bits = group.bits[0][x] & group.bits[1][y]; bits != 0; bits &= bits - 1)
        {
            nearby.pushBack(floorLines.brushes[base + static_cast<za::SizeT>(ZA_CTZLL(bits))]);
        }
        base += 64;
    }
    return nearby.empty() ? slot.tr : worldtrace::withBrushBoxes(slot.tr, from, to, nearby);
}

// A disc on the floor below `from`, fading with the height above it beyond `lift` (gone at
// `range` units), moved by `shift`. `key`: the entity it is for, its line kept (floorLine).
void blob(const glm::vec3& from,
          float            radius,
          float            range,
          float            strength,
          const glm::vec3& shift = glm::vec3{0.f},
          float            lift  = 0.f,
          const entity_t*  key   = nullptr)
{
    const trace_t tr = floorLine(key, from, range + lift);
    if (tr.fraction >= 1.f || tr.startsolid)
    {
        return;
    }

    const glm::vec3 n = worldtrace::normal(tr);
    if (n.z < 0.7f)
    {
        return; // not a floor
    }

    const float     height = za::max(0.f, tr.fraction * (range + lift) - lift);
    const float     alpha  = strength * za::max(0.f, 1.f - height / range);
    const glm::vec3 centre = worldtrace::endPos(tr) + n * 0.25f + shift;
    const glm::vec3 u      = glm::normalize(glm::cross(n, glm::vec3{0.f, 1.f, 0.f} + n * 0.001f)) * radius;
    const glm::vec3 v      = glm::cross(n, u);

    const glm::vec4   color{0.f, 0.f, 0.f, alpha};
    const gfx::Vertex c[4] = {{centre - u - v, {-1.f, -1.f}, color},
                              {centre + u - v, {1.f, -1.f}, color},
                              {centre + u + v, {1.f, 1.f}, color},
                              {centre - u + v, {-1.f, 1.f}, color}};
    for (int i : {0, 1, 2, 0, 2, 3})
    {
        vertices.pushBack(c[i]);
    }
}

// Monsters and items: alias models in the scene, not the player's own, not the flames and beams
// Quake marks as casting no shadow, not see-through ones.
void entityBlobs()
{
    const int visible = cl_numvisedicts;
    indexBrushes(visible);
    for (int i = 0; i < visible; i++)
    {
        const entity_t* e = cl_visedicts[i];
        // Alias models, and the brush models of ammo and health boxes (maps/b_*.bsp).
        const bool itemBox = e->model && e->model->type == mod_brush &&
                             !qvr::modelmeta::has(e->model, qvr::modelmeta::Trait::Submodel) && e->model != cl.worldmodel;
        if (!e->model || (e->model->type != mod_alias && !itemBox) || (e->model->flags & MOD_NOSHADOW) ||
            e == &cl_entities[cl.viewentity] || VR_IsViewEntity(e) || e->alpha != ENTALPHA_DEFAULT)
        {
            continue;
        }

        const float     scale = VR_EntityScale(e);
        const glm::vec3 mins{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
        const glm::vec3 maxs{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
        const float     width = za::max(maxs.x - mins.x, maxs.y - mins.y) * scale;
        if (width < 4.f)
        {
            continue; // nails, gibs' bits
        }
        const float radius = za::clamp(width * 0.45f, 4.f, 40.f);

        // Away from the light, the more so the more directional it is.
        const glm::vec4 light = modellight::direction(e);
        const glm::vec3 shift = glm::vec3{-light.x, -light.y, 0.f} * (radius * 0.4f * light.w);

        // From the origin: a monster's is its middle, an item's its base (the model's own bounds
        // may reach below the floor).
        const glm::vec3 from{e->origin[0], e->origin[1], e->origin[2] + 8.f};
        blob(from, radius, 128.f, 0.6f, shift, 8.f + za::max(0.f, -mins.z * scale), e);
    }
}

void build()
{
    vertices.clear();

    // vr_blob_shadows: 0 none, 1 always, 2 only where real shadows do not fall: the map lights cast
    // the shadows of moving things (vr_shadow_maplights), and the player's (vr_shadow_self).
    const int  blobs       = static_cast<int>(vr_blob_shadows.value);
    const bool realShadows = vr_shadow_maplights.value > 0.f;
    if (blobs <= 0)
    {
        return;
    }
    const bool playerBlobs  = blobs == 1 || !(realShadows && vr_shadow_self.value > 0.f);
    const bool entityBlobs_ = blobs == 1 || !realShadows;

    const hands::State& s    = hands::current();
    const int           mode = playerBlobs ? static_cast<int>(vr_player_shadows.value) : 0;
    if (s.valid && (mode == 2 || mode == 3))
    {
        blob(s.playerOrigin, 14.f, 256.f, 0.65f);
    }
    if (s.valid && (mode == 1 || mode == 3))
    {
        for (const glm::vec3& hand : s.pos)
        {
            blob(hand, 3.5f, 96.f, 0.7f);
        }
    }
    if (vr_entity_shadows.value && entityBlobs_)
    {
        worldtrace::brushBoxes(floorLines.brushes);
        entityBlobs();
    }
}

} // namespace

// From VR_DrawSceneOpaque (vr_text3d.cpp).
void shadows::draw()
{
    QVR_GPU_PROFILE("blob shadows");
    if (!vrActive() || !cl.worldmodel)
    {
        return;
    }

    if (builtFrame != host_framecount || builtSeat != seat::current().index)
    {
        builtFrame = host_framecount;
        builtSeat  = seat::current().index;
        build();
    }
    if (vertices.empty())
    {
        return;
    }

    gfx::draw(vertices,
              gfx::sceneViewProjection(),
              {.shade = gfx::Shade::SoftEdge, .blend = gfx::Blend::Alpha, .depthTest = true, .depthWrite = false});
}
