#pragma once
// Live entries are shared by the registry writer, collision readers and the local renderer.
#include "vr_brush_draw.h"
#include "vr_brushes_internal.hpp"
#include "vr_brushlight.hpp"
#include "vr_mem.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

namespace qvr::brushes::detail
{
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

struct LayoutInput
{
    const qmodel_t*         world{};
    brushlight::StyleLevels styles{};
    double                  shade{}, bedrock{}, luxel{};
    unsigned                worldChanges{}, layoutGeneration{};
    bool                    decals{};
};
struct LaidLight
{
    struct Surface
    {
        glm::vec3 centre;
        int       world;
    };
    za::Vector<Surface>          draw;
    za::Vector<brushlight::Face> faces;
    za::Vector<brushlight::Map>  maps;
    brushlight::Texels           texels;
};

struct Entry
{
    Brush                brush;
    int                  edict{0};
    qmodel_t*            model{nullptr};
    za::UniquePtr<Built> built;
    za::UniquePtr<Built> retired; // the one before (a pointer into it kept a frame somewhere is still good)
    za::U32              revision{0};
    bool                 dirty{false}; // its slot to write (upload)
    void                 requestUpload();
    void                 requestRebake();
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
    int        slot{-1};
    za::U32    uploaded{0};
    za::U32    layKey{0};
    bool       staged{false};
    LaidLight* stagedLight{}; // borrowed from the swap until install or swapDrop
    // geomodcap2: a world piece's (geomod's world, bedrock and core pieces: groupable) own model (no precached name, no
    // entity: built in world space), drawn and collided through its group's (Group), its index there (-1: none); its
    // slot's draw commands as written (copied into its group's).
    za::UniquePtr<qmodel_t>                    own;
    int                                        group{-1};
    za::SmallVector<bmodel_draw_indirect_t, 4> cmds;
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

// A single set of live entries for a hosted map or its remote replica.
// The writer joins readers before applying an edit or freeing models on reset.
struct LiveBrushes
{
    // Set on every request. Only the matching full pass can clear one, retaining it for deferred work.
    bool                             uploadsPending{false}, rebakesPending{false};
    za::Vector<za::UniquePtr<Entry>> entries;
    za::Vector<za::UniquePtr<Group>> groups;
    za::Vector<za::UniquePtr<Entry>> staged;            // hidden until the writer commits a swap
    za::U32                          revisions{0};      // the models made (each its own revision)
    za::U32                          worldRevisions{0}; // skylight3: ... those of the world's pieces and their groups
};
extern mem::Cache<LiveBrushes> liveBrushes;

inline void Entry::requestUpload()
{
    dirty                      = true;
    liveBrushes.uploadsPending = true;
}

inline void Entry::requestRebake()
{
    rebake                     = true;
    liveBrushes.rebakesPending = true;
}

[[nodiscard]] inline Entry* entryOf(int id)
{
    if (id <= 0 || id > static_cast<int>(liveBrushes.entries.size()))
    {
        return nullptr;
    }
    return liveBrushes.entries[static_cast<za::SizeT>(id - 1)].get();
}

[[nodiscard]] inline Group* groupAt(int k)
{
    return k >= 0 && k < static_cast<int>(liveBrushes.groups.size())
               ? liveBrushes.groups[static_cast<za::SizeT>(k)].get()
               : nullptr;
}

[[nodiscard]] Group* groupFromName(const char* name);
[[nodiscard]] Group* groupOf(const qmodel_t* model);
} // namespace qvr::brushes::detail
