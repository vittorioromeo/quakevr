// vr_worldarrays.cpp -- the world's textures in texture arrays (QUEST_OPTIMISATIONS.md, C2f): the Quest, -vkmobile.
//
// With a texture's number in its call's record the world draws a command a texture (r_world.c). Here the map's textures go
// into arrays at its load: one set of four arrays (the texture, its fullbright, normal and specular maps) for the textures
// alike in size, mip levels and formats, a texture a layer, the same layer in all four. A map shared by the set's textures
// (the black of no fullbright, the flat normal, the white of no specular map: tiny, or used by more than one texture) is a
// one-layer array (the shader's layer clamps to it). The opaque world then draws the calls of a set as one draw with its
// programs' array twins (WORLD_ARRAYS; iw/r_world_arrays.c): their indices one after another (arrays_merge.comp), each
// vertex's call from its command (r_brush.c's vertex commands).
// geomodbatch: the carved world's pieces (the runtime brushes' slot and group commands, vertex commands written with
// their slots: r_brush_runtime.c) merge the same way, and the carving's built-in rock and concrete (their cut faces)
// are in the arrays beside the map's own textures (made again when one is made after them).
//
// The arrays are copies (every mip level, external packs' sizes and formats, the normal and specular maps as made); a call
// whose maps are not those copied (a setting changed them, a texture reloaded) draws by itself, and the arrays are made again
// at the next view. They are read with the sampler of the texture they stand for. vr_world_texarrays: 0 off, 1 (default)
// where the vertex commands are made (R_WorldInArrays). vr_world_texarrays_report: the sets and the last frame's draws.

#include "vr_worldarrays.hpp"
#include "vr_geomod.hpp"
#include "vr_ladder_material.hpp"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "tunables/vr_tunables_misc_w.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "vr_api_render.h"
#include "vr_brush_draw.h"
#include "vk/qvk.h"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"

extern "C" void R_BModelCallTextures(texture_t* t, gltexture_t* out[4]); // r_world.c: a call's four maps

