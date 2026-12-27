// vr_aliasprep.cpp -- see vr_aliasprep.hpp.

#include "vr_aliasprep.hpp"
#include <stdio.h>
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "sys.h"
#include "vr_ambient.hpp"
#include "vr_animsmooth.hpp"
#include "vr_api_render.h"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_modellight.hpp"
#include "cvars/vr_cvars_misc_a.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

using namespace qvr;

namespace
{

constexpr int       MIN_LIST = 8;  // a shorter list is set up on the main thread alone (waking the pool costs more)
constexpr za::SizeT CHUNK    = 8;  // models a chunk of the pool's
constexpr int       MIN_LOOK = 16; // a shorter list isn't looked through first

constexpr int PARTS = static_cast<int>(aliasprep::Part::Count);

// The R_DrawAliasModels call under way (the outermost: a call inside another runs nothing ahead)
struct Prep
{
    int             depth{0};
    bool            on{false}; // its list was run ahead
    entity_t**      ents{nullptr};
    int             count{0};
    const entity_t* selected{nullptr}; // the model being set up now
    int             slot{-1};
    bool            looked{false}; // VR_AliasShown went through the list
};
Prep prep; // seat-shared: the main thread's draw under way

// vr_alias_rows_hash: since the last call
struct Tally
{
    za::U64 hash{1469598103934665603ull}; // FNV-1a's offset basis
    za::U64 batches{0}, rows{0};
    za::U64 lists{0}, listsAhead{0};
    za::U64 taken[PARTS]{}, checked[PARTS]{}, differ[PARTS]{};
};
Tally tally;           // seat-shared: a debug tally
bool  hashing = false; // seat-shared: vr_alias_rows_hash called once: the rows hashed from then on (off: no cost)

jobs::Site prepSite{"alias set-up ahead"}; // seat-shared: a parallelFor site's counters (vr_jobs_sites)

void hashBytes(const void* data, za::SizeT bytes)
{
    const auto* p = static_cast<const unsigned char*>(data);
    za::U64     h = tally.hash;
    for (za::SizeT i = 0; i < bytes; i++)
    {
        h = (h ^ p[i]) * 1099511628211ull;
    }
    tally.hash = h;
}

const char* const PART_NAMES[PARTS] = {"light dir", "light grid", "transform"};

// aliaspool2: a model's transform run ahead (R_AliasTransformAhead) on a copy of it (`before`, as the list began),
// taken when the model reaches its transform still byte for byte as it was (VR_AliasTransformTake)
struct TransformAhead
{
    bool       ok{false};
    entity_t   before{};
    entity_t   after{};
    lerpdata_t lerp{};
    float      matrix[16]{};
};
struct TransformScratch
{
    za::Vector<TransformAhead> ahead; // by the R_DrawAliasModels list's order (the slots)
    za::Vector<entity_t*>      shown; // VR_AliasShown's list
    auto                       members()
    {
        return qvr::mem::list(ahead, shown);
    }
};
mem::Scratch<TransformScratch> transformScratch{
    "alias transform ahead"}; // seat-shared: one R_DrawAliasModels list at a time (main thread)

void transformPrepEntity(za::SizeT slot, const entity_t* e)
{
    TransformAhead& a = transformScratch.ahead[slot];
    a.ok              = false;
    if (!e)
    {
        return;
    }
    a.before = *e;
    a.after  = *e;
    a.ok     = R_AliasTransformAhead(&a.after, e, &a.lerp, a.matrix) != 0;
}

// vr_alias_rows_hash: the alias batches' instance rows, bones and swing rows hashed since the last call (compare
// vr_alias_jobs 0 and 1 over the same seeded run), the lists run ahead and the parts taken (vr_alias_jobs 2: compared,
// and how many differed)
FILE* rowsFile = nullptr; // seat-shared: vr_alias_rows_hash with a file: what is hashed goes there too

// What is hashed, for a comparison with the bytes that OpenGL's renderer uploads (vr_dump of its frame ring): a kind
// (0 a row, 1 a posed model's bones, 2 the swings), the length, the bytes.
void keepBytes(za::U32 kind, const void* data, za::SizeT bytes, const void* more = nullptr, za::SizeT moreBytes = 0)
{
    if (!rowsFile || !(bytes + moreBytes))
    {
        return;
    }
    const za::U32 head[2] = {kind, static_cast<za::U32>(bytes + moreBytes)};
    fwrite(head, sizeof(head), 1, rowsFile);
    fwrite(data, 1, bytes, rowsFile);
    fwrite(more, 1, moreBytes, rowsFile);
}

void rowsHash_f()
{
    if (rowsFile)
    {
        fclose(rowsFile);
        rowsFile = nullptr;
    }
    if (Cmd_Argc() > 1)
    {
        rowsFile = Sys_fopen(Cmd_Argv(1), "wb");
    }
    if (!hashing)
    {
        hashing = true;
        tally   = {};
        Con_Printf("vr_alias_rows_hash: hashing the alias batches' rows from now on (call again for the hash)\n");
        return;
    }
    Con_Printf("vr_alias_rows_hash: %llu batches, %llu rows, hash %016llx; %llu of %llu lists run ahead (vr_alias_jobs %g)\n",
               static_cast<unsigned long long>(tally.batches),
               static_cast<unsigned long long>(tally.rows),
               static_cast<unsigned long long>(tally.hash),
               static_cast<unsigned long long>(tally.listsAhead),
               static_cast<unsigned long long>(tally.lists),
               static_cast<double>(vr_alias_jobs.value));
    for (int p = 0; p < PARTS; p++)
    {
        Con_Printf("vr_alias_rows_hash: %s taken %llu, checked %llu, differ %llu\n",
                   PART_NAMES[p],
                   static_cast<unsigned long long>(tally.taken[p]),
                   static_cast<unsigned long long>(tally.checked[p]),
                   static_cast<unsigned long long>(tally.differ[p]));
    }
    tally = {};
}

} // namespace

