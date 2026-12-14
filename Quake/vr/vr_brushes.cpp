// vr_brushes.cpp -- runtime brushes (vr_brushes.hpp; docs/vr-port/BRUSH_TOOL.md): the brush (planes, textures,
// alignment) and its .map text, the brushes of the map (each an entity, func_qvr_brush), the brush model made from a
// brush (planes, hulls 0/1/2 as chains, faces), its slot in the brush buffers (vertices, indices, draw commands, its
// flat light) and the vr_brush_* commands.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "vr_alloccount.h"
#include "vr_brushes.hpp"
#include "vr_brushes_internal.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_trace.hpp"
#include "vr_worldcells.hpp"

#include "vr_box3d.hpp"
#include "vr_brushbake.hpp"
#include "vr_brushlight.hpp"
#include "vr_worldrelight.hpp"
#include "vr_carveperf.hpp"
#include "vr_jobs.hpp" // (geomodperf2: the light laid out on the pool)
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_decals.hpp"
#include "vr_files.hpp"
#include "vr_ledges.hpp"
#include "vr_lightfixtures.hpp"
#include "vr_mem.hpp"
#include "vr_modelcollide.hpp"
#include "vr_nav.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_water.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_api_progs.h"
#include "vr_api_proto.h"
#include "progdefs.h"
#include "q_gltypes.h"
#include "vr_api_render.h"
#include "vr_engine_render.hpp"

#include <stdio.h>
#include <stdlib.h>

namespace qvr::brushes
{
using namespace detail;

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The brushes of the map.

// carvefast3: a part of a slot's lightmap rectangle (x, y, w, h in it; w 0: none): where a bake changed a brush's
// light, which is all its fade writes (R_RuntimeBrushLightmapPart).
struct SlotPart
{
    int rect[4]{0, 0, 0, 0};

    [[nodiscard]] bool empty() const
    {
        return rect[2] <= 0 || rect[3] <= 0;
    }

    void grow(const SlotPart& o)
    {
        if (o.empty())
        {
            return;
        }
        if (empty())
        {
            *this = o;
            return;
        }
        const int x0 = za::min(rect[0], o.rect[0]), y0 = za::min(rect[1], o.rect[1]);
        const int x1 = za::max(rect[0] + rect[2], o.rect[0] + o.rect[2]);
        const int y1 = za::max(rect[1] + rect[3], o.rect[1] + o.rect[3]);
        rect[0]      = x0;
        rect[1]      = y0;
        rect[2]      = x1 - x0;
        rect[3]      = y1 - y0;
    }
};

constexpr SlotPart wholeSlot{{0, 0, brushlight::rectWidth, brushlight::rectHeight}};

// ... the smallest part outside which rectangles `a` and `b` are equal (empty: equal all over).
[[nodiscard]] SlotPart differing(const unsigned* a, const unsigned* b)
{
    const int w = brushlight::rectWidth, h = brushlight::rectHeight;
    int       x0 = w, x1 = -1, y0 = h, y1 = -1;
    for (int r = 0; r < h; r++)
    {
        const unsigned* pa = a + r * w;
        const unsigned* pb = b + r * w;
        if (!ZA_MEMCMP(pa, pb, static_cast<za::SizeT>(w) * sizeof(unsigned)))
        {
            continue;
        }
        int i = 0, k = w - 1;
        while (pa[i] == pb[i])
        {
            i++;
        }
        while (pa[k] == pb[k])
        {
            k--;
        }
        x0 = za::min(x0, i);
        x1 = za::max(x1, k);
        y0 = za::min(y0, r);
        y1 = r;
    }
    return x1 < 0 ? SlotPart{} : SlotPart{{x0, y0, x1 - x0 + 1, y1 - y0 + 1}};
}

struct Entry
{
    Brush                brush;
    int                  edict{0};
    qmodel_t*            model{nullptr};
    za::UniquePtr<Built> built;
    za::UniquePtr<Built> retired; // the one before (a pointer into it kept a frame somewhere is still good)
    za::U32              revision{0};
    bool                 dirty{false}; // its slot to write (upload)
    // geomodperf3: made but not shown yet (create's `hidden`: a crater's pieces, made over a few frames): its entity
    // has no model and is not linked (not sent, not drawn, not collided) until show(); a save leaves it out.
    bool hidden{false};
    int  modelIndex{0}; // its model's precache index (the server's; show() sets the entity's model from it)
    // Its light (vr_brushlight.cpp): its faces' lightmaps in its slot's rectangle and their texels (the seed,
    // then the bake's), laid out at its upload after each change of its faces (lightReady false); the serial its bake
    // carries (a result for an older layout dropped); rebake: a brush near it changed (its shadows).
    za::Vector<brushlight::Map> maps;
    brushlight::Texels          texels;
    bool                        lightReady{false};
    bool                        baked{false};
    bool    fullBake{false}; // its light light.exe's (the relit world's: vr_brushbake.cpp), not the game's bake
    bool    rebake{false};
    za::U32 lightSerial{0};
    // geomodrelight2: a bake come while it was shown fades in from what it showed (fadeFrom: its slot's light texels
    // then; empty: no fade) over vr_brush_bake_world_fade, in vr_brush_bake_world_steps lightmap writes (bakeFades).
    za::Vector<unsigned> fadeFrom;
    double               fadeStart{0.0};
    int                  fadeStep{-1};
    // carvefast3: ... the parts of its rectangle the fade's bakes changed (the texels', the light directions'): all a
    // step writes; and the directions written for this fade already (once: they do not fade)
    SlotPart fadeLight, fadeLux;
    bool     fadeLuxDone{false};
    // geomodquest: its slot in the brush buffers (any free one, not its id's: a swap's brushes are written beside the
    // ones they replace), the revision written there (ready: the slot holds its model), the key of its light's layout
    // on the job pool (0: none under way), and staged: a swap's brush prepared before it is made (Swap; no model, no
    // entity, not in the registry: registry.staged's).
    int     slot{-1};
    za::U32 uploaded{0};
    za::U32 layKey{0};
    bool    staged{false};
    // geomodcap2: a world piece's (geomod's world, bedrock and core pieces: groupable) own model (no precached name, no
    // entity: built in world space), drawn and collided through its group's (Group), its index there (-1: none); its
    // slot's draw commands as written (copied into its group's).
    za::UniquePtr<qmodel_t>            own;
    int                                group{-1};
    za::Vector<bmodel_draw_indirect_t> cmds;
};

// geomodcap2: the world pieces of a cell of the world (groupCell units a side) as one model (`*qvrgroup/<n>`, n its
// index + 1: their faces, their hulls a tree over them: merge) and one entity (SOLID_BSP, at the origin), so a crater's
// hundreds of pieces cost the frame (QuakeC's, the physics', the messages', the client's entities) a few entities, not
// hundreds, and take no model names. Its draw commands its shown members' (their slots' commands copied in turn, by
// texture type) in a run of the groups' commands (r_brush.c's after the slots'). Made again when a member comes, goes,
// changes or shows (hullDirty: the model, its revision; cmdDirty: the commands, a member's slot written).
constexpr float groupCell = 512.f;

struct Group
{
    glm::ivec3             cell{0};
    za::Vector<int>        members; // brush ids
    za::Vector<int>        parts;   // ... the ones in its model (shown, solid or drawn), in its order
    qmodel_t*              model{nullptr};
    int                    modelIndex{0};
    int                    edict{0};
    za::UniquePtr<Built>   built, retired;
    za::Vector<int>        used;                        // its model's texture of each of its commands
    za::Vector<texture_t*> cmdTextures;                 // ... each command's texture
    za::Vector<texture_t*> textures;                    // its model's: its faces' (merge's), then cmdTextures
    int                    texofs[TEXTYPE_COUNT + 1]{}; // its commands' by texture type
    za::U32                revision{0};
    bool                   hullDirty{false};
    bool                   cmdDirty{false};
    int                    cmdFirst{-1}; // its run of the groups' commands (-1: none)
    int                    cmdCount{0};
    za::U32                drawSerial{0}; // darksquare: changes each time they are written (groupDrawSerial)
    // geomoddraw: its parts' boxes as a tree (partNodes[0] the root; a leaf's parts partOrder[first, first + count)),
    // so a trace meets the parts its way only (clipBox), not each of a crater's hundreds
    struct PartNode
    {
        glm::vec3 lo{0.f}, hi{0.f};
        int       child[2]{-1, -1};
        int       first{0}, count{0};
    };
    za::Vector<PartNode> partNodes;
    za::Vector<int>      partOrder; // brush ids
};

// carvefast4: a group's model as a swap's commit will leave it, merged ahead on the job pool (mergeBody): its cell,
// the parts foreseen in their order (the group's members less the swap's removes, then its made pieces: remakeGroup
// takes the model only if its parts are exactly these), the model less its surfaces, and what mergeSurfaces needs.
struct GroupAhead
{
    glm::ivec3               cell{0};
    za::Vector<const Built*> parts;
    za::UniquePtr<Built>     built;
    MergeLinks               links;
};

// A run of the groups' commands let go (taken again slotRest frames later: the frames in flight may draw from it).
struct CmdRun
{
    int first{0}, count{0}, freedAt{0};
};

// An edit undone by vr_brush_undo: a brush made (undone: removed), changed or removed (undone: back as it was before).
struct UndoStep
{
    enum class Kind : int
    {
        Made,
        Changed,
        Removed
    } kind{Kind::Made};
    int   id{0};
    Brush before;
};
constexpr za::SizeT undoDepth = 64;

// The listen server's brushes by id - 1 (an id: a slot in the brush buffers), the main thread's. Emptied with the world.
struct Registry
{
    za::Vector<za::UniquePtr<Entry>> entries;
    za::Vector<UndoStep>             undo;              // oldest first, up to undoDepth
    bool                             undoing{false};    // (an undo's own edits not recorded)
    za::U32                          revisions{0};      // the models made (each its own revision)
    za::U32                          worldRevisions{0}; // skylight3: ... those of the world's pieces and their groups
    za::U32                          groupDraws{0};     // the groups' commands written (each its group's drawSerial)
    bool sweep{false};      // a world began: its brush entities without a brush removed (a saved game's), once
    bool uploadAll{false};  // the map's buffers made again (R_NewMap): every slot written again
    int  lastSpawned{0};    // vr_brush_spawn's last thing (vr_brush_ent last)
    char texture[16]{};     // the texture new brushes get
    bool loadedSave{false}; // this world is a saved game's (its brushes from it: no brush file loaded for it)
    const qmodel_t* reserveWorld{nullptr}; // the world whose load made the brush buffers' reserve (R_NewMap)
    // geomodcap: the slots the reserve's next build makes (0: a map's load's own), its growths this map and their
    // time; the models' room for brush ids (worked out once a host frame)
    int                wantSlots{0};
    int                grown{0};
    double             grownMs{0.0};
    double             grownRebuildMs{0.0}; // perfnight_pc: the last growth's buffers made again, its slots written
    double             grownSlotsMs{0.0};
    int                roomFrame{-1};
    int                room{0};
    za::Vector<za::U8> slotUsed;    // geomodquest: the slots taken (by index)
    za::Vector<int>    slotFreedAt; // ... the host frame each was let go in (taken again frames later)
    // The swaps' brushes prepared (Swap, by key), and the keys and staged revisions given out (a staged brush's
    // revision is its own count's: editSerial unchanged until it is made).
    za::Vector<za::UniquePtr<Entry>> staged;
    za::Vector<za::U32>              stagedKeys; // (staged's)
    za::U32                          nextStagedKey{0};
    za::U32                          stagedRevisions{0x80000000u};
    // geomodcap2: the groups (by index), the runs of their commands let go, the pieces' models no brush has now (taken
    // again: never freed while a map lasts, a pointer to one kept somewhere stays good), a batch's depth (the groups
    // made again at its end, not at each change), and the brush names (`*qvrbrush/`, `*qvrgroup/`) precached
    za::Vector<za::UniquePtr<Group>>    groups;
    za::Vector<CmdRun>                  freedRuns;
    za::Vector<za::UniquePtr<qmodel_t>> spareModels;
    int                                 batch{0};
    // geomoddraw: the boxes rebakeNear was given in a batch, as one (flushRebake at its end: each brush near a crater
    // marked once, not once a piece made or removed: a dense crater's hundreds walked for each)
    glm::vec3 rebakeLo{1.f}, rebakeHi{0.f};
    bool      rebakeHeld{false}; // carvefast: ... and a crater's batches' as one, at its end (holdRebakes)
    // carvefast3: vr_brush_rebake check's (every brush baked again): the bakes landed, those that changed their
    // brush's light, the check under way
    int  bakeLanded{0}, bakeChanged{0};
    bool rebakeCheck{false};
    // carvefast3: worldrelight::changes() as the brushes' bakes were last held against it, and a bake landed that a
    // surface's relight has overtaken (frame: the brushes whose bake read a surface relit since, baked again)
    za::U32         worldLightSeen{0};
    bool            worldLightStale{false};
    int             brushNames{0};
    za::Vector<int> fading; // geomodrelight2: the brushes whose bake is fading in (bakeFades)
    // geomodperf4: each edict's brush id (ofEntity, run on every edict freed), made again from the entries when stale
    // (an entry given an edict marks it; a name the entry no longer holds is found stale at the lookup)
    za::Vector<int> byEdict;
    bool            byEdictStale{true};
    // carvefast4: the swaps whose groups are being merged on the pool (waited for before any Built is freed:
    // aheadWait), the one being committed (remakeGroup takes its models), the counts, and a test's check
    za::Vector<GroupsAhead*> aheadRunning;
    GroupsAhead*             aheadReady{nullptr};
    AheadStats               aheadStats;
    bool                     aheadChecking{false};
};
Registry registry;

// A saved game's brush lines, read before its load (VR_ReadSaveInfo) for after it (VR_OnLoadGame); the text a save
// writes (saveLines). The main thread's.
struct SaveState
{
    za::String pending; // the loading save's brushes' text (allToText's)
    bool       have{false};
    za::String lines; // saveLines' last
};
SaveState saveState;

// The world's textures a brush may have (usableTexture), in its order, and its default (the most used plain one), found
// once a world (the panel asks each frame): the main thread's. Emptied at a map change (the world's textures go with
// the hunk; a later world may be in the same slot) and a game directory change.
struct TextureCache
{
    const qmodel_t*        world{nullptr};
    za::Vector<texture_t*> usable;
    char                   defaultName[16]{};
    auto                   members()
    {
        return mem::list(world, usable, defaultName);
    }
};
mem::Cache<TextureCache> textureCache{"brush textures", mem::MapChange | mem::GameDirChange};

// A brush's lit faces as its bake is queued (frame; the queue keeps its own copy): the main thread's.
struct BakeScratch
{
    za::Vector<brushlight::Face> faces;
    za::Vector<unsigned>         blend; // a fade's step (bakeFades)
    za::Vector<unsigned>         drawn; // a slot's light in the shader's layout (drawnLight)
    auto                         members()
    {
        return mem::list(faces, blend, drawn);
    }
};
mem::Scratch<BakeScratch> bakeScratch{"brush bakes"};

// lmcolour: an entry's light texels (its maps' layout, as the bake writes them) as its slot is written: a map of 3 or
// 4 styles in the shader's (brushlight::drawnTexels); `light` itself when every map reads as written.
[[nodiscard]] const unsigned* drawnLight(const za::Vector<brushlight::Map>& maps, const unsigned* light, za::SizeT n)
{
    if (!light || n != static_cast<za::SizeT>(brushlight::rectWidth * brushlight::rectHeight) ||
        !brushlight::drawnDiffers(maps))
    {
        return light;
    }
    za::Vector<unsigned>& d = bakeScratch.drawn;
    d.resize(n);
    brushlight::drawnTexels(maps, light, d.data());
    return d.data();
}

} // namespace

namespace detail
{
struct GroupsAhead
{
    za::Vector<GroupAhead> items;
    jobs::Future<void>     job;
};
} // namespace detail

namespace
{

// carvefast4: the pool's merges of groups ahead waited for (they read the brushes' models: before one is freed or made
// again, as brushlight::sync for the bake). Nothing running: nothing.
void aheadWait()
{
    for (GroupsAhead* a : registry.aheadRunning)
    {
        if (a->job.valid())
        {
            a->job.wait();
        }
    }
    registry.aheadRunning.clear();
}

void recordUndo(UndoStep::Kind kind, int id, const Brush* before)
{
    if (registry.undoing)
    {
        return;
    }
    if (registry.undo.size() >= undoDepth)
    {
        registry.undo.erase(registry.undo.begin());
    }
    UndoStep s;
    s.kind = kind;
    s.id   = id;
    if (before)
    {
        s.before = *before;
    }
    registry.undo.pushBack(ZA_MOVE(s));
}

[[nodiscard]] Entry* entryOf(int id)
{
    if (id <= 0 || id > static_cast<int>(registry.entries.size()))
    {
        return nullptr;
    }
    return registry.entries[static_cast<za::SizeT>(id - 1)].get();
}

// geomodcap: the budget a PC's or a Quest's brushes get (vr_brush_budget_mb 0), megabytes; the ids kept back from the
// models' lists (the precache's, the known models') for the models a map precaches later.
#ifdef __ANDROID__
constexpr double budgetMbDefault = 96.0;
#else
constexpr double budgetMbDefault = 256.0;
#endif
constexpr int roomMargin = 128;

// geomodcap: the most slots the reserve may grow to this map (the budget over a slot's bytes; the lightmap's room).
[[nodiscard]] int maxSlots()
{
    const double mb = vr_brush_budget_mb.value > 0.f ? static_cast<double>(vr_brush_budget_mb.value) : budgetMbDefault;
    const double bytes = mb * 1048576.0 / static_cast<double>(za::max(R_RuntimeBrushSlotBytes(), 1));
    return R_RuntimeBrushSlotsFor(static_cast<int>(za::min(bytes, static_cast<double>(QVR_BRUSH_MAX_SLOTS))));
}

[[nodiscard]] bool drawing();                         // (below)
void               writeSlots(bool all, bool settle); // (below)
void               syncGroups(bool commands = false); // (below)
// Whether the reserve drawn from here is this map's (made at its load: R_NewMap), so it can grow.
[[nodiscard]] bool reserveHere();
// geomodcap: the reserve grown (doubled, up to maxSlots); false: it can't. Below.
bool grow();

// geomodquest: a free slot taken, -1: none (geomodcap: the reserve grown first when it has none). The lowest let go at
// least slotRest host frames ago (the frames in flight may still draw from it: its writes are unsynchronized,
// r_brush_runtime.c), else the lowest. Before the reserve is made for this map (a saved game's brushes made before the
// client's load) or with none drawn here, any up to maxSlots (the map's load makes as many as were taken).
constexpr int slotRest = 4;

[[nodiscard]] int takeSlot()
{
    const bool here = reserveHere();
    const int  cap  = here ? R_RuntimeBrushReserve()->slots : maxSlots();
    if (static_cast<int>(registry.slotUsed.size()) < cap)
    {
        registry.slotUsed.resize(static_cast<za::SizeT>(cap), 0);
        registry.slotFreedAt.resize(static_cast<za::SizeT>(cap), -slotRest);
    }
    int taken = -1;
    for (int i = 0; i < cap && i < static_cast<int>(registry.slotUsed.size()); i++)
    {
        taken = registry.slotUsed[static_cast<za::SizeT>(i)] ? taken : i;
        if (taken >= 0)
        {
            break;
        }
    }
    if (taken < 0 && here && grow())
    {
        return takeSlot(); // (the new slots, free)
    }
    int resting = -1;
    for (int i = 0; i < cap; i++)
    {
        const za::SizeT k = static_cast<za::SizeT>(i);
        if (registry.slotUsed[k])
        {
            continue;
        }
        if (host_framecount - registry.slotFreedAt[k] < slotRest)
        {
            resting = resting < 0 ? i : resting;
            continue;
        }
        registry.slotUsed[k] = 1;
        return i;
    }
    if (resting >= 0)
    {
        registry.slotUsed[static_cast<za::SizeT>(resting)] = 1;
    }
    return resting;
}

void freeSlot(int slot)
{
    if (slot >= 0 && slot < static_cast<int>(registry.slotUsed.size()))
    {
        registry.slotUsed[static_cast<za::SizeT>(slot)]    = 0;
        registry.slotFreedAt[static_cast<za::SizeT>(slot)] = host_framecount;
    }
}

za::U32 slotsEmptied = 1; // seat-shared: the slots' epoch (reset: every slot free again)

[[nodiscard]] int idFromName(const char* name)
{
    const za::SizeT n = ZA_STRLEN(modelPrefix);
    if (ZA_STRNCMP(name, modelPrefix, n) != 0)
    {
        return 0;
    }
    return atoi(name + n);
}

// geomodcap2: the group whose model's name it is (`*qvrgroup/<n>`), null: none.
[[nodiscard]] Group* groupFromName(const char* name)
{
    const za::SizeT n = ZA_STRLEN(groupPrefix);
    if (!name || ZA_STRNCMP(name, groupPrefix, n) != 0)
    {
        return nullptr;
    }
    const int k = atoi(name + n) - 1;
    return k >= 0 && k < static_cast<int>(registry.groups.size()) ? registry.groups[static_cast<za::SizeT>(k)].get() : nullptr;
}

// A brush's or a group's model name (the models' room counts them apart from the map's own).
[[nodiscard]] bool isBrushName(const char* name)
{
    return idFromName(name) > 0 || !ZA_STRNCMP(name, groupPrefix, ZA_STRLEN(groupPrefix));
}

[[nodiscard]] Group* groupOf(const qmodel_t* model)
{
    Group* g = model && model->name[0] == '*' ? groupFromName(model->name) : nullptr;
    return g && g->model == model ? g : nullptr;
}

// geomodcap: the brush ids the models' lists have room for (each id its own model, `*qvrbrush/<id>`: a precache slot
// and a known model): theirs less the other models' and roomMargin; and as many as the server info's message has room
// for (a saved game's, a joining client's: every model's and sound's name in one reliable message, MAX_MSGLEN; a
// brush's name about nameBytes), less the other names and serverInfoMargin. Worked out once a host frame.
constexpr int nameBytes        = 16;
constexpr int serverInfoMargin = 16384;

[[nodiscard]] int modelRoom()
{
    if (registry.roomFrame == host_framecount)
    {
        return registry.room;
    }
    int other = 0, names = 0; // (the precache list's models that aren't brushes': the server's, else the client's)
    registry.brushNames = 0;
    for (int i = 1; i < MAX_MODELS; i++)
    {
        const char* name = sv.active ? sv.model_precache[i] : (cl.model_precache[i] ? cl.model_precache[i]->name : nullptr);
        if (!name)
        {
            break;
        }
        const bool brush = isBrushName(name);
        other += brush ? 0 : 1;
        registry.brushNames += brush ? 1 : 0;
        names += brush ? 0 : static_cast<int>(ZA_STRLEN(name)) + 1;
    }
    for (int i = 1; sv.active && i < MAX_SOUNDS && sv.sound_precache[i]; i++)
    {
        names += static_cast<int>(ZA_STRLEN(sv.sound_precache[i])) + 1;
    }
    const int message = (MAX_MSGLEN - serverInfoMargin - names) / nameBytes;
    int       known   = 0; // (the known models that aren't brushes')
    for (int i = 0; i < Mod_KnownCount(); i++)
    {
        const qmodel_t* m = Mod_KnownModel(i);
        known += m && m->name[0] && !isBrushName(m->name) ? 1 : 0;
    }
    registry.room = za::max(za::min(za::min(MAX_MODELS - 1 - other, Mod_KnownMax() - known) - roomMargin, message), 0);
    registry.roomFrame = host_framecount;
    return registry.room;
}

[[nodiscard]] bool reserveHere()
{
    return drawing() && registry.reserveWorld == cl.worldmodel && (!sv.active || sv.worldmodel == cl.worldmodel);
}

bool grow()
{
    const int had  = R_RuntimeBrushReserve()->slots;
    const int want = R_RuntimeBrushSlotsFor(za::min(za::max(had * 2, 64), maxSlots()));
    if (!reserveHere() || want <= had)
    {
        return false;
    }
    const double t0 = Sys_DoubleTime();
    brushlight::sync(); // (the bake on the pool reads the slots)
    const double t1    = Sys_DoubleTime();
    registry.wantSlots = want;
    const bool   kept  = R_RuntimeBrushRebuild() != 0;
    const double t2    = Sys_DoubleTime();
    if (kept) // brushgrow: grown in place, the slots as they were: the groups' commands written again now
    {
        syncGroups(true);
    }
    else // Every brush written into its slot again now (not drawn until then: no frame without them).
    {
        registry.uploadAll = false;
        writeSlots(true, false);
    }
    const double ms = (Sys_DoubleTime() - t0) * 1000.0;
    registry.grown++;
    registry.grownMs += ms;
    registry.grownRebuildMs = (t2 - t1) * 1000.0;
    registry.grownSlotsMs   = ms - (t2 - t0) * 1000.0;
    Con_DPrintf("brushes: room for %d made (%d before, %d brushes), %.1f ms (bake wait %.1f, rebuild %.1f, slots %.1f)\n",
                R_RuntimeBrushReserve()->slots,
                had,
                count(),
                ms,
                (t1 - t0) * 1000.0,
                (t2 - t1) * 1000.0,
                ms - (t2 - t0) * 1000.0);
    return R_RuntimeBrushReserve()->slots > had;
}

} // namespace

