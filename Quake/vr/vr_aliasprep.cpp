// vr_aliasprep.cpp -- see vr_aliasprep.hpp.

#include "vr_aliasprep.hpp"
#include <stdio.h>
#include <glm/vec4.hpp>
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "sys.h"
#include "vr_animsmooth.hpp"
#include "vr_api_render.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

using namespace qvr;

namespace
{

// vr_alias_rows_hash: since the last call
struct Tally
{
    za::U64 hash{1469598103934665603ull}; // FNV-1a's offset basis
    za::U64 batches{0}, rows{0};
};
Tally tally;           // seat-shared: a debug tally
bool  hashing = false; // seat-shared: vr_alias_rows_hash called once: the rows hashed from then on (off: no cost)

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

// vr_alias_rows_hash: the alias batches' instance rows, bones and swing rows hashed since the last call (compare two
// builds, or a setting, over the same seeded run)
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
    Con_Printf("vr_alias_rows_hash: %llu batches, %llu rows, hash %016llx\n",
               static_cast<unsigned long long>(tally.batches),
               static_cast<unsigned long long>(tally.rows),
               static_cast<unsigned long long>(tally.hash));
    tally = {};
}

} // namespace

void aliasprep::init()
{
    Cmd_AddCommand("vr_alias_rows_hash", rowsHash_f);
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
