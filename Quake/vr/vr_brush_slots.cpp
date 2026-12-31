// Local GPU reserve and draw batches. The simulation owns brush IDs and their logical slots.
#include "vr_brush_view.hpp"
#include "vr_brush_query_internal.hpp"
#include "vr_device.hpp"
#include "vr_api_render.h"
#include "vr_api_runtime.h"
#include "vr_engine_render.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_water.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "cmd.h"
#include "console.h"
#include "host.h"
namespace qvr::brushes
{
using namespace detail;
namespace
{
// A run of the groups' commands let go (taken again slotRest frames later: the frames in flight may draw from it).
struct CmdRun
{
    int first{0}, count{0}, freedAt{0};
};

struct Reserve
{
    za::U32         groupDraws{0};         // the groups' commands written (each its group's drawSerial)
    bool            uploadAll{false};      // the map's buffers made again (R_NewMap): every slot written again
    const qmodel_t* reserveWorld{nullptr}; // the world whose load made the brush buffers' reserve (R_NewMap)
    // geomodcap: the slots the reserve's next build makes (0: a map's load's own), its growths this map and their
    // time.
    int                wantSlots{0};
    int                grown{0};
    double             grownMs{0.0};
    double             grownRebuildMs{0.0}; // perfnight_pc: the last growth's buffers made again, its slots written
    double             grownSlotsMs{0.0};
    za::Vector<CmdRun> freedRuns;
};
mem::Device<Reserve> gpu;
struct BatchScratch
{
    za::Vector<CmdRun>                 runs;
    za::Vector<bmodel_draw_indirect_t> commands;
    za::Vector<texture_t*>             textures;
    auto                               members()
    {
        return mem::list(runs, commands, textures);
    }
};
mem::Scratch<BatchScratch> batchScratch{"brush draw batches"};
// The groups' commands (the reserve's: twice the slots' room, a group's run taken anew at each change).
[[nodiscard]] int groupCmdRoom()
{
    return R_RuntimeBrushReserve()->slots * QVR_BRUSH_SLOT_CMDS * 2;
}

void freeRun(Group& g)
{
    if (g.cmdFirst >= 0)
    {
        gpu.freedRuns.pushBack(CmdRun{g.cmdFirst, g.cmdCount, host_framecount});
    }
    g.cmdFirst = -1;
    g.cmdCount = 0;
}

// A run of `n` commands free (not a group's, nor let go under slotRest frames ago): the first that fits, -1: none.
[[nodiscard]] int takeRun(int n)
{
    auto& taken = batchScratch.runs;
    taken.clear();
    for (za::SizeT i = 0; i < gpu.freedRuns.size();)
    {
        if (host_framecount - gpu.freedRuns[i].freedAt >= slotRest)
        {
            gpu.freedRuns[i] = gpu.freedRuns.back();
            gpu.freedRuns.popBack();
            continue;
        }
        taken.pushBack(gpu.freedRuns[i]);
        i++;
    }
    for (const auto& g : liveBrushes.groups)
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
    auto& cmds = batchScratch.commands;
    cmds.clear();
    auto& textures = batchScratch.textures;
    textures.clear();
    int texofs[TEXTYPE_COUNT + 1]{};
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
    g.drawSerial = ++gpu.groupDraws;
    if (n > 0)
    {
        R_RuntimeGroupCommands(first, cmds.data(), n);
        g.cmdFirst = first;
        g.cmdCount = n;
    }
    g.cmdTextures.swap(textures);
    for (int i = 0; i <= TEXTYPE_COUNT; i++)
    {
        g.texofs[i] = g.cmdFirst >= 0 ? texofs[i] : 0;
    }
    bindGroupDraw(g);
}

[[nodiscard]] bool reserveHere()
{
    const auto* map = brushview::drawMap();
    return map && gpu.reserveWorld == map && currentDrawMap(map);
}

int maxSlots()
{
    const auto* map = brushview::loadingMap();
    return R_RuntimeBrushSlotsFor(slotBudget(map && map->luxdata));
}
int available()
{
    return reserveHere() ? R_RuntimeBrushReserve()->slots : -1;
}
void submitGroups(bool readyOnly = false)
{
    // Write dirty groups in the same frame as the corresponding slots.
    if (!prepareGroups() || !reserveHere())
        return;
    // A cut usually installs staged pieces whose slots are already written. A stale swap or an
    // unrelated edit may still need uploads. Keep the old commands in that case until writeSlots.
    if (readyOnly)
    {
        if (gpu.uploadAll)
        {
            return;
        }
        for (const auto& g : liveBrushes.groups)
        {
            if (g && g->cmdDirty)
            {
                for (const int id : g->parts)
                {
                    const Entry* e = entryOf(id);
                    if (!e || e->slot < 0 || e->uploaded != e->revision)
                    {
                        return;
                    }
                }
            }
        }
    }
    for (auto& g : liveBrushes.groups)
    {
        if (g && g->cmdDirty)
        {
            writeGroupCommands(*g);
        }
    }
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
    syncLighting(); // (the bake on the pool reads the slots)
    const double t1   = Sys_DoubleTime();
    gpu.wantSlots     = want;
    const bool   kept = R_RuntimeBrushRebuild() != 0;
    const double t2   = Sys_DoubleTime();
    if (kept) // brushgrow: grown in place, the slots as they were: the groups' commands written again now
    {
        submitGroups();
    }
    else // Every brush written into its slot again now (not drawn until then: no frame without them).
    {
        gpu.uploadAll = false;
        rewriteSlots();
    }
    const double ms = (Sys_DoubleTime() - t0) * 1000.0;
    gpu.grown++;
    gpu.grownMs += ms;
    gpu.grownRebuildMs = (t2 - t1) * 1000.0;
    gpu.grownSlotsMs   = ms - (t2 - t0) * 1000.0;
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
               gpu.grownRebuildMs + gpu.grownSlotsMs,
               gpu.grownRebuildMs,
               gpu.grownSlotsMs,
               static_cast<double>(R_LightmapVScale()));
}


void stats(ReserveStats& out)
{
    const auto* map   = brushview::loadingMap();
    out.slotBytes     = slotBytes(map && map->luxdata);
    out.slots         = za::max(available(), 0);
    out.lightmapBytes = R_LightmapBytes();
    out.grown         = gpu.grown;
    out.grownMs       = gpu.grownMs;
    out.rebuildMs     = gpu.grownRebuildMs;
    out.slotsMs       = gpu.grownSlotsMs;
}
} // namespace
namespace detail
{
void uploadGroups()
{
    submitGroups();
}
bool beginUpload()
{
    return gpu.uploadAll;
}
void resetSlots()
{
    gpu.freedRuns.clear();
    gpu.wantSlots = 0;
    gpu.grown     = 0;
    gpu.grownMs = gpu.grownRebuildMs = gpu.grownSlotsMs = 0.;
}
void finishUpload()
{
    gpu.uploadAll = false;
    // geomodcap2: the reserve grown ahead (three quarters of its slots taken), at a frame's start, not in a carve's
    // frame (a slot it needed: its pieces' work and the rebuild in one frame)
    if (reserveHere())
    {
        const int have = R_RuntimeBrushReserve()->slots;
        if (have > 0 && occupiedSlots() * 4 >= have * 3 && have < maxSlots())
        {
            (void)grow();
        }
    }
}
} // namespace detail

} // namespace qvr::brushes
namespace qvr::brushview
{
Slots registerSlots()
{
    using namespace brushes;
    Cmd_AddCommand("vr_brush_grow", grow_f);
    Cmd_AddCommand("vr_lightmap_check", R_LightmapCheck_f);
    Cmd_AddCommand("vr_brush_regions", R_WorldIndexRegions_f);
    return {maxSlots, available, grow, stats, bindGroupDraw, freeRun, [] { submitGroups(true); }};
}
} // namespace qvr::brushview
extern "C" int VR_RuntimeBrushSlots(void)
{
    // geomodcap: what grow() asked for, else (a map's load) vr_brush_slots_start, or as many as its brushes took before
    // it (a saved game's, made before the client's load), at most the budget's.
    using namespace qvr::brushes;
    if (gpu.wantSlots > 0)
    {
        return gpu.wantSlots;
    }
    const int need = slotsNeeded();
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
    for (auto& g : qvr::brushes::liveBrushes.groups)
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
    qvr::brushes::gpu.freedRuns.clear();
}

extern "C" void VR_RuntimeBrushesUpload(void)
{
    // The map's buffers made again: every brush's slot written again (its model not drawn until then).
    for (auto& e : qvr::brushes::liveBrushes.entries)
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
    qvr::brushes::gpu.uploadAll    = true;
    qvr::brushes::gpu.reserveWorld = qvr::brushview::loadingMap();
    qvr::geomodwater::reupload(); // (the floods' surfaces' slots: vr_geomod_water.cpp)
}