// How many brushes the map may have at once (geomodcap): as many as the budget's slots (the reserve grows to them).
// geomodcap2: a world piece takes no model name (its group's model draws it); the others' names are counted as they
// are precached (placeEntity: the models' lists' room).
int capacity()
{
    return maxSlots();
}

void reserveStats(ReserveStats& out)
{
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    out.slots                    = reserveHere() ? r->slots : 0;
    out.maxSlots                 = maxSlots();
    out.modelRoom                = modelRoom();
    out.slotBytes                = R_RuntimeBrushSlotBytes();
    out.lightmapBytes            = R_LightmapBytes();
    out.grown                    = registry.grown;
    out.grownMs                  = registry.grownMs;
}

int takeRenderSlot()
{
    return takeSlot();
}

void freeRenderSlot(int slot)
{
    freeSlot(slot);
}

za::U32 slotEpoch()
{
    return slotsEmptied;
}

namespace
{

// What else keeps things of a model learns that it changed: the ledges (climbing), the held weapons' triangles, the
// decals on its old faces (only those: the world's beside it stay).
void forgetModel(qmodel_t* mod, int id, const glm::vec3& oldLo, const glm::vec3& oldHi)
{
    ledges::forget(mod);
    modelcollide::forget(mod);
    if (oldLo.x <= oldHi.x)
    {
        decals::removeOn(id, oldLo - glm::vec3{2.f}, oldHi + glm::vec3{2.f});
    }
}

// geomodcap2: a brush its cell's group draws and collides (a carve's world pieces: not an entity's, not a tool's).
[[nodiscard]] bool groupable(const Brush& b)
{
    return b.group == geomod::worldGroup || b.group == geomod::bedrockGroup || b.group == geomod::coreGroup;
}

// worldcells: brush `id`'s place in the cells' index (vr_worldcells.hpp) made its built shape's now (none: empty or
// gone), padded a unit (a point on a face still finds it), and the cells it left and took changed. The registry's
// entries only (a staged one is not a brush yet).
void placeInCells(const int id, const Built* built)
{
    cells::DynIndex& d = cells::brushIndex();
    const za::SizeT  k = static_cast<za::SizeT>(id);
    if (k < d.lo.size() && d.lo[k].x <= d.hi[k].x && d.world == cells::grid().world)
    {
        cells::changed(d.lo[k], d.hi[k], cells::KindBrush);
    }
    if (built && !built->surfaces.empty())
    {
        const glm::vec3 lo = built->origin + built->mins - 1.f, hi = built->origin + built->maxs + 1.f;
        cells::place(d, id, lo, hi);
        cells::changed(lo, hi, cells::KindBrush);
    }
    else
    {
        cells::place(d, id, glm::vec3{1.f}, glm::vec3{0.f});
    }
}

// The brushes near the box lo..hi (where `e` was or is) baked again: its shadows on them (lo.x > hi.x: none).
// carvefast3: whether a surface whose light `e`'s bake read was relit after that bake was queued.
// (One with a bake queued since: that bake's stamp, so a bake under way is not begun again for a change it has.)
[[nodiscard]] bool worldLightOvertook(const Entry& e)
{
    const za::U32 stamp = za::max(e.texels.worldStamp, brushlight::queuedStamp(e.brush.id));
    for (const int item : e.texels.worldReads)
    {
        if (worldrelight::changedAt(item) > stamp)
        {
            return true;
        }
    }
    return false;
}

void rebakeNear(const Entry* e, const glm::vec3& lo, const glm::vec3& hi)
{
    if (lo.x > hi.x)
    {
        return;
    }
    if (registry.batch > 0 || registry.rebakeHeld) // (geomoddraw: the batch's boxes as one, at its end)
    {
        const bool any    = registry.rebakeLo.x <= registry.rebakeHi.x;
        registry.rebakeLo = any ? glm::min(registry.rebakeLo, lo) : lo;
        registry.rebakeHi = any ? glm::max(registry.rebakeHi, hi) : hi;
        return;
    }
    const glm::vec3 reach{vr_brush_bake_reach.value};
    // (worldcells: the brushes in the cells within reach, not every brush)
    cells::forEachIn(cells::brushIndex(),
                     lo - reach,
                     hi + reach,
                     [&](int id)
    {
        Entry* other = id <= static_cast<int>(registry.entries.size())
                           ? registry.entries[static_cast<za::SizeT>(id - 1)].get()
                           : nullptr;
        if (other && other != e && other->built && !other->built->surfaces.empty())
        {
            const glm::vec3 olo = other->built->origin + other->built->mins, ohi = other->built->origin + other->built->maxs;
            if (glm::all(glm::lessThan(olo, hi + reach)) && glm::all(glm::greaterThan(ohi, lo - reach)))
            {
                other->rebake = true;
            }
        }
    });
}

// The model of `e` made again from its brush (or empty), in place. `texturesOnly`: only its faces' textures changed
// (Paint, vr_brush_texture): its revision kept and nothing else told (Box3D's hulls, the ledges, the held weapons'
// triangles, the marks on it all stay as they are).
void rebuild(Entry& e, bool empty, bool texturesOnly = false)
{
    brushlight::sync(); // (the bake on the pool reads the brushes' models: stopped first)
    aheadWait();        // (carvefast4: ... and a swap's groups being merged there)
    glm::vec3 oldLo{1.f}, oldHi{0.f};
    if (e.built && !e.built->surfaces.empty())
    {
        oldLo = e.built->origin + e.built->mins;
        oldHi = e.built->origin + e.built->maxs;
    }
    e.retired = ZA_MOVE(e.built);
    e.built   = za::makeUnique<Built>();
    build(empty ? nullptr : &e.brush, *e.built, groupable(e.brush));
    if (!texturesOnly)
    {
        e.revision = ++registry.revisions;
        registry.worldRevisions += geomod::isWorldPiece(e.brush.group) ? 1u : 0u;
        if (e.brush.id > 0 && e.brush.id <= static_cast<int>(registry.entries.size()) &&
            registry.entries[static_cast<za::SizeT>(e.brush.id - 1)].get() == &e)
        {
            placeInCells(e.brush.id, empty ? nullptr : e.built.get());
        }
    }
    if (e.model)
    {
        apply(e.model, e.built.get(), e.brush.id);
        if (!texturesOnly)
        {
            forgetModel(e.model, e.brush.id, oldLo, oldHi);
        }
    }
    if (!texturesOnly)
    {
        // Its light laid out again at its upload; the brushes near where it was and is baked again (its shadows on them).
        e.lightReady = false;
        e.baked      = false;
        e.lightSerial++;
        brushlight::cancel(e.brush.id);
        glm::vec3 lo = oldLo, hi = oldHi;
        if (!e.built->surfaces.empty())
        {
            const glm::vec3 nlo = e.built->origin + e.built->mins, nhi = e.built->origin + e.built->maxs;
            lo = lo.x <= hi.x ? glm::min(lo, nlo) : nlo;
            hi = oldLo.x <= oldHi.x ? glm::max(hi, nhi) : nhi;
        }
        rebakeNear(&e, lo, hi);
    }
    e.dirty    = true;
    e.uploaded = 0; // (apply drew it from nothing: its slot written before it is drawn again)
}

// Whether two brushes' faces have the same texture alignment (their lightmaps' luxels in the same places).
[[nodiscard]] bool sameAlignment(const Brush& a, const Brush& b)
{
    if (a.faces.size() != b.faces.size())
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.faces.size(); i++)
    {
        const Face& f = a.faces[i];
        const Face& g = b.faces[i];
        if (f.uAxis != g.uAxis || f.vAxis != g.vAxis || f.uOffset != g.uOffset || f.vOffset != g.vOffset ||
            f.scaleU != g.scaleU || f.scaleV != g.scaleV)
        {
            return false;
        }
    }
    return true;
}

// Whether two brushes have the same planes, in the same order (only their textures may differ).
[[nodiscard]] bool sameShape(const Brush& a, const Brush& b)
{
    if (a.faces.size() != b.faces.size())
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.faces.size(); i++)
    {
        if (a.faces[i].normal != b.faces[i].normal || a.faces[i].dist != b.faces[i].dist)
        {
            return false;
        }
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// geomodcap2: the groups (Group).

// A piece's own model (a spare one, else a new one), named as its brush's (isRuntime, revision, clipBox find it).
void ownModel(Entry& e)
{
    if (!e.own)
    {
        if (!registry.spareModels.empty())
        {
            e.own = ZA_MOVE(registry.spareModels.back());
            registry.spareModels.popBack();
            ledges::forget(e.own.get());
            modelcollide::forget(e.own.get());
        }
        else
        {
            e.own = za::makeUnique<qmodel_t>();
        }
        q_snprintf(e.own->name, sizeof(e.own->name), "%s%d", modelPrefix, e.brush.id);
        e.model = nullptr;
    }
    if (e.model != e.own.get())
    {
        e.model = e.own.get();
        apply(e.model, e.built.get(), e.brush.id);
    }
}

// A piece's own model let go (kept for the next piece: a pointer to it somewhere stays good).
void spareModel(Entry& e)
{
    if (e.own)
    {
        apply(e.own.get(), nullptr, 0);
        registry.spareModels.pushBack(ZA_MOVE(e.own));
    }
    e.model = nullptr;
}

[[nodiscard]] Group* groupAt(int k)
{
    return k >= 0 && k < static_cast<int>(registry.groups.size()) ? registry.groups[static_cast<za::SizeT>(k)].get() : nullptr;
}

void markGroup(int k, bool hull)
{
    if (Group* g = groupAt(k))
    {
        g->hullDirty = g->hullDirty || hull;
        g->cmdDirty  = true;
    }
}

void leaveGroup(Entry& e)
{
    if (Group* g = groupAt(e.group))
    {
        for (za::SizeT i = 0; i < g->members.size(); i++)
        {
            if (g->members[i] == e.brush.id)
            {
                for (za::SizeT j = i; j + 1 < g->members.size(); j++)
                {
                    g->members[j] = g->members[j + 1];
                }
                g->members.popBack();
                break;
            }
        }
        markGroup(e.group, !e.hidden); // (a hidden piece was in no model: only its commands' list)
    }
    e.group = -1;
}

[[nodiscard]] glm::ivec3 cellOf(const Built& b)
{
    return glm::ivec3{glm::floor((b.origin + (b.mins + b.maxs) * 0.5f) / groupCell)};
}

// The piece into its cell's group (made if it has none); a remote client's replica makes them as the host does (no
// entity: vr_geomod_net.cpp draws their models).
void joinGroup(Entry& e)
{
    const glm::ivec3 cell = e.built && !e.built->surfaces.empty() ? cellOf(*e.built) : glm::ivec3{0};
    if (Group* g = groupAt(e.group); g && g->cell == cell)
    {
        markGroup(e.group, !e.hidden);
        return;
    }
    leaveGroup(e);
    int k = -1, spare = -1;
    for (za::SizeT i = 0; i < registry.groups.size() && k < 0; i++)
    {
        const Group* g = registry.groups[i].get();
        if (!g)
        {
            spare = spare < 0 ? static_cast<int>(i) : spare;
        }
        else if (g->cell == cell)
        {
            k = static_cast<int>(i);
        }
    }
    if (k < 0)
    {
        k = spare >= 0 ? spare : static_cast<int>(registry.groups.size());
        if (k == static_cast<int>(registry.groups.size()))
        {
            registry.groups.pushBack(nullptr);
        }
        registry.groups[static_cast<za::SizeT>(k)]       = za::makeUnique<Group>();
        registry.groups[static_cast<za::SizeT>(k)]->cell = cell;
    }
    registry.groups[static_cast<za::SizeT>(k)]->members.pushBack(e.brush.id);
    e.group = k;
    markGroup(k, !e.hidden || !registry.groups[static_cast<za::SizeT>(k)]->model); // (a new group: its model made)
}

// The groups' commands (the reserve's: twice the slots' room, a group's run taken anew at each change).
[[nodiscard]] int groupCmdRoom()
{
    return R_RuntimeBrushReserve()->slots * QVR_BRUSH_SLOT_CMDS * 2;
}

void freeRun(Group& g)
{
    if (g.cmdFirst >= 0)
    {
        registry.freedRuns.pushBack(CmdRun{g.cmdFirst, g.cmdCount, host_framecount});
    }
    g.cmdFirst = -1;
    g.cmdCount = 0;
}

// A run of `n` commands free (not a group's, nor let go under slotRest frames ago): the first that fits, -1: none.
[[nodiscard]] int takeRun(int n)
{
    za::Vector<CmdRun> taken;
    for (za::SizeT i = 0; i < registry.freedRuns.size();)
    {
        if (host_framecount - registry.freedRuns[i].freedAt >= slotRest)
        {
            registry.freedRuns[i] = registry.freedRuns.back();
            registry.freedRuns.popBack();
            continue;
        }
        taken.pushBack(registry.freedRuns[i]);
        i++;
    }
    for (const auto& g : registry.groups)
    {
        if (g && g->cmdFirst >= 0)
        {
            taken.pushBack(CmdRun{g->cmdFirst, g->cmdCount, 0});
        }
    }
    for (za::SizeT i = 1; i < taken.size(); i++) // (by their first: a few dozen)
    {
        for (za::SizeT j = i; j > 0 && taken[j].first < taken[j - 1].first; j--)
        {
            const CmdRun t = taken[j];
            taken[j]       = taken[j - 1];
            taken[j - 1]   = t;
        }
    }
    int at = 0;
    for (const CmdRun& r : taken)
    {
        if (r.first - at >= n)
        {
            return at;
        }
        at = za::max(at, r.first + r.count);
    }
    return groupCmdRoom() - at >= n ? at : -1;
}

// The group's model's textures: its faces' (merge's, their texinfo's texnum) and after them each command's (`used`
// points there: the commands keep theirs while the model is made again, until they are written again).
void bindGroupTextures(Group& g);

// The group's commands drawn by its model (its run, its textures): after the commands are written, and after the model
// is made again (apply drew it from nothing: its last commands drawn until they are written again).
void bindGroupDraw(Group& g)
{
    if (!g.model)
    {
        return;
    }
    bindGroupTextures(g);
    g.model->firstcmd = R_RuntimeBrushReserve()->firstgroupcmd + za::max(g.cmdFirst, 0);
    for (int i = 0; i <= TEXTYPE_COUNT; i++)
    {
        g.model->texofs[i] = g.cmdFirst >= 0 ? g.texofs[i] : 0;
    }
}

void bindGroupTextures(Group& g)
{
    g.textures.clear();
    g.used.clear();
    const int faces = g.built ? static_cast<int>(g.built->textures.size()) : 0;
    for (int i = 0; i < faces; i++)
    {
        g.textures.pushBack(g.built->textures[static_cast<za::SizeT>(i)]);
    }
    for (za::SizeT j = 0; j < g.cmdTextures.size(); j++)
    {
        g.textures.pushBack(g.cmdTextures[j]);
        g.used.pushBack(faces + static_cast<int>(j));
    }
    g.model->textures     = g.textures.data();
    g.model->numtextures  = static_cast<int>(g.textures.size());
    g.model->usedtextures = g.used.data();
}

// The group's draw commands written: its parts' slots' commands (those written: uploaded), by texture type, in a new
// run (the old one let go once this one is taken: a group is never drawn from nothing).
void writeGroupCommands(Group& g)
{
    g.cmdDirty = false;
    if (!g.model || !g.built)
    {
        return;
    }
    za::Vector<bmodel_draw_indirect_t> cmds;
    za::Vector<texture_t*>             textures;
    int                                texofs[TEXTYPE_COUNT + 1]{};
    for (int ty = 0; ty < TEXTYPE_COUNT; ty++)
    {
        texofs[ty] = static_cast<int>(cmds.size());
        for (const int id : g.parts)
        {
            const Entry* e = entryOf(id);
            if (!e || !e->built || e->slot < 0 || e->uploaded != e->revision || e->built->surfaces.empty())
            {
                continue;
            }
            const Built& b = *e->built;
            for (int j = b.texofs[ty]; j < b.texofs[ty + 1] && j < static_cast<int>(e->cmds.size()); j++)
            {
                if (e->cmds[static_cast<za::SizeT>(j)].count > 0)
                {
                    cmds.pushBack(e->cmds[static_cast<za::SizeT>(j)]);
                    textures.pushBack(b.textures[static_cast<za::SizeT>(b.used[static_cast<za::SizeT>(j)])]);
                }
            }
        }
    }
    texofs[TEXTYPE_COUNT] = static_cast<int>(cmds.size());
    const int n           = static_cast<int>(cmds.size());
    const int first       = n > 0 ? takeRun(n) : -1;
    if (n > 0 && first < 0)
    {
        g.cmdDirty = true; // (no run free now: the next frame's, the old ones rested; the old commands drawn till then)
        return;
    }
    freeRun(g);
    g.drawSerial = ++registry.groupDraws;
    if (n > 0)
    {
        R_RuntimeGroupCommands(first, cmds.data(), n);
        g.cmdFirst = first;
        g.cmdCount = n;
    }
    g.cmdTextures = ZA_MOVE(textures);
    for (int i = 0; i <= TEXTYPE_COUNT; i++)
    {
        g.texofs[i] = g.cmdFirst >= 0 ? texofs[i] : 0;
    }
    bindGroupDraw(g);
}

// The group's entity (made if it has none: SOLID_BSP at the origin) and model (`*qvrgroup/<k + 1>`, precached once).
void placeGroupEntity(Group& g, int k)
{
    const progs::ServerVm vm;
    if (!g.model)
    {
        char name[MAX_QPATH];
        q_snprintf(name, sizeof(name), "%s%d", groupPrefix, k + 1);
        int index = -1;
        for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
        {
            if (!ZA_STRCMP(sv.model_precache[i], name))
            {
                index = i;
                break;
            }
        }
        if (index < 0)
        {
            index = VR_LatePrecacheModel(Hunk_Strdup(name, "qvrgroup")); // (the list keeps the pointer)
            registry.brushNames++;
        }
        if (index <= 0 || !sv.models[index])
        {
            Con_Printf("brush: no model slot for %s\n", name);
            return;
        }
        g.model      = sv.models[index];
        g.modelIndex = index;
    }
    apply(g.model, g.built.get(), 0x7000 + k);
    bindGroupDraw(g);
    edict_t* ed = g.edict > 0 ? EDICT_NUM(g.edict) : nullptr;
    if (!ed || ed->free)
    {
        ed               = ED_Alloc();
        g.edict          = NUM_FOR_EDICT(ed);
        ed->v.classname  = PR_SetConstEngineString(className); // (geomodperf4: indexed under its text)
        ed->v.movetype   = MOVETYPE_PUSH;
        ed->v.takedamage = 0.f;
        VR_EdictIndex_Touch(ed);
    }
    const bool any   = !g.built->surfaces.empty();
    ed->v.solid      = any ? SOLID_BSP : SOLID_NOT;
    ed->v.model      = any ? PR_SetEngineString(sv.model_precache[g.modelIndex]) : 0;
    ed->v.modelindex = any ? static_cast<float>(g.modelIndex) : 0.f;
    VR_EdictIndex_FieldStored(ed, static_cast<int>(offsetof(entvars_t, modelindex) / 4));
    for (int i = 0; i < 3; i++)
    {
        ed->v.origin[i]   = 0.f;
        ed->v.mins[i]     = g.model->clipmins[i];
        ed->v.maxs[i]     = g.model->clipmaxs[i];
        ed->v.size[i]     = g.model->clipmaxs[i] - g.model->clipmins[i];
        ed->v.angles[i]   = 0.f;
        ed->v.velocity[i] = 0.f;
    }
    if (any)
    {
        SV_LinkEdict(ed, false);
    }
    else
    {
        SV_UnlinkEdict(ed);
    }
}

// A remote client's group: its model alone (`*qvrgroup/<k + 1>`, a known model: no server, no entity; the replica
// draws it).
void placeGroupModel(Group& g, int k)
{
    if (!g.model)
    {
        char name[MAX_QPATH];
        q_snprintf(name, sizeof(name), "%s%d", groupPrefix, k + 1);
        g.model = Mod_ForName(name, false);
        if (!g.model)
        {
            return;
        }
    }
    apply(g.model, g.built.get(), 0x7000 + k);
    bindGroupDraw(g);
}

// geomoddraw: node `n` of the group's parts tree over partOrder[first, first + count): its box, then split at the
// median of the parts' centres along the widest spread of them, down to a few parts a leaf.
void buildPartNode(Group& g, za::Vector<glm::vec3>& L, za::Vector<glm::vec3>& H, int n, int first, int count)
{
    constexpr int leafParts = 4;
    glm::vec3     blo{1e30f}, bhi{-1e30f}, clo{1e30f}, chi{-1e30f};
    for (int i = first; i < first + count; i++)
    {
        const za::SizeT j = static_cast<za::SizeT>(i);
        blo               = glm::min(blo, L[j]);
        bhi               = glm::max(bhi, H[j]);
        clo               = glm::min(clo, (L[j] + H[j]) * 0.5f);
        chi               = glm::max(chi, (L[j] + H[j]) * 0.5f);
    }
    g.partNodes[static_cast<za::SizeT>(n)].lo    = blo;
    g.partNodes[static_cast<za::SizeT>(n)].hi    = bhi;
    g.partNodes[static_cast<za::SizeT>(n)].first = first;
    g.partNodes[static_cast<za::SizeT>(n)].count = count;
    const glm::vec3 spread                       = chi - clo;
    const int       axis = spread.x >= spread.y && spread.x >= spread.z ? 0 : spread.y >= spread.z ? 1 : 2;
    if (count <= leafParts || spread[axis] < 1.f)
    {
        return;
    }
    // (partition by centre about the middle of their spread: a few dozen a level, a handful of levels)
    const float mid = (clo[axis] + chi[axis]) * 0.5f;
    int         a = first, b = first + count - 1;
    while (a <= b)
    {
        const za::SizeT ja = static_cast<za::SizeT>(a);
        if ((L[ja][axis] + H[ja][axis]) * 0.5f < mid)
        {
            a++;
            continue;
        }
        const za::SizeT jb = static_cast<za::SizeT>(b);
        za::genericSwap(L[ja], L[jb]);
        za::genericSwap(H[ja], H[jb]);
        za::genericSwap(g.partOrder[ja], g.partOrder[jb]);
        b--;
    }
    const int left = a - first;
    if (left == 0 || left == count)
    {
        return;
    }
    const int c0 = static_cast<int>(g.partNodes.size());
    g.partNodes.pushBack(Group::PartNode{});
    g.partNodes.pushBack(Group::PartNode{});
    g.partNodes[static_cast<za::SizeT>(n)].child[0] = c0;
    g.partNodes[static_cast<za::SizeT>(n)].child[1] = c0 + 1;
    buildPartNode(g, L, H, c0, first, left);
    buildPartNode(g, L, H, c0 + 1, first + left, count - left);
}

void buildPartTree(Group& g)
{
    g.partNodes.clear();
    g.partOrder.clear();
    za::Vector<glm::vec3> lo, hi;
    for (const int id : g.parts)
    {
        const Entry* e = entryOf(id);
        if (e && e->built && !e->built->clipnodes[1].empty())
        {
            g.partOrder.pushBack(id);
            lo.pushBack(e->built->origin + e->built->mins);
            hi.pushBack(e->built->origin + e->built->maxs);
        }
    }
    if (g.partOrder.empty())
    {
        return;
    }
    g.partNodes.pushBack(Group::PartNode{});
    buildPartNode(g, lo, hi, 0, 0, static_cast<int>(g.partOrder.size()));
}

// carvefast4: whether two models are the same (a merge ahead against the plain one: the check's).
[[nodiscard]] bool sameBuilt(const Built& a, const Built& b)
{
    const auto same = [](const auto& x, const auto& y)
    { return x.size() == y.size() && (x.empty() || !ZA_MEMCMP(x.data(), y.data(), x.size() * sizeof(x[0]))); };
    if (!same(a.planes, b.planes) || !same(a.clipnodes[0], b.clipnodes[0]) || !same(a.clipnodes[1], b.clipnodes[1]) ||
        !same(a.clipnodes[2], b.clipnodes[2]) || !same(a.vertexes, b.vertexes) || !same(a.edges, b.edges) ||
        !same(a.surfedges, b.surfedges) || !same(a.surfaceFace, b.surfaceFace) || !same(a.textures, b.textures) ||
        !same(a.partTextures, b.partTextures) || !same(a.used, b.used) || a.texinfo.size() != b.texinfo.size() ||
        a.surfaces.size() != b.surfaces.size() || a.nodes.size() != b.nodes.size() || a.mins != b.mins ||
        a.maxs != b.maxs || a.origin != b.origin || a.worldSpace != b.worldSpace)
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.texinfo.size(); i++)
    {
        const mtexinfo_t &x = a.texinfo[i], &y = b.texinfo[i];
        if (ZA_MEMCMP(x.vecs, y.vecs, sizeof(x.vecs)) || x.texnum != y.texnum || x.flags != y.flags)
        {
            return false;
        }
    }
    for (za::SizeT i = 0; i < a.surfaces.size(); i++)
    {
        msurface_t x = a.surfaces[i], y = b.surfaces[i];
        if (x.plane - a.planes.data() != y.plane - b.planes.data() ||
            x.texinfo - a.texinfo.data() != y.texinfo - b.texinfo.data())
        {
            return false;
        }
        x.plane = y.plane = nullptr;
        x.texinfo = y.texinfo = nullptr;
        if (ZA_MEMCMP(&x, &y, sizeof(x)))
        {
            return false;
        }
    }
    for (int i = 0; i < 2; i++)
    {
        if (a.leafs[i].contents != b.leafs[i].contents ||
            ZA_MEMCMP(a.leafs[i].minmaxs, b.leafs[i].minmaxs, sizeof(a.leafs[i].minmaxs)))
        {
            return false;
        }
    }
    return true;
}

