// vr_ao_cache.cpp -- the AO bakes kept on disk (vr_ao_cache): see vr_ao.cpp.

#include <glm/vec3.hpp>
#include "sys.h"
#include "modelgen.h"
#include "glquake.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_ao_internal.hpp"
#include "vr_diskcache.hpp"
#include "vr_sha256.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

#include <stdio.h>

using namespace qvr;
using namespace qvr::ao::detail;

// ----------------------------------------------------------------------------
// Use the common disk packs. The index's 64-bit key only locates a candidate. The record carries the
// complete SHA-256 digest of the model and bake parameters followed by the visibility bytes. The pack
// checks the data hash. Loose v1 files retain their original header and checks until successfully migrated.

namespace
{

constexpr char FILE_MAGIC[4] = {'Q', 'V', 'R', 'A'};

struct FileHeader
{
    char    magic[4];
    za::U32 version;
    za::U32 numverts;
    za::U32 numposes;
    za::U8  key[32];
    za::U64 payloadBytes;
    za::U64 payloadHash; // FNV-1a (64-bit) of the payload: numposes x numverts bytes, the poses in turn
};
static_assert(sizeof(FileHeader) == 64);

[[nodiscard]] za::U64 fnv64(const unsigned char* b, za::SizeT n)
{
    return diskcache::fnv(aoFnvStart, b, n);
}

// The version's folder (vr_diskcache.cpp's root, shared by every game folder).
[[nodiscard]] za::String buildName()
{
    char keep[16];
    snprintf(keep, sizeof(keep), "v%u", BAKE_VERSION);
    return keep;
}

} // namespace

namespace qvr::ao::detail
{

[[nodiscard]] sha256::Digest bakeKey(const BakeJob& job)
{
    sha256::Hasher hasher;
    const auto     put = [&hasher](const void* data, za::SizeT n)
    {
        if (n)
            hasher.update(data, n);
    };
    const char tag[8] = {'q', 'v', 'r', 'a', 'o', 'k', 'e', 'y'};
    put(tag, sizeof(tag));
    const za::U32 counts[5] = {BAKE_VERSION,
                               static_cast<za::U32>(RAYS),
                               static_cast<za::U32>(job.numverts),
                               static_cast<za::U32>(job.numposes),
                               static_cast<za::U32>(job.tris.size())};
    put(counts, sizeof(counts));
    const float numbers[5] = {REACH_SHARE, REACH_MIN, REACH_MAX, NEAREST_SHARE, LIFT_SHARE};
    put(numbers, sizeof(numbers));
    put(rayDirs.data(), sizeof(glm::vec3) * RAYS);
    put(r_avertexnormals, sizeof(r_avertexnormals));
    put(&job.scale, sizeof(job.scale));
    put(&job.origin, sizeof(job.origin));
    put(job.verts.data(), job.verts.size() * sizeof(trivertx_t));
    put(job.tris.data(), job.tris.size() * sizeof(Tri));
    return hasher.finish();
}

[[nodiscard]] za::String versionDir()
{
    return diskcache::folderOf(diskcache::Product::AO, buildName().cStr());
}

[[nodiscard]] static za::String fileFor(const sha256::Digest& key)
{
    char hex[65];
    sha256::toHex(key, hex);
    hex[32] = '\0'; // (128 bits name it; the whole key is checked in the file)
    return versionDir() + "/" + hex + ".ao";
}

// The model's file, checked whole: its bytes into `vis` (numposes x numverts).
[[nodiscard]] static FileRead readLoose(const za::String&          path,
                                        const BakeJob&             job,
                                        const sha256::Digest&      key,
                                        za::Vector<unsigned char>& vis)
{
    FILE* in = Sys_fopen(path.cStr(), "rb");
    if (!in)
    {
        return FileRead::Missing;
    }
    const za::SizeT count = static_cast<za::SizeT>(job.numposes) * job.numverts;
    FileHeader      h{};
    bool ok = fread(&h, 1, sizeof(h), in) == sizeof(h) && ZA_MEMCMP(h.magic, FILE_MAGIC, 4) == 0 &&
              h.version == BAKE_VERSION && h.numverts == static_cast<za::U32>(job.numverts) &&
              h.numposes == static_cast<za::U32>(job.numposes) && ZA_MEMCMP(h.key, key.bytes, sizeof(h.key)) == 0 &&
              h.payloadBytes == count;
    if (ok)
    {
        vis.resize(count);
        char extra;
        ok = fread(vis.data(), 1, count, in) == count && fread(&extra, 1, 1, in) == 0 && !ferror(in) &&
             fnv64(vis.data(), count) == h.payloadHash;
    }
    fclose(in);
    return ok ? FileRead::Read : FileRead::Rejected;
}

namespace
{
constexpr char recordMagic[] = "QVRA";

za::U64 indexKey(const sha256::Digest& key)
{
    za::U64 prefix;
    ZA_MEMCPY(&prefix, key.bytes, sizeof(prefix));
    return prefix;
}

void storeBake(const BakeJob& job, const sha256::Digest& key, const za::Vector<unsigned char>& vis, za::String loose)
{
    za::Vector<char> data;
    data.resize(sizeof(key.bytes) + vis.size());
    ZA_MEMCPY(data.data(), key.bytes, sizeof(key.bytes));
    ZA_MEMCPY(data.data() + sizeof(key.bytes), vis.data(), vis.size());
    diskcache::writePacked(diskcache::Product::AO,
                           buildName().cStr(),
                           indexKey(key),
                           recordMagic,
                           static_cast<unsigned>(job.numverts),
                           static_cast<unsigned>(job.numposes),
                           data.data(),
                           data.size(),
                           ZA_MOVE(loose));
}
} // namespace

FileRead readBake(const BakeJob& job, const sha256::Digest& key, za::Vector<unsigned char>& vis)
{
    za::Vector<char> data;
    unsigned         verts, poses;
    if (diskcache::lookupPacked(diskcache::Product::AO, buildName().cStr(), indexKey(key), recordMagic, verts, poses, data))
    {
        const za::SizeT count = static_cast<za::SizeT>(job.numposes) * job.numverts;
        if (verts != static_cast<unsigned>(job.numverts) || poses != static_cast<unsigned>(job.numposes) ||
            data.size() != sizeof(key.bytes) + count || ZA_MEMCMP(data.data(), key.bytes, sizeof(key.bytes)) != 0)
        {
            return FileRead::Rejected;
        }
        vis.resize(count);
        ZA_MEMCPY(vis.data(), data.data() + sizeof(key.bytes), count);
        return FileRead::Read;
    }

    za::String     path   = fileFor(key);
    const FileRead result = readLoose(path, job, key, vis);
    if (result == FileRead::Read)
    {
        storeBake(job, key, vis, ZA_MOVE(path));
    }
    return result;
}

void queueBakeWrite(const BakeJob& job, const sha256::Digest& key)
{
    storeBake(job, key, job.vis, {});
}

} // namespace qvr::ao::detail