int aliasprep::slotOf(const entity_t* e)
{
    return prep.on && e && e == prep.selected ? prep.slot : -1;
}

bool aliasprep::checking()
{
    return vr_alias_jobs.value >= 2.f;
}

void aliasprep::checked(Part part, bool same)
{
    tally.checked[static_cast<int>(part)]++;
    tally.differ[static_cast<int>(part)] += same ? 0 : 1;
}

void aliasprep::taken(Part part)
{
    tally.taken[static_cast<int>(part)]++;
}

void aliasprep::init()
{
    Cmd_AddCommand("vr_alias_rows_hash", rowsHash_f);
}

// Two thirds of a large map's models are behind its walls (vr_occlusion.cpp): none of what a drawn one needs is worked
// out for them. Not while a gate may split them or the drawn moves or poses are logged.
extern "C" entity_t** VR_AliasShown(entity_t** ents, int* count, const r_view_s* view)
{
    prep.looked = *count >= MIN_LOOK && !VR_PortalAliasMay() && R_AliasTransformAheadOn() && !VR_DrawnLerpWatching();
    if (!prep.looked)
    {
        return ents;
    }
    za::Vector<entity_t*>& shown = transformScratch.shown;
    shown.clear();
    for (int i = 0; i < *count; i++)
    {
        if (!R_AliasPassedOver(view, ents[i]))
        {
            shown.pushBack(ents[i]);
        }
    }
    *count = static_cast<int>(shown.size());
    return shown.data();
}

extern "C" int VR_AliasLooked(void)
{
    return prep.looked;
}

extern "C" void VR_AliasShownEnd(void)
{
    prep.looked = false;
}

extern "C" void VR_AliasPrepBegin(entity_t** ents, int count)
{
    if (prep.depth++ > 0)
    {
        return; // (inside another list's: that one's slots stand, none taken here)
    }
    prep.on       = false;
    prep.selected = nullptr;
    prep.slot     = -1;
    tally.lists++;
    if (vr_alias_jobs.value <= 0.f || !ents || count < MIN_LIST)
    {
        return;
    }
    const auto n    = static_cast<za::SizeT>(count);
    const bool dir  = modellight::prepBegin(n);
    const bool grid = ambient::gridPrepBegin(n);
    const bool form = R_AliasTransformAheadOn() != 0;
    transformScratch.ahead.clear();
    if (form)
    {
        transformScratch.ahead.resize(n);
    }
    if (!dir && !grid && !form)
    {
        return;
    }
    // Each chunk writes only its own models' slots and reads what the main thread leaves alone while it waits here
    // (the caches, the world, the grid, the frame's light styles and view).
    jobs::parallelFor(prepSite,
                      n,
                      CHUNK,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; i++)
        {
            if (dir)
            {
                modellight::prepEntity(i, ents[i]);
            }
            if (grid)
            {
                ambient::gridPrepEntity(i, ents[i]);
            }
            if (form)
            {
                transformPrepEntity(i, ents[i]);
            }
        }
    });
    prep.on    = true;
    prep.ents  = ents;
    prep.count = count;
    tally.listsAhead++;
}