// carvefast4: the model of the group of `cell` made ahead by the swap being committed, if its parts were foreseen
// (the same models in the same order: merge's input); its surfaces set now. Null: none (merged the plain way).
[[nodiscard]] za::UniquePtr<Built> aheadTake(const glm::ivec3& cell, const za::Vector<const Built*>& parts)
{
    if (!registry.aheadReady)
    {
        return nullptr;
    }
    for (GroupAhead& it : registry.aheadReady->items)
    {
        if (it.cell != cell || !it.built)
        {
            continue;
        }
        bool same = it.parts.size() == parts.size();
        for (za::SizeT i = 0; same && i < parts.size(); i++)
        {
            same = it.parts[i] == parts[i];
        }
        if (!same)
        {
            break;
        }
        mergeSurfaces(parts, *it.built, it.links);
        ++registry.aheadStats.used;
        if (registry.aheadChecking)
        {
            Built plain;
            merge(parts, plain);
            ++registry.aheadStats.checked;
            registry.aheadStats.differed += sameBuilt(*it.built, plain) ? 0 : 1;
        }
        return ZA_MOVE(it.built);
    }
    ++registry.aheadStats.missed;
    return nullptr;
}

// Group `k`'s model made again from its shown members (none left: the group, its entity and its run let go).
void remakeGroup(int k)
{
    Group& g    = *registry.groups[static_cast<za::SizeT>(k)];
    g.hullDirty = false;
    if (g.members.empty())
    {
        if (g.edict > 0 && sv.active)
        {
            const progs::ServerVm vm;
            edict_t*              ed = EDICT_NUM(g.edict);
            g.edict                  = 0; // (being freed: edictFreed finds no group)
            if (!ed->free)
            {
                ED_Free(ed);
            }
        }
        freeRun(g);
        if (g.model)
        {
            apply(g.model, nullptr, 0);
            ledges::forget(g.model);
            modelcollide::forget(g.model);
        }
        registry.groups[static_cast<za::SizeT>(k)].reset();
        return;
    }
    za::Vector<const Built*> parts;
    g.parts.clear();
    for (const int id : g.members)
    {
        const Entry* e = entryOf(id);
        if (e && e->built && !e->hidden && !e->built->surfaces.empty())
        {
            parts.pushBack(e->built.get());
            g.parts.pushBack(id);
        }
    }
    buildPartTree(g);
    za::UniquePtr<Built> built = aheadTake(g.cell, parts); // (carvefast4: the swap's, merged on the pool)
    if (!built)
    {
        built = za::makeUnique<Built>();
        merge(parts, *built);
    }
    g.retired  = ZA_MOVE(g.built);
    g.built    = ZA_MOVE(built);
    g.revision = ++registry.revisions;
    registry.worldRevisions++;
    if (sv.active)
    {
        placeGroupEntity(g, k);
    }
    else
    {
        placeGroupModel(g, k);
    }
    if (g.model)
    {
        ledges::forget(g.model);
        modelcollide::forget(g.model);
    }
    g.cmdDirty = true;
}

// The groups changed made again now (in a batch: at its end); `commands`: their draw commands written too (once a
// frame, after the slots: writeSlots; till then a group draws its last ones, its removed pieces' slots resting).
void syncGroups(bool commands)
{
    if (registry.batch > 0)
    {
        return;
    }
    for (za::SizeT k = 0; k < registry.groups.size(); k++)
    {
        if (registry.groups[k] && registry.groups[k]->hullDirty)
        {
            remakeGroup(static_cast<int>(k));
        }
    }
    if (!commands || !drawing() || !reserveHere())
    {
        return;
    }
    for (auto& g : registry.groups)
    {
        if (g && g->cmdDirty)
        {
            writeGroupCommands(*g);
        }
    }
}


// A world piece placed: its own model, its group (made again now, or at the batch's end); an entity it had before (a
// change made it one) let go.
void placePiece(Entry& e)
{
    if (e.edict > 0 && sv.active)
    {
        const progs::ServerVm vm;
        edict_t*              ed = EDICT_NUM(e.edict);
        e.edict                  = 0; // (being freed: edictFreed finds no brush)
        if (!ed->free)
        {
            ED_Free(ed);
        }
    }
    e.modelIndex = 0;
    ownModel(e);
    joinGroup(e);
    syncGroups();
}

// The entity of brush `e` placed at its model (made if it has none).
bool placeEntity(Entry& e)
{
    if (groupable(e.brush))
    {
        placePiece(e);
        return true;
    }
    if (e.own) // (a world piece no more: its own name and entity from here)
    {
        leaveGroup(e);
        syncGroups();
        spareModel(e);
    }
    char name[MAX_QPATH];
    q_snprintf(name, sizeof(name), "%s%d", modelPrefix, e.brush.id);
    if (!sv.active)
    {
        // A remote client's replica of the carved world (vr_geomod_net.cpp): its model alone (no server, no entity;
        // the replica draws it).
        qmodel_t* mod = Mod_ForName(name, false);
        if (!mod)
        {
            return false;
        }
        if (e.model != mod)
        {
            e.model = mod;
            apply(mod, e.built.get(), e.brush.id);
        }
        return true;
    }
    const progs::ServerVm vm;
    int                   index = -1;
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        if (!ZA_STRCMP(sv.model_precache[i], name))
        {
            index = i;
            break;
        }
    }
    if (index < 0)
    {
        const int room = modelRoom(); // (geomodcap2: the brush names precached counted with it)
        if (registry.brushNames >= room)
        {
            Con_Printf("brush: not made: the models' lists have room for %d brush names\n", room);
            return false;
        }
        index = VR_LatePrecacheModel(Hunk_Strdup(name, "qvrbrush")); // (the list keeps the pointer; made by Mod_LoadModel)
        registry.brushNames++;
    }
    if (index <= 0 || !sv.models[index])
    {
        Con_Printf("brush: no model slot for %s\n", name);
        return false;
    }
    qmodel_t* mod = sv.models[index];
    if (e.model != mod)
    {
        e.model = mod;
        apply(mod, e.built.get(), e.brush.id);
    }
    e.modelIndex = index;
    edict_t* ed  = e.edict > 0 ? EDICT_NUM(e.edict) : nullptr;
    if (!ed || ed->free)
    {
        ed              = ED_Alloc();
        e.edict         = NUM_FOR_EDICT(ed);
        ed->v.classname = PR_SetConstEngineString(className); // (geomodperf4: indexed under its text, not volatile)
        registry.byEdictStale = true;
        ed->v.solid           = SOLID_BSP;
        ed->v.movetype        = MOVETYPE_PUSH;
        ed->v.takedamage      = 0.f; // (DAMAGE_NO)
        VR_EdictIndex_Touch(ed);     // (the edict index: a classname set in C)
    }
    // (hidden: no model, so never sent nor drawn, and not linked below: show() gives it both. Not solid either: a
    // force_retouch (a teleport, a player's spawn) links every entity, and a clip met a SOLID_BSP with no model: a
    // Host_Error, geomodsave)
    // (a ghost: a func_illusionary's carved piece, drawn and never solid: vr_geomod.hpp "Static brush entities")
    if (e.hidden || geomod::isGhostPiece(e.brush.group))
    {
        ed->v.solid = SOLID_NOT;
    }
    ed->v.model      = e.hidden ? 0 : PR_SetEngineString(sv.model_precache[index]);
    ed->v.modelindex = e.hidden ? 0.f : static_cast<float>(index);
    VR_EdictIndex_FieldStored(ed, static_cast<int>(offsetof(entvars_t, modelindex) / 4)); // (the edict index)
    for (int i = 0; i < 3; i++)
    {
        ed->v.origin[i] = e.built->origin[i];
        // NOLINTNEXTLINE(clang-analyzer-core.NullDereference): mod: the brush's model, loaded before it spawns
        ed->v.mins[i]     = mod->clipmins[i];
        ed->v.maxs[i]     = mod->clipmaxs[i];
        ed->v.size[i]     = mod->clipmaxs[i] - mod->clipmins[i];
        ed->v.angles[i]   = 0.f;
        ed->v.velocity[i] = 0.f;
    }
    if (!e.hidden)
    {
        SV_LinkEdict(ed, false);
    }
    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// The slots: each brush's vertices, indices, draw commands and lightmap texels in the brush buffers' reserve.

// A brush's faces as its light sees them (world space): each surface's plane, polygon and texture axes, in the
// surfaces' order (the model's: the faces with area).
void litFaces(const Entry& e, za::Vector<brushlight::Face>& out)
{
    out.clear();
    const Built& b = *e.built;
    for (za::SizeT k = 0; k < b.surfaces.size(); k++)
    {
        const msurface_t& s = b.surfaces[k];
        const Face&       f = e.brush.faces[static_cast<za::SizeT>(b.surfaceFace[k])];
        brushlight::Face  lf;
        lf.normal = f.normal;
        lf.dist   = f.dist;
        for (int i = 0; i < s.numedges; i++)
        {
            const int    se = b.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
            const float* v  = b.vertexes[se >= 0 ? b.edges[static_cast<za::SizeT>(se)].v[0]
                                                 : b.edges[static_cast<za::SizeT>(-se)].v[1]]
                                  .position;
            lf.poly.pushBack(glm::dvec3{v[0], v[1], v[2]} + glm::dvec3{b.origin});
        }
        lf.s = glm::dvec4{f.uAxis / (f.scaleU != 0.0 ? f.scaleU : 1.0), f.uOffset};
        lf.t = glm::dvec4{f.vAxis / (f.scaleV != 0.0 ? f.scaleV : 1.0), f.vOffset};
        out.pushBack(ZA_MOVE(lf));
    }
}

// Its light laid out (its faces' lightmaps in its rectangle) and lit flat (the light where each face is), its bake
// queued (vr_brush_bake).
// The map relit with it in it (vr_brush_bake_map): light.exe's light, its shape and textures the same; false: none.
bool layFromWorld(Entry& e)
{
    if (vr_brush_bake.value == 0.f ||
        !brushbake::fromWorld(e.brush, static_cast<int>(e.built->surfaces.size()), e.maps, e.texels))
    {
        return false;
    }
    e.lightReady = true;
    e.baked      = true;
    e.fullBake   = true;
    e.rebake     = false;
    e.lightSerial++;
    return true;
}

// A brush's light laid out and lit flat, computed only (reads its model, the world and its lights: any thread, the
// job pool's in frame(); geomodperf2: 2-5 ms a crater's frame on the main thread before).
struct LaidLight
{
    za::Vector<brushlight::Face> faces;
    za::Vector<brushlight::Map>  maps;
    brushlight::Texels           texels;
};

void layOut(const Entry& e, LaidLight& out)
{
    litFaces(e, out.faces);
    brushlight::layout(out.faces, out.maps);
    brushlight::seed(cl.worldmodel, // (the main thread's, or the pool's while it waits in writeSlots)
                     out.faces,
                     out.maps,
                     brushlight::styleLevels(),
                     static_cast<double>(vr_brush_shade.value),
                     brushlight::groupShade(e.brush.group),
                     out.texels);
}

// ... taken by its brush, its bake queued (main thread).
void applyLight(Entry& e, LaidLight&& laid)
{
    e.fullBake = false;
    e.fadeFrom.clear(); // (a new layout: a fade of the old one's light ends)
    e.maps       = ZA_MOVE(laid.maps);
    e.texels     = ZA_MOVE(laid.texels);
    e.lightReady = true;
    e.baked      = false;
    e.rebake     = false;
    e.lightSerial++;
    if (vr_brush_bake.value != 0.f && !e.staged) // (a staged brush's bake queued when it is made: install)
    {
        brushlight::queue(e.brush.id, e.lightSerial, laid.faces, e.maps);
    }
}

void layLight(Entry& e)
{
    if (layFromWorld(e))
    {
        return;
    }
    LaidLight laid;
    layOut(e, laid);
    applyLight(e, ZA_MOVE(laid));
}

// Whether upload() would lay out e's light (it has faces and no light that fits them).
[[nodiscard]] bool needsLight(const Entry& e)
{
    return (e.model || e.staged) && e.built && !e.built->surfaces.empty() &&
           (!e.lightReady || e.maps.size() != e.built->surfaces.size());
}

jobs::Site laySite{"brush light laid out"}; // seat-shared: a parallelFor site (vr_jobs_sites)

// geomodquest: the light of brushes not shown yet (a crater's hidden pieces, a swap's staged ones) laid out on the job
// pool while the frames go on, taken in a later frame (its wait was 7-28 ms of a Quest frame). Each item its faces'
// copy (litFaces, main thread), the styles' levels taken at the post: the job reads no brush. An item whose brush
// went, changed or was posted again (its key) is dropped when taken. The main thread's (the job its items').
struct LayItem
{
    Entry*    e{nullptr}; // (compared, not read, until found alive: entryAlive)
    int       id{0};
    za::U32   key{0};
    za::U32   revision{0};
    double    shade{1.0}; // (brushlight::groupShade of its brush's group)
    LaidLight laid;
};
struct LayJob
{
    za::Vector<LayItem>     items;
    brushlight::StyleLevels styles;
    double                  shade{0.0};
    const qmodel_t*         world{nullptr}; // (the client's, taken at the post: modellight2)
    jobs::Future<void>      job;
    za::U32                 nextKey{0};
};
LayJob layJob; // seat-shared: the listen server's brushes (one registry)

// Whether `e` (maybe freed: only compared) is still a brush of the registry's or a staged one.
[[nodiscard]] bool entryAlive(const Entry* e, int id)
{
    if (id > 0 && id <= static_cast<int>(registry.entries.size()) &&
        registry.entries[static_cast<za::SizeT>(id - 1)].get() == e)
    {
        return true;
    }
    for (const auto& s : registry.staged)
    {
        if (s.get() == e)
        {
            return true;
        }
    }
    return false;
}

// The job's results given to their brushes (waited for when `wait`, else only once done); false: still under way.
bool takeLayouts(bool wait)
{
    if (!layJob.job.valid())
    {
        return true;
    }
    if (!wait && !layJob.job.ready())
    {
        return false;
    }
    layJob.job.wait();
    layJob.job = jobs::Future<void>{};
    for (LayItem& it : layJob.items)
    {
        if (!entryAlive(it.e, it.id) || it.e->layKey != it.key)
        {
            continue;
        }
        Entry& e = *it.e;
        e.layKey = 0;
        if (e.revision == it.revision && needsLight(e))
        {
            applyLight(e, ZA_MOVE(it.laid));
        }
    }
    layJob.items.clear();
    return true;
}

// The brushes' light posted (main thread; none under way).
void postLayouts(const za::Vector<Entry*>& lay)
{
    brushlight::prepare();
    layJob.items.resize(lay.size());
    layJob.styles = brushlight::styleLevels();
    layJob.world  = cl.worldmodel;
    layJob.shade  = static_cast<double>(vr_brush_shade.value);
    for (za::SizeT k = 0; k < lay.size(); ++k)
    {
        LayItem& it    = layJob.items[k];
        it.e           = lay[k];
        it.id          = lay[k]->brush.id;
        it.key         = ++layJob.nextKey == 0 ? ++layJob.nextKey : layJob.nextKey;
        it.revision    = lay[k]->revision;
        it.shade       = brushlight::groupShade(lay[k]->brush.group);
        lay[k]->layKey = it.key;
        litFaces(*lay[k], it.laid.faces);
    }
    layJob.job = jobs::async([]
    {
        const carveperf::PoolScope poolTime{carveperf::Pool::Layout};
        jobs::parallelFor(laySite,
                          layJob.items.size(),
                          1,
                          [](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT k = begin; k < end; ++k)
            {
                LaidLight& out = layJob.items[k].laid;
                brushlight::layout(out.faces, out.maps);
                brushlight::seed(layJob.world, out.faces, out.maps, layJob.styles, layJob.shade, layJob.items[k].shade, out.texels);
            }
        });
    });
}

// The job waited for and its results dropped (a world going: the map's lights and the brushes with it).
void dropLayouts()
{
    if (layJob.job.valid())
    {
        layJob.job.wait();
        layJob.job = jobs::Future<void>{};
    }
    layJob.items.clear();
    for (auto& e : registry.entries)
    {
        if (e)
        {
            e->layKey = 0;
        }
    }
    for (auto& e : registry.staged)
    {
        e->layKey = 0;
    }
}

void dropLayoutsReset()
{
    dropLayouts();
}
// (before the worlds go: the job reads the client's world and the map's lights; brushlight's own stop is in the same phase)
mem::Reset layServerStop{"brush light layouts", mem::ResetEvent::ServerWorld, mem::ResetPhase::World, &dropLayoutsReset}; // seat-shared: a registration
mem::Reset layClientStop{"brush light layouts", mem::ResetEvent::ClientWorld, mem::ResetPhase::World, &dropLayoutsReset}; // seat-shared: a registration

// Whether the client draws the brushes now (brushes::frame writes their slots): else a wait for them would not end.
[[nodiscard]] bool drawing()
{
    return cls.state != ca_dedicated && cl.worldmodel && cls.signon == SIGNONS;
}

void upload(int slot, Entry* e); // (below)

// Each brush of the registry's, then each staged one.
template <typename F>
void forEachLive(F&& f)
{
    for (auto& e : registry.entries)
    {
        if (e)
        {
            f(*e);
        }
    }
    for (auto& e : registry.staged)
    {
        f(*e);
    }
}

[[nodiscard]] bool shown(const Entry& e)
{
    return !e.hidden && !e.staged;
}

// The slots of the brushes made or changed written (brushes::frame; `settle`: all of them now, the pool's layouts
// waited for). A shown brush is never drawn from nothing: its light laid out at once (on the pool, waited for) and its
// slot written this frame. One not shown yet (a crater's hidden pieces, a swap's staged ones) has its light laid out
// on the pool over the frames (geomodquest) and its slot written within vr_brush_upload_ms a frame (one at least), as
// are a shown one's new texels (the bake's).
void writeSlots(bool all, bool settle)
{
    {
        QVR_CARVE_PERF(Light);
        (void)takeLayouts(settle || all);
        za::Vector<Entry*> now, later;
        forEachLive([&](Entry& e)
        {
            if ((e.dirty || all) && needsLight(e) && (e.layKey == 0 || shown(e)) && !layFromWorld(e))
            {
                (all || settle || shown(e) ? now : later).pushBack(&e);
            }
        });
        if (!now.empty())
        {
            brushlight::prepare();
            za::Vector<LaidLight> laid(now.size());
            jobs::parallelFor(laySite,
                              now.size(),
                              1,
                              [&](za::SizeT begin, za::SizeT end)
            {
                for (za::SizeT k = begin; k < end; ++k)
                {
                    layOut(*now[k], laid[k]);
                }
            });
            for (za::SizeT k = 0; k < now.size(); ++k)
            {
                now[k]->layKey = 0; // (one under way for it: dropped when taken)
                applyLight(*now[k], ZA_MOVE(laid[k]));
            }
        }
        if (!later.empty() && !layJob.job.valid())
        {
            postLayouts(later);
        }
    }
    const double t0       = Sys_DoubleTime();
    const double budget   = all || settle ? 1e30 : za::max(static_cast<double>(vr_brush_upload_ms.value), 0.0);
    int          budgeted = 0;
    // geomodcutpool: the pieces not shown yet first (a crater's hidden ones, a swap's staged ones: a carve waits for
    // them), then the shown ones (mostly a bake's new light). In the registry's order a carve's few hundred came after
    // thousands of bakes' light in a destroyed map, waited 72 frames, then wrote every slot at once (6-12 ms on vrstart).
    const auto pass = [&](bool pending, Entry& e)
    {
        if ((!e.dirty && !all) || shown(e) == pending)
        {
            return;
        }
        if (e.built && !e.built->surfaces.empty() && (!e.lightReady || e.maps.size() != e.built->surfaces.size()))
        {
            return; // (its light still on the pool)
        }
        const bool urgent = all || settle || (shown(e) && e.uploaded != e.revision);
        if (!urgent && budgeted > 0 && (Sys_DoubleTime() - t0) * 1000.0 >= budget)
        {
            return;
        }
        budgeted += urgent ? 0 : 1;
        e.dirty = false;
        upload(e.slot, &e);
    };
    forEachLive([&](Entry& e) { pass(true, e); });
    forEachLive([&](Entry& e) { pass(false, e); });
    syncGroups(true); // (geomodcap2: the groups whose members' slots were written: their commands, this frame)
}

// geomodcutpool: the slots of `list` alone written now (writeSlots' settle for these: their light laid out here, the
// pool's layouts taken if done but not waited for), the other brushes' left to the frames' budget.
void writeNow(const za::Vector<Entry*>& list)
{
    {
        QVR_CARVE_PERF(Light);
        (void)takeLayouts(false);
        za::Vector<Entry*> now;
        for (Entry* e : list)
        {
            if (e->dirty && needsLight(*e) && !layFromWorld(*e))
            {
                now.pushBack(e); // (one posted to the pool too: its result dropped when taken, layKey 0 below)
            }
        }
        if (!now.empty())
        {
            brushlight::prepare();
            za::Vector<LaidLight> laid(now.size());
            jobs::parallelFor(laySite,
                              now.size(),
                              1,
                              [&](za::SizeT begin, za::SizeT end)
            {
                for (za::SizeT k = begin; k < end; ++k)
                {
                    layOut(*now[k], laid[k]);
                }
            });
            for (za::SizeT k = 0; k < now.size(); ++k)
            {
                now[k]->layKey = 0;
                applyLight(*now[k], ZA_MOVE(laid[k]));
            }
        }
    }
    for (Entry* e : list)
    {
        if (!e->dirty ||
            (e->built && !e->built->surfaces.empty() && (!e->lightReady || e->maps.size() != e->built->surfaces.size())))
        {
            continue;
        }
        e->dirty = false;
        upload(e->slot, e);
    }
    syncGroups(true);
}

// A brush made ready to be made (a swap's, its id `id` then): its model built, a slot taken (its light and slot
// written by writeSlots over the frames); 0 when no slot is free (made the plain way then).
[[nodiscard]] za::U32 stage(const Brush& b, int id, Prebuilt* pre = nullptr)
{
    QVR_CARVE_PERF(Create);
    const int slot = takeSlot();
    if (slot < 0)
    {
        return 0;
    }
    za::UniquePtr<Entry> e = za::makeUnique<Entry>();
    e->brush               = b;
    e->brush.id            = id;
    e->brush.rev           = b.rev > 0 ? b.rev : 1;
    e->staged              = true;
    e->slot                = slot;
    if (pre && pre->built)
    {
        e->built   = za::UniquePtr<Built>{pre->built}; // (carvefast2: built on the pool, the same model)
        pre->built = nullptr;
    }
    else
    {
        e->built = za::makeUnique<Built>();
        build(&e->brush, *e->built, groupable(e->brush)); // (geomodfix: a world piece in world space, as rebuild's:
                                                          // its group draws its slot's vertices at the origin)
    }
    e->revision = ++registry.stagedRevisions; // (editSerial unchanged: nothing made yet)
    e->dirty    = true;
    za::U32 key = ++registry.nextStagedKey;
    if (key == 0)
    {
        key = ++registry.nextStagedKey;
    }
    registry.staged.pushBack(ZA_MOVE(e));
    registry.stagedKeys.pushBack(key);
    return key;
}

