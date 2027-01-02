// Local brush uploads, including layout jobs, baked light transitions and draw diagnostics.
#include "vr_brush_view.hpp"
#include "vr_brush_query_internal.hpp"
#include "vr_brushbake.hpp"
#include "vr_worldrelight.hpp"
#include "vr_carveperf.hpp"
#include "vr_carve_budget.hpp"
#include "vr_geomod.hpp"
#include "vr_permdecals.hpp"
#include "vr_jobs.hpp"
#include "vr_geom.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_api_runtime.h"
#include "vr_api_render.h"
#include "vr_engine_render.hpp"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Round.hpp"
#include <glm/geometric.hpp>
#include <glm/common.hpp>
namespace qvr::brushes
{
using namespace detail;
namespace
{
struct Lighting
{
    // carvefast3: vr_brush_rebake check's (every brush baked again): the bakes landed, those that changed their
    // brush's light, the check under way
    int bakeLanded{0}, bakeChanged{0};
    // carvefast3: worldrelight::changes() as the brushes' bakes were last held against it, and a bake landed that a
    // surface's relight has overtaken (frame: the brushes whose bake read a surface relit since, baked again)
    za::U32         worldLightSeen{0};
    bool            worldLightStale{false};
    bool            rebakeCheck{false};
    za::Vector<int> fading; // geomodrelight2: the brushes whose bake is fading in (bakeFades)
};
mem::Cache<Lighting> lighting{"brush lighting", mem::Never};

// ... the smallest part outside which rectangles `a` and `b` are equal (empty: equal all over).
[[nodiscard]] SlotPart differing(const unsigned* a, const unsigned* b, int h)
{
    const int w  = brushlight::rectWidth;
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

// Main-thread buffers for uploading lightmaps and fading between bakes.
struct BakeScratch
{
    za::Vector<unsigned> blend; // a fade's step (bakeFades)
    za::Vector<unsigned> drawn; // a slot's light in the shader's layout (drawnLight)
};
mem::Scratch<BakeScratch> bakeScratch{"brush bakes"};

// lmcolour: an entry's light texels (its maps' layout, as the bake writes them) as its slot is written: a map of 3 or
// 4 styles in the shader's (brushlight::drawnTexels); `light` itself when every map reads as written.
[[nodiscard]] const unsigned* drawnLight(const za::Vector<brushlight::Map>& maps, const unsigned* light, za::SizeT n)
{
    if (!light || !brushlight::drawnDiffers(maps))
    {
        return light;
    }
    za::Vector<unsigned>& d = bakeScratch.drawn;
    d.resize(n);
    brushlight::drawnTexels(maps, light, d.data(), n);
    return d.data();
}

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

// ---------------------------------------------------------------------------------------------------------------------
// The slots: each brush's vertices, indices, draw commands and lightmap texels in the brush buffers' reserve.

// A brush's faces as its light sees them (world space): each surface's plane, polygon and texture axes, in the
// surfaces' order (the model's: the faces with area).
[[nodiscard]] const float* corner(const Built& b, const msurface_t& s, int i)
{
    return b.corner(static_cast<za::SizeT>(s.firstedge + i));
}

[[nodiscard]] glm::vec3 centreOf(const Built& b, const msurface_t& s)
{
    glm::vec3 centre{0.f};
    for (int i = 0; i < s.numedges; ++i)
        centre += geom::vec(corner(b, s, i)) / static_cast<float>(s.numedges);
    return centre;
}

[[nodiscard]] glm::vec3 outward(const msurface_t& s)
{
    return geom::vec(s.plane->normal) * ((s.flags & SURF_PLANEBACK) ? -1.f : 1.f);
}

void litFaces(const Brush& brush, const Built& b, za::Vector<brushlight::Face>& out)
{
    out.clear();
    out.reserve(b.surfaces.size());
    for (za::SizeT k = 0; k < b.surfaces.size(); k++)
    {
        const msurface_t& s = b.surfaces[k];
        const Face&       f = brush.faces[static_cast<za::SizeT>(b.surfaceFace[k])];
        brushlight::Face  lf;
        lf.normal = f.normal;
        lf.dist   = f.dist;
        for (int i = 0; i < s.numedges; i++)
        {
            const float* v = corner(b, s, i);
            lf.poly.pushBack(glm::dvec3{v[0], v[1], v[2]} + glm::dvec3{b.origin});
        }
        lf.s = glm::dvec4{f.uAxis / (f.scaleU != 0.0 ? f.scaleU : 1.0), f.uOffset};
        lf.t = glm::dvec4{f.vAxis / (f.scaleV != 0.0 ? f.scaleV : 1.0), f.vOffset};
        out.pushBack(ZA_MOVE(lf));
    }
}

void litFaces(const Entry& e, za::Vector<brushlight::Face>& out)
{
    litFaces(e.brush, *e.built, out);
}

void queueRebake(const Entry& e)
{
    za::Vector<brushlight::Face> faces;
    litFaces(e, faces);
    brushlight::queue(e.brush.id, e.lightSerial, ZA_MOVE(faces), e.maps);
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
void prepareLayout(const LayoutInput& in, const Brush& b, Prebuilt& pre)
{
    if (!pre.built || pre.built->surfaces.empty())
    {
        return;
    }
    auto  light = za::makeUnique<LaidLight>();
    auto& out   = *light;
    litFaces(b, *pre.built, out.faces);
    brushlight::layout(out.faces, out.maps, in.luxel);
    brushlight::seed(in.world, out.faces, out.maps, in.styles, in.shade, b.group == geomod::bedrockGroup ? in.bedrock : 1.0, out.texels);
    if (in.decals && in.world)
    {
        out.draw.reserve(pre.built->surfaces.size());
        for (const msurface_t& s : pre.built->surfaces)
        {
            const glm::vec3 centre = centreOf(*pre.built, s);
            const int hint = s.plane ? permdecals::worldSurfaceHint(in.world, centre + pre.built->origin, outward(s)) : -1;
            out.draw.pushBack({centre, hint});
        }
    }
    pre.light = light.release();
}

void layOut(const Entry& e, LaidLight& out)
{
    litFaces(e, out.faces);
    brushlight::layout(out.faces, out.maps);
    brushlight::seed(brushview::drawMap(), // (the main thread's, or the pool's while it waits in writeSlots)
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
    e.fullBake   = false;
    e.fadeFrom   = {}; // (a new layout: a fade of the old one's light ends)
    e.maps       = ZA_MOVE(laid.maps);
    e.texels     = ZA_MOVE(laid.texels);
    e.lightReady = true;
    e.baked      = false;
    e.rebake     = false;
    e.lightSerial++;
    if (vr_brush_bake.value != 0.f && !e.staged) // (a staged brush's bake queued when it is made: install)
    {
        brushlight::queue(e.brush.id, e.lightSerial, ZA_MOVE(laid.faces), e.maps);
    }
}

void layLight(Entry& e)
{
    if (layFromWorld(e))
    {
        return;
    }
    LaidLight laid;
    brushlight::prepare();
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
    using MoveOnlyBuffers = void;

    za::Vector<LayItem>     items;
    brushlight::StyleLevels styles;
    double                  shade{0.0};
    const qmodel_t*         world{nullptr}; // (the client's, taken at the post: modellight2)
    jobs::Future<void>      job;
    za::U32                 nextKey{0};
    unsigned                generation{0}; // main thread, invalidates seeds even if a map address is reused
};
mem::Cache<LayJob> layJob{"brush layouts", mem::Never};

// What a layout made ahead was seeded from (main thread), and whether it still holds.
void captureLayout(LayoutInput& in)
{
    brushlight::prepare();
    in.world            = brushview::drawMap();
    in.styles           = brushlight::styleLevels();
    in.shade            = vr_brush_shade.value;
    in.bedrock          = brushlight::groupShade(geomod::bedrockGroup);
    in.luxel            = vr_brush_luxel.value;
    in.worldChanges     = worldrelight::changes();
    in.layoutGeneration = layJob.generation;
    in.decals           = permdecals::on();
}

bool currentLayout(const LayoutInput& in)
{
    if (in.layoutGeneration != layJob.generation || in.world != brushview::drawMap() ||
        in.shade != vr_brush_shade.value || in.luxel != vr_brush_luxel.value ||
        in.bedrock != brushlight::groupShade(geomod::bedrockGroup) || in.worldChanges != worldrelight::changes())
        return false;
    const auto now = brushlight::styleLevels();
    for (int i = 0; i < MAX_LIGHTSTYLES; ++i)
        if (in.styles.level[i] != now.level[i])
            return false;
    return true;
}

// Whether `e` (maybe freed: only compared) is still a brush of the registry's or a staged one.
[[nodiscard]] bool entryAlive(const Entry* e, int id)
{
    if (id > 0 && id <= static_cast<int>(liveBrushes.entries.size()) &&
        liveBrushes.entries[static_cast<za::SizeT>(id - 1)].get() == e)
    {
        return true;
    }
    for (const auto& s : liveBrushes.staged)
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
    layJob.world  = brushview::drawMap();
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
    geomod::joinStage();
    ++layJob.generation;
    if (layJob.job.valid())
    {
        layJob.job.wait();
        layJob.job = jobs::Future<void>{};
    }
    layJob.items.clear();
    for (auto& e : liveBrushes.entries)
    {
        if (e)
        {
            e->layKey = 0;
        }
    }
    for (auto& e : liveBrushes.staged)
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

// Whether the client draws the brushes now (brushes::updateView writes their slots): else a wait for them would not end.
[[nodiscard]] bool drawing()
{
    return brushview::drawMap() != nullptr;
}

void upload(int slot, Entry* e); // (below)

// Each brush of the registry's, then each staged one.
template <typename F>
void forEachLive(F&& f)
{
    for (auto& e : liveBrushes.entries)
    {
        if (e)
        {
            f(*e);
        }
    }
    for (auto& e : liveBrushes.staged)
    {
        f(*e);
    }
}

[[nodiscard]] bool shown(const Entry& e)
{
    return !e.hidden && !e.staged;
}

// The server creates a crater's pieces after this frame's writeSlots. Give the pool the rest of the frame
// to lay them out. Leave an existing batch alone and let writeSlots retry any work still due next frame.
void postHiddenLayouts(double until)
{
    if (layJob.job.valid())
    {
        return;
    }
    QVR_CARVE_PERF(Light);
    za::Vector<Entry*> later, ready;
    forEachLive([&](Entry& e)
    {
        if (!shown(e) && e.dirty && e.layKey == 0)
        {
            if (needsLight(e) && !layFromWorld(e))
                later.pushBack(&e);
            else if (until > 0.0)
                ready.pushBack(&e);
        }
    });
    if (!later.empty())
    {
        postLayouts(later);
        if (later.size() <= carve::smallBatch && until > Sys_DoubleTime() && carve::ready(layJob.job, until) &&
            takeLayouts(false))
        {
            for (Entry* e : later)
                ready.pushBack(e);
        }
    }
    if (ready.empty())
        return;
    R_LightPagesHold();
    for (Entry* e : ready)
    {
        if (Sys_DoubleTime() >= until)
            break;
        if (e->dirty && !needsLight(*e))
        {
            e->dirty = false;
            upload(e->slot, e);
        }
    }
    R_LightPagesRelease();
}

// The slots of the brushes made or changed written (brushes::updateView; `settle`: all of them now, the pool's layouts
// waited for). A shown brush is never drawn from nothing: its light laid out at once (on the pool, waited for) and its
// slot written this frame. One not shown yet (a crater's hidden pieces, a swap's staged ones) has its light laid out
// on the pool over the frames (geomodquest) and its slot written within vr_brush_upload_ms a frame (one at least), as
// are a shown one's new texels (the bake's).
void writeSlots(bool all, bool settle)
{
    if (!all && !liveBrushes.uploadsPending && !layJob.job.valid())
    {
        uploadGroups(); // A swap can change a group even when all its slots were written ahead.
        return;
    }
    liveBrushes.uploadsPending = false;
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
    const double t0 = Sys_DoubleTime();
    const double budget = all || settle ? 1e30 : carve::share(za::max(static_cast<double>(vr_brush_upload_ms.value), 0.0));
    int budgeted = 0;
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
            liveBrushes.uploadsPending = true; // its light is still on the pool
            return;
        }
        const bool urgent = all || settle || (shown(e) && e.uploaded != e.revision);
        if (!urgent && budgeted > 0 && (Sys_DoubleTime() - t0) * 1000.0 >= budget)
        {
            liveBrushes.uploadsPending = true;
            return;
        }
        budgeted += urgent ? 0 : 1;
        e.dirty = false;
        upload(e.slot, &e);
    };
    R_LightPagesHold();
    forEachLive([&](Entry& e) { pass(true, e); });
    forEachLive([&](Entry& e) { pass(false, e); });
    {
        QVR_CARVE_PERF(Upload);
        QVR_CARVE_PERF(Lightmap);
        R_LightPagesRelease();
    }
    uploadGroups(); // (geomodcap2: the groups whose members' slots were written: their commands, this frame)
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
    R_LightPagesHold();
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
    {
        QVR_CARVE_PERF(Upload);
        QVR_CARVE_PERF(Lightmap);
        R_LightPagesRelease();
    }
    uploadGroups();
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
        permdecals::releasePiece(slot);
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
    // (not a door's pieces: they move)
    const bool worldPiece = geomod::isWorldPiece(e->brush.group) && !geomod::isEntityPiece(e->brush.group);
    if (!worldPiece)
    {
        permdecals::releasePiece(slot);
    }
    za::SmallVector<glm::vec3, 8> facePoly;
    // The vertices a face at a time; the indices a texture at a time (its command's range).
    for (int k = 0; k < numSurfaces; k++)
    {
        msurface_t& s = b.surfaces[static_cast<za::SizeT>(k)];
        if (static_cast<int>(verts.size()) + s.numedges > QVR_BRUSH_SLOT_VERTS)
        {
            s.vbo_firstvert = -1;
            continue;
        }
        s.vbo_firstvert                 = firstVert + static_cast<int>(verts.size());
        const brushlight::Map& m        = e->maps[static_cast<za::SizeT>(k)];
        const texture_t*       t        = b.textures[static_cast<za::SizeT>(s.texinfo->texnum)];
        const float            tw       = t && t->width ? static_cast<float>(t->width) : 64.f,
                               th       = t && t->height ? static_cast<float>(t->height) : 64.f;
        const auto*            prepared = e->stagedLight && e->stagedLight->draw.size() == b.surfaces.size()
                                              ? &e->stagedLight->draw[static_cast<za::SizeT>(k)]
                                              : nullptr;
        const glm::vec3        centre   = prepared ? prepared->centre : centreOf(b, s);
        const unsigned styles = static_cast<unsigned>(m.styles[0]) | (static_cast<unsigned>(m.styles[1]) << 8) |
                                (static_cast<unsigned>(m.styles[2]) << 16) | (static_cast<unsigned>(m.styles[3]) << 24);
        // Preserve baked permanent decals (blood, scorches) on untouched exterior faces of geomod-promoted brushes
        // right up to the edge of the carved hole!
        // A carved piece's other faces (a crater's inside) have pages of their own.
        int worldSurf = -1, pieceFace = -1;
        if (s.plane && permdecals::on())
        {
            const glm::vec3 fn = outward(s);
            worldSurf = permdecals::worldSurfaceForFace(centre + b.origin, fn, prepared ? prepared->world : permdecals::noWorldHint);
            if (worldPiece)
            {
                facePoly.clear();
                for (int i = 0; i < s.numedges; i++)
                {
                    facePoly.pushBack(b.origin + geom::vec(corner(b, s, i)));
                }
                pieceFace = permdecals::pieceFace(slot, k, facePoly, fn, worldSurf);
            }
        }
        for (int i = 0; i < s.numedges; i++)
        {
            const float* v = corner(b, s, i);
            glvert_t     gv{};
            VectorCopy(v, gv.pos);
            if (pieceFace >= 0)
            {
                permdecals::vertexForPieceFace(pieceFace, geom::vec(v) + b.origin, gv.grime);
            }
            else if (worldSurf >= 0)
            {
                permdecals::vertexForWorldSurface(worldSurf, geom::vec(v) + b.origin, gv.grime);
            }
            const float su = DotProduct(v, s.texinfo->vecs[0]) + s.texinfo->vecs[0][3];
            const float tv = DotProduct(v, s.texinfo->vecs[1]) + s.texinfo->vecs[1][3];
            float       sc = su / tw, tc = tv / th;
            if (t && t->shift > 0) // (Q64's texture shift, as r_brush.c)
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
    permdecals::releasePiece(slot, numSurfaces);
    for (int j = 0; j < static_cast<int>(b.used.size()) && j < QVR_BRUSH_SLOT_CMDS; j++)
    {
        bmodel_draw_indirect_t cmd{};
        cmd.firstIndex    = static_cast<uint32_t>(firstIndex + static_cast<int>(indexes.size()));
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
        cmd.count = static_cast<uint32_t>(firstIndex + static_cast<int>(indexes.size())) - cmd.firstIndex;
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
        const int rect[4]{0, 0, brushlight::rectWidth, e->texels.rows()};
        R_RuntimeBrushLightmapPart(slot,
                                   drawnLight(e->maps, e->texels.light.data(), e->texels.light.size()),
                                   rect,
                                   e->texels.lux.data(),
                                   rect);
        e->fadeFrom = {}; // (its light as it is now: a fade under way ends here)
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
        if (auto* g = groupAt(e->group))
            g->cmdDirty = true;
    }
    e->uploaded = e->revision;
    bindSlot(*e);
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
            if (!geomod::isWorldPiece(e.brush.group) || !e.built || !e.lightReady || e.texels.light.empty())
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
    for (za::SizeT k = 0; k < e->maps.size() && !e->texels.light.empty(); k++)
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
    if (e->slot >= 0 && e->slot < r->slots && r->lmxy && !e->texels.light.empty())
    {
        za::Vector<unsigned> drawn(e->texels.light.size(), 0u);
        const int rect[4]{r->lmxy[e->slot * 2], r->lmxy[e->slot * 2 + 1], QVR_BRUSH_SLOT_LMW, e->texels.rows()};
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
        for (auto& e : liveBrushes.entries)
        {
            if (e)
            {
                e->lightReady = false;
                e->requestUpload();
            }
        }
        return;
    }
    const int id = idArg(1);
    if (id)
    {
        entryOf(id)->lightReady = false;
        entryOf(id)->requestUpload();
    }
}


// geomodrelight2: the brushes whose bake came while they were shown, their slot's light written at the fade's next
// step (from what they showed to the bake), at most vr_brush_bake_world_uploads rectangles a frame; the light
// directions written at the first.
void bakeFades()
{
    if (lighting.fading.empty())
    {
        return;
    }
    QVR_CARVE_PERF(Lightmap);
    const double fade  = za::max(static_cast<double>(vr_brush_bake_world_fade.value), 0.0);
    const int    steps = za::max(static_cast<int>(vr_brush_bake_world_steps.value), 1);
    int          cap   = za::max(static_cast<int>(vr_brush_bake_world_uploads.value), 1);
    const double until = Sys_DoubleTime() + carve::share(za::max(static_cast<double>(vr_brush_upload_ms.value), 0.0)) * 0.001;
    za::SizeT keep = 0;
    R_LightPagesHold();
    for (za::SizeT i = 0; i < lighting.fading.size(); i++)
    {
        const int id = lighting.fading[i];
        Entry*    e  = entryOf(id);
        if (!e || e->fadeFrom.empty() || e->fadeFrom.size() != e->texels.light.size() || e->dirty || !e->lightReady)
        {
            // (gone, ended, or its slot to be written whole: its light as it is now)
            if (e)
            {
                e->fadeFrom = {};
            }
            continue;
        }
        lighting.fading[keep++] = id;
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
            e->fadeFrom = {};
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
    lighting.fading.resize(keep);
    R_LightPagesRelease();
}

} // namespace
void syncLayouts()
{
    geomod::joinStage();
    // Finish, rather than discard, the queued work if this is a listen client.
    if (layJob.job.valid())
        layJob.job.wait();
}

SlotLightCheck checkSlotLight(bool print)
{
    SlotLightCheck             out;
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    const za::SizeT            n = static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH);
    za::Vector<unsigned>       drawn(n, 0u);
    for (const auto& e : liveBrushes.entries)
    {
        if (!e || e->slot < 0 || e->slot >= r->slots || !r->lmxy || !e->lightReady || e->dirty ||
            e->uploaded != e->revision || !e->fadeFrom.empty() || e->texels.light.empty())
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
                m.y + m.h > e->texels.rows())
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

void updateView()
{
    // (the client in the game, its light styles come: the flat light and the bake read the world's light with them)
    if (!drawing())
    {
        return;
    }
    const bool all = beginUpload();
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
    writeSlots(all, false);
    finishUpload();
    bakeFades();
    // The promotion worker can still be sampling the world's light. Defer the next write, never wait here.
    if (geomod::previewRunning())
        return;
    // The bakes: the brushes a change near them darkened or lit queued again, then a few milliseconds of the work.
    // (geomodrelight: the world's own light round the craters, the bake stopped; geomodrelight2: started after the
    // queueing, whose cancels stop every slice, so its slices run beside the bake's until the next frame's sync)
    if (vr_brush_bake.value == 0.f ||
        !currentDrawMap(brushview::drawMap())) // (a remote client bakes its replica's: vr_geomod_net.cpp)
    {
        worldrelight::frame();
        return;
    }
    QVR_CARVE_PERF(Bake);
    if (liveBrushes.rebakesPending)
    {
        liveBrushes.rebakesPending = false;
        // (a small part of the frame: a hole has over a hundred pieces near it baked again, and their light comes over
        // the next half second anyway)
        const double until  = Sys_DoubleTime() + carve::smallShare(0.3) * 0.001;
        bool         queued = false;
        for (auto& e : liveBrushes.entries)
        {
            if (!e || !e->rebake)
                continue;
            if (queued && Sys_DoubleTime() >= until)
            {
                liveBrushes.rebakesPending = true;
                break;
            }
            if (e->fullBake)
            {
                e->rebake = false; // keep light.exe's light until the next full bake
            }
            else if (e->lightReady && e->built && !e->built->surfaces.empty())
            {
                e->rebake = false;
                e->lightSerial++;
                queueRebake(*e);
                queued = true;
            }
            else
            {
                liveBrushes.rebakesPending = true;
            }
        }
    }
    worldrelight::frame();
    brushlight::run(za::max(static_cast<double>(vr_brush_bake_ms.value), 0.1),
                    [](int id, za::U32 serial, brushlight::Texels&& texels)
    {
        Entry* e = entryOf(id);
        lighting.bakeLanded += e && e->lightSerial == serial && e->lightReady ? 1 : 0;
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
        const SlotPart allRows{{0, 0, brushlight::rectWidth, texels.rows()}};
        SlotPart       light = allRows, lux = allRows;
        if (e->texels.rows() == texels.rows())
        {
            light = differing(e->texels.light.data(), texels.light.data(), texels.rows());
            lux   = differing(e->texels.lux.data(), texels.lux.data(), texels.rows());
            if (light.empty() && lux.empty())
            {
                e->baked                 = true;
                e->texels.worldReads     = ZA_MOVE(texels.worldReads);
                e->texels.worldStamp     = texels.worldStamp;
                lighting.worldLightStale = lighting.worldLightStale || worldLightOvertook(*e);
                return;
            }
            if (!light.empty() && brushlight::drawnDiffers(e->maps))
            {
                light = allRows;
            }
        }
        lighting.bakeChanged += e->baked ? 1 : 0; // (a baked one's light changed: the check's count)
        // (geomodrelight2: shown and written as it is, it fades from its seed or older bake to this one; else its
        // slot written with it)
        const bool fade = vr_brush_bake_world_fade.value > 0.f && shown(*e) && !e->dirty &&
                          e->uploaded == e->revision && e->slot >= 0 && e->texels.light.size() == texels.light.size();
        if (fade)
        {
            if (e->fadeFrom.empty())
            {
                lighting.fading.pushBack(id);
                // Each fade takes ownership of a different image. Its end
                // releases that allocation since a later fade cannot reuse it.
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
        e->texels = ZA_MOVE(texels);
        e->baked  = true;
        if (!fade)
            e->requestUpload();
        lighting.worldLightStale = lighting.worldLightStale || worldLightOvertook(*e);
    });
    // carvefast3: a brush's bake reads the world's light (its fill; a carved world's piece, the surfaces it lies on),
    // and the world's relight after a carve lands later than the bakes the carve queued: the brushes whose bake read a
    // surface relit since are baked again, once the relight has nothing queued (one rebake for a crater's surfaces,
    // not one a surface). Was: 79 of 496 brushes of a sweep of vrstart ended with a light a full rebake changed.
    if ((lighting.worldLightStale || lighting.worldLightSeen != worldrelight::changes()) && worldrelight::settled())
    {
        lighting.worldLightStale = false;
        lighting.worldLightSeen  = worldrelight::changes();
        for (auto& e : liveBrushes.entries)
        {
            if (e && e->lightReady && !e->fullBake && !e->rebake && worldLightOvertook(*e))
            {
                e->requestRebake();
            }
        }
    }
}


bool rebakeCheck(int& landed, int& changed, za::U32& lightHash)
{
    // With baking disabled, report the initial light. A queued rebake cannot
    // finish in that mode, so waiting for it here would starve the console.
    const bool bake    = vr_brush_bake.value != 0.f;
    bool       waiting = (bake && brushlight::pending() > 0) || !lighting.fading.empty() || !worldrelight::idle();
    for (auto& e : liveBrushes.entries)
    {
        waiting = waiting || (e && ((bake && e->rebake) || e->dirty || needsLight(*e)));
    }
    if (bake && !waiting && !lighting.rebakeCheck)
    {
        lighting.rebakeCheck = true;
        lighting.bakeLanded = lighting.bakeChanged = 0;
        for (auto& e : liveBrushes.entries)
        {
            if (e && e->lightReady && !e->fullBake && e->built && !e->built->surfaces.empty())
            {
                e->requestRebake();
            }
        }
        waiting = true;
    }
    if (waiting)
    {
        return false;
    }
    lighting.rebakeCheck = false;
    landed               = bake ? lighting.bakeLanded : 0;
    changed              = bake ? lighting.bakeChanged : 0;
    lightHash            = 2166136261u; // (every brush's light and light directions, in the ids' order)
    for (auto& e : liveBrushes.entries)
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

bool faceLight(int id, int face, double& mean, bool& baked)
{
    const Entry* e = entryOf(id);
    if (!e || !e->built || !e->lightReady || e->texels.light.empty())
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


namespace
{
void installed(Entry& e)
{
    bindSlot(e);
    if (vr_brush_bake.value != 0.f && e.lightReady && !e.fullBake && !e.built->surfaces.empty())
    {
        if (e.stagedLight && e.stagedLight->faces.size() == e.maps.size())
            brushlight::queue(e.brush.id, e.lightSerial, ZA_MOVE(e.stagedLight->faces), e.maps);
        else
            queueRebake(e);
    }
}
void clearLighting()
{
    brushlight::clear();
    lighting.release();
    resetSlots();
}
} // namespace
void detail::rewriteSlots()
{
    writeSlots(true, false);
}
} // namespace qvr::brushes
namespace qvr::brushview
{
void registerUploads(const SurfaceView& surfaces)
{
    using namespace brushes;
    attach({surfaces,
            registerSlots(),
            drawMap,
            modelName,
            modelStatus,
            draws,
            brushlight::trySync,
            brushlight::sync,
            brushlight::cancel,
            dropLayouts,
            clearLighting,
            installed,
            [](detail::Entry& e) { upload(e.slot, &e); },
            writeSlots,
            writeNow,
            postHiddenLayouts,
            captureLayout,
            currentLayout,
            prepareLayout,
            [](detail::Entry& e, detail::LaidLight& light)
    {
        if (!layFromWorld(e))
            applyLight(e, ZA_MOVE(light));
    }});
    Cmd_AddCommand("vr_brush_light", light_f);
    Cmd_AddCommand("vr_brush_lights", lights_f);
    Cmd_AddCommand("vr_brush_rebake", rebake_f);
}
} // namespace qvr::brushview
