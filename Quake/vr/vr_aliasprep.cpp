// vr_aliasprep.cpp -- see vr_aliasprep.hpp.

#include "vr_aliasprep.hpp"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "vr_ambient.hpp"
#include "vr_api_render.h"
#include "vr_jobs.hpp"
#include "vr_modellight.hpp"
#include "cvars/vr_cvars_misc_a.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"

using namespace qvr;

namespace
{

constexpr int       MIN_LIST = 8; // a shorter list is set up on the main thread alone (waking the pool costs more)
constexpr za::SizeT CHUNK    = 8; // models a chunk of the pool's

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

const char* const PART_NAMES[PARTS] = {"light dir", "light grid"};

// vr_alias_rows_hash: the alias batches' instance rows hashed since the last call (compare vr_alias_jobs 0 and 1 over
// the same seeded run), the lists run ahead and the parts taken (vr_alias_jobs 2: compared, and how many differed)
void rowsHash_f()
{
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
    if (!dir && !grid)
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

extern "C" void VR_AliasRowsHash(const void* rows, int bytes, int count, int extra)
{
    if (!hashing)
    {
        return;
    }
    if (bytes > 0)
    {
        hashBytes(rows, static_cast<za::SizeT>(bytes));
    }
    hashBytes(&count, sizeof(count));
    hashBytes(&extra, sizeof(extra));
    tally.batches++;
    tally.rows += static_cast<za::U64>(count > 0 ? count : 0);
}