[[nodiscard]] Entry* stagedOf(za::U32 key)
{
    for (za::SizeT i = 0; i < registry.stagedKeys.size(); ++i)
    {
        if (registry.stagedKeys[i] == key)
        {
            return registry.staged[i].get();
        }
    }
    return nullptr;
}

// A staged brush taken out of the staged list (null: gone, a world since).
[[nodiscard]] za::UniquePtr<Entry> unstage(za::U32 key)
{
    for (za::SizeT i = 0; i < registry.stagedKeys.size(); ++i)
    {
        if (registry.stagedKeys[i] == key)
        {
            za::UniquePtr<Entry> e = ZA_MOVE(registry.staged[i]);
            registry.staged.erase(registry.staged.begin() + i);
            registry.stagedKeys.erase(registry.stagedKeys.begin() + i);
            return e;
        }
    }
    return nullptr;
}

// Its model drawn from its slot (the draw commands' place; a staged brush's when it is made: install).
void bindSlot(Entry& e)
{
    qmodel_t* mod = e.model;
    if (!mod)
    {
        return;
    }
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    if (!e.built || e.built->surfaces.empty() || e.slot < 0 || e.slot >= r->slots || e.uploaded != e.revision)
    {
        for (int i = 0; i <= TEXTYPE_COUNT; i++)
        {
            mod->texofs[i] = 0;
        }
        return;
    }
    const Built& b  = *e.built;
    mod->firstcmd   = r->firstcmd + e.slot * QVR_BRUSH_SLOT_CMDS;
    const int drawn = za::min(static_cast<int>(b.used.size()), QVR_BRUSH_SLOT_CMDS);
    for (int i = 0; i <= TEXTYPE_COUNT; i++)
    {
        mod->texofs[i] = za::min(b.texofs[i], drawn);
    }
}

// Slot `slot` written for entry `e` (null: emptied).
void upload(int slot, Entry* e)
{
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    if (slot < 0 || slot >= r->slots || !r->lmxy)
    {
        return;
    }
    if (!e || !e->built || e->built->surfaces.empty())
    {
        QVR_CARVE_PERF(Upload);
        R_RuntimeBrushUpload(slot, nullptr, 0, nullptr, 0, nullptr, 0);
        if (e)
        {
            e->uploaded = e->revision;
            bindSlot(*e);
        }
        return;
    }
    if (!e->lightReady || e->maps.size() != e->built->surfaces.size())
    {
        QVR_CARVE_PERF(Light);
        layLight(*e);
    }
    QVR_CARVE_PERF(Upload);
    Built&                                              b          = *e->built;
    const int                                           firstVert  = r->firstvert + slot * QVR_BRUSH_SLOT_VERTS;
    const int                                           firstIndex = r->firstindex + slot * QVR_BRUSH_SLOT_INDEXES;
    za::InPlaceVector<glvert_t, QVR_BRUSH_SLOT_VERTS>   verts;
    za::InPlaceVector<unsigned, QVR_BRUSH_SLOT_INDEXES> indexes;
    za::InPlaceVector<bmodel_draw_indirect_t, QVR_BRUSH_SLOT_CMDS> cmds;
    const float rx = static_cast<float>(r->lmxy[slot * 2]), ry = static_cast<float>(r->lmxy[slot * 2 + 1]);
    const float lw = static_cast<float>(r->lmwidth), lh = static_cast<float>(r->lmheight);
    const int   numSurfaces = static_cast<int>(b.surfaces.size());
    // The vertices a face at a time; the indices a texture at a time (its command's range).
    for (int k = 0; k < numSurfaces; k++)
    {
        msurface_t& s = b.surfaces[static_cast<za::SizeT>(k)];
        if (static_cast<int>(verts.size()) + s.numedges > QVR_BRUSH_SLOT_VERTS)
        {
            s.vbo_firstvert = -1;
            continue;
        }
        s.vbo_firstvert           = firstVert + static_cast<int>(verts.size());
        const brushlight::Map& m  = e->maps[static_cast<za::SizeT>(k)];
        const texture_t*       t  = b.textures[static_cast<za::SizeT>(s.texinfo->texnum)];
        const float            tw = t && t->width ? static_cast<float>(t->width) : 64.f,
                               th = t && t->height ? static_cast<float>(t->height) : 64.f;
        glm::vec3              centre{0.f};
        for (int i = 0; i < s.numedges; i++)
        {
            const int    se = b.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
            const float* v  = b.vertexes[se >= 0 ? b.edges[static_cast<za::SizeT>(se)].v[0]
                                                 : b.edges[static_cast<za::SizeT>(-se)].v[1]]
                                  .position;
            centre += geom::vec(v) / static_cast<float>(s.numedges);
        }
        const unsigned styles = static_cast<unsigned>(m.styles[0]) | (static_cast<unsigned>(m.styles[1]) << 8) |
                                (static_cast<unsigned>(m.styles[2]) << 16) | (static_cast<unsigned>(m.styles[3]) << 24);
        for (int i = 0; i < s.numedges; i++)
        {
            const int    se = b.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
            const float* v  = b.vertexes[se >= 0 ? b.edges[static_cast<za::SizeT>(se)].v[0]
                                                 : b.edges[static_cast<za::SizeT>(-se)].v[1]]
                                  .position;
            glvert_t     gv{};
            VectorCopy(v, gv.pos);
            const float su = DotProduct(v, s.texinfo->vecs[0]) + s.texinfo->vecs[0][3];
            const float tv = DotProduct(v, s.texinfo->vecs[1]) + s.texinfo->vecs[1][3];
            float       sc = su / tw, tc = tv / th;
            if (t && t->shift > 0) // (Q64's texture shift, as GL_BuildBModelVertexBuffer)
            {
                sc /= static_cast<float>(2 * t->shift);
                tc /= static_cast<float>(2 * t->shift);
            }
            gv.st[0] = sc;
            gv.st[1] = tc;
            // The lightmap: luxel (0, 0)'s middle at s0, t0 (model space's s and t are the world's: the offsets carry
            // the origin), `step` texture units a luxel.
            gv.st[2] = (rx + static_cast<float>(m.x) + (su - static_cast<float>(m.s0)) / static_cast<float>(m.step) + 0.5f) /
                       lw;
            gv.st[3] = (ry + static_cast<float>(m.y) + (tv - static_cast<float>(m.t0)) / static_cast<float>(m.step) + 0.5f) /
                       lh;
            gv.lmofs    = static_cast<float>(m.w) / lw;
            gv.styles   = styles;
            gv.swellpin = 0.f;
            geom::store(centre, gv.centre);
            verts.pushBack(gv);
        }
    }
    for (int j = 0; j < static_cast<int>(b.used.size()) && j < QVR_BRUSH_SLOT_CMDS; j++)
    {
        bmodel_draw_indirect_t cmd{};
        cmd.firstIndex    = static_cast<GLuint>(firstIndex + static_cast<int>(indexes.size()));
        cmd.instanceCount = 1;
        for (int k = 0; k < numSurfaces; k++)
        {
            const msurface_t& s = b.surfaces[static_cast<za::SizeT>(k)];
            if (s.texinfo->texnum != b.used[static_cast<za::SizeT>(j)] || s.vbo_firstvert < 0)
            {
                continue;
            }
            for (int i = 2; i < s.numedges && static_cast<int>(indexes.size()) + 3 <= QVR_BRUSH_SLOT_INDEXES; i++)
            {
                indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert));
                indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert + i - 1));
                indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert + i));
            }
        }
        cmd.count = static_cast<GLuint>(firstIndex + static_cast<int>(indexes.size())) - cmd.firstIndex;
        cmds.pushBack(cmd);
    }
    R_RuntimeBrushUpload(slot,
                         verts.data(),
                         static_cast<int>(verts.size()),
                         indexes.data(),
                         static_cast<int>(indexes.size()),
                         cmds.data(),
                         static_cast<int>(cmds.size()));
    {
        QVR_CARVE_PERF(Lightmap);
        R_RuntimeBrushLightmap(slot,
                               drawnLight(e->maps, e->texels.light.data(), e->texels.light.size()),
                               e->texels.lux.data());
        e->fadeFrom.clear(); // (its light as it is now: a fade under way ends here)
    }
    if (developer.value)
    {
        Con_Printf("brush %d: slot %d, %d corners, %d indices, %d textures, luxels %.0f apart, %s\n",
                   e->brush.id,
                   slot,
                   static_cast<int>(verts.size()),
                   static_cast<int>(indexes.size()),
                   static_cast<int>(cmds.size()),
                   e->maps.empty() ? 0.0 : e->maps[0].step,
                   e->baked ? "baked" : "flat");
    }
    // geomodcap2: its commands kept (its group's copies them); the group's written again when they or its being
    // written changed (a bake's new texels change neither)
    bool same = e->uploaded == e->revision && e->cmds.size() == cmds.size();
    for (za::SizeT i = 0; same && i < cmds.size(); i++)
    {
        same = e->cmds[i].count == cmds[i].count && e->cmds[i].firstIndex == cmds[i].firstIndex;
    }
    if (!same)
    {
        e->cmds.clear();
        for (const bmodel_draw_indirect_t& c : cmds)
        {
            e->cmds.pushBack(c);
        }
        markGroup(e->group, false);
    }
    e->uploaded = e->revision;
    bindSlot(*e);
}

// ---------------------------------------------------------------------------------------------------------------------
// Commands.

} // namespace
namespace detail
{
bool parseVec(int first, glm::dvec3& v)
{
    if (Cmd_Argc() < first + 3)
    {
        return false;
    }
    for (int i = 0; i < 3; i++)
    {
        v[i] = Q_atof(Cmd_Argv(first + i));
    }
    return true;
}
} // namespace detail
namespace
{

} // namespace
namespace detail
{
[[nodiscard]] bool serverReady()
{
    if (!sv.active || !sv.worldmodel)
    {
        Con_Printf("brush: no local game\n");
        return false;
    }
    return true;
}
} // namespace detail
namespace
{

// vr_brush_box <x y z> <X Y Z> [texture]: a box from corner to corner.
void box_f()
{
    glm::dvec3 a, c;
    if (!parseVec(1, a) || !parseVec(4, c))
    {
        Con_Printf("usage: vr_brush_box <x y z> <X Y Z> [texture]\n");
        return;
    }
    if (!serverReady())
    {
        return;
    }
    const int id = create(box(glm::min(a, c), glm::max(a, c), Cmd_Argc() > 7 ? Cmd_Argv(7) : currentTexture()));
    if (id)
    {
        Con_Printf("brush: made %d (entity %d)\n", id, entityOf(id));
    }
}

// vr_brush_here [size] [height] [texture] [distance]: a box `size` wide (64) and `height` tall (size) on the floor
// ahead of the player, its middle `distance` away (half its size and 48 more).
void here_f()
{
    if (!serverReady())
    {
        return;
    }
    const double          size     = Cmd_Argc() > 1 ? za::max(Q_atof(Cmd_Argv(1)), 1.0f) : 64.0;
    const double          height   = Cmd_Argc() > 2 ? za::max(Q_atof(Cmd_Argv(2)), 1.0f) : size;
    const double          distance = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : size * 0.5 + 48.0;
    const progs::ServerVm vm;
    edict_t*              player = progs::playerEdict();
    const double          yaw    = glm::radians(static_cast<double>(player->v.angles[1]));
    const glm::dvec3      fwd{za::cos(yaw), za::sin(yaw), 0.0};
    glm::dvec3      centre = glm::dvec3{player->v.origin[0], player->v.origin[1], player->v.origin[2]} + fwd * distance;
    const glm::vec3 start{centre};
    const trace_t   tr  = worldtrace::serverLine(start, start - glm::vec3{0.f, 0.f, 512.f}, player);
    const double floorZ = tr.fraction < 1.f && tr.plane.normal[2] > 0.999f ? tr.plane.dist
                                                                           : tr.endpos[2]; // (the floor's plane: on it)
    centre.x            = za::round(centre.x / 8.0) * 8.0;
    centre.y            = za::round(centre.y / 8.0) * 8.0;
    const glm::dvec3 lo{centre.x - size * 0.5, centre.y - size * 0.5, za::round(floorZ)};
    const int id = create(box(lo, lo + glm::dvec3{size, size, height}, Cmd_Argc() > 3 ? Cmd_Argv(3) : currentTexture()));
    if (id)
    {
        Con_Printf("brush: made %d (entity %d) at %.0f %.0f %.0f\n", id, entityOf(id), lo.x, lo.y, lo.z);
    }
}

[[nodiscard]] int idArg(int i)
{
    const int id = Cmd_Argc() > i ? Q_atoi(Cmd_Argv(i)) : 0;
    if (!find(id))
    {
        Con_Printf("brush: no brush %s\n", Cmd_Argc() > i ? Cmd_Argv(i) : "(none given)");
        return 0;
    }
    return id;
}

// vr_brush_set <id> <x y z> <X Y Z>: its box (a box brush) changed.
void set_f()
{
    glm::dvec3 a, c;
    const int  id = idArg(1);
    if (!id || !parseVec(2, a) || !parseVec(5, c))
    {
        if (id)
        {
            Con_Printf("usage: vr_brush_set <id> <x y z> <X Y Z>\n");
        }
        return;
    }
    // (any shape: stretched from its bounds to these)
    Brush      b = *find(id);
    glm::dvec3 lo, hi;
    if (!bounds(b, lo, hi))
    {
        return;
    }
    scaleTo(b, lo, hi, glm::min(a, c), glm::max(a, c));
    if (change(id, b))
    {
        Con_Printf("brush: %d is %.0f %.0f %.0f .. %.0f %.0f %.0f\n", id, a.x, a.y, a.z, c.x, c.y, c.z);
    }
}

// vr_brush_move <id> <dx dy dz>
void move_f()
{
    glm::dvec3 d;
    const int  id = idArg(1);
    if (!id || !parseVec(2, d))
    {
        return;
    }
    Brush b = *find(id);
    translate(b, d);
    if (change(id, b))
    {
        Con_Printf("brush: %d moved %.0f %.0f %.0f\n", id, d.x, d.y, d.z);
    }
}

// vr_brush_texture <id> <texture> [face]: every face's (or one's) texture.
void texture_f()
{
    const int id = idArg(1);
    if (!id || Cmd_Argc() < 3)
    {
        return;
    }
    if (!worldTexture(Cmd_Argv(2)) || !usableTexture(worldTexture(Cmd_Argv(2))))
    {
        Con_Printf("brush: the map has no texture %s a brush can have\n", Cmd_Argv(2));
        return;
    }
    Brush     b    = *find(id);
    const int face = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : -1;
    for (za::SizeT i = 0; i < b.faces.size(); i++)
    {
        if (face < 0 || face == static_cast<int>(i))
        {
            q_strlcpy(b.faces[i].texture, Cmd_Argv(2), sizeof(b.faces[i].texture));
        }
    }
    if (change(id, b))
    {
        Con_Printf("brush: %d textured %s\n", id, Cmd_Argv(2));
    }
}

// vr_brush_delete <id | all>
void delete_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "all"))
    {
        int n = 0;
        for (za::SizeT i = 0; i < registry.entries.size(); i++)
        {
            if (registry.entries[i] && remove(static_cast<int>(i) + 1))
            {
                n++;
            }
        }
        Con_Printf("brush: removed %d\n", n);
        return;
    }
    const int id = idArg(1);
    if (id && remove(id))
    {
        Con_Printf("brush: removed %d\n", id);
    }
}

// vr_brush_duplicate <id> <dx dy dz>
void duplicate_f()
{
    glm::dvec3 d;
    const int  id = idArg(1);
    if (!id || !parseVec(2, d))
    {
        return;
    }
    Brush b = *find(id);
    translate(b, d);
    const int made = create(b);
    if (made)
    {
        Con_Printf("brush: %d copied as %d (entity %d)\n", id, made, entityOf(made));
    }
}

// brushgrow: the reserve grown once now, as a brush that finds no free slot grows it (doubled, up to the budget's): its
// time and the lightmap's scale after (under 1: grown in place, the texture taller than the world's vertices know).
void grow_f()
{
    const int  had = R_RuntimeBrushReserve()->slots;
    const bool ok  = grow();
    Con_Printf("brushes: grow %s: slots %d -> %d, %.1f ms (rebuild %.1f, slots %.1f), lightmap v scale %.4f\n",
               ok ? "done" : "not done (none to grow, or at the budget)",
               had,
               R_RuntimeBrushReserve()->slots,
               registry.grownRebuildMs + registry.grownSlotsMs,
               registry.grownRebuildMs,
               registry.grownSlotsMs,
               static_cast<double>(R_LightmapVScale()));
}

void list_f()
{
    ReserveStats rs;
    reserveStats(rs);
    Con_Printf(
        "brushes: %d of %d (slots %d of %d at most, %.1f MB; models' room %d; grown %d times, %.0f ms; the last: "
        "rebuild %.1f, slots %.1f)\n",
        count(),
        capacity(),
        rs.slots,
        rs.maxSlots,
        static_cast<double>(rs.slots) * rs.slotBytes / 1048576.0,
        rs.modelRoom,
        rs.grown,
        rs.grownMs,
        registry.grownRebuildMs,
        registry.grownSlotsMs);
    forEach([](const Brush& b)
    {
        glm::dvec3   lo, hi;
        const bool   ok    = bounds(b, lo, hi);
        const Entry* e     = entryOf(b.id);
        const int    marks = decals::countOn(b.id, glm::vec3{lo} - glm::vec3{2.f}, glm::vec3{hi} + glm::vec3{2.f});
        Con_Printf("  %d: entity %d, group %x, rev %u, %d faces, %s, %.0f %.0f %.0f .. %.0f %.0f %.0f, %d decals%s\n",
                   b.id,
                   e ? e->edict : 0,
                   b.group,
                   b.rev,
                   static_cast<int>(b.faces.size()),
                   b.faces.empty() ? "-" : b.faces[0].texture,
                   lo.x,
                   lo.y,
                   lo.z,
                   hi.x,
                   hi.y,
                   hi.z,
                   marks,
                   ok ? "" : " (no volume)");
    });
}

// vr_brush_groups: the groups (geomodcap2) -- the pieces in them, the ones in none, the members not built in world
// space (their group would draw them off: geomodfix); each group's cell, members, command run, model and whether the
// client's entity draws it.
void groups_f()
{
    int all = 0, grouped = 0, loose = 0, offWorld = 0;
    // (questbugs) each kind's pieces, faces and triangles: world, bedrock, core, other
    int kindCount[4]{}, kindFaces[4]{}, kindTris[4]{};
    for (const auto& e : registry.entries)
    {
        if (!e)
        {
            continue;
        }
        ++all;
        grouped += e->group >= 0 ? 1 : 0;
        loose += e->group < 0 && groupable(e->brush) ? 1 : 0;
        offWorld += e->group >= 0 && e->built && !e->built->worldSpace ? 1 : 0;
        const int kind = e->brush.group == geomod::worldGroup     ? 0
                         : e->brush.group == geomod::bedrockGroup ? 1
                         : e->brush.group == geomod::coreGroup    ? 2
                                                                  : 3;
        ++kindCount[kind];
        if (e->built)
        {
            for (const msurface_t& s : e->built->surfaces)
            {
                ++kindFaces[kind];
                kindTris[kind] += za::max(s.numedges - 2, 0);
            }
        }
    }
    Con_Printf("brush groups: %d brushes, %d in groups, %d groupable in none, %d not in world space\n",
               all,
               grouped,
               loose,
               offWorld);
    Con_Printf("brush kinds: world %d (%d faces, %d tris), bedrock %d (%d, %d), core %d (%d, %d), other %d (%d, %d)\n",
               kindCount[0],
               kindFaces[0],
               kindTris[0],
               kindCount[1],
               kindFaces[1],
               kindTris[1],
               kindCount[2],
               kindFaces[2],
               kindTris[2],
               kindCount[3],
               kindFaces[3],
               kindTris[3]);
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "kinds"))
    {
        return;
    }
    for (za::SizeT k = 0; k < registry.groups.size(); k++)
    {
        const Group* g = registry.groups[k].get();
        if (!g)
        {
            continue;
        }
        const entity_t* ce = g->edict > 0 && g->edict < cl.num_entities ? &cl_entities[g->edict] : nullptr;
        Con_Printf("  group %d: cell %d %d %d, %d members (%d drawn), run %d+%d%s, %s %d surfaces, entity %d (%s)\n",
                   static_cast<int>(k),
                   g->cell.x,
                   g->cell.y,
                   g->cell.z,
                   static_cast<int>(g->members.size()),
                   static_cast<int>(g->parts.size()),
                   g->cmdFirst,
                   g->cmdCount,
                   g->cmdDirty ? " dirty" : "",
                   g->model ? g->model->name : "-",
                   g->model ? g->model->nummodelsurfaces : 0,
                   g->edict,
                   !ce                     ? "no client entity"
                   : ce->model == g->model ? "the client draws it"
                                           : "the client has another model");
    }
}

// vr_brush_light check [list]: compareWorld's counts over the carved world; <id>: its faces' lightmaps (luxels, their spacing,
// styles) and their first style's light (the least, the mean and the most of a luxel's brightness, lightmap units: 128 full), flat or baked.
void light_f()
{
    // darksquare: vr_brush_light check -- every carved world piece's faces on the world's own surfaces, lit as those are?
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "check"))
    {
        brushlight::sync();
        brushlight::WorldDiff        d;
        za::Vector<brushlight::Face> faces;
        int                          pieces = 0;
        const bool                   list   = Cmd_Argc() > 2; // (each face that differs visibly)
        forEachLive([&](Entry& e)
        {
            if (!geomod::isWorldPiece(e.brush.group) || !e.built || !e.lightReady ||
                e.texels.light.size() != static_cast<za::SizeT>(brushlight::rectWidth * brushlight::rectHeight))
            {
                return;
            }
            pieces++;
            litFaces(e, faces);
            for (za::SizeT k = 0; k < faces.size() && k < e.maps.size(); k++)
            {
                brushlight::WorldDiff one;
                brushlight::compareWorld(faces[k], e.maps[k], e.texels.light.data(), e.texels.lux.data(), one);
                d.faces += one.faces;
                d.points += one.points;
                d.differ += one.differ;
                d.visible += one.visible;
                d.turned += one.turned;
                if (one.worst > d.worst)
                {
                    d.worst = one.worst;
                    d.at    = one.at;
                    d.has   = one.has;
                    d.want  = one.want;
                }
                const brushlight::Map& m = e.maps[k];
                if (list && one.visible)
                {
                    Con_Printf(
                        "  brush %d face %d (%.2f %.2f %.2f) %s: %d of %d points, worst %.0f at %.0f %.0f %.0f (has %.0f, "
                        "the world %.0f); %dx%d luxels %.0f apart; styles %d %d %d %d, the surface's %d %d %d %d\n",
                        e.brush.id,
                        static_cast<int>(k),
                        faces[k].normal.x,
                        faces[k].normal.y,
                        faces[k].normal.z,
                        e.brush.faces[static_cast<za::SizeT>(e.built->surfaceFace[k])].texture,
                        one.visible,
                        one.points,
                        one.worst,
                        one.at.x,
                        one.at.y,
                        one.at.z,
                        one.has.x,
                        one.want.x,
                        m.w,
                        m.h,
                        m.step,
                        m.styles[0],
                        m.styles[1],
                        m.styles[2],
                        m.styles[3],
                        one.styles[0],
                        one.styles[1],
                        one.styles[2],
                        one.styles[3]);
                }
            }
        });
        Con_Printf(
            "brush light check: %d pieces, %d faces on the world's surfaces, %d points, %d differ, %d visibly, %d turned, "
            "worst %.0f at %.0f %.0f %.0f (has %.0f %.0f %.0f, the world %.0f %.0f %.0f)\n",
            pieces,
            d.faces,
            d.points,
            d.differ,
            d.visible,
            d.turned,
            d.worst,
            d.at.x,
            d.at.y,
            d.at.z,
            d.has.x,
            d.has.y,
            d.has.z,
            d.want.x,
            d.want.y,
            d.want.z);
        return;
    }
    const int id = idArg(1);
    if (!id)
    {
        return;
    }
    const Entry* e = entryOf(id);
    Con_Printf("brush light %d: %s, %d faces\n",
               id,
               !e->lightReady ? "unlaid"
               : e->fullBake  ? "relit"
               : e->baked     ? "baked"
                              : "flat",
               static_cast<int>(e->maps.size()));
    for (za::SizeT k = 0;
         k < e->maps.size() &&
         e->texels.light.size() == static_cast<za::SizeT>(brushlight::rectWidth * brushlight::rectHeight);
         k++)
    {
        const brushlight::Map& m  = e->maps[k];
        double                 lo = 1e9, hi = 0.0, sum = 0.0;
        for (int y = m.y; y < m.y + m.h; y++)
        {
            for (int x = m.x; x < m.x + m.w; x++)
            {
                const unsigned c = e->texels.light[static_cast<za::SizeT>(y * brushlight::rectWidth + x)];
                const double   v = ((c & 0xff) + ((c >> 8) & 0xff) + ((c >> 16) & 0xff)) / 3.0;
                lo               = za::min(lo, v);
                hi               = za::max(hi, v);
                sum += v;
            }
        }
        // (the other styles' means)
        double means[4]{0.0, 0.0, 0.0, 0.0};
        for (int s = 1; s < m.numStyles; s++)
        {
            for (int y = m.y; y < m.y + m.h; y++)
            {
                for (int x = m.x + s * m.w; x < m.x + (s + 1) * m.w; x++)
                {
                    const unsigned c = e->texels.light[static_cast<za::SizeT>(y * brushlight::rectWidth + x)];
                    means[s] += ((c & 0xff) + ((c >> 8) & 0xff) + ((c >> 16) & 0xff)) / 3.0 / (m.w * m.h);
                }
            }
        }
        const Face& f = e->brush.faces[static_cast<za::SizeT>(e->built->surfaceFace[k])];
        Con_Printf("  face %d (%.2f %.2f %.2f) at %.1f: %dx%d luxels %.0f apart, styles %d %d %d %d, light %.0f %.0f %.0f, styles' means %.0f %.0f %.0f\n",
                   static_cast<int>(k),
                   f.normal.x,
                   f.normal.y,
                   f.normal.z,
                   f.dist,
                   m.w,
                   m.h,
                   m.step,
                   m.styles[0],
                   m.styles[1] == 255 ? -1 : m.styles[1],
                   m.styles[2] == 255 ? -1 : m.styles[2],
                   m.styles[3] == 255 ? -1 : m.styles[3],
                   lo,
                   sum / (m.w * m.h),
                   hi,
                   means[1],
                   means[2],
                   means[3]);
    }
    // (geomoddraw: the lightmap's copy of its slot's rectangle, as drawn, against its own texels: the same unless the
    // slot was written from other light)
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    if (e->slot >= 0 && e->slot < r->slots && r->lmxy &&
        e->texels.light.size() == static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH))
    {
        za::Vector<unsigned> drawn(e->texels.light.size(), 0u);
        const int rect[4]{r->lmxy[e->slot * 2], r->lmxy[e->slot * 2 + 1], QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMH};
        if (R_WorldLightmapRead(rect, drawn.data()))
        {
            double          own = 0.0, shown = 0.0;
            int             differ = 0;
            const unsigned* want   = drawnLight(e->maps, e->texels.light.data(), e->texels.light.size());
            for (za::SizeT i = 0; i < drawn.size(); i++)
            {
                const unsigned a = want[i], b = drawn[i];
                own += ((a & 0xff) + ((a >> 8) & 0xff) + ((a >> 16) & 0xff)) / 3.0;
                shown += ((b & 0xff) + ((b >> 8) & 0xff) + ((b >> 16) & 0xff)) / 3.0;
                differ += (a & 0xffffffu) != (b & 0xffffffu) ? 1 : 0;
            }
            Con_Printf("  slot %d: its texels' mean %.1f, the lightmap's %.1f, %d texels differ\n",
                       e->slot,
                       own / static_cast<double>(drawn.size()),
                       shown / static_cast<double>(drawn.size()),
                       differ);
        }
    }
}