extern "C" void VR_AliasPrepSelect(int index)
{
    if (prep.depth != 1 || !prep.on)
    {
        return;
    }
    const bool in = index >= 0 && index < prep.count;
    prep.slot     = in ? index : -1;
    prep.selected = in ? prep.ents[index] : nullptr;
}

extern "C" void VR_AliasPrepEnd(void)
{
    if (prep.depth > 0 && --prep.depth > 0)
    {
        return;
    }
    prep.on       = false;
    prep.ents     = nullptr;
    prep.count    = 0;
    prep.selected = nullptr;
    prep.slot     = -1;
}

extern "C" int VR_AliasTransformTake(const entity_t* e, const entity_t** after, const lerpdata_t** lerpdata, const float** matrix)
{
    const int slot = aliasprep::slotOf(e);
    if (slot < 0 || static_cast<za::SizeT>(slot) >= transformScratch.ahead.size())
    {
        return 0;
    }
    TransformAhead& a = transformScratch.ahead[static_cast<za::SizeT>(slot)];
    if (!a.ok || ZA_MEMCMP(e, &a.before, sizeof(*e)) != 0)
    {
        return 0; // (none, or changed since the list began: worked out here as before)
    }
    a.ok      = false; // (taken once)
    *after    = &a.after;
    *lerpdata = &a.lerp;
    *matrix   = a.matrix;
    if (aliasprep::checking())
    {
        return 2;
    }
    aliasprep::taken(aliasprep::Part::Transform);
    return 1;
}

extern "C" void VR_AliasTransformChecked(int same)
{
    aliasprep::checked(aliasprep::Part::Transform, same != 0);
}

// `rows`: `stride` bytes each, of which `holesize` from `hole` on are not hashed (the textures' places in the table
// differ from run to run).
extern "C" void VR_AliasRowsHash(
    const void*            rows,
    int                    stride,
    int                    hole,
    int                    holesize,
    int                    count,
    int                    extra,
    const entity_t* const* posed,
    qboolean               depth)
{
    if (!hashing)
    {
        return;
    }
    for (int i = 0; i < count; i++)
    {
        const za::U8* row = static_cast<const za::U8*>(rows) + static_cast<za::SizeT>(i) * static_cast<za::SizeT>(stride);
        hashBytes(row, static_cast<za::SizeT>(hole));
        hashBytes(row + hole + holesize, static_cast<za::SizeT>(stride - hole - holesize));
        keepBytes(0, row, static_cast<za::SizeT>(hole), row + hole + holesize, static_cast<za::SizeT>(stride - hole - holesize));
    }
    hashBytes(&count, sizeof(count));
    hashBytes(&extra, sizeof(extra));
    for (int i = 0; posed && i < count; i++)
    {
        const float* bones = nullptr;
        const int    n     = depth ? VR_AliasShadowBonePoses(posed[i], &bones) : VR_AliasBonePoses(posed[i], &bones);
        if (n > 0 && bones)
        {
            hashBytes(bones, sizeof(float) * 12u * static_cast<za::SizeT>(n));
            keepBytes(1, bones, sizeof(float) * 12u * static_cast<za::SizeT>(n));
        }
    }
    const za::Vector<glm::vec4>& swings = animsmooth::batchSwings();
    hashBytes(swings.data(), swings.size() * sizeof(glm::vec4));
    keepBytes(2, swings.data(), swings.size() * sizeof(glm::vec4));
    tally.batches++;
    tally.rows += static_cast<za::U64>(count > 0 ? count : 0);
}