namespace qvr::worldarrays
{
namespace
{

constexpr int     kSlots      = 4;              // the texture, its fullbright, its normal map, its specular map
constexpr int     kMaxLayers  = 256;            // the least that a device has
constexpr int     kTinyTexels = 64;             // a map this small (the defaults) is shared: one layer
constexpr qvk_tex kPlace      = (1u << 20) - 1; // a qvk_tex: its place in the texture table, its sampler above it

// A map as its image is: its size, mip levels and format
struct MapInfo
{
    int        w = 0, h = 0, levels = 0;
    qvk_format format = QVK_FMT_NONE;
};

// A set's slot: one layer of a shared map, or a layer each of maps alike
struct Slot
{
    gltexture_t* shared = nullptr; // non-null: that map, one layer
    MapInfo      info;
    qvk_image    array{};
    qvk_tex      place = 0; // the array's in the table
};

struct Set
{
    Slot                         slots[kSlots];
    za::Vector<const texture_t*> members; // its layers, in order
};

// A world texture's place: its set and layer, and the maps copied there (checked at each call)
struct Entry
{
    int          set = -1, layer = 0;
    gltexture_t* maps[kSlots]   = {};
    qvk_image    images[kSlots] = {};
};

struct WorldarraysState
{
    za::Vector<Set>                                       sets;
    ankerl::unordered_dense::map<const texture_t*, Entry> entries;
    bool     wanted     = false; // a new map's arrays to make (VR_WorldArraysBegin)
    bool     stale      = false; // a call's maps were not those copied: made again
    int      rebuilds   = 0;     // since the map's load (more than kMaxRebuilds: left to a draw a texture)
    int      builtFrame = -1;    // the frame they were last made in (once a frame at most)
    double   megabytes  = 0.0;
    int      textures = 0, skipped = 0;
    int      rocks   = 0; // geomodbatch: the carving's built-ins made when the arrays were (one made later: made again)
    unsigned ladders = 0; // the material variants resident at the last build
    // the last frame's draws (vr_world_texarrays_report)
    int statFrame = -1;
    // draws of many calls, calls in them, calls drawn alone in an array twin, calls of textures that are in no array
    int merged[4] = {}, lastMerged[4] = {};
};
WorldarraysState st;
constexpr int    kMaxRebuilds = 16;

bool wantedHere()
{
    if (!R_WorldInArrays() || !gl_bmodel_vertcmd_buffer.id)
    {
        return false;
    }
    if ((static_cast<int>(vr_debug_group_draw.value) & 16) != 0)
    {
        return false; // (questbugs: the arrays off on a release build, whose tunables are frozen)
    }
    return vr_world_texarrays.value > 0.f;
}

MapInfo query(const gltexture_t* glt)
{
    MapInfo m;
    if (!glt || (glt->flags & (TEXPREF_CUBEMAP | TEXPREF_ARRAY)) || !glt->image.id)
    {
        return m;
    }
    const qvk_image_desc& d = *qvk_image_info(glt->image);
    m.w                     = d.width;
    m.h                     = d.height;
    m.levels                = d.levels > 1 ? d.levels : 1;
    m.format                = d.format;
    return m;
}

bool sameInfo(const MapInfo& a, const MapInfo& b)
{
    return a.w == b.w && a.h == b.h && a.levels == b.levels && a.format == b.format;
}

void clearArrays()
{
    for (Set& s : st.sets)
    {
        for (Slot& slot : s.slots)
        {
            qvk_image_destroy(&slot.array);
        }
    }
    st.sets.clear();
    st.entries.clear();
    st.megabytes = 0.0;
    st.textures = st.skipped = 0;
    // Once disabled there are no array draws to roll over the counters.
    st.statFrame = -1;
    ZA_MEMSET(st.lastMerged, 0, sizeof(st.lastMerged));
    ZA_MEMSET(st.merged, 0, sizeof(st.merged));
}

double bytesOf(const MapInfo& m, int layers)
{
    double texels = 0.0;
    for (int l = 0; l < m.levels; l++)
    {
        texels += static_cast<double>((m.w >> l) > 0 ? m.w >> l : 1) * ((m.h >> l) > 0 ? m.h >> l : 1);
    }
    return texels * layers * 4.0;
}

// A map's every level copied into `slot`'s layer `layer`
void copyLayer(const Slot& slot, const qvk_image from, const int layer)
{
    qvk_cmd* const c = qvk_stream_cmd(QVK_BEFORE);
    for (int l = 0; l < slot.info.levels; l++)
    {
        const int lw = (slot.info.w >> l) > 0 ? slot.info.w >> l : 1;
        const int lh = (slot.info.h >> l) > 0 ? slot.info.h >> l : 1;
        qvk_copy(c, slot.array, l, layer, 0, 0, from, l, 0, qvk_rect{0, 0, lw, lh});
    }
}

// Every world texture drawn by the array twins (not the sky, not the liquids), its maps as R_AddBModelCall picks them
void build()
{
    clearArrays();
    qmodel_t* world = cl.worldmodel;
    if (!world || !world->textures)
    {
        return;
    }

    struct Candidate
    {
        const texture_t* t;
        gltexture_t*     maps[kSlots];
        MapInfo          info[kSlots];
    };
    za::Vector<Candidate>                                 cands;
    ankerl::unordered_dense::map<const gltexture_t*, int> uses[kSlots];
    // geomodbatch: the carving's built-in rock and concrete after the map's own (the pieces' cut faces: vr_geomod_rock.cpp)
    texture_t* rocks[qvr::geomod::builtinTextureMax] = {};
    st.rocks                                         = geomod::madeRockTextures(rocks);
    // A runtime ladder can have a separate command per rung. Use its already
    // resident material in the merge, without loading assets on other maps.
    texture_t* ladder[2]  = {};
    int        numLadders = 0;
    st.ladders            = 0;
    for (int k = 0; k < 2; k++)
    {
        const bool metal = k != 0;
        if (const auto* image = TexMgr_FindTexture(nullptr, ladders::textureKey(metal)))
        {
            auto* t = ladders::material(ladders::textureName(metal));
            if (t && t->gltexture == image)
            {
                ladder[numLadders++] = t;
                st.ladders |= 1u << k;
            }
        }
    }
    const int firstLadder = world->numtextures + st.rocks;
    for (int i = 0; i < firstLadder + numLadders; i++)
    {
        texture_t* t = i < world->numtextures ? world->textures[i]
                       : i < firstLadder      ? rocks[i - world->numtextures]
                                              : ladder[i - firstLadder];
        if (!t || !t->gltexture || t->type == TEXTYPE_SKY || TEXTYPE_ISLIQUID(t->type))
        {
            continue;
        }
        Candidate c{};
        c.t = t;
        R_BModelCallTextures(t, c.maps);
        bool ok = true;
        for (int k = 0; k < kSlots && ok; k++)
        {
            c.info[k] = query(c.maps[k]);
            ok        = c.info[k].levels > 0;
        }
        if (!ok)
        {
            st.skipped++;
            continue;
        }
        for (int k = 0; k < kSlots; k++)
        {
            uses[k][c.maps[k]]++;
        }
        cands.pushBack(c);
    }

    for (const Candidate& c : cands)
    {
        // its slots' kinds: shared (one layer), or a layer of maps alike
        Slot want[kSlots];
        for (int k = 0; k < kSlots; k++)
        {
            const bool shared = uses[k][c.maps[k]] > 1 || c.info[k].w * c.info[k].h <= kTinyTexels;
            want[k].shared    = shared ? c.maps[k] : nullptr;
            want[k].info      = c.info[k];
        }
        if (want[0].shared) // the texture itself shared (two names, one image): a draw of its own
        {
            st.skipped++;
            continue;
        }
        int found = -1;
        for (za::SizeT si = 0; si < st.sets.size() && found < 0; si++)
        {
            const Set& s    = st.sets[si];
            bool       same = static_cast<int>(s.members.size()) < kMaxLayers;
            for (int k = 0; k < kSlots && same; k++)
            {
                same = s.slots[k].shared == want[k].shared && sameInfo(s.slots[k].info, want[k].info);
            }
            if (same)
            {
                found = static_cast<int>(si);
            }
        }
        if (found < 0)
        {
            Set s;
            for (int k = 0; k < kSlots; k++)
            {
                s.slots[k].shared = want[k].shared;
                s.slots[k].info   = want[k].info;
            }
            st.sets.pushBack(s);
            found = static_cast<int>(st.sets.size()) - 1;
        }
        Set&  s = st.sets[static_cast<za::SizeT>(found)];
        Entry e;
        e.set   = found;
        e.layer = static_cast<int>(s.members.size());
        for (int k = 0; k < kSlots; k++)
        {
            e.maps[k]   = c.maps[k];
            e.images[k] = c.maps[k]->image;
        }
        s.members.pushBack(c.t);
        st.entries[c.t] = e;
    }

    // the arrays, then every layer's levels copied
    for (Set& s : st.sets)
    {
        for (int k = 0; k < kSlots; k++)
        {
            Slot&          slot   = s.slots[k];
            const int      layers = slot.shared ? 1 : static_cast<int>(s.members.size());
            qvk_image_desc d{};
            d.name     = "world textures' array";
            d.format   = slot.info.format;
            d.kind     = QVK_2D_ARRAY;
            d.width    = slot.info.w;
            d.height   = slot.info.h;
            d.layers   = layers;
            d.levels   = slot.info.levels;
            slot.array = qvk_image_create(&d);
            if (!slot.array.id)
            {
                Con_Printf("world arrays: no room for them: the world draws a texture at a time\n");
                clearArrays();
                st.rebuilds = kMaxRebuilds + 1; // (not again this map)
                return;
            }
            slot.place = qvk_sample(slot.array, QVK_NEAREST) & kPlace;
            for (int layer = 0; layer < layers; layer++)
            {
                const gltexture_t* src = slot.shared ? slot.shared
                                                     : st.entries[s.members[static_cast<za::SizeT>(layer)]].maps[k];
                copyLayer(slot, src->image, layer);
            }
            st.megabytes += bytesOf(slot.info, layers) / (1024.0 * 1024.0);
        }
        st.textures += static_cast<int>(s.members.size());
    }
}

void reportCmd()
{
    Con_Printf("vr_world_texarrays: %s (%d)%s\n",
               wantedHere() ? "on" : "off",
               static_cast<int>(vr_world_texarrays.value),
               R_WorldInArrays() ? "" : ", a texture's number in its call (not used)");
    Con_Printf("world arrays: %d sets, %d textures, %d left out, %.1f MB, %d rebuilds\n",
               static_cast<int>(st.sets.size()),
               st.textures,
               st.skipped,
               st.megabytes,
               st.rebuilds);
    Con_Printf("world arrays last frame: %d draws of many, %d calls in them, %d alone, %d on the bound path\n",
               st.lastMerged[0],
               st.lastMerged[1],
               st.lastMerged[2],
               st.lastMerged[3]);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_world_texarrays_report", reportCmd);
}

} // namespace qvr::worldarrays

using namespace qvr::worldarrays;

// GL_BuildBModelMarkBuffers: a map's buffers made: its arrays at the next view
extern "C" void VR_WorldArraysNewMap(void)
{
    st.wanted     = true;
    st.stale      = false;
    st.rebuilds   = 0;
    st.builtFrame = -1; // (R_NewMap starts r_framecount again: the last map's frame numbers would skip this one's)
    st.statFrame  = -1;
}

// GL_DeleteBModelBuffers
extern "C" void VR_WorldArraysClear(void)
{
    clearArrays();
    st.wanted = false;
}

// textweaks -- TexMgr_RebakeTweak: `glt`'s texels were changed in place (the same image): its layers copied again.
// One made new instead has another image: its calls find the arrays stale (VR_WorldArraysLookup).
extern "C" void VR_WorldArraysTexture(const gltexture_t* glt)
{
    for (const auto& [t, e] : st.entries)
    {
        for (int k = 0; k < kSlots; k++)
        {
            if (e.maps[k] != glt || e.images[k].id != glt->image.id)
            {
                continue;
            }
            const Slot& slot = st.sets[static_cast<za::SizeT>(e.set)].slots[k];
            copyLayer(slot, glt->image, slot.shared ? 0 : e.layer);
        }
    }
}

// R_World_Gather: the arrays made, or made again, when wanted; nonzero: in use
extern "C" int VR_WorldArraysBegin(void)
{
    if (!wantedHere())
    {
        if (!st.sets.empty())
        {
            clearArrays();
            st.wanted = true; // (made when turned on again)
        }
        return 0;
    }
    if ((st.wanted || st.stale) && st.builtFrame != r_framecount && st.rebuilds <= kMaxRebuilds)
    {
        st.rebuilds += st.wanted ? 0 : 1;
        st.wanted = st.stale = false;
        st.builtFrame        = r_framecount;
        build();
    }
    return !st.sets.empty();
}

// R_BModelCallCache: texture t's four arrays (0: in none, a draw of its own) and its layer, `maps` the call's four
extern "C" int VR_WorldArraysLookup(const texture_t* t, gltexture_t* const maps[4], int* layer, qvk_tex arrays[4])
{
    if (!t || st.sets.empty())
    {
        return 0;
    }
    const auto it = st.entries.find(t);
    if (it == st.entries.end())
    {
        texture_t* rocks[qvr::geomod::builtinTextureMax] = {};
        // The editor can add a ladder after the level has finished loading.
        if (t->name[0] == 'q' && st.ladders != 3u)
        {
            for (int k = 0; k < 2; k++)
            {
                if (!(st.ladders & (1u << k)) && !q_strcasecmp(t->name, qvr::ladders::textureName(k != 0)))
                {
                    st.stale = true;
                }
            }
        }
        if (qvr::geomod::madeRockTextures(rocks) > st.rocks) // geomodbatch: a built-in made since (carving turned on later)
        {
            st.stale = true;
        }
        return 0;
    }
    const Entry& e = it->second;
    for (int k = 0; k < kSlots; k++)
    {
        if (e.maps[k] != maps[k] || e.images[k].id != maps[k]->image.id)
        {
            st.stale = true;
            return 0;
        }
        arrays[k] = st.sets[static_cast<za::SizeT>(e.set)].slots[k].place | (maps[k]->texnum & ~kPlace); // its own sampler
    }
    *layer = e.layer;
    return 1;
}

// R_DrawBatchArrays: a batch's draws (vr_world_texarrays_report)
extern "C" void VR_WorldArraysCount(int manyDraws, int callsInMany, int alone, int bound)
{
    if (st.statFrame != r_framecount)
    {
        ZA_MEMCPY(st.lastMerged, st.merged, sizeof(st.merged));
        ZA_MEMSET(st.merged, 0, sizeof(st.merged));
        st.statFrame = r_framecount;
    }
    st.merged[0] += manyDraws;
    st.merged[1] += callsInMany;
    st.merged[2] += alone;
    st.merged[3] += bound;
}