// vr_brush_lights [x y z]: the map's lights as the bake has them; with a point, the nearest five.
void lights_f()
{
    glm::dvec3 p;
    if (parseVec(1, p))
    {
        const glm::vec3 q{p};
        brushlight::listLights(&q, false);
        return;
    }
    brushlight::listLights(nullptr, Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "styled"));
}

// vr_brush_rebake [id | all | check]: baked again (all: every brush); check: rebakeCheck's counts.
void rebake_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "check"))
    {
        int     landed = 0, changed = 0;
        za::U32 hash = 0;
        if (!rebakeCheck(landed, changed, hash))
        {
            Cbuf_InsertText("wait\nvr_brush_rebake check\n");
            return;
        }
        Con_Printf("brush_rebake_check: %d bakes landed, %d changed their brush's light; light hash %08x, world's %016llx\n",
                   landed,
                   changed,
                   hash,
                   static_cast<unsigned long long>(worldrelight::hash()));
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "all"))
    {
        for (auto& e : registry.entries)
        {
            if (e)
            {
                e->lightReady = false;
                e->dirty      = true;
            }
        }
        return;
    }
    const int id = idArg(1);
    if (id)
    {
        entryOf(id)->lightReady = false;
        entryOf(id)->dirty      = true;
    }
}

// vr_brush_text <id>: its .map text.
void text_f()
{
    const int id = idArg(1);
    if (!id)
    {
        return;
    }
    za::String text;
    toText(*find(id), text);
    Con_Printf("%s", text.cStr());
}

// vr_brush_spawn <classname> <x y z> [yaw] [drop] (tests): a thing made there by its spawn function (as the toolgun's
// Spawn tool: a monster on a box); "drop": a prop let fall from there (its bottom at z: a crate dropped onto a box).
void spawn_f()
{
    glm::dvec3 at;
    if (Cmd_Argc() < 5 || !parseVec(2, at))
    {
        Con_Printf("usage: vr_brush_spawn <classname> <x y z> [yaw]\n");
        return;
    }
    if (!serverReady())
    {
        return;
    }
    const float yaw = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 0.f;
    edict_t*    e   = box3d::spawnClass(Cmd_Argv(1), glm::vec3{at}, glm::vec3{0.f, yaw, 0.f}, nullptr, nullptr, 0.f);
    if (e)
    {
        const progs::ServerVm vm;
        registry.lastSpawned = NUM_FOR_EDICT(e);
        Con_Printf("brush: spawned %d %s\n", registry.lastSpawned, Cmd_Argv(1));
        if (Cmd_Argc() > 6 && !q_strcasecmp(Cmd_Argv(6), "drop"))
        {
            // (a prop made there lies still, asleep, where its placing put it: held there awake, its bottom at z, it falls)
            Cbuf_InsertText(va("vr_physics_stack %d 1 %g %g %g\n", registry.lastSpawned, at.x, at.y, at.z));
        }
    }
}

// vr_brush_ent <entity> (tests): where it is, what it stands on (a brush's: its id) and whether it lives.
void ent_f()
{
    if (!serverReady() || Cmd_Argc() < 2)
    {
        return;
    }
    const progs::ServerVm vm;
    const int             num = !q_strcasecmp(Cmd_Argv(1), "last") ? registry.lastSpawned : Q_atoi(Cmd_Argv(1));
    if (num <= 0 || num >= qcvm->num_edicts)
    {
        Con_Printf("brush ent: no entity %d\n", num);
        return;
    }
    edict_t* e = EDICT_NUM(num);
    const int ground = (static_cast<int>(e->v.flags) & FL_ONGROUND) ? NUM_FOR_EDICT(PROG_TO_EDICT(e->v.groundentity)) : -1;
    Con_Printf("brush ent: %d %s at %.1f %.1f %.1f, %s, ground %d%s, health %.0f, enemy %d\n",
               num,
               e->free ? "(free)" : PR_GetString(e->v.classname),
               e->v.origin[0],
               e->v.origin[1],
               e->v.origin[2],
               (static_cast<int>(e->v.flags) & FL_ONGROUND) ? "on ground" : "in the air",
               ground,
               ground > 0 && ofEntity(ground) ? va(" (brush %d)", ofEntity(ground)) : "",
               e->v.health,
               e->v.enemy ? NUM_FOR_EDICT(PROG_TO_EDICT(e->v.enemy)) : 0);
}

void textures_f()
{
    Con_Printf("brush textures: %d (current %s)\n", textureCount(), currentTexture());
    for (int i = 0; i < textureCount(); i++)
    {
        const texture_t* t = textureAt(i);
        Con_Printf("  %d: %s %ux%u%s\n", i, t->name, t->width, t->height, t->type == TEXTYPE_CUTOUT ? " (fence)" : "");
    }
}

// vr_brush_shape <box | wedge | cylinder | pyramid> <x y z> <X Y Z> [sides] [up] [rise] [texture]: a shape filling the box
// from corner to corner; `up` and `rise` an axis with its way (z, -z, x, ...: the default z, the wedge rising along x).
[[nodiscard]] bool parseAxis(const char* s, int& axis, double& sign)
{
    sign         = s[0] == '-' ? -1.0 : 1.0;
    const char c = s[s[0] == '-' || s[0] == '+' ? 1 : 0];
    axis         = c == 'x' || c == 'X' ? 0 : c == 'y' || c == 'Y' ? 1 : c == 'z' || c == 'Z' ? 2 : -1;
    return axis >= 0;
}

void shape_f()
{
    glm::dvec3 a, c;
    if (Cmd_Argc() < 8 || !parseVec(2, a) || !parseVec(5, c))
    {
        Con_Printf(
            "usage: vr_brush_shape <box | wedge | cylinder | pyramid> <x y z> <X Y Z> [sides] [up] [rise] [texture]\n");
        return;
    }
    if (!serverReady())
    {
        return;
    }
    int    up = 2, rise = 0;
    double upSign = 1.0, riseSign = 1.0;
    if (Cmd_Argc() > 9 && !parseAxis(Cmd_Argv(9), up, upSign))
    {
        up = 2;
    }
    if (Cmd_Argc() > 10 && !parseAxis(Cmd_Argv(10), rise, riseSign))
    {
        rise = 0;
    }
    const Shape s     = shapeFromName(Cmd_Argv(1));
    const int   sides = Cmd_Argc() > 8 ? Q_atoi(Cmd_Argv(8)) : 8;
    const int   id    = create(
        shape(s, glm::min(a, c), glm::max(a, c), up, upSign, rise, riseSign, sides, Cmd_Argc() > 11 ? Cmd_Argv(11) : currentTexture()));
    if (id)
    {
        Con_Printf("brush: made %d, a %s of %d faces (entity %d)\n",
                   id,
                   shapeName(s),
                   static_cast<int>(find(id)->faces.size()),
                   entityOf(id));
    }
}

// vr_brush_rotate <id> <pitch yaw roll> [lock]: turned about its bounds' middle (lock 0: the textures stay the world's).
void rotate_f()
{
    glm::dvec3 ang;
    const int  id = idArg(1);
    if (!id || !parseVec(2, ang))
    {
        return;
    }
    Brush      b = *find(id);
    glm::dvec3 lo, hi;
    if (!bounds(b, lo, hi))
    {
        return;
    }
    const glm::dmat3 r = turnFromAngles(ang);
    rotate(b, r, glm::floor((lo + hi) * 0.5 + 0.5), Cmd_Argc() > 5 ? Q_atoi(Cmd_Argv(5)) != 0 : true);
    if (change(id, b))
    {
        glm::dvec3 l2, h2;
        (void)bounds(b, l2, h2);
        Con_Printf("brush: %d turned %.0f %.0f %.0f, %.1f %.1f %.1f .. %.1f %.1f %.1f\n",
                   id,
                   ang.x,
                   ang.y,
                   ang.z,
                   l2.x,
                   l2.y,
                   l2.z,
                   h2.x,
                   h2.y,
                   h2.z);
    }
}

void undo_f()
{
    if (serverReady())
    {
        (void)undo();
    }
}

// vr_brush_align <id> <face | all> <reset | shift du dv | scale su sv | turn degrees>: a face's texture alignment.
void align_f()
{
    const int id = idArg(1);
    if (!id || Cmd_Argc() < 4)
    {
        if (id)
        {
            Con_Printf("usage: vr_brush_align <id> <face | all> <reset | shift du dv | scale su sv | turn degrees>\n");
        }
        return;
    }
    Brush        b    = *find(id);
    const bool   all  = !q_strcasecmp(Cmd_Argv(2), "all");
    const int    face = all ? -1 : Q_atoi(Cmd_Argv(2));
    const char*  op   = Cmd_Argv(3);
    const double x = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 0.0, y = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : x;
    for (za::SizeT i = 0; i < b.faces.size(); i++)
    {
        if (!all && face != static_cast<int>(i))
        {
            continue;
        }
        Face& f = b.faces[i];
        if (!q_strcasecmp(op, "reset"))
        {
            defaultAlignment(f);
        }
        else if (!q_strcasecmp(op, "shift"))
        {
            f.uOffset += x;
            f.vOffset += y;
        }
        else if (!q_strcasecmp(op, "scale") && x != 0.0 && y != 0.0)
        {
            f.scaleU = x;
            f.scaleV = y;
        }
        else if (!q_strcasecmp(op, "turn"))
        {
            // The axes turned about the face's normal (Valve 220's rotation: the number kept with them).
            const glm::dmat3 r = glm::mat3_cast(glm::angleAxis(glm::radians(x), f.normal));
            f.uAxis            = r * f.uAxis;
            f.vAxis            = r * f.vAxis;
            f.rotation         = za::remainder(f.rotation + x, 360.0);
        }
    }
    if (change(id, b))
    {
        Con_Printf("brush: %d aligned (%s %s)\n", id, Cmd_Argv(2), op);
    }
}

[[nodiscard]] za::String brushFile(const char* name); // (below)

// vr_brush_save [name]: this map's brushes to <game folder>/brushes/<map>[-name].brushes.
void save_f()
{
    if (!serverReady())
    {
        return;
    }
    const za::String path = brushFile(Cmd_Argc() > 1 ? Cmd_Argv(1) : "");
    za::String       text;
    allToText(text);
    (void)files::createDirectories(za::String{files::parentPath(path)}.cStr());
    if (!files::writeText(path.cStr(), text))
    {
        Con_Printf("brush: couldn't write %s\n", path.cStr());
        return;
    }
    Con_Printf("brush: %d brushes saved to %s\n", count(), path.cStr());
}

// vr_brush_load [name] [add]: the brushes of <game folder>/brushes/<map>[-name].brushes made (the map's removed first,
// unless "add").
void load_f()
{
    if (!serverReady())
    {
        return;
    }
    const char*      name = Cmd_Argc() > 1 && q_strcasecmp(Cmd_Argv(1), "add") ? Cmd_Argv(1) : "";
    const bool       add  = !q_strcasecmp(Cmd_Argv(Cmd_Argc() - 1), "add");
    const za::String path = brushFile(name);
    za::String       text, warning;
    if (!files::readText(path.cStr(), text))
    {
        Con_Printf("brush: no brush file %s\n", path.cStr());
        return;
    }
    const int made = fromAllText(text, !add, warning);
    Con_Printf("brush: %d brushes made from %s%s%s\n", made, path.cStr(), warning.empty() ? "" : ": ", warning.cStr());
}

// vr_brush_bake_write <name> [fake <level>] (tests): the full bake's input without light: this map with its brushes
// as submodels, solid (func_wall entities), their notes in its entities, each face lit `level` if given (the light read
// back without light.exe), written to <game folder>/maps/<name>.bsp. `map <name>` loads it.
void bakeWrite_f()
{
    if (!serverReady() || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_brush_bake_write <name> [fake <level>]\n");
        return;
    }
    const char* name = Cmd_Argv(1);
    for (const char* p = name; *p; ++p)
    {
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '_' || *p == '-'))
        {
            Con_Printf("brush: invalid output map name\n");
            return;
        }
    }
    if (!name[0] || !q_strcasecmp(name, sv.name) || COM_FileExists(va("maps/%s.bsp", name), nullptr))
    {
        Con_Printf("brush: output must be a new map; existing maps are never overwritten\n");
        return;
    }
    unsigned int pathId = 0;
    byte*        data   = COM_LoadMallocFile(va("maps/%s.bsp", sv.name), &pathId);
    if (!data)
    {
        Con_Printf("brush: maps/%s.bsp can't be read\n", sv.name);
        return;
    }
    brushbake::Options o;
    o.classname      = "func_wall";
    o.entitiesIn     = true;
    o.sourceEntities = sv.worldmodel ? sv.worldmodel->entities : nullptr;
    o.fakeLight = Cmd_Argc() > 3 && !q_strcasecmp(Cmd_Argv(2), "fake") ? za::clamp(Q_atoi(Cmd_Argv(3)), 0, 255) : -1;
    za::Vector<unsigned char> out;
    za::String                entities, notes, error;
    const bool ok = brushbake::augment(data, static_cast<za::SizeT>(com_filesize), out, entities, notes, error, o);
    VR_HeapFree(data);
    if (!ok)
    {
        Con_Printf("brush: not written: %s\n", error.cStr());
        return;
    }
    const za::String path{va("%s/maps/%s.bsp", com_gamedir, Cmd_Argv(1))};
    if (!files::writeBytes(path.cStr(), out.data(), out.size()))
    {
        Con_Printf("brush: can't write %s\n", path.cStr());
        return;
    }
    VR_FileCacheForget();
    Con_Printf("brush: %s written (%d brushes as submodels, %d bytes)\n", path.cStr(), count(), static_cast<int>(out.size()));
}

// vr_brush_texture_set <name>: the texture new brushes get.
void textureSet_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("brush: new brushes get %s\n", currentTexture());
        return;
    }
    setCurrentTexture(Cmd_Argv(1));
    Con_Printf("brush: new brushes get %s\n", currentTexture());
}

} // namespace


// ---------------------------------------------------------------------------------------------------------------------
// The registry.

namespace
{
// The entity create gives the next brush instead of a new one (restoreAfterLoad: the saved game's), 0: a new one.
int adoptEdict = 0;
// The carved world's replication (vr_geomod_net.cpp): the journal kept while one is set, and a remote client's replica
// making its brushes (no server: models alone).
Journal* journal = nullptr; // seat-shared: the main thread's edits (one registry)
bool     replica = false;   // seat-shared: the remote client's replay (one registry)

[[nodiscard]] bool canMake()
{
    return (sv.active && sv.worldmodel) || (replica && !sv.active && cl.worldmodel);
}
} // namespace

void setJournal(Journal* j)
{
    journal = j;
}

void setReplica(bool on)
{
    replica = on;
}

bool modelOf(int id, qmodel_t*& model, glm::vec3& origin)
{
    const Entry* e = entryOf(id);
    if (!e || !e->model || !e->built)
    {
        return false;
    }
    model  = e->model;
    origin = e->built->origin;
    return true;
}

int create(const Brush& b, int wantId, bool hidden)
{
    QVR_CARVE_PERF(Create);
    const int adopt = adoptEdict;
    adoptEdict      = 0;
    if (!canMake())
    {
        return 0;
    }
    if (journal && journal->nextId < journal->ids.size())
    {
        wantId = journal->ids[journal->nextId++]; // (a replica's: the server's id for it)
    }
    if (const char* why = invalid(b))
    {
        Con_Printf("brush: not made: %s\n", why);
        return 0;
    }
    const int cap = capacity();
    int       id  = 0;
    if (wantId > 0 && wantId <= cap && !entryOf(wantId))
    {
        id = wantId;
    }
    for (int i = 0; i < cap && !id; i++)
    {
        if (i >= static_cast<int>(registry.entries.size()) || !registry.entries[static_cast<za::SizeT>(i)])
        {
            id = i + 1;
            break;
        }
    }
    if (!id)
    {
        Con_Printf("brush: not made: the map has room for %d brushes (vr_brush_budget_mb, the models' lists)\n", cap);
        return 0;
    }
    brushlight::sync(); // (the bake on the pool walks the registry: stopped before it changes)
    if (id > static_cast<int>(registry.entries.size()))
    {
        registry.entries.resize(static_cast<za::SizeT>(id));
    }
    registry.entries[static_cast<za::SizeT>(id - 1)] = za::makeUnique<Entry>();
    Entry& e                                         = *registry.entries[static_cast<za::SizeT>(id - 1)];
    e.brush                                          = b;
    e.brush.id                                       = id;
    e.brush.rev                                      = b.rev > 0 ? b.rev : 1;
    e.edict                                          = adopt;
    registry.byEdictStale                            = true;
    e.hidden                                         = hidden && sv.active; // (a replica's: shown as made)
    e.slot                                           = takeSlot();
    if (e.slot < 0)
    {
        Con_Printf("brush: not made: no slot free (%d, some held by a crater's pieces being made)\n", cap);
        registry.entries[static_cast<za::SizeT>(id - 1)].reset();
        return 0;
    }
    rebuild(e, false);
    if (!placeEntity(e))
    {
        freeSlot(e.slot);
        placeInCells(id, nullptr);
        registry.entries[static_cast<za::SizeT>(id - 1)].reset();
        return 0;
    }
    recordUndo(UndoStep::Kind::Made, id, nullptr);
    nav::addBrushObstacle(e.brush); // (M3: the brush's footprint out of the navmesh's tiles, DEFORMATION.md)
    if (journal)
    {
        journal->made.pushBack(e.brush);
    }
    return id;
}

bool undo()
{
    if (registry.undo.empty())
    {
        Con_Printf("brush: nothing to undo\n");
        return false;
    }
    const UndoStep s = registry.undo.back();
    registry.undo.popBack();
    registry.undoing = true;
    bool ok          = false;
    switch (s.kind)
    {
        case UndoStep::Kind::Made:
            ok = remove(s.id);
            Con_Printf("brush: undone: %d made%s\n", s.id, ok ? " (removed)" : " (already gone)");
            break;
        case UndoStep::Kind::Changed:
            ok = change(s.id, s.before);
            Con_Printf("brush: undone: %d changed%s\n", s.id, ok ? " (as it was)" : " (gone)");
            break;
        case UndoStep::Kind::Removed:
        {
            const int id = create(s.before, s.id);
            ok           = id != 0;
            Con_Printf("brush: undone: %d removed (back as %d)\n", s.id, id);
            break;
        }
    }
    registry.undoing = false;
    return ok;
}

bool change(int id, const Brush& b)
{
    QVR_CARVE_PERF(Create);
    Entry* e = entryOf(id);
    if (!e)
    {
        return false;
    }
    if (const char* why = invalid(b))
    {
        Con_Printf("brush: %d not changed: %s\n", id, why);
        return false;
    }
    const za::U32 rev     = e->brush.rev;
    const bool    painted = e->built && !e->built->surfaces.empty() && sameShape(e->brush, b);
    const bool    aligned = sameAlignment(e->brush, b);
    recordUndo(UndoStep::Kind::Changed, id, &e->brush);
    e->brush     = b;
    e->brush.id  = id;
    e->brush.rev = rev + 1;
    nav::addBrushObstacle(e->brush); // (M3: the footprint follows the change; the old mark's tiles dirty with it)
    rebuild(*e, false, painted);
    if (painted && !aligned)
    {
        // (its textures moved on its faces: its luxels with them; its shadows on others the same)
        e->lightReady = false;
        e->baked      = false;
        e->lightSerial++;
        brushlight::cancel(id);
    }
    return placeEntity(*e);
}

bool remove(int id)
{
    QVR_CARVE_PERF(Create);
    Entry* e = entryOf(id);
    if (!e)
    {
        return false;
    }
    const int num = e->edict;
    nav::removeBrushObstacle(id); // (M3: the brush's footprint back into the navmesh's tiles)
    recordUndo(UndoStep::Kind::Removed, id, &e->brush);
    if (journal)
    {
        journal->removed.pushBack(e->brush);
    }
    e->edict = 0; // (its entity's free below finds no brush: edictFreed)
    rebuild(*e, true);
    upload(e->slot, e);
    freeSlot(e->slot);
    leaveGroup(*e); // (geomodcap2: its group made again without it, now)
    spareModel(*e);
    registry.entries[static_cast<za::SizeT>(id - 1)].reset();
    syncGroups();
    if (num > 0 && sv.active)
    {
        const progs::ServerVm vm;
        edict_t*              ed = EDICT_NUM(num);
        if (!ed->free)
        {
            ED_Free(ed);
        }
    }
    return true;
}

za::U32 editSerial()
{
    return registry.revisions;
}

za::U32 worldPieceSerial()
{
    return registry.worldRevisions;
}

void show(int id)
{
    Entry* e = entryOf(id);
    if (!e || !e->hidden)
    {
        return;
    }
    e->hidden = false;
    if (e->own) // (geomodcap2: a world piece: into its group's model now)
    {
        (void)placeEntity(*e);
        return;
    }
    if (!sv.active || e->edict <= 0 || e->modelIndex <= 0 || !sv.model_precache[e->modelIndex])
    {
        (void)placeEntity(*e);
        return;
    }
    const progs::ServerVm vm;
    edict_t*              ed = EDICT_NUM(e->edict);
    if (ed->free)
    {
        (void)placeEntity(*e);
        return;
    }
    ed->v.solid      = geomod::isGhostPiece(e->brush.group) ? SOLID_NOT : SOLID_BSP;
    ed->v.model      = PR_SetEngineString(sv.model_precache[e->modelIndex]);
    ed->v.modelindex = static_cast<float>(e->modelIndex);
    VR_EdictIndex_FieldStored(ed, static_cast<int>(offsetof(entvars_t, modelindex) / 4)); // (the edict index)
    SV_LinkEdict(ed, false);
}

bool hidden(int id)
{
    const Entry* e = entryOf(id);
    return e && e->hidden;
}

bool ready(int id)
{
    const Entry* e = entryOf(id);
    return !e || e->slot < 0 || !drawing() || e->uploaded == e->revision;
}

void settle()
{
    if (!drawing())
    {
        return;
    }
    brushlight::sync();
    writeSlots(false, true);
}

void settle(const za::Vector<int>& ids)
{
    if (!drawing())
    {
        return;
    }
    brushlight::sync();
    za::Vector<Entry*> list;
    for (const int id : ids)
    {
        if (Entry* e = entryOf(id))
        {
            list.pushBack(e);
        }
    }
    writeNow(list);
}

namespace
{
// The lowest free id (create's for wantId 0), 0: none.
[[nodiscard]] int lowestFree()
{
    const int cap = capacity();
    for (int i = 0; i < cap; i++)
    {
        if (i >= static_cast<int>(registry.entries.size()) || !registry.entries[static_cast<za::SizeT>(i)])
        {
            return i + 1;
        }
    }
    return 0;
}

// A staged brush made (create's, its model and slot already made: no build, no light laid, no upload); its id.
int install(za::UniquePtr<Entry> ep)
{
    QVR_CARVE_PERF(Create);
    const int id = ep->brush.id;
    brushlight::sync(); // (the bake on the pool walks the registry: stopped before it changes)
    if (id > static_cast<int>(registry.entries.size()))
    {
        registry.entries.resize(static_cast<za::SizeT>(id));
    }
    registry.entries[static_cast<za::SizeT>(id - 1)] = ZA_MOVE(ep);
    registry.byEdictStale                            = true;
    Entry&     e                                     = *registry.entries[static_cast<za::SizeT>(id - 1)];
    const bool written                               = e.uploaded == e.revision;
    e.staged                                         = false;
    e.hidden                                         = false;
    e.revision                                       = ++registry.revisions;
    registry.worldRevisions += geomod::isWorldPiece(e.brush.group) ? 1u : 0u;
    e.uploaded = written ? e.revision : 0;
    e.lightSerial++;
    placeInCells(id, e.built.get());
    if (!e.built->surfaces.empty())
    {
        rebakeNear(&e, e.built->origin + e.built->mins, e.built->origin + e.built->maxs);
    }
    if (!placeEntity(e))
    {
        freeSlot(e.slot);
        placeInCells(id, nullptr);
        registry.entries[static_cast<za::SizeT>(id - 1)].reset();
        return 0;
    }
    bindSlot(e);
    if (vr_brush_bake.value != 0.f && e.lightReady && !e.fullBake && !e.built->surfaces.empty())
    {
        litFaces(e, bakeScratch.faces);
        brushlight::queue(id, e.lightSerial, bakeScratch.faces, e.maps);
    }
    recordUndo(UndoStep::Kind::Made, id, nullptr);
    // (carvefast4: a world piece's bounds from its model, built in world space from the same polygons: not built again)
    const bool bounded = e.built->worldSpace && !e.built->surfaces.empty();
    if (bounded && registry.aheadChecking) // (a test's: the same numbers as worked out from its faces)
    {
        glm::dvec3 lo{}, hi{};
        const bool same = bounds(e.brush, lo, hi) && glm::vec3{lo} == e.built->mins && glm::vec3{hi} == e.built->maxs;
        ++registry.aheadStats.bounds;
        registry.aheadStats.boundsDiffered += same ? 0 : 1;
    }
    nav::addBrushObstacle(e.brush, bounded ? &e.built->mins : nullptr, bounded ? &e.built->maxs : nullptr);
    if (journal)
    {
        journal->made.pushBack(e.brush);
    }
    return id;
}
} // namespace

Swap::~Swap()
{
    swapDrop(*this);
}

Prebuilt::~Prebuilt()
{
    const za::UniquePtr<Built> gone{built};
}

Prebuilt& Prebuilt::operator=(Prebuilt&& o) noexcept
{
    if (this != &o)
    {
        const za::UniquePtr<Built> gone{built};
        built   = o.built;
        o.built = nullptr;
    }
    return *this;
}

void noteTexture(const char* name, TextureTable& t)
{
    if (!name || !name[0])
    {
        return;
    }
    for (const TextureTable::Item& it : t.items)
    {
        if (!q_strcasecmp(it.name, name))
        {
            return;
        }
    }
    texture_t* tex = worldTexture(name);
    if (tex && usableTexture(tex)) // (else the build's fallbacks: the main thread's)
    {
        TextureTable::Item it;
        q_strlcpy(it.name, name, sizeof(it.name));
        it.texture = tex;
        // skylight: a lamp's texture while some fixture is dark: its twin, and the dark fixtures for the job
        if (!lightfixtures::dark().empty() && lightfixtures::lightTexture(name))
        {
            it.unlit = lightfixtures::unlitTwin(tex);
            t.dark   = lightfixtures::dark();
        }
        t.items.pushBack(it);
    }
}

int retexture(const glm::vec3& lo, const glm::vec3& hi)
{
    za::Vector<int> ids;
    cells::listIn(cells::brushIndex(), lo, hi, ids);
    int count = 0;
    for (const int id : ids)
    {
        Entry* e = id > 0 && id <= static_cast<int>(registry.entries.size()) ? entryOf(id) : nullptr;
        if (!e || !e->built || e->built->surfaces.empty())
        {
            continue;
        }
        bool lamp = false;
        for (const Face& f : e->brush.faces)
        {
            lamp = lamp || lightfixtures::lightTexture(f.texture);
        }
        if (!lamp)
        {
            continue;
        }
        rebuild(*e, false, true);
        markGroup(e->group, !e->hidden); // (a world piece's group: its model made again at the sync)
        count++;
    }
    if (count > 0)
    {
        syncGroups();
    }
    return count;
}

int facesWith(bool (*wanted)(const texture_s*))
{
    int count = 0;
    for (const auto& e : registry.entries)
    {
        if (!e || !e->built)
        {
            continue;
        }
        for (const msurface_t& s : e->built->surfaces)
        {
            const int k = s.texinfo ? s.texinfo->texnum : -1;
            count += k >= 0 && static_cast<za::SizeT>(k) < e->built->textures.size() &&
                             wanted(e->built->textures[static_cast<za::SizeT>(k)])
                         ? 1
                         : 0;
        }
    }
    return count;
}

void noteTextures(const Brush& b, TextureTable& t)
{
    for (const Face& f : b.faces)
    {
        noteTexture(f.texture, t);
    }
}

Prebuilt prebuild(const Brush& b, const TextureTable& t)
{
    Prebuilt             p;
    za::UniquePtr<Built> built = za::makeUnique<Built>();
    if (buildPooled(b, *built, groupable(b), t))
    {
        p.built = built.release();
    }
    return p;
}

namespace
{
// carvefast4: the swap's groups ahead let go (its job waited for first: it reads the staged pieces' models).
void aheadDrop(Swap& s)
{
    if (s.ahead)
    {
        if (s.ahead->job.valid())
        {
            s.ahead->job.wait();
        }
        for (za::SizeT i = 0; i < registry.aheadRunning.size(); i++)
        {
            if (registry.aheadRunning[i] == s.ahead)
            {
                registry.aheadRunning.erase(registry.aheadRunning.begin() + i);
                break;
            }
        }
        const za::UniquePtr<GroupsAhead> gone{s.ahead};
        s.ahead = nullptr;
    }
    s.aheadTried = false;
}

// carvefast4: the groups the swap's commit will change, as it will leave them (every made piece staged: its removes
// taken out of their groups, its pieces put into their cells' in order, as remove's leaveGroup and install's joinGroup
// will), their models merged on the pool from now. A piece not staged, or no group changed: none.
void aheadStart(Swap& s)
{
    if (registry.batch > 0 || s.keys.size() != s.made.size())
    {
        return;
    }
    struct Sim
    {
        int                      group{-1}; // (-1: a group the commit makes, of `cell`)
        glm::ivec3               cell{0};
        za::Vector<const Entry*> members;
    };
    za::Vector<Sim> sims;
    const auto      simOf = [&](int k, const glm::ivec3& cell) -> Sim&
    {
        for (Sim& m : sims)
        {
            if (k >= 0 ? m.group == k : m.group < 0 && m.cell == cell)
            {
                return m;
            }
        }
        Sim m;
        m.group = k;
        m.cell  = cell;
        if (const Group* g = groupAt(k))
        {
            m.cell = g->cell;
            for (const int id : g->members)
            {
                m.members.pushBack(entryOf(id));
            }
        }
        sims.pushBack(ZA_MOVE(m));
        return sims.back();
    };
    for (const int id : s.remove)
    {
        const Entry* e = entryOf(id);
        if (!e || !groupAt(e->group))
        {
            continue;
        }
        Sim& m = simOf(e->group, glm::ivec3{0});
        for (za::SizeT i = 0; i < m.members.size(); i++)
        {
            if (m.members[i] == e)
            {
                m.members.erase(m.members.begin() + i);
                break;
            }
        }
    }
    for (const za::U32 key : s.keys)
    {
        const Entry* e = key ? stagedOf(key) : nullptr;
        if (!e || !e->built)
        {
            return; // (made the plain way: its model is not made yet)
        }
        if (!groupable(e->brush))
        {
            continue;
        }
        const glm::ivec3 cell = !e->built->surfaces.empty() ? cellOf(*e->built) : glm::ivec3{0};
        int              k    = -1;
        for (za::SizeT i = 0; i < registry.groups.size() && k < 0; i++)
        {
            if (registry.groups[i] && registry.groups[i]->cell == cell)
            {
                k = static_cast<int>(i);
            }
        }
        simOf(k, cell).members.pushBack(e);
    }
    za::UniquePtr<GroupsAhead> a = za::makeUnique<GroupsAhead>();
    for (const Sim& m : sims)
    {
        GroupAhead it;
        it.cell = m.cell;
        for (const Entry* e : m.members)
        {
            if (e && e->built && (e->staged || !e->hidden) && !e->built->surfaces.empty())
            {
                it.parts.pushBack(e->built.get());
            }
        }
        if (!it.parts.empty())
        {
            a->items.pushBack(ZA_MOVE(it));
        }
    }
    if (a->items.empty())
    {
        return;
    }
    s.ahead        = a.release();
    GroupsAhead* w = s.ahead;
    registry.aheadRunning.pushBack(w);
    w->job = jobs::async([w]
    {
        const carveperf::PoolScope poolTime{carveperf::Pool::Group};
        for (GroupAhead& it : w->items)
        {
            it.built = za::makeUnique<Built>();
            mergeBody(it.parts, *it.built, it.links);
        }
    });
}
} // namespace

void swapDrop(Swap& s)
{
    aheadDrop(s);
    for (const za::U32 key : s.keys)
    {
        if (key)
        {
            const za::UniquePtr<Entry> e = unstage(key);
            if (e)
            {
                freeSlot(e->slot);
            }
        }
    }
    s.keys.clear();
    s.ids.clear();
    s.next     = 0;
    s.waited   = 0;
    s.waitFrom = 0.0;
}

void swapBegin(Swap& s)
{
    swapDrop(s);
    s.serial = editSerial();
    if (!drawing() || !canMake() || journal || replica || !sv.active)
    {
        return; // (made the plain way: nothing drawn here to wait for, or a replay's ids)
    }
    const int          cap = capacity();
    za::Vector<za::U8> taken(static_cast<za::SizeT>(cap + 1), 0);
    for (int id = 1; id <= cap; id++)
    {
        taken[static_cast<za::SizeT>(id)] = entryOf(id) ? 1 : 0;
    }
    for (const int id : s.remove)
    {
        if (id >= 1 && id <= cap)
        {
            taken[static_cast<za::SizeT>(id)] = 0;
        }
    }
    int low = 1;
    for (const Brush& b : s.made)
    {
        int id = 0;
        if (!invalid(b))
        {
            while (low <= cap && taken[static_cast<za::SizeT>(low)])
            {
                low++;
            }
            if (low <= cap)
            {
                id                                 = low;
                taken[static_cast<za::SizeT>(low)] = 1;
            }
        }
        s.ids.pushBack(id);
        s.keys.pushBack(0);
    }
}

bool swapPrepare(Swap& s, double budgetMs)
{
    if (s.ids.empty() || s.serial != editSerial())
    {
        return true; // (the plain way at the commit)
    }
    const double t0 = Sys_DoubleTime();
    while (s.next < s.made.size())
    {
        if (s.ids[s.next])
        {
            s.keys[s.next] = stage(s.made[s.next], s.ids[s.next], s.built.size() == s.made.size() ? &s.built[s.next] : nullptr);
        }
        ++s.next;
        if (s.next < s.made.size() && (Sys_DoubleTime() - t0) * 1000.0 >= budgetMs)
        {
            return false;
        }
    }
    if (!s.aheadTried)
    {
        s.aheadTried = true;
        aheadStart(s); // (carvefast4: its groups' models merged on the pool from here)
    }
    bool done = true;
    for (const za::U32 key : s.keys)
    {
        const Entry* e = key ? stagedOf(key) : nullptr;
        done           = done && (!e || e->slot < 0 || e->uploaded == e->revision);
    }
    // (a save's flush, or no frames drawn to write them: now; a second at 72 Hz at most, then now)
    const bool now = budgetMs >= 1e9 || !drawing();
    if (done)
    {
        // (carvefast4: ... and its groups merged: a frame more at most in practice, the merge began frames ago)
        return now || !s.ahead || !s.ahead->job.valid() || s.ahead->job.ready();
    }
    if (now)
    {
        settle();
        return true;
    }
    // (geomodcutpool: a second at 72 Hz at most, and a second of the clock: a fast uncapped frame no shorter a wait;
    // then its own pieces written now, not every brush's)
    if (s.waitFrom <= 0.0)
    {
        s.waitFrom = Sys_DoubleTime();
    }
    if (++s.waited > 72 && Sys_DoubleTime() - s.waitFrom >= 1.0)
    {
        brushlight::sync();
        za::Vector<Entry*> list;
        for (const za::U32 key : s.keys)
        {
            if (Entry* e = key ? stagedOf(key) : nullptr)
            {
                list.pushBack(e);
            }
        }
        writeNow(list);
        return true;
    }
    return false;
}

namespace
{
// carvefast4: a commit's hold on its swap's groups ahead: the job waited for, the models offered to remakeGroup while
// the commit's batch ends (fresh only: no brush changed since they were foreseen), then let go.
struct AheadUse
{
    za::UniquePtr<GroupsAhead> ahead;
    AheadUse(Swap& s, bool fresh)
    {
        aheadWait();
        ahead   = za::UniquePtr<GroupsAhead>{s.ahead};
        s.ahead = nullptr;
        if (ahead && fresh && registry.batch == 0)
        {
            registry.aheadReady = ahead.get();
        }
    }
    ~AheadUse()
    {
        registry.aheadReady = nullptr;
    }
    AheadUse(const AheadUse&)            = delete;
    AheadUse& operator=(const AheadUse&) = delete;
};
} // namespace

int swapCommit(Swap& s)
{
    const bool       fresh = s.serial == editSerial() && !s.ids.empty();
    const AheadUse   use{s, fresh}; // (carvefast4: declared first: let go after the batch's end)
    const GroupBatch batch;         // (geomodcap2: the groups its removes and makes touch made again once, at its end)
    for (const int id : s.remove)
    {
        (void)remove(id);
    }
    int made = 0;
    for (za::SizeT i = 0; i < s.made.size(); ++i)
    {
        za::UniquePtr<Entry> e = fresh && i < s.keys.size() && s.keys[i] ? unstage(s.keys[i]) : nullptr;
        if (e && e->uploaded == e->revision && canMake() && !(journal && journal->nextId < journal->ids.size()) &&
            s.ids[i] == lowestFree())
        {
            made += install(ZA_MOVE(e)) != 0 ? 1 : 0;
            continue;
        }
        if (e)
        {
            freeSlot(e->slot);
        }
        made += create(s.made[i]) != 0 ? 1 : 0;
    }
    swapDrop(s); // (any left staged: a stale swap's)
    return made;
}

AheadStats aheadStats()
{
    return registry.aheadStats;
}

void aheadCheck(bool on)
{
    registry.aheadChecking = on;
    registry.aheadStats    = AheadStats{};
}

const Brush* find(int id)
{
    const Entry* e = entryOf(id);
    return e ? &e->brush : nullptr;
}

int ofEntity(int num)
{
    if (num <= 0)
    {
        return 0;
    }
    for (const auto& g : registry.groups) // (geomodcap2: a group's entity: its first piece's)
    {
        if (g && g->edict == num)
        {
            return g->members.empty() ? 0 : g->members[0];
        }
    }
    // (the first entry holding it, as the walk of the entries found)
    for (int pass = 0; pass < 2; ++pass)
    {
        if (registry.byEdictStale)
        {
            registry.byEdict.clear();
            for (za::SizeT i = 0; i < registry.entries.size(); i++)
            {
                const int ed = registry.entries[i] ? registry.entries[i]->edict : 0;
                if (ed > 0)
                {
                    if (registry.byEdict.size() <= static_cast<za::SizeT>(ed))
                    {
                        registry.byEdict.resize(static_cast<za::SizeT>(ed) + 1, 0);
                    }
                    int& slot = registry.byEdict[static_cast<za::SizeT>(ed)];
                    slot      = slot ? slot : static_cast<int>(i) + 1;
                }
            }
            registry.byEdictStale = false;
        }
        const int    id = static_cast<za::SizeT>(num) < registry.byEdict.size()
                              ? registry.byEdict[static_cast<za::SizeT>(num)]
                              : 0;
        const Entry* e  = id ? entryOf(id) : nullptr;
        if (!id || (e && e->edict == num))
        {
            return id;
        }
        registry.byEdictStale = true; // (its entry gone or given another edict since)
    }
    return 0;
}

int ofEntityAt(int num, const glm::vec3& at)
{
    for (const auto& g : registry.groups)
    {
        if (!g || g->edict != num || num <= 0)
        {
            continue;
        }
        int   best = 0;
        float near = 1e30f;
        for (const int id : g->parts)
        {
            const Entry* e = entryOf(id);
            if (!e || !e->built)
            {
                continue;
            }
            const glm::vec3 lo = e->built->origin + e->built->mins, hi = e->built->origin + e->built->maxs;
            const glm::vec3 d  = glm::max(glm::max(lo - at, at - hi), glm::vec3{0.f});
            const float     d2 = glm::dot(d, d);
            if (d2 < near)
            {
                near = d2;
                best = id;
            }
        }
        return best;
    }
    return ofEntity(num);
}

int ofModel(const char* modelName)
{
    if (const Group* g = groupFromName(modelName)) // (geomodcap2: a group's model: its first piece's)
    {
        return g->members.empty() ? 0 : g->members[0];
    }
    const int id = modelName ? idFromName(modelName) : 0;
    return entryOf(id) ? id : 0;
}

int entityOf(int id)
{
    const Entry* e = entryOf(id);
    if (const Group* g = e ? groupAt(e->group) : nullptr)
    {
        return g->edict; // (geomodcap2: a world piece's: its group's)
    }
    return e ? e->edict : 0;
}

int count()
{
    int n = 0;
    for (const auto& e : registry.entries)
    {
        n += e ? 1 : 0;
    }
    return n;
}

void forEach(za::FunctionRef<void(const Brush&)> f)
{
    for (const auto& e : registry.entries)
    {
        if (e)
        {
            f(e->brush);
        }
    }
}

SlotLightCheck checkSlotLight(bool print)
{
    SlotLightCheck             out;
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    const za::SizeT            n = static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH);
    za::Vector<unsigned>       drawn(n, 0u);
    for (const auto& e : registry.entries)
    {
        if (!e || e->slot < 0 || e->slot >= r->slots || !r->lmxy || !e->lightReady || e->dirty ||
            e->uploaded != e->revision || !e->fadeFrom.empty() || e->texels.light.size() != n)
        {
            continue;
        }
        const int rect[4]{r->lmxy[e->slot * 2], r->lmxy[e->slot * 2 + 1], QVR_BRUSH_SLOT_LMW, QVR_BRUSH_SLOT_LMH};
        if (!R_WorldLightmapRead(rect, drawn.data()))
        {
            continue;
        }
        out.slots++;
        for (za::SizeT k = 0; k < e->maps.size(); k++)
        {
            const brushlight::Map& m = e->maps[k];
            if (m.x < 0 || m.y < 0 || m.x + m.w * za::max(m.numStyles, 3) > brushlight::rectWidth ||
                m.y + m.h > brushlight::rectHeight)
            {
                continue;
            }
            out.maps++;
            out.maps3 += m.numStyles >= 3 ? 1 : 0;
            int wrong = 0;
            for (int y = 0; y < m.h; y++)
            {
                for (int x = 0; x < m.w; x++)
                {
                    for (int st = 0; st < m.numStyles; st++)
                    {
                        const unsigned own = e->texels.light[static_cast<za::SizeT>(
                                                 (m.y + y) * brushlight::rectWidth + m.x + st * m.w + x)] &
                                             0xffffffu;
                        wrong += brushlight::drawnStyle(m, drawn.data(), x, y, st) != own ? 1 : 0;
                    }
                }
            }
            if (wrong)
            {
                out.bad++;
                if (print && out.bad <= 8)
                {
                    Con_Printf("brush light: brush %d's face %d (%d styles) drawn otherwise in %d of %d luxels' styles\n",
                               e->brush.id,
                               static_cast<int>(k),
                               m.numStyles,
                               wrong,
                               m.w * m.h * m.numStyles);
                }
            }
        }
    }
    return out;
}

bool bakeShape(const Brush& b, BakeShape& out)
{
    out = BakeShape{};
    Built built;
    build(&b, built);
    if (built.surfaces.empty())
    {
        return false;
    }
    const glm::dvec3 origin{built.origin};
    out.lo = origin + glm::dvec3{built.mins};
    out.hi = origin + glm::dvec3{built.maxs};
    for (za::SizeT k = 0; k < built.surfaces.size(); k++)
    {
        const msurface_t&  s = built.surfaces[k];
        const Face&        f = b.faces[static_cast<za::SizeT>(built.surfaceFace[k])];
        BakeShape::Surface o;
        o.normal = f.normal;
        o.dist   = f.dist;
        for (int i = 0; i < s.numedges; i++)
        {
            const int    se = built.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
            const float* v  = built
                                  .vertexes[se >= 0 ? built.edges[static_cast<za::SizeT>(se)].v[0]
                                                    : built.edges[static_cast<za::SizeT>(-se)].v[1]]
                                  .position;
            o.poly.pushBack(glm::dvec3{v[0], v[1], v[2]} + origin);
        }
        o.vecs[0]          = glm::dvec4{f.uAxis / (f.scaleU != 0.0 ? f.scaleU : 1.0), f.uOffset};
        o.vecs[1]          = glm::dvec4{f.vAxis / (f.scaleV != 0.0 ? f.scaleV : 1.0), f.vOffset};
        const texture_t* t = built.textures[static_cast<za::SizeT>(s.texinfo->texnum)];
        q_strlcpy(o.texture, t ? t->name : f.texture, sizeof(o.texture));
        out.surfaces.pushBack(ZA_MOVE(o));
    }
    for (int h = 1; h <= 2; h++)
    {
        for (const glm::dvec4& p : built.hullPlanes[h])
        {
            out.hulls[h - 1].pushBack(glm::dvec4{glm::dvec3{p}, p.w + glm::dot(glm::dvec3{p}, origin)});
        }
    }
    return true;
}

unsigned long long bakeHash(const Brush& b)
{
    // Its faces' numbers rounded (a sloped face read back from a save's text moves in its last digits), and textures.
    unsigned long long h   = 1469598103934665603ull;
    const auto         add = [&h](const void* p, za::SizeT n)
    {
        for (za::SizeT i = 0; i < n; i++)
        {
            h = (h ^ static_cast<const unsigned char*>(p)[i]) * 1099511628211ull;
        }
    };
    for (const Face& f : b.faces)
    {
        const double v[14] =
            {f.normal.x,
             f.normal.y,
             f.normal.z,
             f.dist / 64.0,
             f.uAxis.x,
             f.uAxis.y,
             f.uAxis.z,
             f.uOffset / 64.0,
             f.vAxis.x,
             f.vAxis.y,
             f.vAxis.z,
             f.vOffset / 64.0,
             f.scaleU,
             f.scaleV};
        for (const double x : v)
        {
            const long long q = static_cast<long long>(za::round(x * 1e4));
            add(&q, sizeof(q));
        }
        add(f.texture, ZA_STRLEN(f.texture));
    }
    return h;
}

// ---------------------------------------------------------------------------------------------------------------------
// Keeping them.

namespace
{

// The map's shape (its planes: a relit copy has the same), as a brush file names it.
[[nodiscard]] unsigned mapHash()
{
    unsigned        h = 2166136261u;
    const qmodel_t* w = sv.worldmodel;
    if (!w || !w->planes)
    {
        return 0u;
    }
    const unsigned char* bytes = nullptr;
    for (za::SizeT i = 0; i < static_cast<za::SizeT>(w->numplanes); i++)
    {
        const mplane_t& p    = w->planes[i];
        const float     v[4] = {p.normal[0], p.normal[1], p.normal[2], p.dist};
        bytes                = reinterpret_cast<const unsigned char*>(v);
        // NOLINTNEXTLINE(bugprone-sizeof-expression): hashes the array's bytes
        for (za::SizeT k = 0; k < sizeof(v); k++)
        {
            // NOLINTNEXTLINE(clang-analyzer-core.UndefinedBinaryOperatorResult): hashes bytes the caller filled
            h = (h ^ bytes[k]) * 16777619u;
        }
    }
    return h;
}

// The brushes in a text: each "{ ... }" with the lines before it (its header) since the last.
bool parseAll(za::StringView text, za::Vector<Brush>& out, za::String& error)
{
    out.clear();
    za::SizeT start = 0, at = 0;
    while (at < text.size())
    {
        za::SizeT end = at;
        while (end < text.size() && text[end] != '\n')
        {
            end++;
        }
        // (a line that is "}" alone, spaces aside, ends a brush)
        za::SizeT a = at, z = end;
        while (a < z && (text[a] == ' ' || text[a] == '\t' || text[a] == '\r'))
        {
            a++;
        }
        while (z > a && (text[z - 1] == ' ' || text[z - 1] == '\t' || text[z - 1] == '\r'))
        {
            z--;
        }
        if (z - a == 1 && text[a] == '}')
        {
            Brush      b;
            za::String why;
            if (!fromText(za::StringView{text.data() + start, end - start}, b, why))
            {
                error = va("brush %d: %s", static_cast<int>(out.size()) + 1, why.cStr());
                return false;
            }
            out.pushBack(ZA_MOVE(b));
            start = end + 1;
        }
        at = end + 1;
    }
    return true;
}

// The brush file's path for `name` (empty: the map's own): <game folder>/brushes/<map>[-name].brushes.
[[nodiscard]] za::String brushFile(const char* name)
{
    if (name && name[0] == '@')
    {
        return za::String{va("%s/brushes/%s.brushes", com_gamedir, name + 1)}; // (another map's: @<map>[-name])
    }
    return za::String{va("%s/brushes/%s%s%s.brushes", com_gamedir, sv.name, name && name[0] ? "-" : "", name ? name : "")};
}

} // namespace

void allToText(za::String& out)
{
    out.clear();
    out += va("// qvrbrushes 1 map %s bsp %08x\n", sv.name, mapHash());
    za::String one;
    for (const auto& e : registry.entries)
    {
        if (e && !e->hidden) // (a crater's pieces not shown yet: its box is not saved either)
        {
            toText(e->brush, one);
            out += one;
        }
    }
}

int fromAllText(za::StringView text, bool replace, za::String& warning)
{
    warning.clear();
    za::Vector<Brush> list;
    za::String        error;
    if (!parseAll(text, list, error))
    {
        warning = error;
        return 0;
    }
    char             map[64] = "";
    unsigned         hash    = 0;
    const za::String copy{text.data(), text.size()};
    const char*      header = ZA_STRSTR(copy.cStr(), "// qvrbrushes ");
    if (header && sscanf(header, "// qvrbrushes %*d map %63s bsp %x", map, &hash) == 2 &&
        (q_strcasecmp(map, sv.name) || hash != mapHash()))
    {
        warning = va("made for %s (bsp %08x), this is %s (bsp %08x)", map, hash, sv.name, mapHash());
    }
    if (replace)
    {
        for (za::SizeT i = 0; i < registry.entries.size(); i++)
        {
            if (registry.entries[i])
            {
                remove(static_cast<int>(i) + 1);
            }
        }
    }
    int made = 0;
    for (const Brush& b : list)
    {
        made += create(b, b.id) ? 1 : 0;
    }
    return made;
}

const char* saveLines()
{
    SaveState& s = saveState;
    s.lines.clear();
    if (!count())
    {
        return "";
    }
    za::String all;
    allToText(all);
    za::SizeT at = 0;
    while (at < all.size())
    {
        za::SizeT end = at;
        while (end < all.size() && all[end] != '\n')
        {
            end++;
        }
        s.lines += "// qvrb ";
        s.lines += za::StringView{all.data() + at, end - at};
        s.lines += '\n';
        at = end + 1;
    }
    return s.lines.cStr();
}

void readSaveLines(const char* saveText)
{
    SaveState& s = saveState;
    s.pending.clear();
    s.have = false;
    for (const char* p = saveText ? ZA_STRSTR(saveText, "\n// qvrb ") : nullptr; p; p = ZA_STRSTR(p + 1, "\n// qvrb "))
    {
        const char*     line = p + 9;
        const za::SizeT n    = ZA_STRCSPN(line, "\r\n");
        s.pending += za::StringView{line, n};
        s.pending += '\n';
        s.have = true;
    }
}

void restoreAfterLoad()
{
    SaveState& s        = saveState;
    registry.loadedSave = true;
    if (!s.have)
    {
        return;
    }
    s.have = false;
    za::Vector<Brush> list;
    za::String        error;
    if (!parseAll(s.pending, list, error))
    {
        Con_Printf("brush: the saved game's brushes can't be read (%s)\n", error.cStr());
        return;
    }
    const progs::ServerVm vm;
    // geomodcap2: the saved groups' entities let go (the groups are made again from their pieces below; an older
    // save's world pieces' own entities are let go as their pieces are made: placePiece)
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* ed = EDICT_NUM(i);
        if (!ed->free && !ZA_STRCMP(PR_GetString(ed->v.classname), className) &&
            !ZA_STRNCMP(PR_GetString(ed->v.model), groupPrefix, ZA_STRLEN(groupPrefix)) && !ofEntity(i))
        {
            ED_Free(ed);
        }
    }
    const GroupBatch batch;
    registry.undoing = true;
    int made         = 0;
    for (const Brush& b : list)
    {
        // Its entity: the one whose model is its own.
        char name[MAX_QPATH];
        q_snprintf(name, sizeof(name), "%s%d", modelPrefix, b.id);
        int num = 0;
        for (int i = 1; i < qcvm->num_edicts && !num; i++)
        {
            edict_t* ed = EDICT_NUM(i);
            if (!ed->free && !ZA_STRCMP(PR_GetString(ed->v.classname), className) &&
                !ZA_STRCMP(PR_GetString(ed->v.model), name) && !ofEntity(i))
            {
                num = i;
            }
        }
        adoptEdict = num;
        made += create(b, b.id) ? 1 : 0;
    }
    adoptEdict       = 0;
    registry.undoing = false;
    s.pending.clear();
    Con_Printf("brush: %d brushes of the saved game made again\n", made);
}

// ---------------------------------------------------------------------------------------------------------------------
// Textures.

bool usableTexture(const texture_t* t)
{
    if (!t || !t->name[0] || !t->gltexture)
    {
        return false;
    }
    if (t->type != TEXTYPE_DEFAULT && t->type != TEXTYPE_CUTOUT)
    {
        return false; // (sky, liquids)
    }
    if (t->name[0] == '+' && t->name[1] != '0' && t->name[1] != 'a' && t->name[1] != 'A')
    {
        return false; // (an animation's later frames: its first is the one)
    }
    return q_strncasecmp(t->name, "trigger", 7) != 0 && q_strncasecmp(t->name, "clip", 4) != 0 &&
           q_strncasecmp(t->name, "skip", 4) != 0 && q_strncasecmp(t->name, "hint", 4) != 0 &&
           q_strncasecmp(t->name, "notexture", 9) != 0;
}

namespace
{

// The world's usable textures and its default (textureCache), found for the world now (again after a map change).
[[nodiscard]] const TextureCache& textures()
{
    TextureCache&   c = textureCache;
    const qmodel_t* w = sv.worldmodel ? sv.worldmodel : cl.worldmodel;
    if (c.world == w && !c.usable.empty())
    {
        return c;
    }
    c.world = w;
    c.usable.clear();
    c.defaultName[0] = 0;
    if (!w || !w->textures)
    {
        return c;
    }
    for (int i = 0; i < w->numtextures; i++)
    {
        if (usableTexture(w->textures[i]))
        {
            c.usable.pushBack(w->textures[i]);
        }
    }
    // The map's most used plain texture (its walls').
    const texture_t* best = c.usable.empty() ? nullptr : c.usable[0];
    if (w->surfaces)
    {
        za::Vector<int> uses(static_cast<za::SizeT>(w->numtextures), 0);
        for (int i = 0; i < w->numsurfaces; i++)
        {
            const mtexinfo_t* ti = w->surfaces[i].texinfo;
            if (ti && ti->texnum >= 0 && ti->texnum < w->numtextures)
            {
                uses[static_cast<za::SizeT>(ti->texnum)]++;
            }
        }
        int most = 0;
        for (int i = 0; i < w->numtextures; i++)
        {
            const texture_t* t = w->textures[i];
            // (a wall's texture: not a trim strip, a light's or a button's)
            if (usableTexture(t) && t->type == TEXTYPE_DEFAULT && t->name[0] != '+' && t->width >= 32 &&
                t->height >= 32 && uses[static_cast<za::SizeT>(i)] > most)
            {
                most = uses[static_cast<za::SizeT>(i)];
                best = t;
            }
        }
    }
    q_strlcpy(c.defaultName, best ? best->name : "base", sizeof(c.defaultName));
    return c;
}

} // namespace

int textureCount()
{
    return static_cast<int>(textures().usable.size());
}

texture_t* textureAt(int index)
{
    const TextureCache& c = textures();
    return index >= 0 && index < static_cast<int>(c.usable.size()) ? c.usable[static_cast<za::SizeT>(index)] : nullptr;
}

const char* currentTexture()
{
    if (registry.texture[0] && usableTexture(worldTexture(registry.texture)))
    {
        return registry.texture;
    }
    const TextureCache& c = textures();
    return c.defaultName[0] ? c.defaultName : "base";
}

void setCurrentTexture(const char* name)
{
    texture_t* t = worldTexture(name);
    if (usableTexture(t))
    {
        q_strlcpy(registry.texture, t->name, sizeof(registry.texture));
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The models.

bool isRuntime(const qmodel_t* model)
{
    return model && model->name[0] == '*' && isBrushName(model->name);
}

bool isGroup(const qmodel_t* model)
{
    return groupOf(model) != nullptr;
}

za::U32 revision(const qmodel_t* model)
{
    if (!isRuntime(model))
    {
        return 0;
    }
    if (const Group* g = groupOf(model))
    {
        return g->revision;
    }
    const Entry* e = entryOf(idFromName(model->name));
    return e && e->model == model ? e->revision : 0u;
}

namespace
{
// The client's entity drawing brush `e` (its own; a world piece's: its group's, geomodcap2), null: none (not drawn).
[[nodiscard]] const entity_t* clientEntity(const Entry& e)
{
    const Group*    g     = groupAt(e.group);
    const int       num   = g ? g->edict : e.edict;
    const qmodel_t* model = g ? g->model : e.model;
    if ((g && e.hidden) || num <= 0 || num >= cl.num_entities || !model || cl_entities[num].model != model)
    {
        return nullptr;
    }
    return &cl_entities[num];
}

void clearTrace(const glm::vec3& end, trace_t& trace)
{
    ZA_MEMSET(&trace, 0, sizeof(trace));
    trace.fraction = 1.f;
    trace.inopen   = true;
    VectorCopy(end, trace.endpos);
}

// clipBox's against one brush's planes (model space) and its bevels: hulls 1 and 2's before they were pushed out.
// crouchfps: a line (no box: `mins` and `maxs` 0) takes each plane's distance as it is (the box's share of it is 0),
// and the planes are left once the move is known to miss (outside at its start, and in past a plane only after it is
// out past another: nothing a later plane says changes that). A line near a crater met a dozen of its parts' boxes
// and read every plane of each, 250 a line, to find it met one or none.
bool clipConvex(const za::Vector<glm::vec4>& planes,
                const glm::vec3&             start,
                const glm::vec3&             mins,
                const glm::vec3&             maxs,
                const glm::vec3&             end,
                trace_t&                     trace)
{
    clearTrace(end, trace);
    float      enter = -1.f, leave = 1.f;
    int        lead     = -1;
    bool       startOut = false, getOut = false;
    const bool line = mins == glm::vec3{0.f} && maxs == glm::vec3{0.f};
    for (za::SizeT i = 0; i < planes.size(); i++)
    {
        const glm::vec3 n{planes[i]};
        float           dist = planes[i].w;
        if (!line)
        {
            glm::vec3 ofs;
            for (int k = 0; k < 3; k++)
            {
                ofs[k] = n[k] < 0.f ? maxs[k] : mins[k];
            }
            dist = planes[i].w - glm::dot(ofs, n);
        }
        const float d1 = glm::dot(start, n) - dist, d2 = glm::dot(end, n) - dist;
        if (d2 > 0.f)
        {
            getOut = true;
        }
        if (d1 > 0.f)
        {
            startOut = true;
        }
        if (d1 > 0.f && d2 >= d1)
        {
            return true; // (wholly in front of a plane: never in it)
        }
        if (d1 <= 0.f && d2 <= 0.f)
        {
            continue;
        }
        if (d1 > d2)
        {
            const float f = (d1 - distEpsilon) / (d1 - d2);
            if (f > enter)
            {
                enter = f;
                lead  = static_cast<int>(i);
            }
        }
        else
        {
            const float f = (d1 + distEpsilon) / (d1 - d2);
            leave         = za::min(leave, f);
        }
        if (startOut && enter >= leave)
        {
            return true; // (a miss: `enter` only grows from here and `leave` only shrinks)
        }
    }
    if (!startOut)
    {
        trace.startsolid = true;
        trace.allsolid   = !getOut;
        trace.inopen     = !trace.allsolid;
        if (trace.allsolid)
        {
            return true;
        }
        // (starting in it, getting out: Quake's trace from within a solid goes on to the end)
        return true;
    }
    if (enter < leave && enter > -1.f && lead >= 0)
    {
        const float f  = za::max(enter, 0.f);
        trace.fraction = f;
        for (int k = 0; k < 3; k++)
        {
            trace.endpos[k] = start[k] + f * (end[k] - start[k]);
        }
        const glm::vec3 n{planes[static_cast<za::SizeT>(lead)]};
        glm::vec3       ofs;
        for (int k = 0; k < 3; k++)
        {
            ofs[k] = n[k] < 0.f ? maxs[k] : mins[k];
        }
        VectorCopy(n, trace.plane.normal);
        trace.plane.dist = planes[static_cast<za::SizeT>(lead)].w - glm::dot(ofs, n);
    }
    return true;
}
} // namespace

bool clipBox(const qmodel_t*  model,
             const glm::vec3& start,
             const glm::vec3& mins,
             const glm::vec3& maxs,
             const glm::vec3& end,
             trace_t&         trace)
{
    const Group* const g = groupOf(model); // (a group's model is a runtime one: no second look at its name)
    if (!g && !isRuntime(model))
    {
        return false;
    }
    clearTrace(end, trace);
    if (g) // (geomodcap2: its pieces' each, the nearest hit kept)
    {
        // geomoddraw: only the parts whose box the swept box meets (the parts tree: a crater's hundreds of pieces
        // were each clipped by every trace near the cell)
        if (g->partNodes.empty())
        {
            return true;
        }
        const glm::vec3 d = end - start;
        int             stack[64];
        int             top = 0;
        stack[top++]        = 0;
        while (top > 0)
        {
            const Group::PartNode& n = g->partNodes[static_cast<za::SizeT>(stack[--top])];
            // (the node's box grown by the moving box and a unit, against the segment: slabs)
            const glm::vec3 lo = n.lo - maxs - 1.f, hi = n.hi - mins + 1.f;
            float           t0 = 0.f, t1 = 1.f;
            bool            meets = true;
            for (int k = 0; k < 3 && meets; k++)
            {
                if (d[k] > -1e-6f && d[k] < 1e-6f)
                {
                    meets = start[k] >= lo[k] && start[k] <= hi[k];
                    continue;
                }
                float a = (lo[k] - start[k]) / d[k], b = (hi[k] - start[k]) / d[k];
                if (a > b)
                {
                    za::genericSwap(a, b);
                }
                t0    = za::max(t0, a);
                t1    = za::min(t1, b);
                meets = t0 <= t1;
            }
            if (!meets)
            {
                continue;
            }
            if (n.child[0] >= 0 && top + 2 <= 64)
            {
                stack[top++] = n.child[0];
                stack[top++] = n.child[1];
                continue;
            }
            for (int i = n.first; i < n.first + n.count; i++)
            {
                const Entry* e = entryOf(g->partOrder[static_cast<za::SizeT>(i)]);
                if (!e || !e->built || e->built->clipnodes[1].empty())
                {
                    continue;
                }
                trace_t t;
                (void)clipConvex(e->built->clipPlanes, start, mins, maxs, end, t);
                if (t.allsolid)
                {
                    trace = t;
                    return true;
                }
                const bool startsolid = trace.startsolid || t.startsolid;
                if (t.fraction < trace.fraction)
                {
                    trace = t;
                }
                trace.startsolid = startsolid;
            }
        }
        return true;
    }
    const Entry* e = entryOf(idFromName(model->name));
    if (!e || e->model != model || !e->built || e->built->clipnodes[1].empty())
    {
        return true; // (nothing solid)
    }
    return clipConvex(e->built->clipPlanes, start, mins, maxs, end, trace);
}

namespace
{

// The boxes rebakeNear was given in a batch (or a crater's hold), as one.
void flushRebake()
{
    const glm::vec3 lo = registry.rebakeLo, hi = registry.rebakeHi;
    registry.rebakeLo = glm::vec3{1.f};
    registry.rebakeHi = glm::vec3{0.f};
    rebakeNear(nullptr, lo, hi);
}

} // namespace

GroupBatch::GroupBatch()
{
    registry.batch++;
}

GroupBatch::~GroupBatch()
{
    if (--registry.batch == 0)
    {
        if (!registry.rebakeHeld)
        {
            flushRebake();
        }
        syncGroups();
    }
}

void holdRebakes(bool on)
{
    if (registry.rebakeHeld == on)
    {
        return;
    }
    registry.rebakeHeld = on;
    if (!on && registry.batch == 0)
    {
        flushRebake();
    }
}

void forEachGroupModel(za::FunctionRef<void(qmodel_t* model)> f)
{
    for (const auto& g : registry.groups)
    {
        if (g && g->model && g->built && !g->built->surfaces.empty() && g->cmdFirst >= 0)
        {
            f(g->model);
        }
    }
}

za::U32 groupDrawSerial(const qmodel_t* model)
{
    const Group* g = groupOf(model);
    return g ? g->drawSerial : 0u;
}

bool inGroup(int id)
{
    const Entry* e = entryOf(id);
    return e && groupAt(e->group);
}

bool forEachPart(const qmodel_t* model, za::FunctionRef<void(const za::Vector<glm::dvec4>& planes)> f)
{
    const Group* g = groupOf(model);
    if (!g)
    {
        return false;
    }
    for (const int id : g->parts)
    {
        const Entry* e = entryOf(id);
        if (e && e->built && !e->built->clipnodes[0].empty())
        {
            f(e->built->hullPlanes[0]);
        }
    }
    return true;
}

void facesIn(const glm::vec3&                                                                          lo,
             const glm::vec3&                                                                          hi,
             za::FunctionRef<void(const za::Vector<glm::vec3>& poly, const glm::vec3& normal, int id)> f)
{
    za::Vector<glm::vec3> poly;
    for (const auto& ep : registry.entries)
    {
        if (!ep || !ep->built || ep->built->surfaces.empty() || !clientEntity(*ep))
        {
            continue;
        }
        const Built&    b   = *ep->built;
        const entity_t& ent = *clientEntity(*ep);
        if (!ent.model)
        {
            continue;
        }
        const glm::vec3 origin{ent.origin[0], ent.origin[1], ent.origin[2]};
        if (glm::any(glm::lessThan(origin + b.maxs, lo)) || glm::any(glm::greaterThan(origin + b.mins, hi)))
        {
            continue;
        }
        for (const msurface_t& s : b.surfaces)
        {
            const glm::vec3 smin = origin + geom::vec(s.mins);
            const glm::vec3 smax = origin + geom::vec(s.maxs);
            if (glm::any(glm::lessThan(smax, lo)) || glm::any(glm::greaterThan(smin, hi)))
            {
                continue;
            }
            poly.clear();
            for (int i = 0; i < s.numedges; i++)
            {
                const int    se = b.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
                const float* v  = b.vertexes[se >= 0 ? b.edges[static_cast<za::SizeT>(se)].v[0]
                                                     : b.edges[static_cast<za::SizeT>(-se)].v[1]]
                                      .position;
                poly.pushBack(origin + geom::vec(v));
            }
            glm::vec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
            if (s.flags & SURF_PLANEBACK)
            {
                n = -n;
            }
            f(poly, n, ep->brush.id);
        }
    }
}

bool blocks(const glm::vec3& a, const glm::vec3& b, int except, bool worldPieces)
{
    // (worldcells: the brushes in the cells the segment's box meets, not every brush; any thread, the bake's: the
    // index changes only after brushlight::sync)
    bool hit = false;
    cells::forEachIn(cells::brushIndex(),
                     glm::min(a, b),
                     glm::max(a, b),
                     [&](int id)
    {
        if (hit || id > static_cast<int>(registry.entries.size()))
        {
            return;
        }
        const Entry* ep = registry.entries[static_cast<za::SizeT>(id - 1)].get();
        if (!ep || !ep->built || ep->built->surfaces.empty() || ep->brush.id == except ||
            (worldPieces && !geomod::isWorldPiece(ep->brush.group)))
        {
            return;
        }
        const Built&    bt = *ep->built;
        const glm::vec3 pa = a - bt.origin, pb = b - bt.origin;
        if (glm::any(glm::lessThan(glm::max(pa, pb), bt.mins)) || glm::any(glm::greaterThan(glm::min(pa, pb), bt.maxs)))
        {
            return;
        }
        // (the segment against its planes: in front of one all along, out; else the part behind them all)
        float enter = 0.f, leave = 1.f;
        bool  out = false;
        for (const glm::vec4& p : bt.clipPlanes)
        {
            const glm::vec3 n{p};
            const float     d1 = glm::dot(n, pa) - p.w, d2 = glm::dot(n, pb) - p.w;
            if (d1 > 0.f && d2 > 0.f)
            {
                out = true;
                break;
            }
            if (d1 <= 0.f && d2 <= 0.f)
            {
                continue;
            }
            const float f = d1 / (d1 - d2);
            if (d1 > d2)
            {
                enter = za::max(enter, f);
            }
            else
            {
                leave = za::min(leave, f);
            }
            if (enter > leave)
            {
                out = true;
                break;
            }
        }
        hit = hit || !out;
    });
    return hit;
}

bool traceLine(const glm::vec3& start, const glm::vec3& end, glm::vec3& where, glm::vec3& normal, float& fraction)
{
    bool hit = false;
    fraction = 1.f;
    for (const auto& ep : registry.entries)
    {
        if (!ep || !ep->built || ep->built->surfaces.empty() || !clientEntity(*ep))
        {
            continue;
        }
        const entity_t& ent = *clientEntity(*ep);
        if (!ent.model)
        {
            continue;
        }
        const glm::vec3 origin{ent.origin[0], ent.origin[1], ent.origin[2]};
        trace_t         tr;
        if (clipBox(ep->model, start - origin, glm::vec3{0.f}, glm::vec3{0.f}, end - origin, tr) && !tr.startsolid &&
            tr.fraction < fraction)
        {
            fraction = tr.fraction;
            where    = geom::vec(tr.endpos) + origin;
            normal   = geom::vec(tr.plane.normal);
            hit      = true;
        }
    }
    return hit;
}

// ---------------------------------------------------------------------------------------------------------------------
// Hooks.

void reset()
{
    brushlight::sync(); // (the bake on the pool reads the registry)
    aheadWait();        // (carvefast4: ... and a swap's groups being merged there: the staged pieces' models)
    dropLayouts();      // (the layouts on the pool read the map's lights, cleared below)
    registry.staged.clear();
    registry.stagedKeys.clear();
    registry.slotUsed.clear();
    registry.slotFreedAt.clear();
    registry.wantSlots = 0; // (geomodcap: the next map's load starts small again)
    registry.grown     = 0;
    registry.grownMs   = 0.0;
    registry.roomFrame = -1;
    ++slotsEmptied; // (the floods' slots too: vr_geomod_water.cpp)
    // The models keep their names (the next map's load may find them in mod_known): empty until made again.
    for (auto& e : registry.entries)
    {
        if (e && e->model)
        {
            apply(e->model, nullptr, e->brush.id);
        }
        if (e && e->own)
        {
            registry.spareModels.pushBack(ZA_MOVE(e->own)); // (geomodcap2: kept: a pointer to it stays good)
        }
    }
    for (auto& g : registry.groups)
    {
        if (g && g->model)
        {
            apply(g->model, nullptr, 0);
        }
    }
    registry.groups.clear();
    registry.freedRuns.clear();
    registry.batch      = 0;
    registry.brushNames = 0;
    registry.entries.clear();
    cells::clear(cells::brushIndex());
    cells::changedAll();
    registry.undo.clear();
    brushlight::clear();
    registry.sweep      = true;
    registry.loadedSave = false;
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the boxes made in the game, the map's.
mem::Reset serverWorldReset{"brushes", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset};
// ... and with a remote client's (no server here: its replica of the carved world's pieces, vr_geomod_net.cpp).
void resetReplica()
{
    if (!sv.active)
    {
        reset();
    }
}
mem::Reset clientStateReset{"brushes replica", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &resetReplica}; // seat-shared: a registration
} // namespace

void edictFreed(int num)
{
    for (za::SizeT k = 0; k < registry.groups.size(); k++) // (geomodcap2: a group's: made again at the next sync)
    {
        Group* g = registry.groups[k].get();
        if (g && g->edict == num && num > 0)
        {
            g->edict     = 0;
            g->hullDirty = true;
            return;
        }
    }
    const int id = ofEntity(num);
    if (!id)
    {
        return;
    }
    Entry* e = entryOf(id);
    e->edict = 0; // (being freed: not again)
    remove(id);
}

namespace
{

// geomodrelight2: the brushes whose bake came while they were shown, their slot's light written at the fade's next
// step (from what they showed to the bake), at most vr_brush_bake_world_uploads rectangles a frame; the light
// directions written at the first.
void bakeFades()
{
    if (registry.fading.empty())
    {
        return;
    }
    QVR_CARVE_PERF(Lightmap);
    const double fade  = za::max(static_cast<double>(vr_brush_bake_world_fade.value), 0.0);
    const int    steps = za::max(static_cast<int>(vr_brush_bake_world_steps.value), 1);
    int          cap   = za::max(static_cast<int>(vr_brush_bake_world_uploads.value), 1);
    const double until = Sys_DoubleTime() + za::max(static_cast<double>(vr_brush_upload_ms.value), 0.0) * 0.001;
    za::SizeT    keep  = 0;
    for (za::SizeT i = 0; i < registry.fading.size(); i++)
    {
        const int id = registry.fading[i];
        Entry*    e  = entryOf(id);
        if (!e || e->fadeFrom.empty() || e->fadeFrom.size() != e->texels.light.size() || e->dirty || !e->lightReady)
        {
            // (gone, ended, or its slot to be written whole: its light as it is now)
            if (e)
            {
                e->fadeFrom.clear();
            }
            continue;
        }
        registry.fading[keep++] = id;
        const double t          = fade > 0.0 ? za::clamp((realtime - e->fadeStart) / fade, 0.0, 1.0) : 1.0;
        const int    step       = static_cast<int>(t * steps);
        if (step == e->fadeStep || cap <= 0)
        {
            continue;
        }
        cap--;
        e->fadeStep = step;
        // (carvefast3: the part the bake changed only; the directions once a fade; the frame's writes within
        // vr_brush_upload_ms, one at least)
        const unsigned* lux = !e->fadeLuxDone && (step == 0 || step >= steps) ? e->texels.lux.data() : nullptr;
        e->fadeLuxDone      = e->fadeLuxDone || lux != nullptr;
        if (step >= steps)
        {
            R_RuntimeBrushLightmapPart(e->slot,
                                       drawnLight(e->maps, e->texels.light.data(), e->texels.light.size()),
                                       e->fadeLight.rect,
                                       lux,
                                       e->fadeLux.rect);
            e->fadeFrom.clear();
            keep--;
        }
        else
        {
            za::Vector<unsigned>& blend = bakeScratch.blend;
            blend.resize(e->texels.light.size());
            const SlotPart& part = e->fadeLight;
            for (int r = part.rect[1]; r < part.rect[1] + part.rect[3]; r++)
            {
                const za::SizeT at = static_cast<za::SizeT>(r * brushlight::rectWidth + part.rect[0]);
                brushlight::blendTexels(e->fadeFrom.data() + at,
                                        e->texels.light.data() + at,
                                        static_cast<za::SizeT>(part.rect[2]),
                                        static_cast<unsigned>(step * 256 / steps),
                                        blend.data() + at);
            }
            R_RuntimeBrushLightmapPart(e->slot,
                                       part.empty() ? nullptr : drawnLight(e->maps, blend.data(), blend.size()),
                                       part.rect,
                                       lux,
                                       e->fadeLux.rect);
        }
        if (Sys_DoubleTime() >= until)
        {
            cap = 0;
        }
    }
    registry.fading.resize(keep);
}

} // namespace

void frame()
{
    if (registry.sweep && sv.active && sv.state == ss_active)
    {
        registry.sweep = false;
        const progs::ServerVm vm;
        int                   strays = 0;
        progs::forEachEdict(svs.maxclients + 1,
                            [&](edict_t* ed)
        {
            if (!ZA_STRCMP(PR_GetString(ed->v.classname), className) && !ofEntity(NUM_FOR_EDICT(ed)))
            {
                ED_Free(ed);
                strays++;
            }
        });
        if (strays)
        {
            Con_Printf("brush: %d brush entities without their brush left out (a save of a build that didn't keep them)\n",
                       strays);
        }
        // A new map (not a saved game's): its brush file's brushes, if it has one and vr_brush_autoload is on.
        if (!registry.loadedSave && vr_brush_autoload.value != 0.f && files::exists(brushFile("").cStr()))
        {
            za::String text, warning;
            if (files::readText(brushFile("").cStr(), text))
            {
                registry.undoing = true;
                const int made   = fromAllText(text, false, warning);
                registry.undoing = false;
                Con_Printf("brush: %d brushes made from %s%s%s\n",
                           made,
                           brushFile("").cStr(),
                           warning.empty() ? "" : ": ",
                           warning.cStr());
            }
        }
    }
    syncGroups(); // (geomodcap2: a group whose entity something freed: made again)
    // (the client in the game, its light styles come: the flat light and the bake read the world's light with them)
    if (cls.state == ca_dedicated || !cl.worldmodel || cls.signon != SIGNONS)
    {
        return;
    }
    const bool all = registry.uploadAll;
    // (the bake started last frame: stopped while the slots and the queue change; run() goes on)
    // carvefast5: ... within vr_brush_sync_ms. A slice still running then (its worker not scheduled: the worst carve
    // frames were this wait, 3-4 ms on e1m1, 6-14 on vrstart) is left to end by itself and the light's step waits for
    // the next frame: nothing below is due this frame but the slot of a shown brush made or changed (never drawn from
    // an old slot: waited for as before).
    if (!brushlight::trySync())
    {
        bool due = all;
        forEachLive([&](Entry& e) { due = due || (shown(e) && e.uploaded != e.revision); });
        if (!due)
        {
            carveperf::putOff(carveperf::PutOff::Light);
            return;
        }
        brushlight::sync();
    }
    registry.uploadAll = false;
    writeSlots(all, false);
    // geomodcap2: the reserve grown ahead (three quarters of its slots taken), at a frame's start, not in a carve's
    // frame (a slot it needed: its pieces' work and the rebuild in one frame)
    if (reserveHere())
    {
        int used = 0;
        for (const za::U8 u : registry.slotUsed)
        {
            used += u ? 1 : 0;
        }
        const int have = R_RuntimeBrushReserve()->slots;
        if (have > 0 && used * 4 >= have * 3 && have < maxSlots())
        {
            (void)grow();
        }
    }
    bakeFades();
    // The bakes: the brushes a change near them darkened or lit queued again, then a few milliseconds of the work.
    // (geomodrelight: the world's own light round the craters, the bake stopped; geomodrelight2: started after the
    // queueing, whose cancels stop every slice, so its slices run beside the bake's until the next frame's sync)
    if (vr_brush_bake.value == 0.f ||
        (sv.active && sv.worldmodel != cl.worldmodel)) // (a remote client bakes its replica's: vr_geomod_net.cpp)
    {
        worldrelight::frame();
        return;
    }
    QVR_CARVE_PERF(Bake);
    for (auto& e : registry.entries)
    {
        if (e && e->rebake && e->fullBake)
        {
            e->rebake = false; // (light.exe's light kept: the next full bake has the change)
        }
        if (e && e->rebake && e->lightReady && e->built && !e->built->surfaces.empty())
        {
            e->rebake = false;
            e->lightSerial++;
            litFaces(*e, bakeScratch.faces);
            brushlight::queue(e->brush.id, e->lightSerial, bakeScratch.faces, e->maps);
        }
    }
    worldrelight::frame();
    brushlight::run(za::max(static_cast<double>(vr_brush_bake_ms.value), 0.1),
                    [](int id, za::U32 serial, const brushlight::Texels& texels)
    {
        Entry* e = entryOf(id);
        registry.bakeLanded += e && e->lightSerial == serial && e->lightReady ? 1 : 0;
        if (!e || e->lightSerial != serial || !e->lightReady)
        {
            return;
        }
        // carvefast: a rebake that came out as the light the piece has (a carve near it that neither lit nor shaded
        // it: most of the pieces within vr_brush_bake_reach) changes nothing: no fade (8 writes of its lightmap
        // rectangle), no slot written again. (One fading towards these texels goes on.)
        // carvefast3: ... and one that changed it fades in where it changed only (the part of the 64x32 rectangle
        // outside which the old and the new texels are equal: the slot holds those already); a brush with a map of 3+
        // styles is drawn from another layout of its texels (drawnLight): its whole rectangle.
        const za::SizeT slotTexels = static_cast<za::SizeT>(brushlight::rectWidth * brushlight::rectHeight);
        SlotPart        light = wholeSlot, lux = wholeSlot;
        if (e->texels.light.size() == slotTexels && texels.light.size() == slotTexels &&
            e->texels.lux.size() == slotTexels && texels.lux.size() == slotTexels)
        {
            light = differing(e->texels.light.data(), texels.light.data());
            lux   = differing(e->texels.lux.data(), texels.lux.data());
            if (light.empty() && lux.empty())
            {
                e->baked                 = true;
                e->texels.worldReads     = texels.worldReads;
                e->texels.worldStamp     = texels.worldStamp;
                registry.worldLightStale = registry.worldLightStale || worldLightOvertook(*e);
                return;
            }
            if (!light.empty() && brushlight::drawnDiffers(e->maps))
            {
                light = wholeSlot;
            }
        }
        registry.bakeChanged += e->baked ? 1 : 0; // (a baked one's light changed: the check's count)
        // (geomodrelight2: shown and written as it is, it fades from its seed or older bake to this one; else its
        // slot written with it)
        const bool fade = vr_brush_bake_world_fade.value > 0.f && shown(*e) && !e->dirty &&
                          e->uploaded == e->revision && e->slot >= 0 && e->texels.light.size() == texels.light.size();
        if (fade)
        {
            if (e->fadeFrom.empty())
            {
                registry.fading.pushBack(id);
                e->fadeFrom    = ZA_MOVE(e->texels.light);
                e->fadeLight   = light;
                e->fadeLux     = lux;
                e->fadeLuxDone = false;
            }
            else
            {
                if (e->fadeStep >= 0 && e->fadeFrom.size() == e->texels.light.size())
                {
                    // (one under way: from the step it shows)
                    const int steps = za::max(static_cast<int>(vr_brush_bake_world_steps.value), 1);
                    brushlight::blendTexels(e->fadeFrom.data(),
                                            e->texels.light.data(),
                                            e->fadeFrom.size(),
                                            static_cast<unsigned>(za::min(e->fadeStep, steps) * 256 / steps),
                                            e->fadeFrom.data());
                }
                // (the slot differs from the new light where the fade under way wrote, and where this bake changed)
                e->fadeLight.grow(light);
                e->fadeLux.grow(lux);
                e->fadeLuxDone = e->fadeLuxDone && lux.empty(); // (new directions: written again)
            }
            e->fadeStart = realtime;
            e->fadeStep  = -1;
        }
        e->texels                = texels;
        e->baked                 = true;
        e->dirty                 = e->dirty || !fade;
        registry.worldLightStale = registry.worldLightStale || worldLightOvertook(*e);
    });
    // carvefast3: a brush's bake reads the world's light (its fill; a carved world's piece, the surfaces it lies on),
    // and the world's relight after a carve lands later than the bakes the carve queued: the brushes whose bake read a
    // surface relit since are baked again, once the relight has nothing queued (one rebake for a crater's surfaces,
    // not one a surface). Was: 79 of 496 brushes of a sweep of vrstart ended with a light a full rebake changed.
    if ((registry.worldLightStale || registry.worldLightSeen != worldrelight::changes()) && worldrelight::settled())
    {
        registry.worldLightStale = false;
        registry.worldLightSeen  = worldrelight::changes();
        for (auto& e : registry.entries)
        {
            if (e && e->lightReady && !e->fullBake && !e->rebake && worldLightOvertook(*e))
            {
                e->rebake = true;
            }
        }
    }
}


bool rebakeCheck(int& landed, int& changed, za::U32& lightHash)
{
    bool waiting = brushlight::pending() > 0 || !registry.fading.empty() || !worldrelight::idle();
    for (auto& e : registry.entries)
    {
        waiting = waiting || (e && (e->rebake || e->dirty || !e->lightReady));
    }
    if (!waiting && !registry.rebakeCheck)
    {
        registry.rebakeCheck = true;
        registry.bakeLanded = registry.bakeChanged = 0;
        for (auto& e : registry.entries)
        {
            if (e && e->lightReady && !e->fullBake && e->built && !e->built->surfaces.empty())
            {
                e->rebake = true;
            }
        }
        waiting = true;
    }
    if (waiting)
    {
        return false;
    }
    registry.rebakeCheck = false;
    landed               = registry.bakeLanded;
    changed              = registry.bakeChanged;
    lightHash            = 2166136261u; // (every brush's light and light directions, in the ids' order)
    for (auto& e : registry.entries)
    {
        if (e)
        {
            for (const za::Vector<unsigned>* v : {&e->texels.light, &e->texels.lux})
            {
                for (const unsigned t : *v)
                {
                    lightHash = (lightHash ^ t) * 16777619u;
                }
            }
        }
    }
    return true;
}

void registerCommands()
{
    Cmd_AddCommand("vr_brush_box", box_f);
    Cmd_AddCommand("vr_brush_here", here_f);
    Cmd_AddCommand("vr_brush_set", set_f);
    Cmd_AddCommand("vr_brush_move", move_f);
    Cmd_AddCommand("vr_brush_texture", texture_f);
    Cmd_AddCommand("vr_brush_texture_set", textureSet_f);
    Cmd_AddCommand("vr_brush_delete", delete_f);
    Cmd_AddCommand("vr_brush_duplicate", duplicate_f);
    Cmd_AddCommand("vr_brush_list", list_f);
    Cmd_AddCommand("vr_brush_grow", grow_f);
    Cmd_AddCommand("vr_brush_groups", groups_f);
    Cmd_AddCommand("vr_brush_text", text_f);
    Cmd_AddCommand("vr_brush_textures", textures_f);
    registerDiagCommands(); // vr_brush_selftest, vr_brush_trace (vr_brushes_diag.cpp)
    Cmd_AddCommand("vr_brush_spawn", spawn_f);
    Cmd_AddCommand("vr_brush_ent", ent_f);
    Cmd_AddCommand("vr_brush_shape", shape_f);
    Cmd_AddCommand("vr_brush_rotate", rotate_f);
    Cmd_AddCommand("vr_brush_undo", undo_f);
    Cmd_AddCommand("vr_brush_align", align_f);
    Cmd_AddCommand("vr_brush_save", save_f);
    Cmd_AddCommand("vr_brush_load", load_f);
    Cmd_AddCommand("vr_brush_light", light_f);
    Cmd_AddCommand("vr_brush_lights", lights_f);
    Cmd_AddCommand("vr_brush_rebake", rebake_f);
    Cmd_AddCommand("vr_brush_bake_write", bakeWrite_f);
}

void rebakeIn(const glm::vec3& lo, const glm::vec3& hi)
{
    cells::forEachIn(cells::brushIndex(),
                     lo,
                     hi,
                     [&](int id)
    {
        Entry* e = id >= 1 && id <= static_cast<int>(registry.entries.size())
                       ? registry.entries[static_cast<za::SizeT>(id - 1)].get()
                       : nullptr;
        if (e && e->built && !e->built->surfaces.empty())
        {
            const glm::vec3 elo = e->built->origin + e->built->mins, ehi = e->built->origin + e->built->maxs;
            if (glm::all(glm::lessThan(elo, hi)) && glm::all(glm::greaterThan(ehi, lo)))
            {
                e->rebake = true;
            }
        }
    });
}

bool faceLight(int id, int face, double& mean, bool& baked)
{
    const Entry* e = entryOf(id);
    if (!e || !e->built || !e->lightReady ||
        e->texels.light.size() != static_cast<za::SizeT>(brushlight::rectWidth * brushlight::rectHeight))
    {
        return false;
    }
    for (za::SizeT k = 0; k < e->maps.size(); k++)
    {
        if (e->built->surfaceFace[k] != face)
        {
            continue;
        }
        const brushlight::Map& m   = e->maps[k];
        double                 sum = 0.0;
        for (int y = m.y; y < m.y + m.h; y++)
        {
            for (int x = m.x; x < m.x + m.w; x++)
            {
                const unsigned c = e->texels.light[static_cast<za::SizeT>(y * brushlight::rectWidth + x)];
                sum += ((c & 0xff) + ((c >> 8) & 0xff) + ((c >> 16) & 0xff)) / 3.0;
            }
        }
        mean  = sum / za::max(1, m.w * m.h);
        baked = e->baked || e->fullBake;
        return true;
    }
    return false;
}

} // namespace qvr::brushes

// ---------------------------------------------------------------------------------------------------------------------
// The engine's hooks.

extern "C" int VR_RuntimeBrushModel(qmodel_t* mod)
{
    using namespace qvr::brushes;
    if (mod->name[0] == '*' && !ZA_STRNCMP(mod->name, groupPrefix, ZA_STRLEN(groupPrefix)))
    {
        // geomodcap2: a group's (its entity's precache, a saved game's: empty until the group places it)
        Group* g = groupFromName(mod->name);
        apply(mod, g && g->model == mod ? g->built.get() : nullptr, 0);
        if (g && g->model == mod)
        {
            bindGroupDraw(*g);
        }
        return 1;
    }
    const int id = idFromName(mod->name);
    if (mod->name[0] != '*' || id <= 0)
    {
        return 0;
    }
    Entry* e = entryOf(id);
    if (e && e->own)
    {
        apply(mod, nullptr, id); // (geomodcap2: a world piece draws from its own model: this name an older save's)
    }
    else if (e && e->built)
    {
        e->model = mod;
        apply(mod, e->built.get(), id);
        e->dirty    = true;
        e->uploaded = 0;
    }
    else
    {
        apply(mod, nullptr, id); // (a save's brush, or one gone: empty)
    }
    return 1;
}

extern "C" int VR_IsRuntimeBrushModel(const qmodel_t* mod)
{
    return qvr::brushes::isRuntime(mod) || qvr::geomodwater::isFloodModel(mod); // (a flood's surface: vr_geomod_water.cpp)
}

namespace
{
// Whether lo..hi meets a leaf `vis` holds (the world's BSP walked over the box).
[[nodiscard]] bool boxInVis(const mnode_t* node, float* lo, float* hi, const byte* vis)
{
    while (node->contents >= 0)
    {
        const int side = BoxOnPlaneSide(lo, hi, const_cast<mplane_t*>(node->plane));
        if (side == 3 && boxInVis(node->children[0], lo, hi, vis))
        {
            return true;
        }
        node = node->children[side == 1 ? 0 : 1];
    }
    const int leaf = static_cast<int>(reinterpret_cast<const mleaf_t*>(node) - cl.worldmodel->leafs) - 1;
    return leaf >= 0 && (vis[leaf >> 3] & (1 << (leaf & 7))) != 0;
}
} // namespace

extern "C" int VR_GroupDrawSkip(const entity_t* e, int stage)
{
    const int bits = static_cast<int>(qvr::vr_debug_group_draw.value);
    // (questbugs) Under the ES profile the groups stay out of the depth pre-pass: their shading pass writes the same
    // depth (opaque, depth test and writes on), so the image is the same; his destroyed e1m1 on the Quest 3 went from
    // 31.5 to 18.1 ms of GPU a frame (31 -> 53 fps; half the groups left out of both passes cost the same as all:
    // the groups' cost there is the pre-pass's, not their triangles'). 32: in the pre-pass as before (the A/B).
    const bool es = VR_GLESCompat() || VR_Android();
    if ((bits == 0 && !es) || !e || !e->model || !qvr::brushes::isGroup(e->model) || !cl.worldmodel)
    {
        return 0;
    }
    if (stage == 1)
    {
        return (bits & 1) != 0 || (es && (bits & 32) == 0) ? 1 : 0;
    }
    if (stage == 2)
    {
        return (bits & 8) != 0 ? 1 : 0;
    }
    if ((bits & 4) != 0 && ((e - cl_entities) & 1) != 0)
    {
        return 1;
    }
    const byte* vis = R_ViewVis();
    if ((bits & 2) != 0 && vis)
    {
        float lo[3], hi[3];
        for (int i = 0; i < 3; ++i)
        {
            lo[i] = e->origin[i] + e->model->mins[i];
            hi[i] = e->origin[i] + e->model->maxs[i];
        }
        return boxInVis(cl.worldmodel->nodes, lo, hi, vis) ? 0 : 1;
    }
    return 0;
}

extern "C" int VR_RuntimeBrushSlots(void)
{
    // geomodcap: what grow() asked for, else (a map's load) vr_brush_slots_start, or as many as its brushes took before
    // it (a saved game's, made before the client's load), at most the budget's.
    using namespace qvr::brushes;
    if (registry.wantSlots > 0)
    {
        return registry.wantSlots;
    }
    int need = 0;
    for (za::SizeT i = 0; i < registry.slotUsed.size(); i++)
    {
        need = registry.slotUsed[i] ? static_cast<int>(i) + 1 : need;
    }
    // (perfnight_quest: with the destructible world on, vr_brush_slots_start_carving: its first growths out of play)
    const float first = qvr::geomod::enabled() ? qvr::vr_brush_slots_start_carving.value : qvr::vr_brush_slots_start.value;
    const int start = za::max(static_cast<int>(first), (need + 63) / 64 * 64);
    return za::min(start, maxSlots());
}

extern "C" int VR_RuntimeBrushSlotsMax(void)
{
    return qvr::brushes::maxSlots();
}

extern "C" void VR_RuntimeBrushGroupsMoved(void)
{
    // The groups' commands' room made again (a load's, a rebuild's, brushgrow's growth in place): every group's
    // commands written again (not drawn until then: syncGroups), the runs they had forgotten.
    for (auto& g : qvr::brushes::registry.groups)
    {
        if (g)
        {
            g->cmdFirst = -1;
            g->cmdCount = 0;
            g->cmdDirty = true;
            if (g->model)
            {
                for (int i = 0; i <= TEXTYPE_COUNT; i++)
                {
                    g->model->texofs[i] = 0;
                }
            }
        }
    }
    qvr::brushes::registry.freedRuns.clear();
}

extern "C" void VR_RuntimeBrushesUpload(void)
{
    // The map's buffers made again: every brush's slot written again (its model not drawn until then).
    for (auto& e : qvr::brushes::registry.entries)
    {
        if (e && e->model)
        {
            for (int i = 0; i <= TEXTYPE_COUNT; i++)
            {
                e->model->texofs[i] = 0;
            }
        }
    }
    VR_RuntimeBrushGroupsMoved(); // (geomodcap2: the groups' commands written again with them)
    qvr::brushes::registry.uploadAll    = true;
    qvr::brushes::registry.reserveWorld = cl.worldmodel;
    qvr::geomodwater::reupload(); // (the floods' surfaces' slots: vr_geomod_water.cpp)
}

extern "C" const char* VR_SaveBrushLines(void)
{
    return qvr::geomod::saveLines(qvr::brushes::saveLines()); // (and the carved world's boxes after them: vr_geomod.cpp)
}
