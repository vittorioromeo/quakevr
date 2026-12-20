// vr_water.cpp -- see vr_water.hpp.

#include "vr_water.hpp"
#include <stddef.h>
#include <stdlib.h>
#include "q_types.h"
#include "cvar_type.h"
#include "client_seat.h"
#include "vr_gatepicture.hpp"
#include "vr_geom.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_envmap.hpp"
#include "vr_portals.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_water.hpp"
#include "tunables/vr_tunables_misc_l.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "vr_lowceil.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_water.hpp"
#include "vr_testkit.hpp"
#include <stdio.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "view.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_stereo.hpp"
#include "vr_jobs.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"

#include "Zancle/Algorithm/Count.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Chrono/Time.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Llround.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_core.h"
#include "vr_api_runtime.h"
#include "q_gltypes.h"
#include "vr_api_render.h"


extern "C" za::SizeT gl_bmodel_vbo_size; // r_brush.c

namespace qvr::water
{
namespace
{

// ----------------------------------------------------------------------------
// Where the liquids are, for the caustics: a 3D texture over the box round the map's water and slime leaves, 1 in
// them, linearly filtered, 0 past its border. The shader reads it a cell out from a surface, on the side it is seen
// from: the floors and walls of a pool are lit, a dry ledge over the water or the far side of a pool's wall not.

GLuint          volumeTex             = 0;
const qmodel_t* volumeModel           = nullptr;
char            volumeName[MAX_QPATH] = {};
bool            volumeWet             = false;
float           volumeOrigin[3]       = {};
float           volumeScale[3]        = {};
float           volumeCell            = 16.f;

// A water or slime leaf, not a teleport's (the thin water brush a teleport's face is on).
bool wetLeaf(const qmodel_t* m, const mleaf_t* leaf)
{
    if (const int kind = worldtrace::liquidKind(leaf->contents);
        kind != CONTENTS_WATER && kind != CONTENTS_SLIME) // (a current: water)
    {
        return false;
    }
    bool liquid = false, tele = false;
    for (int i = 0; i < leaf->nummarksurfaces; i++)
    {
        const int s = leaf->firstmarksurface[i];
        if (s < 0 || s >= m->numsurfaces)
        {
            continue;
        }
        const int flags = m->surfaces[s].flags;
        tele |= (flags & SURF_DRAWTELE) != 0;
        liquid |= (flags & (SURF_DRAWWATER | SURF_DRAWSLIME)) != 0;
    }
    return liquid || !tele;
}

// A box of the volume's cells (each axis lo to hi, hi excluded).
struct CellBox
{
    int lo[3];
    int hi[3];
};

// What buildVolume fills its texels by: the cells' centres (as the point test takes them) and what they go to.
struct VolumeFill
{
    qmodel_t*                  m;
    const za::Vector<char>&    wet;
    za::Vector<unsigned char>& texels;
    int                        nx, ny;
    float                      cell;
    bool                       hasFloods = false;
    glm::vec3                  floodLo{0.f}, floodHi{0.f};
    int                        ox{0}, oy{0}, oz{0};

    // The centre of cell `i` along `axis`: the very float the point test was given (the same expression).
    [[nodiscard]] float centre(int axis, int i) const
    {
        return volumeOrigin[axis] + (i + 0.5f) * cell;
    }

    void set(int x, int y, int z, const mleaf_t* leaf) const
    {
        const za::PtrDiffT li    = leaf - m->leafs;
        bool               isWet = li >= 0 && li <= m->numleafs && wet[li] != 0;
        if (hasFloods)
        {
            const glm::vec3 p{centre(0, x), centre(1, y), centre(2, z)};
            const bool      inFloodBox = p.x >= floodLo.x && p.x <= floodHi.x && p.y >= floodLo.y && p.y <= floodHi.y &&
                                         p.z >= floodLo.z && p.z <= floodHi.z;
            if (isWet || inFloodBox)
            {
                const int c = geomodwater::contents(&p.x, isWet ? CONTENTS_WATER : CONTENTS_EMPTY);
                isWet       = (c == CONTENTS_WATER || c == CONTENTS_SLIME);
            }
        }
        texels[(static_cast<za::SizeT>(z - oz) * ny + (y - oy)) * nx + (x - ox)] = isWet ? 255 : 0;
    }

    // The cells of `box`, from `node` down: a whole box goes to the side of a node's plane all its centres are on,
    // the whole box takes a leaf's; one the plane may cut is halved, down to a cell, which takes the point test's own
    // leaf (Mod_PointInLeaf from the root). The texels a point test of every cell gave (FNV hash: developer 1), in
    // a few thousand box tests and the cells along the planes' cuts instead of a descent for each of up to 4M cells.
    void fill(const mnode_t* node, const CellBox& box) const
    {
        while (node->contents >= 0)
        {
            // The plane's distance over the box's centres (a linear function: the extremes at its corners, the centres
            // growing with the index along each axis), in double; a float's test (DotProduct less dist) is within
            // `slack` of it.
            const mplane_t* plane = node->plane;
            double lo = -static_cast<double>(plane->dist), hi = lo, size = za::abs(static_cast<double>(plane->dist));
            for (int a = 0; a < 3; a++)
            {
                const double n  = plane->normal[a];
                const double c0 = centre(a, box.lo[a]), c1 = centre(a, box.hi[a] - 1);
                lo += za::min(n * c0, n * c1);
                hi += za::max(n * c0, n * c1);
                size += za::max(za::abs(n * c0), za::abs(n * c1));
            }
            const double slack = size * 1e-5 + 1e-6; // (the float test's rounding: a few times 2^-24 of `size`)
            if (lo > slack)
            {
                node = node->children[0]; // all in front (d > 0)
            }
            else if (hi < -slack)
            {
                node = node->children[1]; // all behind
            }
            else
            {
                int widest = 0;
                for (int a = 1; a < 3; a++)
                {
                    if (box.hi[a] - box.lo[a] > box.hi[widest] - box.lo[widest])
                    {
                        widest = a;
                    }
                }
                if (box.hi[widest] - box.lo[widest] == 1)
                {
                    // One cell on (or about) the plane: the point test itself.
                    vec3_t p = {centre(0, box.lo[0]), centre(1, box.lo[1]), centre(2, box.lo[2])};
                    set(box.lo[0], box.lo[1], box.lo[2], Mod_PointInLeaf(p, m));
                    return;
                }
                const int mid   = (box.lo[widest] + box.hi[widest]) / 2;
                CellBox   half  = box;
                half.hi[widest] = mid;
                fill(node, half);
                half            = box;
                half.lo[widest] = mid;
                fill(node, half);
                return;
            }
        }
        const mleaf_t*     leaf    = reinterpret_cast<const mleaf_t*>(node);
        const za::PtrDiffT li      = leaf - m->leafs;
        const bool         leafWet = li >= 0 && li <= m->numleafs && wet[li] != 0;
        const bool boxHitsFlood    = hasFloods &&
                                     (leafWet ||
                                      (centre(0, box.hi[0] - 1) >= floodLo.x && centre(0, box.lo[0]) <= floodHi.x &&
                                       centre(1, box.hi[1] - 1) >= floodLo.y && centre(1, box.lo[1]) <= floodHi.y &&
                                       centre(2, box.hi[2] - 1) >= floodLo.z && centre(2, box.lo[2]) <= floodHi.z));
        if (!boxHitsFlood)
        {
            const unsigned char val = leafWet ? 255 : 0;
            for (int z = box.lo[2]; z < box.hi[2]; z++)
            {
                for (int y = box.lo[1]; y < box.hi[1]; y++)
                {
                    ZA_MEMSET(&texels[(static_cast<za::SizeT>(z - oz) * ny + (y - oy)) * nx + (box.lo[0] - ox)],
                              val,
                              static_cast<za::SizeT>(box.hi[0] - box.lo[0]));
                }
            }
            return;
        }
        for (int z = box.lo[2]; z < box.hi[2]; z++)
        {
            for (int y = box.lo[1]; y < box.hi[1]; y++)
            {
                for (int x = box.lo[0]; x < box.hi[0]; x++)
                {
                    set(x, y, z, leaf);
                }
            }
        }
    }
};

jobs::Site layersSite{"water volume"}; // (its parallelFor: vr_jobs_sites)
jobs::Site meshSite{"water mesh"};     // (buildMesh's rims and faces, a face at a time: vr_jobs_sites)

// All seats sample the same caustics texture. A map reload can reuse the same model and name.
struct VolumeGeneration
{
    int       map{-1};
    za::U32   floods{~0u};
    za::U32   cells{~0u};    // the floods' cells it was filled with (geomodwater::meshGeneration)
    unsigned  carve{0};      // ... and the carved boxes' version
    double    filledAt{0.0}; // ... and the moment (realtime: the rising floods' heights)
    double    lastFloodBuild{-1.0};
    int       dims[3]{0, 0, 0};
    bool      hasFloods{false};
    glm::vec3 floodLo{0.f}, floodHi{0.f};
    glm::vec3 moon{0.f}; // the way to the map's moon (readMoon; z 0: none)
    // (vr_geomodwater_test volume) its updates' times and, with checkOn, each one against all of it filled anew
    VolumeCheck check;
    bool        checkOn{false};
};
VolumeGeneration volumeGeneration{};

// The map's wet leaves (wetLeaf: kept for its updates), and an update's buffers.
struct VolumeScratch
{
    za::Vector<char>                   wet;
    za::Vector<geomodwater::PassedBox> passed;
    za::Vector<unsigned char>          texels;
    auto                               members()
    {
        return mem::list(wet, passed, texels);
    }
};
mem::Cache<VolumeScratch> volumeScratch{"water volume", mem::MapChange};

void buildVolume(qmodel_t* m)
{
    volumeModel = m;
    q_strlcpy(volumeName, m->name, sizeof(volumeName));
    volumeWet                  = false;
    volumeGeneration.dims[0]   = 0;
    volumeGeneration.dims[1]   = 0;
    volumeGeneration.dims[2]   = 0;
    volumeGeneration.hasFloods = false;

    za::Vector<char>& wet = volumeScratch.wet;
    wet.assign(static_cast<za::SizeT>(m->numleafs) + 1, 0);
    float mins[3] = {1e9f, 1e9f, 1e9f}, maxs[3] = {-1e9f, -1e9f, -1e9f};
    for (int i = 0; i <= m->numleafs; i++)
    {
        const mleaf_t* leaf = m->leafs + i;
        if (!wetLeaf(m, leaf))
        {
            continue;
        }
        wet[i]    = 1;
        volumeWet = true;
        for (int a = 0; a < 3; a++)
        {
            mins[a] = za::min(mins[a], leaf->minmaxs[a]);
            maxs[a] = za::max(maxs[a], leaf->minmaxs[3 + a]);
        }
    }
    glm::vec3  floodLo{0.f}, floodHi{0.f};
    const bool hasFloods = geomodwater::bounds(floodLo, floodHi);
    if (hasFloods && floodLo.x <= floodHi.x)
    {
        floodLo -= glm::vec3{16.f};
        floodHi += glm::vec3{16.f};
        volumeWet = true;
        for (int a = 0; a < 3; a++)
        {
            mins[a] = za::min(mins[a], floodLo[a]);
            maxs[a] = za::max(maxs[a], floodHi[a]);
        }
    }
    if (!volumeWet)
    {
        return;
    }

    // 16-unit cells, coarser for big water (at most 256 a side, 4M cells); a cell of margin all round.
    float cell = 16.f;
    int   dims[3];
    for (;;)
    {
        za::SizeT total = 1;
        bool      fits  = true;
        for (int a = 0; a < 3; a++)
        {
            dims[a] = static_cast<int>(za::ceil((maxs[a] - mins[a]) / cell)) + 2;
            fits &= dims[a] <= 256;
            total *= static_cast<za::SizeT>(dims[a]);
        }
        if (fits && total <= (4u << 20))
        {
            break;
        }
        cell *= 1.25f;
    }
    for (int a = 0; a < 3; a++)
    {
        volumeOrigin[a] = mins[a] - cell;
        volumeScale[a]  = 1.f / (dims[a] * cell);
    }

    volumeCell                 = cell;
    volumeGeneration.dims[0]   = dims[0];
    volumeGeneration.dims[1]   = dims[1];
    volumeGeneration.dims[2]   = dims[2];
    volumeGeneration.hasFloods = hasFloods && floodLo.x <= floodHi.x;
    volumeGeneration.floodLo   = floodLo;
    volumeGeneration.floodHi   = floodHi;

    const int                 nx = dims[0], ny = dims[1], nz = dims[2];
    za::Vector<unsigned char> texels(static_cast<za::SizeT>(nx) * ny * nz);
    // Up to 4M cells, each the leaf its centre is in (a descent of the BSP tree each: 80-90 ms for e1m1 on one thread,
    // before 2026-10-12): boxes of cells down the tree instead (VolumeFill::fill), the layers shared out among the
    // game's threads (vr_jobs.hpp), each writing its own (the model only read), all done before the upload. The same
    // texels.
    const VolumeFill volume{m, wet, texels, nx, ny, cell, hasFloods, floodLo, floodHi};
    const za::Clock  clock;
    jobs::parallelFor(layersSite, static_cast<za::SizeT>(nz), 1, [&](za::SizeT z0, za::SizeT z1) {
        volume.fill(m->nodes, CellBox{{0, 0, static_cast<int>(z0)}, {nx, ny, static_cast<int>(z1)}});
    });
    const double ms   = static_cast<double>(clock.getElapsedTime().asMicroseconds()) / 1e3;
    za::U32      hash = 2166136261u; // (FNV-1a: the same texels whatever the threads, developer 1)
    if (developer.value)
    {
        for (const unsigned char t : texels)
        {
            hash = (hash ^ t) * 16777619u;
        }
    }

    if (!volumeTex)
    {
        glGenTextures(1, &volumeTex);
    }
    GL_BindNative(GL_TEXTURE7, GL_TEXTURE_3D, volumeTex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    GL_TexImage3DFunc(GL_TEXTURE_3D, 0, GL_R8, nx, ny, nz, 0, GL_RED, GL_UNSIGNED_BYTE, texels.data());
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER);
    const float border[4] = {0.f, 0.f, 0.f, 0.f};
    glTexParameterfv(GL_TEXTURE_3D, GL_TEXTURE_BORDER_COLOR, border);
    GL_ObjectLabelFunc(GL_TEXTURE, volumeTex, -1, "vr liquid volume");
    Con_DPrintf("VR water: liquid volume %d x %d x %d, %g-unit cells from %g %g %g (%.1f ms, %d workers; texels %08x)\n",
                nx,
                ny,
                nz,
                cell,
                volumeOrigin[0],
                volumeOrigin[1],
                volumeOrigin[2],
                ms,
                jobs::workers(),
                hash);
}

// Incremental caustics sub-volume update when geomodwater floods/drains within the existing 3D texture bounds.
// Avoids rebuilding and re-uploading up to 4M voxels on the main thread during grenade destruction.
[[nodiscard]] bool tryUpdateVolumeSubBox(qmodel_t* m)
{
    if (!volumeTex || !volumeWet || volumeGeneration.dims[0] <= 0 || volumeGeneration.dims[1] <= 0 ||
        volumeGeneration.dims[2] <= 0 || volumeCell <= 0.f)
    {
        return false;
    }
    glm::vec3  curLo{0.f}, curHi{0.f};
    const bool curHas = geomodwater::bounds(curLo, curHi) && curLo.x <= curHi.x;
    if (curHas)
    {
        curLo -= glm::vec3{16.f};
        curHi += glm::vec3{16.f};
    }
    const bool prevHas = volumeGeneration.hasFloods;
    if (!curHas && !prevHas)
    {
        return true;
    }
    glm::vec3 dirtyLo = curHas ? curLo : volumeGeneration.floodLo;
    glm::vec3 dirtyHi = curHas ? curHi : volumeGeneration.floodHi;
    if (curHas && prevHas)
    {
        dirtyLo = glm::min(dirtyLo, volumeGeneration.floodLo);
        dirtyHi = glm::max(dirtyHi, volumeGeneration.floodHi);
    }
    for (int a = 0; a < 3; a++)
    {
        const float volHi = volumeOrigin[a] + static_cast<float>(volumeGeneration.dims[a]) * volumeCell;
        if (dirtyLo[a] < volumeOrigin[a] || dirtyHi[a] > volHi)
        {
            return false; // flood expanded outside current 3D volume bounds: full rebuild needed
        }
    }
    int lo[3], hi[3];
    for (int a = 0; a < 3; a++)
    {
        lo[a] = za::clamp(static_cast<int>(za::floor((dirtyLo[a] - volumeOrigin[a]) / volumeCell)),
                          0,
                          volumeGeneration.dims[a]);
        hi[a] = za::clamp(static_cast<int>(za::ceil((dirtyHi[a] - volumeOrigin[a]) / volumeCell)),
                          0,
                          volumeGeneration.dims[a]);
    }
    const int sx = hi[0] - lo[0], sy = hi[1] - lo[1], sz = hi[2] - lo[2];
    if (sx > 0 && sy > 0 && sz > 0)
    {
        za::Vector<char> wet(static_cast<za::SizeT>(m->numleafs) + 1, 0);
        for (int i = 0; i <= m->numleafs; i++)
        {
            if (wetLeaf(m, m->leafs + i))
            {
                wet[i] = 1;
            }
        }
        za::Vector<unsigned char> subTexels(static_cast<za::SizeT>(sx) * sy * sz);
        const VolumeFill volume{m, wet, subTexels, sx, sy, volumeCell, curHas, curLo, curHi, lo[0], lo[1], lo[2]};
        if (sz >= 4)
        {
            jobs::parallelFor(layersSite,
                              static_cast<za::SizeT>(sz),
                              1,
                              [&](za::SizeT z0, za::SizeT z1)
            {
                volume.fill(m->nodes,
                            CellBox{{lo[0], lo[1], lo[2] + static_cast<int>(z0)},
                                    {hi[0], hi[1], lo[2] + static_cast<int>(z1)}});
            });
        }
        else
        {
            volume.fill(m->nodes, CellBox{{lo[0], lo[1], lo[2]}, {hi[0], hi[1], hi[2]}});
        }
        GL_BindNative(GL_TEXTURE7, GL_TEXTURE_3D, volumeTex);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        GL_TexSubImage3DFunc(GL_TEXTURE_3D, 0, lo[0], lo[1], lo[2], sx, sy, sz, GL_RED, GL_UNSIGNED_BYTE, subTexels.data());
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    }
    volumeGeneration.hasFloods = curHas;
    volumeGeneration.floodLo   = curLo;
    volumeGeneration.floodHi   = curHi;
    return true;
}

// Where the map's moon is (the worldspawn's "_qvr_moon" "<yaw> <height>", degrees; the hub's): the water's glints run
// towards it (LiquidShade) instead of from straight above. z 0: none.
void readMoon(const qmodel_t* m)
{
    volumeGeneration.moon = glm::vec3{0.f};
    const char* data      = m->entities ? COM_Parse(m->entities) : nullptr; // (the worldspawn's opening brace)
    while (data && (data = COM_Parse(data)) && com_token[0] != '}')
    {
        const bool wanted = !ZA_STRCMP(com_token, "_qvr_moon");
        float      yaw = 0.f, height = 0.f;
        data = COM_Parse(data);
        if (data && wanted && sscanf(com_token, "%f %f", &yaw, &height) == 2 && height > 0.f)
        {
            const float h = glm::radians(za::min(height, 90.f)), y = glm::radians(yaw);
            volumeGeneration.moon = {za::cos(h) * za::cos(y), za::cos(h) * za::sin(y), za::sin(h)};
        }
    }
}

// A flood rising: only the texels its surface passed since the volume was filled have changed. They alone are filled,
// with what filling the whole of the floods' box (tryUpdateVolumeSubBox: ~1.5 ms every 0.12 s, waited for) gave them.
// False: more than the heights changed (the floods' cells, a carve).
[[nodiscard]] bool tryUpdateVolumePassed(qmodel_t* m)
{
    VolumeGeneration& g = volumeGeneration;
    if (!volumeTex || !volumeWet || !g.hasFloods || g.cells != geomodwater::meshGeneration() ||
        g.carve != geomod::version() || volumeScratch.wet.size() != static_cast<za::SizeT>(m->numleafs) + 1)
    {
        return false;
    }
    geomodwater::passedSince(g.filledAt, realtime, volumeScratch.passed);
    bool uploading = false;
    for (const geomodwater::PassedBox& box : volumeScratch.passed)
    {
        int lo[3], hi[3];
        for (int a = 0; a < 3; a++)
        {
            // The texels whose centres are in the box (set): a surface rising 4 units passes one layer in four updates.
            constexpr float slack = 0.01f; // (the centres' rounding)
            lo[a] = za::clamp(static_cast<int>(za::ceil((box.lo[a] - slack - volumeOrigin[a]) / volumeCell - 0.5f)),
                              0,
                              g.dims[a]);
            hi[a] = za::clamp(static_cast<int>(za::floor((box.hi[a] + slack - volumeOrigin[a]) / volumeCell - 0.5f)) + 1,
                              0,
                              g.dims[a]);
        }
        const int sx = hi[0] - lo[0], sy = hi[1] - lo[1], sz = hi[2] - lo[2];
        if (sx <= 0 || sy <= 0 || sz <= 0)
        {
            continue;
        }
        za::Vector<unsigned char>& texels = volumeScratch.texels;
        texels.clear();
        texels.resize(static_cast<za::SizeT>(sx) * sy * sz);
        const VolumeFill
            volume{m, volumeScratch.wet, texels, sx, sy, volumeCell, true, g.floodLo, g.floodHi, lo[0], lo[1], lo[2]};
        jobs::parallelFor(layersSite,
                          static_cast<za::SizeT>(sy),
                          4,
                          [&](za::SizeT y0, za::SizeT y1)
        {
            volume.fill(m->nodes,
                        CellBox{{lo[0], lo[1] + static_cast<int>(y0), lo[2]}, {hi[0], lo[1] + static_cast<int>(y1), hi[2]}});
        });
        if (!uploading)
        {
            GL_BindNative(GL_TEXTURE7, GL_TEXTURE_3D, volumeTex);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            uploading = true;
        }
        GL_TexSubImage3DFunc(GL_TEXTURE_3D, 0, lo[0], lo[1], lo[2], sx, sy, sz, GL_RED, GL_UNSIGNED_BYTE, texels.data());
    }
    if (uploading)
    {
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    }
    return true;
}

// What the volume holds now, noted for the next update.
void volumeFilled(za::U32 floods)
{
    volumeGeneration.floods         = floods;
    volumeGeneration.cells          = geomodwater::meshGeneration();
    volumeGeneration.carve          = geomod::version();
    volumeGeneration.filledAt       = realtime;
    volumeGeneration.lastFloodBuild = realtime;
}

// The test's: the volume on the card against all of it filled anew, as it is this frame.
void checkVolume(qmodel_t* m, bool passed)
{
#ifndef __ANDROID__
    const VolumeGeneration& g = volumeGeneration;
    if (!volumeTex || !volumeWet || g.dims[0] <= 0)
    {
        return;
    }
    const za::SizeT           n = static_cast<za::SizeT>(g.dims[0]) * g.dims[1] * g.dims[2];
    za::Vector<unsigned char> want(n), have(n);
    const VolumeFill volume{m, volumeScratch.wet, want, g.dims[0], g.dims[1], volumeCell, g.hasFloods, g.floodLo, g.floodHi};
    volume.fill(m->nodes, CellBox{{0, 0, 0}, {g.dims[0], g.dims[1], g.dims[2]}});
    GL_BindNative(GL_TEXTURE7, GL_TEXTURE_3D, volumeTex);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glGetTexImage(GL_TEXTURE_3D, 0, GL_RED, GL_UNSIGNED_BYTE, have.data());
    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    volumeGeneration.check.updates++;
    volumeGeneration.check.passed += passed ? 1 : 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        volumeGeneration.check.wrong += have[i] != want[i] ? 1 : 0;
        volumeGeneration.check.wet = i == 0 ? (want[i] ? 1 : 0) : volumeGeneration.check.wet + (want[i] ? 1 : 0);
    }
#else
    (void)m;
    (void)passed;
#endif
}

void ensureVolume()
{
    qmodel_t* m = cl.worldmodel;
    if (!m)
    {
        return;
    }
    const int     curMap    = worldGeneration();
    const za::U32 curFloods = geomodwater::volumeGeneration();
    const bool    sameMap   = m == volumeModel && ZA_STRCMP(m->name, volumeName) == 0 && volumeGeneration.map == curMap;
    if (!sameMap)
    {
        readMoon(m);
        buildVolume(m);
        volumeGeneration.map = curMap;
        volumeFilled(curFloods);
    }
    else if (volumeGeneration.floods != curFloods)
    {
        if (vr_water_caustics.value > 0.f &&
            (volumeGeneration.lastFloodBuild < 0.0 || realtime - volumeGeneration.lastFloodBuild >= 0.1))
        {
            const double t0     = Sys_DoubleTime();
            const bool   passed = tryUpdateVolumePassed(m);
            if (!passed && !tryUpdateVolumeSubBox(m))
            {
                buildVolume(m);
            }
            double& worst = passed ? volumeGeneration.check.passedMsWorst : volumeGeneration.check.boxMsWorst;
            worst         = za::max(worst, (Sys_DoubleTime() - t0) * 1000.0);
            volumeFilled(curFloods);
            if (volumeGeneration.checkOn)
            {
                checkVolume(m, passed);
            }
        }
    }
}

// Unit 6 reads the opaque scene (refraction) and nothing else: smoothly, clamped.
GLuint linearSampler = 0;

void ensureSampler()
{
    if (linearSampler)
    {
        return;
    }
    GL_GenSamplersFunc(1, &linearSampler);
    GL_SamplerParameteriFunc(linearSampler, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    GL_SamplerParameteriFunc(linearSampler, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    GL_SamplerParameteriFunc(linearSampler, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    GL_SamplerParameteriFunc(linearSampler, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    GL_BindSamplerFunc(6, linearSampler);
}

// How far the opaque scene is, for the refraction (unit 8): what is in front of a translucent liquid's surface is not
// read through it (gl_shaders.h, LiquidRefract); and for the soft particles and sprites (vr_particles.cpp:
// opaqueSceneDistances). Made once a view, as the first translucent liquid draws (or, with none, as the particles
// draw after the translucent pass), by a small pass: the scene's depth/stencil is the target then (depth tested, its
// stencil written), which a shader may not read. Half the size, in R32F, each texel the distance (along the view) of
// the nearest of its four: at 3292 x 3524 it reads the 46 MB of depth once and writes 12 MB. Multisampled depth
// (vid_fsaa, the particles only): its first sample.
constexpr const char* distanceVs = gfx::fullscreenTriangleVs;

constexpr const char* distanceFs = R"(#version 430
#ifdef MULTISAMPLED
layout(binding = 0) uniform sampler2DMS Depth;
#define DEPTH_SIZE textureSize(Depth)
#else
layout(binding = 0) uniform sampler2D Depth;
#define DEPTH_SIZE textureSize(Depth, 0)
#endif
layout(location = 0) uniform vec3 Proj; // clip z = x * w + y; z 1: depth is clip z (reversed Z), 0: (clip z + 1) / 2
layout(location = 0) out float Out;
void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy) * 2;
    ivec2 last = DEPTH_SIZE - 1;
    float a = texelFetch(Depth, min(p, last), 0).r;
    float b = texelFetch(Depth, min(p + ivec2(1, 0), last), 0).r;
    float c = texelFetch(Depth, min(p + ivec2(0, 1), last), 0).r;
    float d = texelFetch(Depth, min(p + ivec2(1, 1), last), 0).r;
    float z = Proj.z > 0.5 ? max(max(a, b), max(c, d)) : min(min(a, b), min(c, d)) * 2.0 - 1.0;
    Out = Proj.y / (z - Proj.x);
}
)";

GLuint distanceProgram   = 0;
bool   distanceFailed    = false;
GLuint distanceProgramMs = 0; // from multisampled depth
bool   distanceFailedMs  = false;

// Two, used in turn: the next view's does not wait for the last one's reads.
struct Distances
{
    GLuint texture = 0;
    GLuint fbo     = 0;
    int    width = 0, height = 0;
};
// Two for the eyes, two for the window's spectator camera (vr_window.cpp): each pair keeps its size.
Distances distances[4];
int       distancesIndex   = 0;
int       distancesTurn[2] = {0, 0};
int       distancesFrame   = -1; // r_framecount the current one is for (one a view: each eye)

// This view's distances from the depth texture `source` (made now if not yet: then `restore` puts back the framebuffer
// drawn to), 0 if there is none.
// What makeDistances last sized its target for, per slot (the eyes', the spectator camera's).
// (Each eye's, as single-pass stereo gives each eye its own depth texture; the spectator camera's.)
struct SizedDistances
{
    GLuint source[3]      = {};
    GLint  sourceWidth[3] = {}, sourceHeight[3] = {};
    int    vidWidth[3] = {}, vidHeight[3] = {};
    int serial[3] = {}; // gl_framebufs_serial: the window's made again at another size for the same vid (vr_flat_render_scale)
};
SizedDistances sizedDistances;

// The scene distances' program (one sample or several), unless made or failed already.
void makeDistanceProgram(bool multisampled)
{
    GLuint& program = multisampled ? distanceProgramMs : distanceProgram;
    bool&   failed  = multisampled ? distanceFailedMs : distanceFailed;
    if (program || failed)
    {
        return;
    }
    za::String fs = distanceFs;
    if (multisampled)
    {
        fs.insert(fs.find('\n') + 1, "#define MULTISAMPLED\n");
    }
    program = gfx::glProgram(distanceVs, fs.cStr(), "vr scene distances");
    failed  = !program;
    gfx::ownDeferred(program, &failed);
}

GLuint makeDistances(GLuint source, bool multisampled, void (*restore)())
{
    if (portals::viewing())
    {
        return 0; // (the depth through a teleporter is oblique: no distances to be had from it)
    }
    bool& failed = multisampled ? distanceFailedMs : distanceFailed;
    if (!source || failed)
    {
        return 0;
    }
    if (distancesFrame == r_framecount && distances[distancesIndex].texture)
    {
        return distances[distancesIndex].texture;
    }
    GLuint& program = multisampled ? distanceProgramMs : distanceProgram;
    if (!program)
    {
        makeDistanceProgram(multisampled);
        if (failed)
        {
            return 0;
        }
    }
    const GLenum sourceTarget = multisampled ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D;

    // The scene's size: the framebuffers' (vid's while they were made: an eye's, or the window's), asked of GL only
    // for another texture (a query a view cost a quarter of a millisecond of CPU), or another size of vid: GL
    // reuses a deleted texture's name, so framebuffers made anew at another size (vr_render_scale, the window) can
    // come back under the same name.
    // (One for the eyes' size, one for the window's views: the spectator camera's, or mixedseats' desk seat's flat
    // view, drawn after the eyes: sharing the eyes' slot, its other size made the texture again and asked GL its
    // source's size every view, a glGet stall of 4-5 ms in the next view's liquids.)
    const bool windowView   = stereo::isWindowView();
    const int  slot         = windowView ? 1 : 0;
    const int  sized        = windowView ? 2 : stereo::eye() & 1;
    GLuint&    sizedSource  = sizedDistances.source[sized];
    GLint&     sourceWidth  = sizedDistances.sourceWidth[sized];
    GLint&     sourceHeight = sizedDistances.sourceHeight[sized];
    if (source != sizedSource || vid.width != sizedDistances.vidWidth[sized] ||
        vid.height != sizedDistances.vidHeight[sized] || gl_framebufs_serial != sizedDistances.serial[sized])
    {
        sizedDistances.serial[sized]    = gl_framebufs_serial;
        sizedDistances.vidWidth[sized]  = vid.width;
        sizedDistances.vidHeight[sized] = vid.height;
        GL_BindNative(GL_TEXTURE0, sourceTarget, source);
        glGetTexLevelParameteriv(sourceTarget, 0, GL_TEXTURE_WIDTH, &sourceWidth);
        glGetTexLevelParameteriv(sourceTarget, 0, GL_TEXTURE_HEIGHT, &sourceHeight);
        sizedSource = source;
    }
    if (sourceWidth <= 0 || sourceHeight <= 0)
    {
        return 0;
    }
    const int width = (sourceWidth + 1) / 2, height = (sourceHeight + 1) / 2;

    distancesTurn[slot] ^= 1;
    distancesIndex    = slot * 2 + distancesTurn[slot];
    Distances& target = distances[distancesIndex];
    if (!target.texture || width != target.width || height != target.height)
    {
        if (target.texture)
        {
            GL_DeleteFramebuffersFunc(1, &target.fbo);
            GL_DeleteNativeTexture(target.texture);
        }
        glGenTextures(1, &target.texture);
        GL_BindNative(GL_TEXTURE8, GL_TEXTURE_2D, target.texture);
        GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, GL_R32F, width, height);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
        GL_ObjectLabelFunc(GL_TEXTURE, target.texture, -1, "vr scene distances");
        GL_GenFramebuffersFunc(1, &target.fbo);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, target.texture, 0);
        target.width  = width;
        target.height = height;
    }

    // Into its own framebuffer (no depth or stencil: the tests pass), then back to the pass's: the half of the scene's
    // viewport (from the corner: the readers' pixels), all of it but under dynamic resolution (its targets allocated at
    // its ceiling, a part of them drawn: stereo::ViewSize; the readers keep to the part, SceneViewport).
    int viewport[4];
    R_SceneViewport(viewport);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
    glViewport(0, 0, za::min(width, (viewport[0] + viewport[2] + 1) / 2), za::min(height, (viewport[1] + viewport[3] + 1) / 2));
    GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
    GL_UseProgram(program);
    GL_BindNative(GL_TEXTURE0, sourceTarget, source);
    GL_Uniform3fFunc(0, r_matproj[0 * 4 + 2], r_matproj[3 * 4 + 2], gl_clipcontrol_able ? 1.f : 0.f);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    restore();
    distancesFrame = r_framecount;
    return target.texture;
}

// The liquids' (unit 8), as a pass of them draws: for the refraction (translucent ones), and the shoreline foam (any,
// multisampled too). Made before opaque liquids draw, they are not in it: it is made again for whatever reads it
// later in the view (the translucent liquids, the soft particles, the haze), with them.
GLuint sceneDistances(bool translucent)
{
    const bool refract = translucent && r_framedata.water[2] > 0.f;
    if (r_framedata.causticsscale[3] == 0.f || (!refract && r_framedata.water3[0] <= 0.f))
    {
        return 0;
    }
    GLuint color = 0, depth = 0;
    int    samples = 1, viewport[4];
    VR_SceneTarget(&color, &depth, &samples, viewport);
    const GLuint made = makeDistances(depth, samples > 1, translucent ? R_RestoreTranslucentTarget : R_SetupGL);
    if (!translucent)
    {
        distancesFrame = -1; // the opaque liquids are about to be drawn into the depth
    }
    return made;
}

// ----------------------------------------------------------------------------
// Geometric waves (vr_water_geo_waves): the level faces of the world's water, slime and lava are cut by a world grid
// (vr_water_geo_cell units) as a map's first view is drawn, into vertex and index buffers of their own; the liquid
// programs' vertex shaders raise each vertex by the swells (gl_shaders.h, LiquidSwell) times its pin. The pin is 0 on
// a pool's rim, where the liquid meets a wall or another kind of liquid, rising to 1 kPinDistance units in: no gap
// opens there. Faces sharing an edge cut it alike (the grid is the world's, a cut point is computed the same from
// either face), and the pin is a function of the place alone, so they move together; a face's top and underside
// too. The swells fade out from half kFadeEnd to kFadeEnd units from the eye (in the shaders); a face wholly past
// that is drawn as its plain polygon. What is seen of it is picked each view (VR_WaterMarkVis: the PVS, the frustum,
// the side it's seen from), and r_world.c draws it with Ironwail's liquid programs in place of the world's own liquid
// faces (brush entities' liquids stay flat). The shading's normal and the fragments' positions stay the flat
// surface's (the swells are in LiquidWaves' normal): the faces only move on screen and in depth.

constexpr float kPinDistance = 32.f;
// (geoflood m2) A flood's light: its template face's lightmap this far inside that face's bounds (a luxel and a half
// at Quake's 16 units: past the wall's shadow at the pool's edge).
constexpr float floodLightInset = 24.f;
// ... a flood's polygon is cut along the lines the pool's lit faces within this of it end at, by so many lines at most
constexpr float     kFloodCutReach = 192.f;
constexpr za::SizeT kFloodCuts     = 16;
constexpr float     kFadeEnd       = 1024.f; // gl_shaders.h, LiquidDisplace
constexpr float kMaxSwell = 64.f; // the most the swells rise or sink (vr_water_geo_amplitude up to 24, lava 1.3 times), and the ripples (kMaxRipple)
constexpr za::SizeT kMaxCells = 2u << 20; // grid cells in a map at most (the cell grows past it)

struct MeshVert
{
    float    pos[3];
    float    st[4];
    float    lmofs;
    unsigned styles;
    float pin; // 0: not held (a sloped or vertical face), -1: a level face under more liquid; else 1 + how far the rim is, in units (up to kPinDistance)
};
static_assert(sizeof(MeshVert) == 40, "the vertex layout VR_WaterMeshBind gives");

struct MeshFace
{
    int      texnum = 0;
    unsigned full = 0, fullCount = 0; // its triangles, cut by the grid (a level face) or its polygon's fan
    unsigned flat = 0, flatCount = 0; // its polygon's fan (far away)
    float    mins[3] = {}, maxs[3] = {};
    float    normal[3] = {}, dist = 0.f; // facing where it is seen from
    int      firstLeaf = 0, numLeaves = 0;
    int      group    = -1;    // its level group's (a kind, a side, a height), -1: not level
    int      pvsFrame = -1;    // r_framecount it was last in the view's PVS (VR_WaterMarkVis)
    int      lava     = -1;    // its entry in Mesh::lava (the top of a level lava face), -1: none
    int      rise     = -1;    // (geomodwater) >= 0: rise index, <= -2: drain sheet index, -1: static map water
    bool     flood    = false; // (geomodwater2) a flood's surface (vr_geomod_water.cpp), not the map's own face
};

// (geoflood m2) A vertex of a flood's top face as floodLightCheck reads it: where it is, the luxel of its template's
// lightmap it reads (in that surface's own luxels), the flood face it is of.
struct FloodLightVert
{
    float pos[3];
    float luxel[2];
    float ref[2]; // (face -1: a vertex of the pool's own on a rim whose wall is gone) where the pool's light is taken
    int   surf, face;
};


struct Mesh
{
    const qmodel_t* model           = nullptr;
    char            name[MAX_QPATH] = {};
    int             visframe        = 0;   // r_visframecount last seen (R_NewMap sets it back to 0: rebuilt then)
    float           cell            = 0.f; // vr_water_geo_cell it was cut at
    bool            built           = false;
    GLuint          vbo = 0, ibo = 0;
    // (floodtime) The pair of buffers not in use: a floods' swap writes the new mesh into it and takes it, the pair in
    // use until then becomes the spare. No buffer name is made or freed at a swap (making one cost 0.3 to 1.2 ms on
    // the PC: glGenBuffers gives a value back, so the driver's own thread is waited for).
    GLuint               spareVbo = 0, spareIbo = 0;
    za::Vector<MeshFace> faces; // by texnum
    za::Vector<int>      leaves;
    // this view's: (first index, count) pairs, a texture's from ranges[texBegin[texnum]] to ranges[texEnd[texnum]]
    int                      framecount = -1;
    za::Vector<unsigned>     ranges;
    za::Vector<float>        rangeZ; // vertical Z offset per (first, count) range pair (0 for static/settled)
    za::Vector<int>          texBegin, texEnd;
    za::Vector<LavaTop>      lava;           // the heat haze's (vr_haze.cpp)
    za::Vector<ShoreSegment> shore;          // the shore's foam particles' (vr_particles.cpp shoreFoam)
    unsigned                 generation = 0; // made anew each build
    // (geomodwater2) the floods' surfaces it holds: their working out's generation and epoch, the rises held (a flag
    // a rise), the checks made with them
    za::U32                    floodGen = 0, floodEpoch = 0;
    bool                       floodsTaken = false;
    za::Vector<char>           floodRises;
    za::Vector<char>           floodDrains;
    FloodMeshStats             floodStats;
    za::Vector<FloodLightVert> floodLight; // (floodLightCheck's)
};
Mesh mesh;

using Poly = za::Vector<glm::vec3>;

bool lexLess(const glm::vec3& a, const glm::vec3& b)
{
    return a.x != b.x ? a.x < b.x : a.y != b.y ? a.y < b.y : a.z < b.z;
}

// Where edge a-b crosses the plane axis = at, the same whichever way round the edge is.
glm::vec3 cutPoint(glm::vec3 a, glm::vec3 b, int axis, float at)
{
    if (lexLess(b, a))
    {
        za::genericSwap(a, b);
    }
    const float t = (at - a[axis]) / (b[axis] - a[axis]);
    glm::vec3   p = a + (b - a) * t;
    p[axis]       = at;
    return p;
}

// Splits a convex polygon by the plane axis = at (points within 0.01 of it go to both sides).
void splitPoly(const Poly& in, int axis, float at, Poly& back, Poly& front)
{
    back.clear();
    front.clear();
    const za::SizeT n    = in.size();
    const auto      side = [&](const glm::vec3& p)
    {
        const float d = p[axis] - at;
        return d > 0.01f ? 1 : d < -0.01f ? -1 : 0;
    };
    for (za::SizeT i = 0; i < n; i++)
    {
        const glm::vec3& a  = in[i];
        const glm::vec3& b  = in[(i + 1) % n];
        const int        sa = side(a), sb = side(b);
        if (sa <= 0)
        {
            back.pushBack(a);
        }
        if (sa >= 0)
        {
            front.pushBack(a);
        }
        if (sa * sb < 0)
        {
            const glm::vec3 p = cutPoint(a, b, axis, at);
            back.pushBack(p);
            front.pushBack(p);
        }
    }
}

// Cuts a convex polygon along the grid lines of one axis (every `cell` units of the world), left to right.
void cutAlong(const Poly& poly, int axis, float cell, za::Vector<Poly>& out)
{
    float lo = 1e30f, hi = -1e30f;
    for (const glm::vec3& p : poly)
    {
        lo = za::min(lo, p[axis]);
        hi = za::max(hi, p[axis]);
    }
    Poly rest = poly, back, front;
    for (long long k = static_cast<long long>(za::ceil(lo / cell)); k * cell < hi; k++)
    {
        splitPoly(rest, axis, static_cast<float>(k * cell), back, front);
        if (back.size() >= 3)
        {
            out.pushBack(back);
        }
        rest.swap(front);
        if (rest.size() < 3)
        {
            return;
        }
    }
    out.pushBack(rest);
}

float cross2(const glm::vec2& a, const glm::vec2& b)
{
    return a.x * b.y - a.y * b.x;
}

// Items (faces, rim segments) bucketed by the xy cells their boxes cover: a point's cell lists every item whose box
// holds it (buildMesh's lookups, which went through every face or segment of a group: 2.2 s a load on vrstart's lake,
// 1/10th of its faces level water). The boxes' cells are found with the same arithmetic as the point's, so an item
// whose box holds the point is always in the point's cell.
struct XYBuckets
{
    float           x0 = 0.f, y0 = 0.f, inv = 1.f;
    int             nx = 0, ny = 0;
    za::Vector<int> start; // [cell .. cell + 1): its items in `items`
    za::Vector<int> items;

    [[nodiscard]] int cellX(float x) const
    {
        return za::clamp(static_cast<int>(za::floor((x - x0) * inv)), 0, nx - 1);
    }
    [[nodiscard]] int cellY(float y) const
    {
        return za::clamp(static_cast<int>(za::floor((y - y0) * inv)), 0, ny - 1);
    }

    // count items, box(i, lo, hi) their boxes (only items with box() true are bucketed); cells about `target` items
    // across the whole area at most a few million
    template <typename Box>
    void build(int count, const Box& box)
    {
        glm::vec2 lo{1e30f}, hi{-1e30f}, a, b;
        int       n = 0;
        for (int i = 0; i < count; ++i)
        {
            if (box(i, a, b))
            {
                lo = glm::min(lo, a);
                hi = glm::max(hi, b);
                ++n;
            }
        }
        nx = ny = 0;
        start.clear();
        items.clear();
        if (n == 0)
        {
            return;
        }
        x0                   = lo.x;
        y0                   = lo.y;
        const glm::vec2 size = glm::max(hi - lo, glm::vec2{1.f});
        // about one item a cell, cells of 16 units at least, 1024 x 1024 cells at most
        float cell = za::max(16.f, za::sqrt(size.x * size.y / static_cast<float>(n)));
        cell       = za::max(cell, za::max(size.x, size.y) / 1024.f);
        inv        = 1.f / cell;
        nx         = static_cast<int>(size.x * inv) + 1;
        ny         = static_cast<int>(size.y * inv) + 1;
        start.resize(static_cast<za::SizeT>(nx) * static_cast<za::SizeT>(ny) + 1, 0);
        const auto each = [&](const auto& visit)
        {
            for (int i = 0; i < count; ++i)
            {
                if (!box(i, a, b))
                {
                    continue;
                }
                const int ax = cellX(a.x), bx = cellX(b.x), ay = cellY(a.y), by = cellY(b.y);
                for (int y = ay; y <= by; ++y)
                {
                    for (int x = ax; x <= bx; ++x)
                    {
                        visit(static_cast<za::SizeT>(y) * static_cast<za::SizeT>(nx) + static_cast<za::SizeT>(x), i);
                    }
                }
            }
        };
        each([&](za::SizeT c, int) { ++start[c + 1]; });
        for (za::SizeT c = 1; c < start.size(); ++c)
        {
            start[c] += start[c - 1];
        }
        items.resize(static_cast<za::SizeT>(start.back()));
        za::Vector<int> fill;
        fill.resize(start.size() - 1);
        for (za::SizeT c = 0; c < fill.size(); ++c)
        {
            fill[c] = start[c];
        }
        each([&](za::SizeT c, int i) { items[static_cast<za::SizeT>(fill[c]++)] = i; });
    }

    // The items whose boxes may hold p (in the order they were numbered), visited until visit returns false.
    template <typename Visit>
    void at(const glm::vec2& p, const Visit& visit) const
    {
        if (nx == 0)
        {
            return;
        }
        const za::SizeT c = static_cast<za::SizeT>(cellY(p.y)) * static_cast<za::SizeT>(nx) +
                            static_cast<za::SizeT>(cellX(p.x));
        for (int k = start[c]; k < start[c + 1]; ++k)
        {
            if (!visit(items[static_cast<za::SizeT>(k)]))
            {
                return;
            }
        }
    }
};

float segmentDistance(const glm::vec2& p, const glm::vec2& a, const glm::vec2& b)
{
    const glm::vec2 ab   = b - a;
    const float     len2 = glm::dot(ab, ab);
    const float     t    = len2 > 0.f ? za::clamp(glm::dot(p - a, ab) / len2, 0.f, 1.f) : 0.f;
    return glm::length(p - (a + ab * t));
}

struct SrcFace
{
    int  surf       = 0;
    bool level      = false;
    bool submerged  = false; // a level face with liquid over it (two liquid brushes stacked): no foam, no swells
    bool suppressed = false; // replaced by a dynamic geomodwater surface (kept as lightmap template only)
    int  group      = -1;
    Poly poly;
    const glvert_t* verts     = nullptr; // Ironwail's, for the attributes
    float           normal[3] = {};
    float           dist      = 0.f;
    float           mins[2] = {}, maxs[2] = {};
    float           winding = 1.f; // the sign of its area in xy
    int             texnum  = 0;   // the world's texture
    // (geomodwater2) a flood's surface: no surface of the map's (surf -1); its attributes its template's (a face of
    // the map's of its texture: the texture's coordinates continued over the plane, the lightmap's clamped to that
    // face's), its bounds and the leaves it is seen from its own
    int             tmpl    = -1;
    int             rise    = -1; // >= 0: geomodwater rise; <= -2: geomodwater drain sheet; -1: map surface
    float           lmLo[2] = {}, lmHi[2] = {};
    float           lo3[3] = {}, hi3[3] = {};
    za::Vector<int> leaves;
};

bool insideXY(const SrcFace& f, const glm::vec2& p)
{
    if (p.x < f.mins[0] - 0.1f || p.x > f.maxs[0] + 0.1f || p.y < f.mins[1] - 0.1f || p.y > f.maxs[1] + 0.1f)
    {
        return false;
    }
    const za::SizeT n = f.poly.size();
    for (za::SizeT i = 0; i < n; i++)
    {
        const glm::vec2 a(f.poly[i]), b(f.poly[(i + 1) % n]);
        if (cross2(b - a, p - a) * f.winding < -0.01f)
        {
            return false;
        }
    }
    return true;
}

// The vertex attributes at p on face f: its texture and lightmap coordinates are affine over the plane (fitted to
// three of Ironwail's vertices), the lightmap offset and styles its own.
struct Affine
{
    glm::vec3       p0{}, e1{}, e2{};
    float           g11 = 0.f, g12 = 0.f, g22 = 0.f, det = 0.f;
    const glvert_t *v0 = nullptr, *v1 = nullptr, *v2 = nullptr;

    explicit Affine(const SrcFace& f)
    {
        const za::SizeT n = f.poly.size();
        v0 = v1 = v2 = f.verts;
        p0           = f.poly[0];
        float best   = 0.f;
        for (za::SizeT i = 1; i + 1 < n; i++)
        {
            for (za::SizeT j = i + 1; j < n; j++)
            {
                const float area = glm::length(glm::cross(f.poly[i] - p0, f.poly[j] - p0));
                if (area > best)
                {
                    best = area;
                    e1   = f.poly[i] - p0;
                    e2   = f.poly[j] - p0;
                    v1   = f.verts + i;
                    v2   = f.verts + j;
                }
            }
        }
        g11 = glm::dot(e1, e1);
        g12 = glm::dot(e1, e2);
        g22 = glm::dot(e2, e2);
        det = g11 * g22 - g12 * g12;
    }

    MeshVert at(const glm::vec3& p, float pin) const
    {
        MeshVert v{};
        geom::store(p, v.pos);
        float a = 0.f, b = 0.f;
        if (det > 1e-6f)
        {
            const glm::vec3 d  = p - p0;
            const float     r1 = glm::dot(d, e1), r2 = glm::dot(d, e2);
            a = (r1 * g22 - r2 * g12) / det;
            b = (r2 * g11 - r1 * g12) / det;
        }
        for (int i = 0; i < 4; i++)
        {
            v.st[i] = v0->st[i] + a * (v1->st[i] - v0->st[i]) + b * (v2->st[i] - v0->st[i]);
        }
        v.lmofs  = v0->lmofs;
        v.styles = v0->styles;
        v.pin    = pin;
        return v;
    }
};

[[nodiscard]] za::U64 gridKey(long long ix, long long iy, float z)
{
    return (static_cast<za::U64>(ix & 0x1fffff) << 42) | (static_cast<za::U64>(iy & 0x1fffff) << 21) |
           static_cast<za::U64>(za::llround(z * 2.f) & 0x1fffff);
}

// A grid key's first slot in a table of `mask` + 1 slots (a power of two): the key mixed (splitmix64's finaliser),
// as neighbouring crossings differ only in a few low bits of each field.
[[nodiscard]] za::SizeT gridSlot(za::U64 key, za::SizeT mask)
{
    key = (key ^ (key >> 30)) * 0xbf58476d1ce4e5b9ull;
    key = (key ^ (key >> 27)) * 0x94d049bb133111ebull;
    return static_cast<za::SizeT>(key ^ (key >> 31)) & mask;
}

// The pins of the mesh's vertices on the grid's crossings (the tops of level faces), by crossing and height: where the
// liquid's surface is on the CPU (surfaceRise: the splashes' rings and foam lying on it, drops going back in). Built
// once a map: a flat table, open addressed (linear probing), at most half full; a pin of 0 is an empty slot (the ones
// recorded are 1 or more).
struct PinSlot
{
    za::U64 key{0};
    float   pin{0.f};
};
za::Vector<PinSlot> gridPins;
za::SizeT           gridPinCount = 0;
float               gridPinCell  = 0.f;

// The table made from `verts` into `pins` (any thread: a flood's build makes its own on the pool), its count returned.
za::SizeT makePins(const za::Vector<MeshVert>& verts, float cell, za::Vector<PinSlot>& pins)
{
    za::SizeT  count      = 0;
    const auto onCrossing = [cell](const MeshVert& v)
    {
        const float gx = v.pos[0] / cell, gy = v.pos[1] / cell;
        return v.pin >= 1.f && za::abs(gx - za::round(gx)) < 1e-3f && za::abs(gy - za::round(gy)) < 1e-3f;
    };
    const za::SizeT most = static_cast<za::SizeT>(za::countIf(verts.begin(), verts.end(), onCrossing));
    za::SizeT       size = 16;
    while (size < most * 2)
    {
        size *= 2;
    }
    pins.clear();
    pins.resize(size, PinSlot{});
    const za::SizeT mask = size - 1;
    for (const MeshVert& v : verts)
    {
        if (!onCrossing(v))
        {
            continue;
        }
        const za::U64 key = gridKey(za::llround(v.pos[0] / cell), za::llround(v.pos[1] / cell), v.pos[2]);
        za::SizeT     i   = gridSlot(key, mask);
        while (pins[i].pin != 0.f && pins[i].key != key)
        {
            i = (i + 1) & mask;
        }
        count += pins[i].pin == 0.f;
        pins[i] = {key, v.pin}; // the last one at a crossing and height, as before
    }
    return count;
}

void recordPins(const za::Vector<MeshVert>& verts, float cell)
{
    gridPinCell  = cell;
    gridPinCount = makePins(verts, cell, gridPins);
}

// The pin at a crossing and height (its grid key), or 0: none.
[[nodiscard]] float gridPin(za::U64 key)
{
    if (gridPins.empty())
    {
        return 0.f;
    }
    const za::SizeT mask = gridPins.size() - 1;
    for (za::SizeT i = gridSlot(key, mask);; i = (i + 1) & mask)
    {
        const PinSlot& s = gridPins[i];
        if (s.pin == 0.f || s.key == key)
        {
            return s.pin;
        }
    }
}

void dropFloodBuild(); // (below: a floods' build on the pool waited for and dropped)

void freeMesh()
{
    dropFloodBuild();
    if (mesh.vbo)
    {
        GL_DeleteBuffer(mesh.vbo);
    }
    if (mesh.ibo)
    {
        GL_DeleteBuffer(mesh.ibo);
    }
    if (mesh.spareVbo)
    {
        GL_DeleteBuffer(mesh.spareVbo);
    }
    if (mesh.spareIbo)
    {
        GL_DeleteBuffer(mesh.spareIbo);
    }
    mesh.vbo = mesh.ibo = mesh.spareVbo = mesh.spareIbo = 0;
    mesh.faces.clear();
    mesh.leaves.clear();
    mesh.lava.clear();
    mesh.shore.clear();
    mesh.generation++;
    mesh.built       = false;
    mesh.floodsTaken = false;
    mesh.floodRises.clear();
    mesh.floodDrains.clear();
    mesh.floodLight.clear();
    mesh.floodStats = FloodMeshStats{};
}

// A rim's piece (buildMesh): a level face's edge no other face of its group continues past.
struct Segment
{
    glm::vec2 a, b;
};

// (geoflood m2) A piece of a map's level face's edge that no other face of the MAP's continues past (the pool's rim as
// compiled; `gone`: a flood's face continues past it now, the wall there carved away). The lightmap's luxels along it
// are that wall's shadow (half in the rock): a flood's vertices, and the pool's own beside a gone piece, read the
// lightmap `depth` units in from it (floodLightInset, half the face's width if it is narrower): lightPoint.
struct LightRim
{
    glm::vec2 a, b, in; // its ends; the unit normal into its face
    float     depth;
    bool      gone;
};

// A rim's piece with its group (buildMesh's pins).
struct GroupSegment
{
    int     group;
    Segment s;
};

// A face's vertices and triangles (buildMesh), numbered from 0.
struct FaceMade
{
    za::Vector<MeshVert> verts;
    za::Vector<unsigned> flat, full;
};

// Ironwail's vertices of the brush models, read as a map's mesh is first built and kept for its floods' builds (the
// world's part never changes within a map; a build on the pool only reads it, and freeMesh waits for one first).
za::Vector<glvert_t> meshSrc; // seat-shared: the map's (one world, one mesh)

// buildMesh's state from phase to phase (each phase a function below, in the order buildMesh calls them).
struct MeshBuild
{
    bool                        diagnostics = false; // Captured before dispatch. Never read test state on a worker.
    qmodel_t*                   m{nullptr};
    Mesh*                       out{&mesh};                  // where its faces, leaves, lava tops and shore go
    float                       cell{0.f};                   // (grown for big water: gatherFaces)
    const za::Vector<glvert_t>* srcp{&meshSrc};              // Ironwail's vertices of the brush models
    za::Vector<geomodwater::MeshFace> floods;                // (geomodwater2) the settled floods' surfaces
    int                               noTex = 0, noTmpl = 0; // ... left out: no texture of theirs, no template
    za::Vector<SrcFace>               faces;                 // the world's liquid faces (then the floods')
    za::Vector<int>                   faceOfSurface;         // each surface's face (-1 none)
    za::Vector<za::Vector<int>>       groups;                // the level faces in groups: a kind, a side, a height
    za::Vector<za::Array<int, 3>>     groupKeys;
    double                            area{0.};
    za::Vector<za::Vector<Segment>>   rims;      // each group's rim
    za::Vector<za::Vector<Segment>>   faceRims;  // the same, by the face whose edge it is on
    za::Vector<za::Vector<LightRim>>  lightRims; // (geoflood m2) the map's faces' compiled rims, by face
    za::Vector<GroupSegment>          allRims;
    XYBuckets                         rimBuckets;
    za::Vector<int>                   order; // the faces, by texture
    za::Vector<FaceMade>              made;
    za::Vector<int>                   meshFaceOf;
    za::Vector<MeshVert>              verts;
    za::Vector<unsigned>              fullIdx;
    unsigned                          flatBase{0};
};

// Ironwail's vertices of the brush models (once a map: a wait for the GPU is fine); false if they can't be read.
bool readSource(MeshBuild& b)
{
    if (!gl_bmodel_vbo || gl_bmodel_vbo_size < sizeof(glvert_t))
    {
        return false;
    }
    za::Vector<glvert_t>& src = meshSrc;
    src.resize(gl_bmodel_vbo_size / sizeof(glvert_t));
    b.srcp = &meshSrc;
    GL_BindBuffer(GL_ARRAY_BUFFER, gl_bmodel_vbo);
    return gfx::readBuffer(GL_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(src.size() * sizeof(glvert_t)), src.data());
}

// The level group of a kind, a side (the normal's z) and a height (to half a unit), made if new; `face` added to it.
int groupFor(MeshBuild& b, int type, float normalZ, float z, int face)
{
    const za::Array<int, 3> key = {type, normalZ > 0.f ? 1 : -1, static_cast<int>(za::lround(z * 2.f))};
    za::SizeT               g   = 0;
    while (g < b.groupKeys.size() && b.groupKeys[g] != key)
    {
        g++;
    }
    if (g == b.groupKeys.size())
    {
        b.groupKeys.pushBack(key);
        b.groups.emplaceBack();
    }
    b.groups[g].pushBack(face);
    return static_cast<int>(g);
}

// The world's liquid faces; the level ones (not teleports') in groups: a kind, a side, a height.
void gatherFaces(MeshBuild& b)
{
    qmodel_t*                   m             = b.m;
    const za::Vector<glvert_t>& src           = *b.srcp;
    za::Vector<SrcFace>&        faces         = b.faces;
    za::Vector<int>&            faceOfSurface = b.faceOfSurface;
    faceOfSurface                             = za::Vector<int>(static_cast<za::SizeT>(m->numsurfaces), -1);
    double& area                              = b.area;
    for (int i = m->firstmodelsurface; i < m->firstmodelsurface + m->nummodelsurfaces; i++)
    {
        const msurface_t& s = m->surfaces[i];
        if (!(s.flags & SURF_DRAWTURB) || s.numedges < 3 || s.texinfo->texnum < 0 || s.texinfo->texnum >= m->numtextures)
        {
            continue;
        }
        const texture_t* t = m->textures[s.texinfo->texnum];
        if (!t || !TEXTYPE_ISLIQUID(t->type) || t->type == TEXTYPE_TELE ||
            s.vbo_firstvert + s.numedges > static_cast<int>(src.size()))
        {
            continue;
        }
        SrcFace f;
        f.surf           = i;
        f.texnum         = s.texinfo->texnum;
        f.verts          = src.data() + s.vbo_firstvert;
        const float flip = (s.flags & SURF_PLANEBACK) ? -1.f : 1.f;
        for (int a = 0; a < 3; a++)
        {
            f.normal[a] = s.plane->normal[a] * flip;
        }
        f.dist    = s.plane->dist * flip;
        f.mins[0] = f.mins[1] = 1e30f;
        f.maxs[0] = f.maxs[1] = -1e30f;
        float twice           = 0.f;
        for (int k = 0; k < s.numedges; k++)
        {
            const float* p = f.verts[k].pos;
            f.poly.emplaceBack(p[0], p[1], p[2]);
            for (int a = 0; a < 2; a++)
            {
                f.mins[a] = za::min(f.mins[a], p[a]);
                f.maxs[a] = za::max(f.maxs[a], p[a]);
            }
        }
        for (za::SizeT k = 0; k < f.poly.size(); k++)
        {
            twice += cross2(glm::vec2(f.poly[k]), glm::vec2(f.poly[(k + 1) % f.poly.size()]));
        }
        f.winding = twice < 0.f ? -1.f : 1.f;
        f.level   = za::fabs(f.normal[2]) > 0.99f && t->type != TEXTYPE_TELE;
        if (f.level)
        {
            vec3_t above = {0.f, 0.f, f.poly[0].z + 1.f};
            for (const glm::vec3& p : f.poly)
            {
                above[0] += p.x / static_cast<float>(f.poly.size());
                above[1] += p.y / static_cast<float>(f.poly.size());
            }
            if (geomodwater::suppressedPoint(glm::vec3{above[0], above[1], f.poly[0].z - 4.f}) ||
                geomodwater::suppressedPoint(glm::vec3{above[0], above[1], f.poly[0].z + 4.f}))
            {
                f.suppressed = true;
            }
            const int contents = Mod_PointInLeaf(above, m)->contents;
            f.submerged        = worldtrace::isLiquid(contents);
        }
        if (f.level && !f.suppressed)
        {
            area += za::fabs(twice) * 0.5;
            f.group = groupFor(b, static_cast<int>(t->type), f.normal[2], f.poly[0].z, static_cast<int>(faces.size()));
        }
        // Drained surfaces remain lighting templates, but makeFaces omits them. They have
        // no mesh face for findLeaves to attach visibility to (possibly no faces remain).
        if (!f.suppressed)
        {
            faceOfSurface[static_cast<za::SizeT>(i)] = static_cast<int>(faces.size());
        }
        faces.pushBack(ZA_MOVE(f));
    }
}

// The world's leaves (not solid) a box meets, by number (1 up: the PVS's), the BSP walked over it.
void leavesIn(const mnode_t* node, const vec3_t lo, const vec3_t hi, const qmodel_t* m, za::Vector<int>& out)
{
    while (node->contents >= 0)
    {
        const mplane_t* p     = node->plane;
        float           nearD = 0.f, farD = 0.f; // the box's least and most distance along the plane's normal
        for (int a = 0; a < 3; a++)
        {
            nearD += p->normal[a] * (p->normal[a] >= 0.f ? lo[a] : hi[a]);
            farD += p->normal[a] * (p->normal[a] >= 0.f ? hi[a] : lo[a]);
        }
        const bool front = farD >= p->dist, back = nearD < p->dist;
        if (front && back)
        {
            leavesIn(node->children[0], lo, hi, m, out);
            node = node->children[1];
        }
        else
        {
            node = node->children[front ? 0 : 1];
        }
    }
    const int index = static_cast<int>(reinterpret_cast<const mleaf_t*>(node) - m->leafs);
    if (node->contents != CONTENTS_SOLID && index >= 1 && index <= m->numleafs)
    {
        out.pushBack(index);
    }
}

// (geomodwater2) The settled floods' surfaces as faces of the map's liquid, both ways up, after the world's: each in
// the group of its kind, side and height (the pool it was breached from: one rim, one set of pins across both), its
// attributes from its template (the nearest level face of its texture, of its group first, then of its side), seen
// from the leaves round it (it is in the compiled solid: no leaf of its own).
void gatherFloods(MeshBuild& b)
{
    qmodel_t*             m          = b.m;
    za::Vector<SrcFace>&  faces      = b.faces;
    const za::SizeT       worldFaces = faces.size();
    za::Vector<Poly>      pieces, cut;
    za::Vector<glm::vec2> cutAt; // (an axis, a coordinate)
    for (const geomodwater::MeshFace& mf : b.floods)
    {
        if (mf.poly.size() < 3)
        {
            continue;
        }
        int texnum = -1;
        for (int i = 0; i < m->numtextures && texnum < 0; i++)
        {
            texnum = m->textures[i] &&
                             (m->textures[i] == mf.tex || (mf.tex && !q_strcasecmp(m->textures[i]->name, mf.tex->name)))
                         ? i
                         : -1;
        }
        if (texnum < 0 || !TEXTYPE_ISLIQUID(m->textures[texnum]->type) || m->textures[texnum]->type == TEXTYPE_TELE)
        {
            b.noTex++;
            continue;
        }
        const int type = static_cast<int>(m->textures[texnum]->type);
        // (geoflood m2) Cut along the lines the pool's lit faces near it end at: a piece then lies off one face of the
        // pool, its template, and two pieces off two faces meet on the line those faces share -- both read the pool's
        // light at the same point there (uncut, a flood across such a line took one face's lightmap held at its
        // corner: a step of light against the next flood, a tenth of the hall's light). A liquid with no lightmap
        // (id's maps) is never cut.
        pieces.clear();
        pieces.emplaceBack();
        glm::vec2 plo{1e30f}, phi{-1e30f};
        for (const glm::vec3& p : mf.poly)
        {
            pieces[0].pushBack(p);
            plo = glm::min(plo, glm::vec2(p));
            phi = glm::max(phi, glm::vec2(p));
        }
        cutAt.clear();
        for (za::SizeT i = 0; i < worldFaces && cutAt.size() < kFloodCuts; i++)
        {
            const SrcFace& w = faces[i];
            // (floodsync: a drained pool's faces too, whose surface is this flood now, lower)
            if (!w.level || w.texnum != texnum || (!w.suppressed && za::fabs(w.poly[0].z - mf.poly[0].z) > 0.5f) ||
                w.mins[0] > phi.x + kFloodCutReach || w.maxs[0] < plo.x - kFloodCutReach ||
                w.mins[1] > phi.y + kFloodCutReach || w.maxs[1] < plo.y - kFloodCutReach)
            {
                continue;
            }
            const msurface_t& ws = m->surfaces[w.surf];
            if (!ws.samples || (ws.flags & SURF_DRAWTILED))
            {
                continue;
            }
            for (int a = 0; a < 2; a++)
            {
                for (const float at : {w.mins[a], w.maxs[a]})
                {
                    const glm::vec2 line{static_cast<float>(a), at};
                    if (at <= plo[a] + 0.5f || at >= phi[a] - 0.5f ||
                        za::find(cutAt.begin(), cutAt.end(), line) != cutAt.end())
                    {
                        continue;
                    }
                    cutAt.pushBack(line);
                    cut.clear();
                    for (const Poly& p : pieces)
                    {
                        Poly back, front;
                        splitPoly(p, a, at, back, front);
                        if (back.size() >= 3)
                        {
                            cut.pushBack(ZA_MOVE(back));
                        }
                        if (front.size() >= 3)
                        {
                            cut.pushBack(ZA_MOVE(front));
                        }
                    }
                    za::genericSwap(pieces, cut);
                }
            }
        }
        bool noTemplate = false;
        for (za::SizeT pi = 0; pi < pieces.size() * 2 && !noTemplate; pi++)
        {
            const int       side  = static_cast<int>(pi & 1);
            const Poly&     piece = pieces[pi / 2];
            SrcFace         f;
            const za::SizeT n = piece.size();
            glm::vec2       centre{0.f};
            for (za::SizeT k = 0; k < n; k++)
            {
                f.poly.pushBack(piece[side == 0 ? k : n - 1 - k]);
                centre += glm::vec2(piece[k]) / static_cast<float>(n);
            }
            const float z = f.poly[0].z;
            f.surf        = -1;
            f.texnum      = texnum;
            f.level       = true;
            f.normal[2]   = side == 0 ? 1.f : -1.f;
            f.dist        = side == 0 ? z : -z;
            f.mins[0] = f.mins[1] = 1e30f;
            f.maxs[0] = f.maxs[1] = -1e30f;
            float twice           = 0.f;
            for (za::SizeT k = 0; k < n; k++)
            {
                const glm::vec3& p = f.poly[k];
                for (int a = 0; a < 2; a++)
                {
                    f.mins[a] = za::min(f.mins[a], p[a]);
                    f.maxs[a] = za::max(f.maxs[a], p[a]);
                }
                twice += cross2(glm::vec2(p), glm::vec2(f.poly[(k + 1) % n]));
            }
            f.winding = twice < 0.f ? -1.f : 1.f;
            f.lo3[0] = f.mins[0], f.lo3[1] = f.mins[1], f.lo3[2] = z;
            f.hi3[0] = f.maxs[0], f.hi3[1] = f.maxs[1], f.hi3[2] = z;
            // its template: the nearest face of its texture, of its group first, then of its side
            const za::Array<int, 3> key  = {type, side == 0 ? 1 : -1, static_cast<int>(za::lround(z * 2.f))};
            float                   best = 1e30f;
            for (za::SizeT i = 0; i < worldFaces; i++)
            {
                const SrcFace& w = faces[i];
                if (!w.level || w.texnum != texnum)
                {
                    continue;
                }
                // (m2: from the piece's middle, not its bounds: a piece touching two faces is off the one its
                // middle is nearest)
                const float dx    = za::max(w.mins[0] - centre.x, 0.f, centre.x - w.maxs[0]);
                const float dy    = za::max(w.mins[1] - centre.y, 0.f, centre.y - w.maxs[1]);
                const bool  same  = w.group >= 0 && b.groupKeys[static_cast<za::SizeT>(w.group)] == key;
                const float score = (same ? 0.f : 1e7f) + ((w.normal[2] > 0.f) == (side == 0) ? 0.f : 1e6f) + dx * dx +
                                    dy * dy;
                if (score < best)
                {
                    best   = score;
                    f.tmpl = static_cast<int>(i);
                }
            }
            if (f.tmpl < 0)
            {
                b.noTmpl++;
                noTemplate = true; // (no face of its texture in the world: not drawn as its liquid)
                continue;
            }
            const SrcFace& t = faces[static_cast<za::SizeT>(f.tmpl)];
            f.verts          = t.verts;
            f.lmLo[0] = f.lmLo[1] = 1e30f;
            f.lmHi[0] = f.lmHi[1] = -1e30f;
            for (za::SizeT k = 0; k < t.poly.size(); k++)
            {
                for (int a = 0; a < 2; a++)
                {
                    f.lmLo[a] = za::min(f.lmLo[a], t.verts[k].st[2 + a]);
                    f.lmHi[a] = za::max(f.lmHi[a], t.verts[k].st[2 + a]);
                }
            }
            const float zLo = za::min(z, mf.zMin), zHi = za::max(z, mf.zMax);
            vec3_t      lo = {f.mins[0] - 8.f, f.mins[1] - 8.f, zLo - 8.f};
            vec3_t      hi = {f.maxs[0] + 8.f, f.maxs[1] + 8.f, zHi + 8.f};
            leavesIn(m->nodes, lo, hi, m, f.leaves);
            // A face deep inside the old wall can have no nearby leaves, or only an unrelated room's.
            // Use the opening as well, so the entire sheet is visible through the breach.
            if (mf.openingLeaf)
            {
                f.leaves.pushBack(mf.openingLeaf);
            }
            b.area += za::fabs(twice) * 0.5;
            f.rise  = mf.rise;
            f.group = groupFor(b, type, f.normal[2], z, static_cast<int>(faces.size()));
            faces.pushBack(ZA_MOVE(f));
            if (mf.rise >= 0)
            {
                za::Vector<char>& held = b.out->floodRises; // (its rise's model left out while this mesh is in use)
                if (static_cast<za::SizeT>(mf.rise) >= held.size())
                {
                    held.resize(static_cast<za::SizeT>(mf.rise) + 1, 0);
                }
                held[static_cast<za::SizeT>(mf.rise)] = 1;
            }
            else if (mf.rise <= -2)
            {
                const za::SizeT   di   = static_cast<za::SizeT>(-(mf.rise + 2));
                za::Vector<char>& held = b.out->floodDrains;
                if (di >= held.size())
                {
                    held.resize(di + 1, 0);
                }
                held[di] = 1;
            }
        }
    }
}

// Each group's rim: the parts of its faces' edges that no other face of the group continues past (sampled every
// 2 units, half a unit out).
void findRims(MeshBuild& b)
{
    const za::Vector<SrcFace>&       faces    = b.faces;
    za::Vector<za::Vector<Segment>>& rims     = b.rims;
    za::Vector<za::Vector<Segment>>& faceRims = b.faceRims;
    rims.resize(b.groups.size());
    faceRims.resize(faces.size());
    za::Vector<za::Vector<LightRim>>& lightRims = b.lightRims;
    lightRims.resize(faces.size());
    XYBuckets faceBuckets; // the level faces (insideXY's slack included)
    faceBuckets.build(static_cast<int>(faces.size()),
                      [&](int i, glm::vec2& lo, glm::vec2& hi)
    {
        const SrcFace& f = faces[static_cast<za::SizeT>(i)];
        lo               = {f.mins[0] - 0.1f, f.mins[1] - 0.1f};
        hi               = {f.maxs[0] + 0.1f, f.maxs[1] + 0.1f};
        return f.level;
    });
    // (floodsync) A drained pool's face (suppressed: no mesh of its own, the template of the floods that are its
    // surface now, lower) has its compiled rims as well: lit without them, the pool's lowered surface kept the shadow
    // of a wall that is gone, a step of light along the old rim against the crater's. Its neighbours: the map's faces
    // of its liquid at its height, drained or not; `flood`: such a lowered surface goes on past it.
    const auto beside = [&](const SrcFace& f, const SrcFace& o)
    {
        if (!f.suppressed)
        {
            return o.group == f.group;
        }
        const SrcFace& at = o.surf >= 0 || o.tmpl < 0 ? o : faces[static_cast<za::SizeT>(o.tmpl)];
        return o.level && o.texnum == f.texnum && (o.normal[2] > 0.f) == (f.normal[2] > 0.f) &&
               (o.surf >= 0 || at.suppressed) && za::fabs(at.poly[0].z - f.poly[0].z) <= 0.5f;
    };
    // (each face's own on the pool, then added to its group's in the faces' order: the same lists as one face after
    // another)
    jobs::parallelFor(meshSite,
                      faces.size(),
                      16,
                      [&](za::SizeT faceBegin, za::SizeT faceEnd)
    {
        for (za::SizeT fi = faceBegin; fi < faceEnd; fi++)
        {
            const SrcFace& f = faces[fi];
            if (!f.level)
            {
                continue;
            }
            const za::SizeT n = f.poly.size();
            for (za::SizeT i = 0; i < n; i++)
            {
                const glm::vec2 a(f.poly[i]), b(f.poly[(i + 1) % n]);
                const float     len = glm::length(b - a);
                if (len < 0.01f)
                {
                    continue;
                }
                const glm::vec2 out = glm::vec2((b - a).y, -(b - a).x) / len * f.winding; // right of a->b: out of a CCW face
                const int samples  = za::max(1, static_cast<int>(za::ceil(len / 2.f)));
                int       runStart = -1;
                // (geoflood m2) the light rims' runs: 1 the map's rim still, 2 a flood past it now (0: the map's
                // own face goes on); the face's width in from this edge
                int   lightStart = 0, lightState = 0;
                float width = 0.f;
                for (za::SizeT q = 0; q < n; q++)
                {
                    width = za::max(width, glm::dot(glm::vec2(f.poly[q]) - a, -out));
                }
                for (int k = 0; k <= samples; k++)
                {
                    bool open  = false;
                    int  light = 0;
                    if (k < samples)
                    {
                        const glm::vec2 p     = a + (b - a) * ((k + 0.5f) / samples) + out * 0.5f;
                        bool            world = false, flood = false;
                        faceBuckets.at(p,
                                       [&](int other)
                        {
                            const SrcFace& o = faces[static_cast<za::SizeT>(other)];
                            if (other != static_cast<int>(fi) && beside(f, o) && insideXY(o, p))
                            {
                                if (o.surf >= 0)
                                {
                                    world = true;
                                    return false;
                                }
                                flood = true;
                            }
                            return true;
                        });
                        open  = !world && !flood && !f.suppressed; // (no shore of its own)
                        light = f.surf < 0 || world ? 0 : flood ? 2 : 1;
                    }
                    if (light != lightState)
                    {
                        if (lightState != 0)
                        {
                            lightRims[fi].pushBack({a + (b - a) * (static_cast<float>(lightStart) / samples),
                                                    a + (b - a) * (static_cast<float>(k) / samples),
                                                    -out,
                                                    width, // (its depth: below, once the face's rims are known)
                                                    lightState == 2});
                        }
                        lightStart = k;
                        lightState = light;
                    }
                    if (open && runStart < 0)
                    {
                        runStart = k;
                    }
                    else if (!open && runStart >= 0)
                    {
                        faceRims[fi].pushBack({a + (b - a) * (static_cast<float>(runStart) / samples),
                                               a + (b - a) * (static_cast<float>(k) / samples)});
                        runStart = -1;
                    }
                }
            }
            // (geoflood m2) a light rim's depth: the inset, the face's width if it is narrower (its far edge's
            // luxels, where the pool goes on: a step's strip of the hall's pool, 24 wide), half of it if the far edge
            // is a rim too (a trough: its middle)
            for (LightRim& r : lightRims[fi])
            {
                bool facing = false;
                for (const LightRim& o : lightRims[fi])
                {
                    facing = facing || glm::dot(o.in, r.in) < -0.9f;
                }
                r.depth = za::min(floodLightInset, facing ? r.depth * 0.5f : r.depth);
            }
        }
    });
    for (za::SizeT fi = 0; fi < faces.size(); fi++)
    {
        if (faces[fi].level && !faces[fi].suppressed)
        {
            for (const Segment& r : faceRims[fi])
            {
                rims[static_cast<za::SizeT>(faces[fi].group)].pushBack(r);
            }
        }
    }
}

// The rims' segments (with their groups), bucketed by their boxes grown by the pin's reach.
void bucketRims(MeshBuild& b)
{
    za::Vector<GroupSegment>&              allRims = b.allRims;
    const za::Vector<za::Vector<Segment>>& rims    = b.rims;
    for (za::SizeT g = 0; g < rims.size(); ++g)
    {
        for (const Segment& r : rims[g])
        {
            allRims.pushBack(GroupSegment{static_cast<int>(g), r});
        }
    }
    XYBuckets& rimBuckets = b.rimBuckets;
    rimBuckets.build(static_cast<int>(allRims.size()),
                     [&](int i, glm::vec2& lo, glm::vec2& hi)
    {
        const Segment& r = allRims[static_cast<za::SizeT>(i)].s;
        lo               = glm::min(r.a, r.b) - kPinDistance;
        hi               = glm::max(r.a, r.b) + kPinDistance;
        return true;
    });
}

// A vertex's pin (the shaders' smoothstep(1, 1 + kPinDistance); the foam's distance to the shore): 1 + its distance to
// its group's rim, kPinDistance at most.
float pinAt(const MeshBuild& b, int group, const glm::vec3& p)
{
    const za::Vector<GroupSegment>& allRims    = b.allRims;
    const XYBuckets&                rimBuckets = b.rimBuckets;
    const glm::vec2                 q(p);
    float d = kPinDistance; // (the nearest segment's distance: the same whatever order they are looked at in)
    rimBuckets.at(q,
                  [&](int i)
    {
        const GroupSegment& gs = allRims[static_cast<za::SizeT>(i)];
        const Segment&      s  = gs.s;
        if (gs.group != group || q.x < za::min(s.a.x, s.b.x) - d || q.x > za::max(s.a.x, s.b.x) + d ||
            q.y < za::min(s.a.y, s.b.y) - d || q.y > za::max(s.a.y, s.b.y) + d)
        {
            return true;
        }
        d = za::min(d, segmentDistance(q, s.a, s.b));
        return true;
    });
    return 1.f + d; // the shaders' pin: smoothstep(1, 1 + kPinDistance); the foam's distance to the shore
}

// (geoflood m2) Where a point of a map's level face (or a flood's, brought to its template's bounds) reads that face's
// lightmap: `depth` in from each of the face's light rims it lies along. `own`: a vertex of the pool's own, moved only
// if it lies along a rim whose wall is gone (elsewhere a standing wall's shadow stays as compiled) -- and then, as a
// flood's, in from every rim it lies along: a flood's vertex and the pool's at one place read the same point.
glm::vec3 lightPoint(const za::Vector<LightRim>& rims, glm::vec3 p, bool own)
{
    // how far short of the rim's depth p is (0 or less: not along it, or far enough in)
    const auto shortOf = [](const LightRim& r, const glm::vec3& q)
    {
        const glm::vec2 ab = r.b - r.a, d = glm::vec2(q) - r.a;
        const float     len = glm::length(ab);
        if (len < 0.01f)
        {
            return 0.f;
        }
        const float along = glm::dot(d, ab) / len;
        return along >= -0.01f && along <= len + 0.01f ? r.depth - glm::dot(d, r.in) : 0.f;
    };
    bool move = !own;
    for (za::SizeT i = 0; !move && i < rims.size(); i++)
    {
        move = rims[i].gone && shortOf(rims[i], p) > 0.f;
    }
    for (za::SizeT i = 0; move && i < rims.size(); i++)
    {
        const float by = shortOf(rims[i], p);
        if (by > 0.f)
        {
            p.x += rims[i].in.x * by;
            p.y += rims[i].in.y * by;
        }
    }
    return p;
}

// The faces, by texture: their vertices, their triangles (cut, or the polygon's fan) and their fans.
// Each face's vertices (shared within the face only) and triangles made on the pool, numbered from 0.
void makeFaces(MeshBuild& b)
{
    const za::Vector<SrcFace>& faces = b.faces;
    const float                cell  = b.cell;
    za::Vector<int>&           order = b.order;
    order.clear();
    order.reserve(faces.size());
    for (za::SizeT i = 0; i < faces.size(); i++)
    {
        if (!faces[i].suppressed)
        {
            order.pushBack(static_cast<int>(i));
        }
    }
    za::stableSort(order.begin(), order.end(), [&](int a, int b) {
        return faces[static_cast<za::SizeT>(a)].texnum < faces[static_cast<za::SizeT>(b)].texnum;
    });
    b.meshFaceOf.resize(faces.size());
    za::Vector<FaceMade>& made = b.made;
    made.resize(order.size());
    jobs::parallelFor(meshSite,
                      order.size(),
                      16,
                      [&](za::SizeT orderBegin, za::SizeT orderEnd)
    {
        ankerl::unordered_dense::map<za::U64, unsigned> index;
        za::Vector<Poly>                                strips, pieces;
        for (za::SizeT k = orderBegin; k < orderEnd; k++)
        {
            const SrcFace& f  = faces[static_cast<za::SizeT>(order[k])];
            FaceMade&      fm = made[k];
            const Affine   affine(f.tmpl >= 0 ? faces[static_cast<za::SizeT>(f.tmpl)] : f);
            index.clear();
            // (geoflood m2) the pool's own face beside a wall that is gone: its lightmap's bounds, for its vertices
            // along that rim (lightPoint)
            bool  ownGone  = false;
            float ownLo[2] = {1e30f, 1e30f}, ownHi[2] = {-1e30f, -1e30f};
            if (f.tmpl < 0 && f.level)
            {
                for (const LightRim& r : b.lightRims[static_cast<za::SizeT>(order[k])])
                {
                    ownGone = ownGone || r.gone;
                }
                for (za::SizeT q = 0; ownGone && q < f.poly.size(); q++)
                {
                    for (int a = 0; a < 2; a++)
                    {
                        ownLo[a] = za::min(ownLo[a], f.verts[q].st[2 + a]);
                        ownHi[a] = za::max(ownHi[a], f.verts[q].st[2 + a]);
                    }
                }
            }
            // (floodsync) a drained pool's surface where its own face was (not a crater's beside it): lit as that face
            // would be, its compiled light but along a rim whose wall is gone
            bool asPool = false;
            if (f.tmpl >= 0 && faces[static_cast<za::SizeT>(f.tmpl)].suppressed)
            {
                glm::vec2 middle{0.f};
                for (const glm::vec3& p : f.poly)
                {
                    middle += glm::vec2(p) / static_cast<float>(f.poly.size());
                }
                asPool = insideXY(faces[static_cast<za::SizeT>(f.tmpl)], middle);
            }
            const auto vertex = [&](const glm::vec3& p)
            {
                const za::U64 key = (static_cast<za::U64>(za::llround(p.x * 16.f) & 0x1fffff) << 42) |
                                    (static_cast<za::U64>(za::llround(p.y * 16.f) & 0x1fffff) << 21) |
                                    static_cast<za::U64>(za::llround(p.z * 16.f) & 0x1fffff);
                const auto    it  = index.find(key);
                if (it != index.end())
                {
                    return it->second;
                }
                const unsigned v = static_cast<unsigned>(fm.verts.size());
                fm.verts.pushBack(affine.at(p, !f.level ? 0.f : f.submerged ? -1.f : pinAt(b, f.group, p)));
                if (f.tmpl >= 0)
                {
                    // (a flood's: its template's lightmap, not read past its block. geoflood m2: read floodLightInset
                    // inside that face's bounds, not at its edge: the pool's last luxels along its wall are the
                    // wall's shadow (half in the rock), and a flood lit by them was a darker water than the pool
                    // beside it, with a straight seam at the old rim -- the same with the water opaque, so no
                    // matter of what shows through.)
                    // (m2, second pass: in from the template's compiled RIMS only, not from an edge another face
                    // of the pool continues past -- two floods off two faces of one pool read the same point at the
                    // edge those share, no step of light between them)
                    const SrcFace& t = faces[static_cast<za::SizeT>(f.tmpl)];
                    glm::vec3      q = p;
                    for (int a = 0; a < 2; a++)
                    {
                        q[a] = za::clamp(p[a], t.mins[a], t.maxs[a]);
                    }
                    const auto lit = affine.at(lightPoint(b.lightRims[static_cast<za::SizeT>(f.tmpl)], q, asPool), 0.f);
                    for (int a = 0; a < 2; a++)
                    {
                        fm.verts.back().st[2 + a] = za::clamp(lit.st[2 + a], f.lmLo[a], f.lmHi[a]);
                    }
                }
                else if (ownGone)
                {
                    // (the thin dark line left along the old rim: the pool's own edge luxels, shadowed by a wall
                    // that is gone)
                    const glm::vec3 q = lightPoint(b.lightRims[static_cast<za::SizeT>(order[k])], p, true);
                    if (q != p)
                    {
                        const auto lit = affine.at(q, 0.f);
                        for (int a = 0; a < 2; a++)
                        {
                            fm.verts.back().st[2 + a] = za::clamp(lit.st[2 + a], ownLo[a], ownHi[a]);
                        }
                    }
                }
                index.emplace(key, v);
                return v;
            };
            for (za::SizeT q = 2; q < f.poly.size(); q++)
            {
                fm.flat.pushBack(vertex(f.poly[0]));
                fm.flat.pushBack(vertex(f.poly[q - 1]));
                fm.flat.pushBack(vertex(f.poly[q]));
            }
            if (f.level)
            {
                strips.clear();
                pieces.clear();
                cutAlong(f.poly, 0, cell, strips);
                for (const Poly& strip : strips)
                {
                    cutAlong(strip, 1, cell, pieces);
                }
                for (const Poly& piece : pieces)
                {
                    for (za::SizeT q = 2; q < piece.size(); q++)
                    {
                        fm.full.pushBack(vertex(piece[0]));
                        fm.full.pushBack(vertex(piece[q - 1]));
                        fm.full.pushBack(vertex(piece[q]));
                    }
                }
            }
        }
    });
}

// Where each face's vertices and indices go (the faces in order: the full section, then the level faces' fans),
// then everything copied there on the pool: the same vertices and indices as one face after another. The
// mesh's faces, lava tops and shore made on the way.
void placeFaces(MeshBuild& b)
{
    Mesh&                                  dst        = *b.out;
    const qmodel_t*                        m          = b.m;
    const za::Vector<SrcFace>&             faces      = b.faces;
    const za::Vector<int>&                 order      = b.order;
    const za::Vector<FaceMade>&            made       = b.made;
    const za::Vector<za::Vector<Segment>>& faceRims   = b.faceRims;
    za::Vector<int>&                       meshFaceOf = b.meshFaceOf;
    za::Vector<MeshVert>&                  verts      = b.verts;
    za::Vector<unsigned>&                  fullIdx    = b.fullIdx;
    za::Vector<unsigned>                   vertAt(order.size()), fullAt(order.size()), flatAt(order.size());
    unsigned                               vertTotal = 0, fullTotal = 0, flatTotal = 0;
    for (za::SizeT k = 0; k < order.size(); k++)
    {
        const int         fi = order[k];
        const SrcFace&    f  = faces[static_cast<za::SizeT>(fi)];
        const msurface_t* s  = f.surf >= 0 ? &m->surfaces[f.surf] : nullptr; // (null: a flood's)
        const FaceMade&   fm = made[k];
        vertAt[k]            = vertTotal;
        vertTotal += static_cast<unsigned>(fm.verts.size());

        MeshFace out;
        out.texnum = f.texnum;
        out.rise   = f.rise;
        out.flood  = s == nullptr;
        for (int a = 0; a < 3; a++)
        {
            out.mins[a]   = s ? s->mins[a] : f.lo3[a];
            out.maxs[a]   = s ? s->maxs[a] : f.hi3[a];
            out.normal[a] = f.normal[a];
        }
        out.dist             = f.dist;
        out.group            = f.group;
        const texture_t* tex = m->textures[f.texnum];
        if (f.level && tex->type == TEXTYPE_LAVA && f.normal[2] > 0.f)
        {
            LavaTop top;
            top.face = static_cast<int>(dst.faces.size());
            top.z    = f.poly[0].z;
            top.poly = f.poly;
            for (const Segment& r : faceRims[static_cast<za::SizeT>(fi)])
            {
                top.rim.pushBack(r.a);
                top.rim.pushBack(r.b);
            }
            out.lava = static_cast<int>(dst.lava.size());
            dst.lava.pushBack(ZA_MOVE(top));
        }
        if (f.level && !f.submerged && f.normal[2] > 0.f)
        {
            // the shore along this top's rim (into the liquid: left of a->b on a face wound CCW in xy)
            const int liquid = tex->type == TEXTYPE_LAVA ? 1 : tex->type == TEXTYPE_SLIME ? 2 : 0;
            for (const Segment& r : faceRims[static_cast<za::SizeT>(fi)])
            {
                const glm::vec2 d   = r.b - r.a;
                const float     len = glm::length(d);
                if (len >= 0.5f)
                {
                    dst.shore.pushBack(ShoreSegment{r.a,
                                                    r.b,
                                                    glm::vec2(-d.y, d.x) / len * f.winding,
                                                    f.poly[0].z,
                                                    static_cast<int>(dst.faces.size()),
                                                    liquid});
                }
            }
        }

        out.full      = fullTotal;
        out.fullCount = static_cast<unsigned>(f.level ? fm.full.size() : fm.flat.size());
        fullAt[k]     = fullTotal;
        fullTotal += out.fullCount;
        if (f.level)
        {
            out.flat      = flatTotal; // offset by the full ones' below
            out.flatCount = static_cast<unsigned>(fm.flat.size());
            flatAt[k]     = flatTotal;
            flatTotal += out.flatCount;
        }
        else
        {
            out.flat      = out.full;
            out.flatCount = out.fullCount;
            out.flatCount |= 0x80000000u; // marks "already in the full section" until the offsets are fixed
        }
        meshFaceOf[static_cast<za::SizeT>(fi)] = static_cast<int>(dst.faces.size());
        dst.faces.pushBack(out);
    }
    b.flatBase              = fullTotal;
    const unsigned flatBase = fullTotal;
    verts.resize(vertTotal);
    fullIdx.resize(static_cast<za::SizeT>(fullTotal) + flatTotal);
    jobs::parallelFor(meshSite,
                      order.size(),
                      64,
                      [&](za::SizeT orderBegin, za::SizeT orderEnd)
    {
        for (za::SizeT k = orderBegin; k < orderEnd; k++)
        {
            const FaceMade& fm    = made[k];
            const bool      level = faces[static_cast<za::SizeT>(order[k])].level;
            const unsigned  base  = vertAt[k];
            for (za::SizeT v = 0; v < fm.verts.size(); v++)
            {
                verts[base + v] = fm.verts[v];
            }
            const za::Vector<unsigned>& full = level ? fm.full : fm.flat;
            for (za::SizeT i = 0; i < full.size(); i++)
            {
                fullIdx[fullAt[k] + i] = base + full[i];
            }
            if (level)
            {
                for (za::SizeT i = 0; i < fm.flat.size(); i++)
                {
                    fullIdx[flatBase + flatAt[k] + i] = base + fm.flat[i];
                }
            }
        }
    });
    for (MeshFace& face : dst.faces)
    {
        if (face.flatCount & 0x80000000u)
        {
            face.flatCount &= 0x7fffffffu;
        }
        else
        {
            face.flat += flatBase;
        }
    }
}

// The leaves each face is in, for the PVS.
void findLeaves(const MeshBuild& b)
{
    Mesh&                       dst           = *b.out;
    const qmodel_t*             m             = b.m;
    const za::Vector<int>&      faceOfSurface = b.faceOfSurface;
    const za::Vector<int>&      meshFaceOf    = b.meshFaceOf;
    za::Vector<za::Vector<int>> faceLeaves(dst.faces.size());
    for (int i = 1; i <= m->numleafs; i++)
    {
        const mleaf_t* leaf = m->leafs + i;
        for (int j = 0; j < leaf->nummarksurfaces; j++)
        {
            const int s = leaf->firstmarksurface[j];
            if (s >= 0 && s < m->numsurfaces && faceOfSurface[static_cast<za::SizeT>(s)] >= 0)
            {
                faceLeaves[static_cast<za::SizeT>(meshFaceOf[static_cast<za::SizeT>(faceOfSurface[static_cast<za::SizeT>(s)])])]
                    .pushBack(i);
            }
        }
    }
    for (za::SizeT fi = 0; fi < b.faces.size(); fi++)
    {
        if (b.faces[fi].surf < 0) // (a flood's: the leaves round it)
        {
            faceLeaves[static_cast<za::SizeT>(meshFaceOf[fi])] = b.faces[fi].leaves;
        }
    }
    for (za::SizeT i = 0; i < dst.faces.size(); i++)
    {
        dst.faces[i].firstLeaf = static_cast<int>(dst.leaves.size());
        dst.faces[i].numLeaves = static_cast<int>(faceLeaves[i].size());
        dst.leaves.emplaceBackRange(faceLeaves[i].data(), faceLeaves[i].size());
    }
}

// The mesh's buffers (and, developer 1, its numbers and hash). `vbo`, `ibo`: a pair of buffers to take instead of new
// ones (a floods' swap's spare pair: their storage given anew with the data, their names kept).
void uploadMesh(const MeshBuild& b, const GLuint vbo = 0, const GLuint ibo = 0)
{
    Mesh&                                  dst      = *b.out;
    const za::Vector<MeshVert>&            verts    = b.verts;
    const za::Vector<unsigned>&            fullIdx  = b.fullIdx;
    const za::Vector<za::Vector<Segment>>& rims     = b.rims;
    const unsigned                         flatBase = b.flatBase;
    const float                            cell     = b.cell;
    if (vbo && ibo)
    {
        GL_BindBuffer(GL_ARRAY_BUFFER, vbo);
        GL_BufferDataFunc(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(verts.size() * sizeof(MeshVert)), verts.data(), GL_STATIC_DRAW);
        GL_BindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
        GL_BufferDataFunc(GL_ELEMENT_ARRAY_BUFFER,
                          static_cast<GLsizeiptr>(fullIdx.size() * sizeof(unsigned)),
                          fullIdx.data(),
                          GL_STATIC_DRAW);
        dst.vbo = vbo;
        dst.ibo = ibo;
    }
    else
    {
        dst.vbo = GL_CreateBuffer(GL_ARRAY_BUFFER,
                                  GL_STATIC_DRAW,
                                  "vr liquid mesh verts",
                                  verts.size() * sizeof(MeshVert),
                                  verts.data());
        dst.ibo = GL_CreateBuffer(GL_ELEMENT_ARRAY_BUFFER,
                                  GL_STATIC_DRAW,
                                  "vr liquid mesh indices",
                                  fullIdx.size() * sizeof(unsigned),
                                  fullIdx.data());
    }
    za::SizeT rimCount = 0;
    for (const auto& r : rims)
    {
        rimCount += r.size();
    }
    if (developer.value)
    {
        // (FNV-1a of the vertices, the indices, the faces' ranges and the rims: the same mesh whatever the threads)
        za::U32    hash = 2166136261u;
        const auto mix  = [&hash](const void* data, za::SizeT bytes)
        {
            for (za::SizeT i = 0; i < bytes; i++)
            {
                // NOLINTNEXTLINE(clang-analyzer-core.UndefinedBinaryOperatorResult): hashes bytes the caller filled
                hash = (hash ^ static_cast<const byte*>(data)[i]) * 16777619u;
            }
        };
        mix(verts.data(), verts.size() * sizeof(MeshVert));
        mix(fullIdx.data(), fullIdx.size() * sizeof(unsigned));
        for (const MeshFace& face : dst.faces)
        {
            const unsigned ranges[6] = {face.full,
                                        face.fullCount,
                                        face.flat,
                                        face.flatCount,
                                        static_cast<unsigned>(face.firstLeaf),
                                        static_cast<unsigned>(face.numLeaves)};
            mix(ranges, sizeof(ranges));
        }
        for (const auto& r : rims)
        {
            mix(r.data(), r.size() * sizeof(Segment));
        }
        Con_DPrintf(
            "VR water: geometric waves' mesh: %d faces, %d vertices, %d triangles, %g-unit cells, %d rim segments "
            "(hash %08x)\n",
            static_cast<int>(dst.faces.size()),
            static_cast<int>(verts.size()),
            static_cast<int>(flatBase / 3),
            cell,
            static_cast<int>(rimCount),
            hash);
    }
}

// (geomodwater2) The settled floods' surfaces taken for a build (main thread), with the generation they are.
bool floodDiagnostics = false; // seat-shared: only vr_geomodwater_test needs per-vertex data

void takeFloods(MeshBuild& b, Mesh& out)
{
    b.diagnostics = floodDiagnostics;
    geomodwater::meshFaces(b.floods);
    out.floodGen    = geomodwater::meshGeneration();
    out.floodEpoch  = geomodwater::meshEpoch();
    out.floodsTaken = true;
    out.floodRises.clear();
    out.floodDrains.clear();
}

// (geomodwater2) The floods' checks (floodMeshStats): their faces' texture coordinates their template's texinfo's
// (a liquid's: the plane's dot product over 128, no offset: r_brush.c), the shore on them, and the map's shore with a
// flood face just past it (a wall that is gone: stale).
// (geoflood m2, floodLightCheck) A map's face's lightmap coordinates as its own luxels: both run straight along the
// texture's axes, fitted to the face's vertices.
struct LuxelMap
{
    float scale[2] = {0.f, 0.f}, lmBase[2] = {0.f, 0.f}, luxBase[2] = {0.f, 0.f};

    LuxelMap(const SrcFace& t, const msurface_t& ts)
    {
        const mtexinfo_t* ti = ts.texinfo;
        for (int a = 0; a < 2; a++)
        {
            const auto luxelOf = [&](const glm::vec3& p)
            {
                return (p.x * ti->vecs[a][0] + p.y * ti->vecs[a][1] + p.z * ti->vecs[a][2] + ti->vecs[a][3] -
                        static_cast<float>(ts.texturemins[a])) /
                       16.f;
            };
            lmBase[a]  = t.verts[0].st[2 + a];
            luxBase[a] = luxelOf(t.poly[0]);
            float most = 0.5f;
            for (za::SizeT q = 1; q < t.poly.size(); q++)
            {
                const float dl = luxelOf(t.poly[q]) - luxBase[a], ds = t.verts[q].st[2 + a] - lmBase[a];
                if (za::fabs(dl) > most && za::fabs(ds) > 1e-9f)
                {
                    most     = za::fabs(dl);
                    scale[a] = dl / ds;
                }
            }
        }
    }

    [[nodiscard]] float at(int a, float st) const
    {
        return luxBase[a] + (st - lmBase[a]) * scale[a];
    }
};

void checkFloods(const MeshBuild& b)
{
    Mesh&           dst = *b.out;
    FloodMeshStats& st  = dst.floodStats;
    st                  = FloodMeshStats{};
    st.noTex            = b.noTex;
    st.noTmpl           = b.noTmpl;
    dst.floodLight.clear();
    for (za::SizeT k = 0; k < b.order.size(); k++)
    {
        const SrcFace& f = b.faces[static_cast<za::SizeT>(b.order[k])];
        if (f.surf >= 0 && f.level && f.normal[2] > 0.f)
        {
            // (geoflood m2, floodLightCheck) the pool's own vertices on a rim whose wall is gone: what they read,
            // and where the pool's light beside them is taken (32 in; a narrow face: its middle)
            const LuxelMap map(f, b.m->surfaces[f.surf]);
            for (const LightRim& r : b.lightRims[static_cast<za::SizeT>(b.order[k])])
            {
                const glm::vec2 ab  = r.b - r.a;
                const float     len = glm::length(ab);
                for (za::SizeT q = 0; r.gone && len > 0.01f && q < b.made[k].verts.size(); q++)
                {
                    const MeshVert& v     = b.made[k].verts[q];
                    const glm::vec2 d     = glm::vec2{v.pos[0], v.pos[1]} - r.a;
                    const float     along = glm::dot(d, ab) / len;
                    if (along >= 0.f && along <= len && glm::dot(d, r.in) < 1.f)
                    {
                        dst.floodLight.pushBack(
                            {{v.pos[0], v.pos[1], v.pos[2]},
                             {map.at(0, v.st[2]), map.at(1, v.st[3])},
                             {v.pos[0] + r.in.x * r.depth, v.pos[1] + r.in.y * r.depth},
                             f.surf,
                             -1});
                    }
                }
            }
        }
        if (f.surf >= 0 || f.tmpl < 0)
        {
            continue;
        }
        st.faces++;
        st.noLeaf += f.leaves.empty() ? 1 : 0;
        const SrcFace&    t  = b.faces[static_cast<za::SizeT>(f.tmpl)];
        const mtexinfo_t* ti = b.m->surfaces[t.surf].texinfo;
        const LuxelMap    map(t, b.m->surfaces[t.surf]);
        for (const MeshVert& v : b.made[k].verts)
        {
            // (floodsync) a drained pool's surface is a flood's: its vertices on the old rim are the pool's own there
            for (const LightRim& r : b.lightRims[static_cast<za::SizeT>(f.tmpl)])
            {
                const glm::vec2 ab = r.b - r.a, d = glm::vec2{v.pos[0], v.pos[1]} - r.a;
                const float     len = glm::length(ab), along = len > 0.01f ? glm::dot(d, ab) / len : -1.f;
                if (t.suppressed && r.gone && f.normal[2] > 0.f && along >= 0.f && along <= len &&
                    za::fabs(glm::dot(d, r.in)) < 1.f)
                {
                    dst.floodLight.pushBack(
                        {{v.pos[0], v.pos[1], v.pos[2]},
                         {map.at(0, v.st[2]), map.at(1, v.st[3])},
                         {v.pos[0] + r.in.x * r.depth, v.pos[1] + r.in.y * r.depth},
                         t.surf,
                         -1});
                }
            }
            if (f.normal[2] > 0.f)
            {
                dst.floodLight.pushBack(
                    {{v.pos[0], v.pos[1], v.pos[2]}, {map.at(0, v.st[2]), map.at(1, v.st[3])}, {0.f, 0.f}, t.surf, st.faces});
            }
            st.verts++;
            for (int a = 0; a < 2; a++)
            {
                const float want = (v.pos[0] * ti->vecs[a][0] + v.pos[1] * ti->vecs[a][1] + v.pos[2] * ti->vecs[a][2]) / 128.f;
                st.stOff += za::fabs(v.st[a] - want) > 1e-3f + 1e-5f * za::fabs(want) ? 1 : 0;
            }
        }
    }
    for (const ShoreSegment& s : dst.shore)
    {
        if (s.face < 0 || static_cast<za::SizeT>(s.face) >= dst.faces.size())
        {
            continue;
        }
        if (dst.faces[static_cast<za::SizeT>(s.face)].flood)
        {
            st.shoreOnFloods++;
            continue;
        }
        const glm::vec2 past = (s.a + s.b) * 0.5f - s.in * 1.f;
        for (const SrcFace& f : b.faces)
        {
            if (f.surf < 0 && f.normal[2] > 0.f && za::fabs(f.poly[0].z - s.z) < 0.5f && insideXY(f, past))
            {
                st.stale.pushBack({glm::vec3{(s.a + s.b) * 0.5f, s.z}, glm::vec3{past, s.z}});
                break;
            }
        }
    }
}

// The mesh's faces made from the map's and the floods' (no GL: a flood's build runs on the pool); false: none.
bool makeMesh(MeshBuild& b)
{
    const double t0 = Sys_DoubleTime();
    gatherFaces(b);
    gatherFloods(b);
    if (b.faces.empty())
    {
        return false;
    }
    while (b.area / (static_cast<double>(b.cell) * b.cell) > kMaxCells)
    {
        b.cell *= 1.5f;
    }
    findRims(b);
    bucketRims(b);
    makeFaces(b);
    placeFaces(b);
    findLeaves(b);
    if (b.diagnostics)
    {
        checkFloods(b);
    }
    b.out->floodStats.meshFaces = static_cast<int>(b.out->faces.size());
    b.out->floodStats.buildMs   = (Sys_DoubleTime() - t0) * 1000.0;
    return true;
}

void buildMesh(qmodel_t* m, float cell)
{
    freeMesh();
    mesh.model = m;
    q_strlcpy(mesh.name, m->name, sizeof(mesh.name));
    mesh.cell  = cell;
    mesh.built = true;

    MeshBuild b;
    b.m    = m;
    b.cell = cell;
    if (!readSource(b))
    {
        return;
    }
    takeFloods(b, mesh);
    if (!makeMesh(b))
    {
        return;
    }
    uploadMesh(b);
    // (floodtime) the floods' swaps' spare pair, made with the map's mesh (empty until the first swap fills it)
    mesh.spareVbo = GL_CreateBuffer(GL_ARRAY_BUFFER, GL_STATIC_DRAW, "vr liquid mesh verts", 0, nullptr);
    mesh.spareIbo = GL_CreateBuffer(GL_ELEMENT_ARRAY_BUFFER, GL_STATIC_DRAW, "vr liquid mesh indices", 0, nullptr);
    recordPins(b.verts, b.cell); // the surface's height on the CPU (surfaceRise)
}

// ----------------------------------------------------------------------------
// (geomodwater2) The floods' builds: the whole mesh made again on the pool from the map's faces (Ironwail's vertices
// kept from its first build) and the settled floods' surfaces taken on the main thread; its buffers made and it put
// in place of the one in use at the next scene's making after it is done (syncFloods: before any view of that frame
// picks its faces). A later change waits for it to finish, then starts another.

struct FloodBuild
{
    MeshBuild           b;
    Mesh                out;
    jobs::Future<void>  done;
    za::Vector<PinSlot> pins; // (its pins' table, made on the pool too)
    za::SizeT           pinCount = 0;
};
za::UniquePtr<FloodBuild> floodBuild; // seat-shared: the world's floods' mesh being made on the pool (null: none)

// (watercrash) vr_seat_maps_test's aids: the next build posted whatever the floods' state, its job asleep before it
// reads the map; the builds found unfinished as their world went (finishLoads).
struct FloodBuildTest
{
    bool force   = false;
    int  delayMs = 0;
    int  joined  = 0;
} floodBuildTest; // seat-shared: a test's own state

void dropFloodBuild()
{
    if (floodBuild)
    {
        floodBuild->done.get();
        floodBuild.reset();
    }
}

// Whether the mesh is wanted (the swells, ripples, foam or haze on: ensureMesh's test).
[[nodiscard]] bool meshWanted()
{
    const bool waves = (vr_water_geo_waves.value > 0.f && vr_water_geo_amplitude.value > 0.f) ||
                       vr_water_ripples.value > 0.f;
    return waves || vr_water_foam.value > 0.f || vr_heat_haze.value > 0.f;
}

// A finished build put in place of the mesh in use: its data put in the spare pair of buffers, which is taken; the
// pair in use until now is the next swap's spare (last drawn from a swap ago: the floods' rise or a job between).
void putFloodBuild(FloodBuild& fb)
{
    const double t0 = Sys_DoubleTime();
    uploadMesh(fb.b, mesh.spareVbo, mesh.spareIbo);
    Mesh& o          = fb.out;
    mesh.spareVbo    = mesh.vbo;
    mesh.spareIbo    = mesh.ibo;
    mesh.vbo         = o.vbo;
    mesh.ibo         = o.ibo;
    mesh.faces       = ZA_MOVE(o.faces);
    mesh.leaves      = ZA_MOVE(o.leaves);
    mesh.lava        = ZA_MOVE(o.lava);
    mesh.shore       = ZA_MOVE(o.shore);
    mesh.floodGen    = o.floodGen;
    mesh.floodEpoch  = o.floodEpoch;
    mesh.floodsTaken = true;
    mesh.floodRises  = ZA_MOVE(o.floodRises);
    mesh.floodDrains = ZA_MOVE(o.floodDrains);
    mesh.floodStats  = o.floodStats;
    mesh.floodLight  = ZA_MOVE(o.floodLight);
    mesh.framecount  = -1; // (this frame's views pick their faces again)
    mesh.generation++;
    gridPins               = ZA_MOVE(fb.pins); // (made on the pool)
    gridPinCount           = fb.pinCount;
    gridPinCell            = fb.b.cell;
    mesh.floodStats.swapMs = (Sys_DoubleTime() - t0) * 1000.0;
}

} // namespace

void syncFloods()
{
    if (floodBuild)
    {
        if (!floodBuild->done.ready())
        {
            return;
        }
        floodBuild->done.get();
        za::UniquePtr<FloodBuild> fb = ZA_MOVE(floodBuild);
        if (mesh.built && mesh.vbo && fb->b.m == mesh.model && cl.worldmodel == mesh.model)
        {
            putFloodBuild(*fb);
            geomodwater::costAdd(geomodwater::CostStep::MeshBuild, mesh.floodStats.buildMs);
            geomodwater::costAdd(geomodwater::CostStep::MeshSwap, mesh.floodStats.swapMs);
        }
    }
    if (!mesh.built || !mesh.vbo || !cl.worldmodel || cl.worldmodel != mesh.model || !meshWanted() ||
        (mesh.floodsTaken && mesh.floodGen == geomodwater::meshGeneration() && !floodBuildTest.force))
    {
        return;
    }
    const int delayMs    = za::exchange(floodBuildTest.delayMs, 0);
    floodBuildTest.force = false;
    floodBuild           = za::makeUnique<FloodBuild>();
    FloodBuild* raw      = floodBuild.get();
    raw->b.m             = cl.worldmodel;
    raw->b.out           = &raw->out;
    raw->b.cell          = mesh.cell;
    raw->out.cell        = mesh.cell;
    const double t0      = Sys_DoubleTime();
    takeFloods(raw->b, raw->out);
    geomodwater::costAdd(geomodwater::CostStep::MeshTake, (Sys_DoubleTime() - t0) * 1000.0);
    // (the job reads the world model: finishLoads waits for it before the model goes)
    raw->done = jobs::async([raw, delayMs]
    {
        if (delayMs > 0)
        {
            Sys_Sleep(static_cast<unsigned long>(delayMs)); // (a test's)
        }
        if (makeMesh(raw->b))
        {
            raw->pinCount = makePins(raw->b.verts, raw->b.cell, raw->pins);
        }
    });
}

void finishLoads()
{
    floodBuildTest.joined += floodBuildBusy() ? 1 : 0;
    dropFloodBuild();
    mesh.model = nullptr; // (freed next; a map loaded again has its address: made again for it, ensureMesh)
}

bool floodBuildBusy()
{
    return floodBuild && !floodBuild->done.ready();
}

void testForceFloodBuild(const int delayMs)
{
    floodBuildTest.force   = true;
    floodBuildTest.delayMs = delayMs;
}

bool floodBuildAsked()
{
    return floodBuildTest.force;
}

int floodBuildsJoined()
{
    return floodBuildTest.joined;
}

bool meshHoldsFloodRise(int rise)
{
    if (!(mesh.built && mesh.vbo && mesh.floodsTaken && cl.worldmodel == mesh.model && meshWanted() &&
          mesh.floodEpoch == geomodwater::meshEpoch()))
    {
        return false;
    }
    if (rise >= 0)
    {
        return static_cast<za::SizeT>(rise) < mesh.floodRises.size() && mesh.floodRises[static_cast<za::SizeT>(rise)];
    }
    if (rise <= -2)
    {
        const za::SizeT di = static_cast<za::SizeT>(-(rise + 2));
        return di < mesh.floodDrains.size() && mesh.floodDrains[di];
    }
    return false;
}

void setFloodDiagnostics(bool enabled)
{
    floodDiagnostics = enabled;
}

FloodMeshStats floodMeshStats()
{
    FloodMeshStats s = mesh.floodStats;
    s.current        = mesh.built && mesh.floodsTaken && mesh.floodGen == geomodwater::meshGeneration();
    return s;
}

VolumeCheck volumeCheck()
{
    return volumeGeneration.check;
}

void volumeCheckStart(bool on)
{
    volumeGeneration.check   = VolumeCheck{};
    volumeGeneration.checkOn = on;
}

FloodLightCheck floodLightCheck()
{
    FloodLightCheck c;
    const qmodel_t* m = mesh.model;
    if (!mesh.built || !m || cl.worldmodel != m)
    {
        return c;
    }
    const auto lit = [](const msurface_t& s) { return s.samples && !(s.flags & SURF_DRAWTILED) && s.styles[0] != 255; };
    // a surface's light at a luxel of its lightmap (between four, as it is drawn; its first style, the colours' mean)
    const auto lightAt = [](const msurface_t& s, float ls, float lt)
    {
        const int smax = (s.extents[0] >> 4) + 1, tmax = (s.extents[1] >> 4) + 1;
        ls             = za::clamp(ls, 0.f, static_cast<float>(smax - 1));
        lt             = za::clamp(lt, 0.f, static_cast<float>(tmax - 1));
        const int   s0 = static_cast<int>(ls), t0 = static_cast<int>(lt);
        const int   s1 = za::min(s0 + 1, smax - 1), t1 = za::min(t0 + 1, tmax - 1);
        const float fs = ls - static_cast<float>(s0), ft = lt - static_cast<float>(t0);
        const auto  at = [&](int x, int y)
        {
            const byte* p = s.samples + (y * smax + x) * 3;
            return static_cast<float>(p[0] + p[1] + p[2]) / 3.f;
        };
        return (at(s0, t0) * (1.f - fs) + at(s1, t0) * fs) * (1.f - ft) + (at(s0, t1) * (1.f - fs) + at(s1, t1) * fs) * ft;
    };
    const auto lightAtPoint = [&](const msurface_t& s, const glm::vec2& p, float z)
    {
        float l[2];
        for (int a = 0; a < 2; a++)
        {
            const float* v = s.texinfo->vecs[a];
            l[a]           = (p.x * v[0] + p.y * v[1] + z * v[2] + v[3] - static_cast<float>(s.texturemins[a])) / 16.f;
        }
        return lightAt(s, l[0], l[1]);
    };
    // the map's own level liquid faces with a lightmap
    struct Pool
    {
        const msurface_t*     s = nullptr;
        za::Vector<glm::vec2> poly;
        float                 z = 0.f;
    };
    za::Vector<Pool> pools;
    for (int i = m->firstmodelsurface; i < m->firstmodelsurface + m->nummodelsurfaces; i++)
    {
        const msurface_t& s = m->surfaces[i];
        if (!(s.flags & SURF_DRAWTURB) || s.numedges < 3 || !lit(s) || za::fabs(s.plane->normal[2]) < 0.99f)
        {
            continue;
        }
        Pool p;
        p.s = &s;
        for (int k = 0; k < s.numedges; k++)
        {
            const int    e = m->surfedges[s.firstedge + k];
            const float* v = m->vertexes[e >= 0 ? m->edges[e].v[0] : m->edges[-e].v[1]].position;
            p.poly.pushBack(glm::vec2{v[0], v[1]});
            p.z = v[2];
        }
        pools.pushBack(ZA_MOVE(p));
    }
    const auto holds = [](const Pool& p, const glm::vec2& q)
    {
        bool pos = false, neg = false;
        for (za::SizeT k = 0; k < p.poly.size(); k++)
        {
            const float x = cross2(p.poly[(k + 1) % p.poly.size()] - p.poly[k], q - p.poly[k]);
            pos           = pos || x > 0.01f;
            neg           = neg || x < -0.01f;
        }
        return !(pos && neg);
    };
    struct Seen
    {
        float light;
        int   face;
    };
    ankerl::unordered_dense::map<za::U64, Seen> seen;
    double                                      ratioSum = 0.0, lineSum = 0.0;
    c.ratioMin = c.lineMin = c.lightMin = c.rawMin = 1e30f;
    for (const FloodLightVert& v : mesh.floodLight)
    {
        const msurface_t& ts = m->surfaces[v.surf];
        if (v.face < 0)
        {
            // (the pool's own vertex on a rim whose wall is gone: what it reads over the pool's light beside it; and
            // the lightmap's own luxel there, the shadow it no longer reads)
            if (lit(ts))
            {
                const float ref  = za::max(lightAtPoint(ts, glm::vec2{v.ref[0], v.ref[1]}, v.pos[2]), 1.f);
                const float line = lightAt(ts, v.luxel[0], v.luxel[1]) / ref;
                lineSum += static_cast<double>(line);
                if (line < c.lineMin)
                {
                    c.lineMin      = line;
                    c.lineMinAt[0] = v.pos[0];
                    c.lineMinAt[1] = v.pos[1];
                }
                c.rawMin = za::min(c.rawMin, lightAtPoint(ts, glm::vec2{v.pos[0], v.pos[1]}, v.pos[2]) / ref);
                c.linePoints++;
            }
            continue;
        }
        c.verts++;
        if (!lit(ts))
        {
            c.unlit++;
            continue;
        }
        const float light = lightAt(ts, v.luxel[0], v.luxel[1]);
        c.lightMin        = za::min(c.lightMin, light);
        c.lightMax        = za::max(c.lightMax, light);
        const za::U64 key = (static_cast<za::U64>(za::llround(v.pos[0] * 16.f) & 0x1fffff) << 42) |
                            (static_cast<za::U64>(za::llround(v.pos[1] * 16.f) & 0x1fffff) << 21) |
                            static_cast<za::U64>(za::llround(v.pos[2] * 16.f) & 0x1fffff);
        const auto    it  = seen.find(key);
        if (it == seen.end())
        {
            seen.emplace(key, Seen{light, v.face});
        }
        else if (it->second.face != v.face)
        {
            if (za::fabs(it->second.light - light) > c.seamMax)
            {
                c.seamMax   = za::fabs(it->second.light - light);
                c.seamAt[0] = v.pos[0];
                c.seamAt[1] = v.pos[1];
            }
        }
        // the pool's rim nearest to it
        const glm::vec2 q{v.pos[0], v.pos[1]};
        float           best = 1e30f;
        glm::vec2       rim{};
        const Pool*     rimPool = nullptr;
        // (floodsync: the pool by its height in the map, the template's: its surface may stand lower now)
        const float poolZ = ts.plane->normal[2] < 0.f ? -ts.plane->dist : ts.plane->dist;
        for (const Pool& p : pools)
        {
            if (za::fabs(p.z - poolZ) > 0.5f || p.s->texinfo->texnum != ts.texinfo->texnum)
            {
                continue;
            }
            if (holds(p, q))
            {
                best = 0.f;
                break;
            }
            for (za::SizeT k = 0; k < p.poly.size(); k++)
            {
                const glm::vec2 a = p.poly[k], ab = p.poly[(k + 1) % p.poly.size()] - a;
                const float     len2 = glm::dot(ab, ab);
                const glm::vec2 on   = a + ab * (len2 > 0.f ? za::clamp(glm::dot(q - a, ab) / len2, 0.f, 1.f) : 0.f);
                const float     d    = glm::length(q - on);
                if (d < best)
                {
                    best    = d;
                    rim     = on;
                    rimPool = &p;
                }
            }
        }
        if (!rimPool || best < 0.05f)
        {
            continue; // (no pool of its liquid at its height, or it is on the pool's own face)
        }
        const glm::vec2 in  = (rim - q) / best;
        float           ref = -1.f;
        for (const float depth : {floodLightInset, 16.f, 8.f, 1.f})
        {
            const glm::vec2 at = rim + in * depth;
            for (const Pool& p : pools)
            {
                if (za::fabs(p.z - poolZ) <= 0.5f && p.s->texinfo->texnum == ts.texinfo->texnum && holds(p, at))
                {
                    ref = lightAtPoint(*p.s, at, p.z);
                    break;
                }
            }
            if (ref >= 0.f)
            {
                c.narrow += depth < floodLightInset ? 1 : 0;
                break;
            }
        }
        if (ref < 0.f)
        {
            continue;
        }
        c.compared++;
        const float ratio = light / za::max(ref, 1.f);
        ratioSum += static_cast<double>(ratio);
        c.ratioMin = za::min(c.ratioMin, ratio);
        if (ratio > c.ratioMax)
        {
            c.ratioMax      = ratio;
            c.ratioMaxAt[0] = v.pos[0];
            c.ratioMaxAt[1] = v.pos[1];
        }
        c.dark += ratio < 0.85f && ref - light > 12.f ? 1 : 0;
    }
    c.ratioMean = c.compared > 0 ? static_cast<float>(ratioSum / c.compared) : 0.f;
    c.lineMean  = c.linePoints > 0 ? static_cast<float>(lineSum / c.linePoints) : 0.f;
    c.ratioMin  = c.compared > 0 ? c.ratioMin : 0.f;
    c.lightMin  = c.lightMax > 0.f ? c.lightMin : 0.f;
    c.lineMin   = c.linePoints > 0 ? c.lineMin : 0.f;
    c.rawMin    = c.linePoints > 0 ? c.rawMin : 0.f;
    return c;
}

namespace
{

// The mesh for this map and cell size, built if need be; false if the waves are off or it has nothing.
bool ensureMesh()
{
    qmodel_t* m = cl.worldmodel;
    if (r_visframecount < mesh.visframe)
    {
        freeMesh(); // a map (re)loaded: its lightmaps and Ironwail's vertices made again (and not kept with the waves off)
    }
    mesh.visframe = r_visframecount;
    // wanted for the swells, the splashes' ripples, the shoreline foam (the distance to the shore, in the pins) or the
    // haze over lava
    if (!m || !meshWanted())
    {
        return false;
    }
    const float cell = za::clamp(vr_water_geo_cell.value, 4.f, 128.f);
    if (!mesh.built || m != mesh.model || ZA_STRCMP(m->name, mesh.name) != 0 || cell != mesh.cell)
    {
        buildMesh(m, cell);
        mesh.cell = cell;
    }
    return mesh.vbo != 0 && !mesh.faces.empty();
}

// This view's faces of the mesh: in the PVS, the frustum and seen from their side; cut near the eye, flat past it.
void markMesh(const byte* vis)
{
    QVR_PROFILE("water mesh pick");
    mesh.framecount = -1;
    if (!ensureMesh())
    {
        return;
    }
    mesh.framecount = r_framecount;
    mesh.ranges.clear();
    mesh.rangeZ.clear();
    const za::SizeT numtex = static_cast<za::SizeT>(mesh.model->numtextures);
    mesh.texBegin.clear();
    mesh.texBegin.resize(numtex, 0);
    mesh.texEnd.clear();
    mesh.texEnd.resize(numtex, 0);
    const float* eye     = r_refdef.vieworg;
    int          lastTex = -1;
    for (MeshFace& f : mesh.faces)
    {
        if (f.texnum != lastTex)
        {
            if (lastTex >= 0)
            {
                mesh.texEnd[static_cast<za::SizeT>(lastTex)] = static_cast<int>(mesh.ranges.size());
            }
            lastTex                                        = f.texnum;
            mesh.texBegin[static_cast<za::SizeT>(lastTex)] = static_cast<int>(mesh.ranges.size());
        }
        bool        visRise = true;
        const float dz      = f.rise != -1 ? geomodwater::riseOffset(f.rise, &visRise) : 0.f;
        if (!visRise)
        {
            continue;
        }
        if (eye[0] * f.normal[0] + eye[1] * f.normal[1] + eye[2] * f.normal[2] - (f.dist + f.normal[2] * dz) <
            -2.f * kMaxSwell)
        {
            continue;
        }
        bool seen = vis == nullptr;
        for (int i = 0; i < f.numLeaves && !seen; i++)
        {
            const int l = mesh.leaves[static_cast<za::SizeT>(f.firstLeaf + i)] - 1;
            seen        = (vis[l >> 3] & (1 << (l & 7))) != 0;
        }
        if (seen)
        {
            f.pvsFrame = r_framecount;
        }
        vec3_t mins, maxs;
        float  d2 = 0.f;
        for (int a = 0; a < 3; a++)
        {
            const float fmin = f.mins[a] + (a == 2 ? dz : 0.f);
            const float fmax = f.maxs[a] + (a == 2 ? dz : 0.f);
            mins[a]          = fmin - kMaxSwell;
            maxs[a]          = fmax + kMaxSwell;
            const float d    = za::max(fmin - eye[a], 0.f, eye[a] - fmax);
            d2 += d * d;
        }
        if (!seen || R_CullBox(mins, maxs))
        {
            continue;
        }
        const bool      flat  = d2 > (kFadeEnd + 16.f) * (kFadeEnd + 16.f);
        const unsigned  first = flat ? f.flat : f.full, count = flat ? f.flatCount : f.fullCount;
        const za::SizeT n = mesh.ranges.size();
        if (n > static_cast<za::SizeT>(mesh.texBegin[static_cast<za::SizeT>(lastTex)]) &&
            mesh.ranges[n - 2] + mesh.ranges[n - 1] == first && mesh.rangeZ.back() == dz)
        {
            mesh.ranges[n - 1] += count;
        }
        else
        {
            mesh.ranges.pushBack(first);
            mesh.ranges.pushBack(count);
            mesh.rangeZ.pushBack(dz);
        }
    }
    if (lastTex >= 0)
    {
        mesh.texEnd[static_cast<za::SizeT>(lastTex)] = static_cast<int>(mesh.ranges.size());
    }
}

// ----------------------------------------------------------------------------
// The underwater view: no pass of its own. The fog is the engine's (Fog_SetupFrame: every shader has it), the tint
// Quake's colour shift in the liquid's colour, the wobble and blur the eye's post-processing (GL_PostProcess).

int   viewLiquid = 0;   // the contents the eye is in this view (0: none, or the underwater view off)
float viewLight  = 1.f; // how lit the place is (1: Quake's full light), for the fog's colour

struct Look
{
    float         fog[3];
    float         distance; // units at which half the view is fogged
    unsigned char tint[3];  // the colour shift's colour
    int           percent;  // and its strength (Quake's: 128 water, 150 slime and lava)
    bool          lit;      // the fog is as lit as the place (lava glows)
};

// Water's greenish murk, slime's thick green, lava's glow.
constexpr Look looks[3] = {
    {{0.09f, 0.15f, 0.15f}, 400.f, {30, 80, 80}, 50, true},
    {{0.04f, 0.12f, 0.02f}, 160.f, {20, 70, 10}, 120, true},
    {{0.95f, 0.35f, 0.05f}, 45.f, {255, 100, 20}, 150, false},
};

[[nodiscard]] const Look& look()
{
    return looks[viewLiquid == CONTENTS_SLIME ? 1 : viewLiquid == CONTENTS_LAVA ? 2 : 0];
}

// Whether this view gets the underwater view: an eye's, and a flat screen's (no headset for this seat) as well (his
// words 2026-12-01, words_1201t 10: "we don't really apply any underwater distorsion in flatscreen with the default
// settings, it should match the same distorsion we have in VR"). Not a headset's other views (its desktop window's).
[[nodiscard]] bool underwaterViewHere()
{
    return stereo::isRenderingEye() || !vrActive();
}

// vr_water_view_test (tutfix3): with the view in a liquid (the script puts him there: vrtutorial's pool), the
// underwater view is on with the settings as they are (the defaults in a test run): its liquid, its wobble, and on a
// flat screen the post-process that draws it, r_waterwarp's warp off. Ends "water_view_test: N passed, M failed".
struct ViewTest
{
    bool           on{false};
    int            views{0};
    int            wet{0}; // views in a row in a liquid
    testkit::Tally tally;
};
ViewTest viewTest; // seat-shared: the main view's

constexpr const char* viewTestName = "water_view_test";

void viewTestFrame(int contents)
{
    if (!viewTest.on || (vrActive() && !stereo::isRenderingEye()))
    {
        return;
    }
    viewTest.views++;
    viewTest.wet = worldtrace::isLiquid(contents) ? viewTest.wet + 1 : 0;
    if (viewTest.wet < 3)
    {
        if (viewTest.views > 600)
        {
            viewTest.tally.check(false, viewTestName, "timed out: the view never in a liquid (put him under water first)");
            viewTest.on = false;
            viewTest.tally.verdict(viewTestName);
        }
        return;
    }
    const glm::vec3 w = viewWobble();
    viewTest.tally.check(viewLiquid != 0,
                         viewTestName,
                         va("the underwater view on in a liquid (%s; vr_water_underwater %s)",
                            vrActive() ? "headset" : "flat screen",
                            vr_water_underwater.string));
    viewTest.tally.check(w.y > 0.f, viewTestName, va("its wobble on (%.4f; vr_water_wobble %s)", w.y, vr_water_wobble.string));
    viewTest.tally.check(w.z > 0.f, viewTestName, va("its blur on (%.4f)", w.z));
    if (!vrActive())
    {
        viewTest.tally.check(VR_WaterPostProcess() != 0 && GL_NeedsPostprocess(),
                             viewTestName,
                             "a flat screen: the post-process draws it");
    }
    Con_Printf("%s: %s, liquid %d, wobble %.4f, blur %.4f\n",
               viewTestName,
               vrActive() ? "headset" : "flat screen",
               viewLiquid,
               w.y,
               w.z);
    viewTest.on = false;
    viewTest.tally.verdict(viewTestName);
}

} // namespace

void viewTest_f()
{
    viewTest    = ViewTest{};
    viewTest.on = true;
    Con_Printf("%s: started\n", viewTestName);
}

bool uiMaskWanted{
    false}; // seat-shared: this frame's 2D layers keep their coverage in the target's alpha (VR_WaterUiMaskFrame)
bool uiMask{false};        // seat-shared: some 2D layer did this frame: the post-process reads it
bool uiMaskDrawing{false}; // seat-shared: a 2D layer is being drawn (its blend accumulates that alpha)
bool uiTestWet{false};     // seat-shared: vr_water_ui_test: every view under water
bool uiMaskOff{false};     // seat-shared: vr_water_ui_test: the mask left off, to see what the warp does to the menu

// Splitscreen (uwseat): each seat's view as its pass drew it (VR_WaterSeatDrawn), so the post-process warps each tile
// by its own view (a seat in water, another dry: only the first's tile wobbles). The post-process runs all frame or not
// (every view's target the same), from the seats' last frame: a seat going under shows its warp a frame late.
struct SeatWarp
{
    unsigned  frame{0}; // seatFrame when drawn (an older one: not drawn this frame)
    glm::vec3 wobble{}; // viewWobble's: time, wobble, blur (both 0: dry)
    float     proj[4]{};
    float     fwd[3]{}, left[3]{}, up[3]{};
    int       tile[4]{}; // its tile in the window, GL's pixels (x, y from the lower left, w, h)
};
SeatWarp seatWarps[MAX_SPLITSEATS]; // seat-shared: every seat's, indexed by seat (the window's post-process reads them all)
unsigned seatFrame{0};              // seat-shared: the window's frames (VR_WaterUiMaskFrame)
bool     seatsSplit{false};         // seat-shared: this frame's views are the seats' tiles
bool     seatsWet{false};           // seat-shared: ... and a seat's warped last frame: the post-process runs this frame
int      seatTestWet{-1};           // seat-shared: vr_water_seat_test: the seats forced wet (a bit each; -1: off)
bool     seatTestNoWarp{false};     // seat-shared: vr_water_seat_test: the post-process's warp left out
int seatDraws[MAX_SPLITSEATS + 1]{}; // seat-shared: this post-process's draws: a seat each (-1: the window, unwarped)

[[nodiscard]] bool seatWarped(const SeatWarp& s, unsigned frame)
{
    return s.frame == frame && s.wobble.y + s.wobble.z > 0.f;
}

// vr_water_ui_test (uwmenu): with the view under water and a menu open (the script's: flat, or splitscreen after
// seat_join), the window as the post-process leaves it (read back before the present) three ways: the warp with the
// 2D layers masked (the default), the warp with the mask off, and no warp at all (wobble and blur 0). The menu and the
// HUD must be the same as in the no warp image: the masked one differs from it in far fewer pixels than the unmasked.
// Ends "water_ui_test: N passed, M failed".
struct UiTest
{
    int phase{0}; // 0 off, 1 wait (masked), 2 read (masked), 3 wait (off), 4 read (off), 5 wait (no warp), 6 read
    int wait{0};
    int w{0}, h{0};
    za::Vector<unsigned char> masked, unmasked;
    char                      savedWobble[32]{}, savedUnder[32]{};
    testkit::Tally            tally;
};
UiTest uiTest; // seat-shared: the window's

constexpr const char* uiTestName   = "water_ui_test";
constexpr int         uiTestSettle = 4; // frames for a changed setting to reach the window

void uiTestRead(za::Vector<unsigned char>& out)
{
    uiTest.w = glwidth;
    uiTest.h = glheight;
    out.resize(static_cast<za::SizeT>(uiTest.w) * static_cast<za::SizeT>(uiTest.h) * 4u);
    GLint previous = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previous);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, 0);
    glReadPixels(glx, gly, uiTest.w, uiTest.h, GL_RGBA, GL_UNSIGNED_BYTE, out.data());
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previous));
}

// Pixels of `a` that differ from `b` by more than a level or two (a menu's text edges, boxes and bars; not the faint
// tint the underwater fog gives the world behind a fade).
int uiTestDiff(const za::Vector<unsigned char>& a, const za::Vector<unsigned char>& b)
{
    int count = 0;
    for (za::SizeT i = 0; i + 3 < a.size() && i + 3 < b.size(); i += 4)
    {
        int d = 0;
        for (za::SizeT c = 0; c < 3; c++)
        {
            d = za::max(d, za::abs(static_cast<int>(a[i + c]) - static_cast<int>(b[i + c])));
        }
        count += d > 24 ? 1 : 0;
    }
    return count;
}

void uiTestFrame()
{
    UiTest& t = uiTest;
    if (t.phase == 0)
    {
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    switch (t.phase)
    {
        case 1:
            if (!water::uiMask)
            {
                t.tally.check(false,
                              uiTestName,
                              "no 2D layer was masked: not under water or not a flat screen (put him under water first)");
                t.phase = 7;
                break;
            }
            uiTestRead(t.masked);
            water::uiMaskOff = true;
            t.phase          = 3;
            t.wait           = uiTestSettle;
            break;
        case 3:
            uiTestRead(t.unmasked);
            water::uiMaskOff = false;
            Cvar_Set("vr_water_wobble", "0");
            Cvar_Set("vr_water_underwater", "0");
            t.phase = 5;
            t.wait  = uiTestSettle;
            break;
        case 5:
        {
            za::Vector<unsigned char> plain;
            uiTestRead(plain);
            const int withMask    = uiTestDiff(t.masked, plain);
            const int withoutMask = uiTestDiff(t.unmasked, plain);
            Con_Printf("%s: %dx%d, pixels off the unwarped window: masked %d, unmasked %d\n",
                       uiTestName,
                       t.w,
                       t.h,
                       withMask,
                       withoutMask);
            t.tally.check(withoutMask > 200, uiTestName, va("the warp does reach an unmasked menu (%d pixels)", withoutMask));
            t.tally.check(withMask * 5 <= withoutMask,
                          uiTestName,
                          va("masked: the menu and HUD keep their pixels (%d against %d unmasked)", withMask, withoutMask));
            t.phase = 7;
            break;
        }
        default:
            break;
    }
    if (t.phase == 7)
    {
        Cvar_Set("vr_water_wobble", t.savedWobble);
        Cvar_Set("vr_water_underwater", t.savedUnder);
        water::uiMaskOff = false;
        water::uiTestWet = false;
        t.phase          = 0;
        t.tally.verdict(uiTestName);
    }
}

void uiTest_f()
{
    uiTest           = UiTest{};
    uiTest.phase     = 1;
    water::uiTestWet = true;
    uiTest.wait      = uiTestSettle;
    q_strlcpy(uiTest.savedWobble, vr_water_wobble.string, sizeof(uiTest.savedWobble));
    q_strlcpy(uiTest.savedUnder, vr_water_underwater.string, sizeof(uiTest.savedUnder));
    Con_Printf("%s: started\n", uiTestName);
}

// vr_water_seat_test <wet seats> (uwseat): splitscreen with the seats in a bitmask forced under water (1: seat 1, 2:
// seat 2, 3: both, 0: neither) and the others forced dry, the window read back twice: with the post-process's warp and
// without it (the same views otherwise, their fog and tint too). Each wet seat's tile must change, each dry one's not
// (the warp stays in its own tile). Ends "water_seat_test: N passed, M failed".
struct SeatTest
{
    int                       phase{0}; // 0 off, 1 wait (warped), 2 wait (no warp), 3 done
    int                       wait{0};
    int                       mask{0};
    za::Vector<unsigned char> warped;
    testkit::Tally            tally;
};
SeatTest seatTest; // seat-shared: the window's

constexpr const char* seatTestName = "water_seat_test";

// Pixels of tile (GL's x, y, w, h) that differ between the two window images (uiTestDiff's threshold).
int seatTestTileDiff(const za::Vector<unsigned char>& a, const za::Vector<unsigned char>& b, const int tile[4])
{
    int count = 0;
    for (int y = za::max(tile[1], 0); y < za::min(tile[1] + tile[3], uiTest.h); y++)
    {
        for (int x = za::max(tile[0], 0); x < za::min(tile[0] + tile[2], uiTest.w); x++)
        {
            const za::SizeT i = (static_cast<za::SizeT>(y) * static_cast<za::SizeT>(uiTest.w) + static_cast<za::SizeT>(x)) *
                                4u;
            int d = 0;
            for (za::SizeT c = 0; c < 3 && i + 3 < a.size() && i + 3 < b.size(); c++)
            {
                d = za::max(d, za::abs(static_cast<int>(a[i + c]) - static_cast<int>(b[i + c])));
            }
            count += d > 24 ? 1 : 0;
        }
    }
    return count;
}

void seatTestFrame()
{
    SeatTest& t = seatTest;
    if (t.phase == 0)
    {
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    if (t.phase == 1)
    {
        uiTestRead(t.warped);
        water::seatTestNoWarp = true;
        t.phase               = 2;
        t.wait                = uiTestSettle;
        return;
    }
    za::Vector<unsigned char> plain;
    uiTestRead(plain);
    int tiles = 0;
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        const SeatWarp& seat = seatWarps[s];
        if (seat.frame != seatFrame || !seatsSplit)
        {
            continue;
        }
        tiles++;
        const int  area = za::max(seat.tile[2] * seat.tile[3], 1);
        const int  diff = seatTestTileDiff(t.warped, plain, seat.tile);
        const bool wet  = (t.mask >> s) & 1;
        Con_Printf("%s: seat %d (%s) tile %d,%d %dx%d: %d pixels warped (%.2f%%)\n",
                   seatTestName,
                   s + 1,
                   wet ? "wet" : "dry",
                   seat.tile[0],
                   seat.tile[1],
                   seat.tile[2],
                   seat.tile[3],
                   diff,
                   100.f * diff / area);
        // (wet: over 0.5% of the tile, e1m1's start fogged under water gave 1.6%; dry: at most 0.1%, it gave 11 pixels)
        t.tally.check(wet ? diff * 200 > area : diff * 1000 <= area,
                      seatTestName,
                      va("seat %d's tile %s (%d of %d pixels changed by the warp)",
                         s + 1,
                         wet ? "warped" : "not warped",
                         diff,
                         area));
    }
    t.tally.check(tiles >= 2, seatTestName, va("the seats drawn in tiles (%d; seat_join first)", tiles));
    water::seatTestWet    = -1;
    water::seatTestNoWarp = false;
    t.phase               = 0;
    t.tally.verdict(seatTestName);
}

void seatTest_f()
{
    seatTest       = SeatTest{};
    seatTest.phase = 1;
    seatTest.mask  = Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 1;
    seatTest.wait  = uiTestSettle;
    seatTestWet    = seatTest.mask;
    if (seatTest.mask < 0 ||
        (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "hold"))) // (a look, a bench: kept so; -1 ends it)
    {
        seatTest.phase = 0;
        Con_Printf("%s: wet seats %d held (vr_water_seat_test -1: as they are)\n", seatTestName, seatTest.mask);
        return;
    }
    Con_Printf("%s: started (wet seats %d)\n", seatTestName, seatTest.mask);
}

const za::Vector<LavaTop>& lavaTops(unsigned& generation)
{
    generation = mesh.built ? mesh.generation : 0;
    return mesh.lava;
}

bool lavaTopInPvs(const LavaTop& top)
{
    return top.face >= 0 && static_cast<za::SizeT>(top.face) < mesh.faces.size() &&
           mesh.faces[static_cast<za::SizeT>(top.face)].pvsFrame == r_framecount;
}

const za::Vector<ShoreSegment>& shoreSegments(unsigned& generation)
{
    generation = mesh.built ? mesh.generation : 0;
    return mesh.shore;
}

bool shoreSeen(const ShoreSegment& s)
{
    // (the particles run once a frame, before its views: the last frame's, every eye and the spectator)
    return s.face >= 0 && static_cast<za::SizeT>(s.face) < mesh.faces.size() &&
           mesh.faces[static_cast<za::SizeT>(s.face)].pvsFrame >= r_framecount - 6;
}

namespace
{

// Each liquid's foam (FoamLook), water's, lava's, slime's: its settings (on, opacity, particles) and its look's tuning
// constants (vr_tunables.inc, "Graphics > Liquids - Shoreline Foam").
struct FoamCvars
{
    cvar_t *       on, *opacity;
    const Tunable *frequency, *strength, *breathe, *breatheSpeed, *breatheIrregularity, *red, *green, *blue;
    cvar_t*        particles;
    const Tunable *particleLife, *particleOpacity, *particleSize, *particleShore, *edge;
};
constexpr FoamCvars foamCvars[3] = {
    {&vr_water_foam_on,
     &vr_water_foam_opacity,
     &vr_water_foam_frequency,
     &vr_water_foam_strength,
     &vr_water_foam_breathe,
     &vr_water_foam_breathe_speed,
     &vr_water_foam_breathe_irregularity,
     &vr_water_foam_red,
     &vr_water_foam_green,
     &vr_water_foam_blue,
     &vr_water_foam_particles,
     &vr_water_foam_particle_life,
     &vr_water_foam_particle_opacity,
     &vr_water_foam_particle_size,
     &vr_water_foam_particle_shore,
     &vr_water_foam_edge},
    {&vr_lava_foam_on,
     &vr_lava_foam_opacity,
     &vr_lava_foam_frequency,
     &vr_lava_foam_strength,
     &vr_lava_foam_breathe,
     &vr_lava_foam_breathe_speed,
     &vr_lava_foam_breathe_irregularity,
     &vr_lava_foam_red,
     &vr_lava_foam_green,
     &vr_lava_foam_blue,
     &vr_lava_foam_particles,
     &vr_lava_foam_particle_life,
     &vr_lava_foam_particle_opacity,
     &vr_lava_foam_particle_size,
     &vr_lava_foam_particle_shore,
     &vr_lava_foam_edge},
    {&vr_slime_foam_on,
     &vr_slime_foam_opacity,
     &vr_slime_foam_frequency,
     &vr_slime_foam_strength,
     &vr_slime_foam_breathe,
     &vr_slime_foam_breathe_speed,
     &vr_slime_foam_breathe_irregularity,
     &vr_slime_foam_red,
     &vr_slime_foam_green,
     &vr_slime_foam_blue,
     &vr_slime_foam_particles,
     &vr_slime_foam_particle_life,
     &vr_slime_foam_particle_opacity,
     &vr_slime_foam_particle_size,
     &vr_slime_foam_particle_shore,
     &vr_slime_foam_edge},
};

} // namespace

FoamLook foamLook(int liquid)
{
    const FoamCvars& v = foamCvars[za::clamp(liquid, 0, 2)];
    FoamLook         l;
    l.opacity             = za::clamp(v.opacity->value, 0.f, 1.5f);
    l.on                  = vr_water_foam.value > 0.f && v.on->value != 0.f && l.opacity > 0.f;
    l.frequency           = za::clamp(v.frequency->value, 0.25f, 4.f);
    l.strength            = za::clamp(v.strength->value, 0.25f, 3.f);
    l.breathe             = za::clamp(v.breathe->value, 0.f, 1.f);
    l.breatheSpeed        = za::clamp(v.breatheSpeed->value, 0.1f, 4.f);
    l.breatheIrregularity = za::clamp(v.breatheIrregularity->value, 0.f, 1.f);
    l.color = {za::clamp(v.red->value, 0.f, 2.f), za::clamp(v.green->value, 0.f, 2.f), za::clamp(v.blue->value, 0.f, 2.f)};
    l.particles       = za::clamp(v.particles->value, 0.f, 4.f);
    l.particleLife    = za::clamp(v.particleLife->value, 0.2f, 4.f);
    l.particleOpacity = za::clamp(v.particleOpacity->value, 0.f, 1.f);
    l.particleSize    = za::clamp(v.particleSize->value, 0.25f, 4.f);
    l.particleShore   = za::clamp(v.particleShore->value, -4.f, 16.f);
    l.edge            = za::clamp(v.edge->value, 0.f, 12.f);
    return l;
}

int foamContents(int liquid)
{
    return liquid == 1 ? CONTENTS_LAVA : liquid == 2 ? CONTENTS_SLIME : CONTENTS_WATER;
}

// ----------------------------------------------------------------------------
// Ripples (vr_water_ripples): each splash the client is sent (particles::spawn: Preset::Splash, and an explosion under
// a surface) starts a ring of waves on the liquid, kept here (the last kMaxRipples, a stronger one close by just
// now merged into it) and put in each view's frame data: where, the surface's height, how old, how high it is now
// (rising over a tenth of a second, then dying down by e every vr_water_ripple_decay seconds). The shaders
// (gl_shaders.h, LiquidRipples) add a travelling ring of crests round each on the level liquid faces at that height:
// in the vertices of the geometric waves' mesh (held still at the rim, faded out with distance, as the swells), and
// in the shading's normal, with finer ripples riding on them. All from the client's time: the same in both eyes and
// at any frame rate.

namespace
{

constexpr int   kMaxRipples = 32;   // gl_shaders.h's RippleAt
constexpr float kMaxRipple  = 24.f; // units, one ripple's height at most (kMaxSwell leaves room for it)

// How many may be kept (vr_water_ripple_max).
[[nodiscard]] int maxRipples()
{
    return za::clamp(static_cast<int>(vr_water_ripple_max.value), 1, kMaxRipples);
}

struct RippleEvent
{
    glm::vec3       at{0.f};
    double          time    = 0.0;
    float           amp     = 0.f; // units at its start (0: none)
    const qmodel_t* world   = nullptr;
    float           seconds = 0.f; // it dies down to a third in (0: vr_water_ripple_decay)
};
za::Array<RippleEvent, kMaxRipples> rippleEvents;

// How high it is `age` seconds on.
[[nodiscard]] float rippleHeight(const RippleEvent& e, float age)
{
    if (e.amp <= 0.f || e.world != cl.worldmodel || age < 0.f)
    {
        return 0.f;
    }
    const float rise = za::min(age / 0.1f, 1.f);
    return e.amp * rise * rise * (3.f - 2.f * rise) *
           za::exp(-age / za::clamp(e.seconds > 0.f ? e.seconds : vr_water_ripple_decay.value, 0.1f, 10.f));
}

// This view's ripples into the frame data (the ones still there, packed).
void fillRipples()
{
    int n = 0;
    if (vr_water_ripples.value > 0.f)
    {
        const int most = maxRipples();
        for (int i = 0; i < kMaxRipples; i++)
        {
            RippleEvent& e = rippleEvents[static_cast<za::SizeT>(i)];
            if (i >= most)
            {
                e.amp = 0.f; // over vr_water_ripple_max
                continue;
            }
            const float age = static_cast<float>(cl.time - e.time);
            const float h   = rippleHeight(e, age);
            if (h < 0.02f)
            {
                // (a little in the future is one made just before the client's clock was pulled back to the server's:
                // still to come; far off, a map's or a demo's before)
                if (age > 0.1f || age < -1.f || e.world != cl.worldmodel)
                {
                    e.amp = 0.f; // gone (or a map's before this one)
                }
                continue;
            }
            float* at = r_framedata.rippleat[n];
            geom::store(e.at, at);
            at[3]                                = age;
            r_framedata.rippleamp[n >> 2][n & 3] = h;
            n++;
        }
    }
    const float wavelength = za::clamp(vr_water_ripple_wavelength.value, 8.f, 512.f);
    const float cell       = za::clamp(vr_water_geo_cell.value, 4.f, 128.f);
    const float cells = za::clamp((wavelength / cell - 2.f), 0.f, 1.f); // too short for the grid: in the shading only
    r_framedata.ripple[0] = static_cast<float>(n);
    r_framedata.ripple[1] = rippleSpeed(CONTENTS_WATER);
    r_framedata.ripple[2] = 6.2831853f / wavelength;
    r_framedata.ripple[3] = cells * cells * (3.f - 2.f * cells);
    r_framedata.water3[1] = za::clamp(vr_water_ripple_normal.value, 0.f, 4.f); // their slopes in the shading, times the shape's
}

} // namespace

void addRipple(const glm::vec3& at, float strength, float seconds)
{
    if (vr_water_ripples.value <= 0.f || !cl.worldmodel || VR_NoLiquidEffects(cl.worldmodel, &at.x))
    {
        return;
    }
    // A hand's slap (strength 10) vr_water_ripple_amplitude units high; a shot (4) about half that, a rocket (19) 1.7
    // times, a body (20-50) 1.7 to 3 times; at most kMaxRipple. Splashes (1 and up) at least a quarter; a spent casing
    // (under 1, vr_shells.cpp) less: a tenth of a slap or so.
    const float amp = za::min(za::clamp(vr_water_ripple_amplitude.value, 0.f, 24.f) *
                                  za::clamp(za::pow(strength / 10.f, 0.8f), strength < 1.f ? 0.02f : 0.25f, 3.f),
                              kMaxRipple);
    if (amp <= 0.f)
    {
        return;
    }
    // One close by just now (both hands, a shotgun's pellets, the way out after the way in): that one stronger.
    for (RippleEvent& e : rippleEvents)
    {
        const double age = cl.time - e.time;
        if (e.amp > 0.f && e.world == cl.worldmodel && age >= -0.15 && age < 0.15 && za::abs(e.at.z - at.z) < 2.f &&
            glm::distance(glm::vec2{e.at}, glm::vec2{at}) < 16.f)
        {
            e.seconds = amp > e.amp ? seconds : e.seconds;
            e.amp     = za::min(za::max(e.amp, amp) + 0.3f * za::min(e.amp, amp), kMaxRipple);
            return;
        }
    }
    // Else in the place of the weakest now (one gone first; one just made is at its start's height).
    RippleEvent* slot    = &rippleEvents[0];
    float        weakest = 1e9f;
    for (int i = 0, most = maxRipples(); i < most; i++)
    {
        RippleEvent& e   = rippleEvents[static_cast<za::SizeT>(i)];
        const float  age = static_cast<float>(cl.time - e.time);
        const float  h   = rippleHeight(e, za::max(age, 0.1f)) * (age >= -1.f ? 1.f : 0.f);
        if (h < weakest)
        {
            weakest = h;
            slot    = &e;
        }
    }
    *slot = {at, cl.time, amp, cl.worldmodel, seconds};
    if (developer.value >= 2)
    {
        Con_Printf("VR ripple: %.1f %.1f %.1f, %.2f units\n", at.x, at.y, at.z, amp);
    }
}

float rippleSpeed(int contents)
{
    const float speed = za::clamp(vr_water_ripple_speed.value, 1.f, 500.f);
    return speed * (contents == CONTENTS_LAVA ? 0.35f : contents == CONTENTS_SLIME ? 0.7f : 1.f); // as LiquidRipples
}

// ----------------------------------------------------------------------------
// Blood in the liquids (vr_water_blood): what bleeds into water or slime (addBlood: a hit, a gib's burst, a corpse, a
// wounded body or you standing in it, a bloody prop washed) leaves a cloud on the surface above it, kept here (at most
// kMaxBlood; a new one inside a living one strengthens that one instead, and the weakest gives way when all are taken)
// and put in each view's frame data: its centre, the surface's height, its radius now (spreading as the square root of
// its age, 8 units to 60 over 20 seconds, bigger for more blood) and its strength now (fading out over
// vr_water_blood_time). The liquid shaders (vr_glsl.h, LiquidBlood) mix a dark red into the surface there.

namespace
{

constexpr int   kMaxBlood         = 16; // vr_glsl.h's BloodAt
constexpr float kMaxBloodStrength = 1.5f;

struct BloodCloud
{
    glm::vec2       at{0.f};
    float           z        = 0.f;
    float           size     = 1.f; // its radius's multiplier
    float           peak     = 0.f; // its strength as of `fadeFrom` (0: none)
    double          born     = 0.0; // (its spreading)
    double          fadeFrom = 0.0; // (its fading: from its last top-up)
    const qmodel_t* world    = nullptr;
};
za::Array<BloodCloud, kMaxBlood> bloodClouds;
int                              bloodAdded = 0, bloodMerged = 0; // since the map began (vr_water_blood_info)

[[nodiscard]] float bloodLife()
{
    return za::clamp(vr_water_blood_time.value, 2.f, 120.f);
}

// Its strength `t` on the client's clock (0: gone), without its first half second's rise.
[[nodiscard]] float bloodStrength(const BloodCloud& c, double t)
{
    if (c.peak <= 0.f || c.world != cl.worldmodel)
    {
        return 0.f;
    }
    const float u = static_cast<float>(t - c.fadeFrom) / bloodLife();
    return u >= 1.f ? 0.f : c.peak * za::pow(1.f - za::max(u, 0.f), 1.3f);
}

[[nodiscard]] float bloodRadius(const BloodCloud& c, double t)
{
    const float age = za::max(static_cast<float>(t - c.born), 0.f);
    return c.size * (8.f + 52.f * za::sqrt(za::min(age / 20.f, 1.5f)));
}

[[nodiscard]] int liquidContents(const glm::vec3& p)
{
    return worldtrace::compiledLiquid(cl.worldmodel, p);
}

// Halving between a wet `wet` and a dry `dry` point (one above the other): the surface.
[[nodiscard]] glm::vec3 halve(glm::vec3 wet, glm::vec3 dry)
{
    for (int i = 0; i < 6; i++)
    {
        const glm::vec3 mid               = (wet + dry) * 0.5f;
        (liquidContents(mid) ? wet : dry) = mid;
    }
    return (wet + dry) * 0.5f;
}

// This view's blood clouds into the frame data (the ones still there, packed).
void fillBlood()
{
    int         n    = 0;
    const float mult = za::clamp(vr_water_blood.value, 0.f, 2.f);
    for (BloodCloud& c : bloodClouds)
    {
        const float s = bloodStrength(c, cl.time);
        if (s <= 0.f)
        {
            c.peak = 0.f; // gone (or a map's before this one)
            continue;
        }
        if (mult <= 0.f)
        {
            continue;
        }
        const float rise                    = glm::smoothstep(0.f, 0.5f, static_cast<float>(cl.time - c.born));
        float*      at                      = r_framedata.bloodat[n];
        at[0]                               = c.at.x;
        at[1]                               = c.at.y;
        at[2]                               = c.z;
        at[3]                               = bloodRadius(c, cl.time);
        r_framedata.bloodamp[n >> 2][n & 3] = s * rise * mult;
        n++;
    }
    r_framedata.bloodinfo[0] = static_cast<float>(n);
}

} // namespace

void addBloodAt(const glm::vec3& surface, float amount)
{
    if (vr_water_blood.value <= 0.f || !cl.worldmodel || amount <= 0.f)
    {
        return;
    }
    amount = za::min(amount, kMaxBloodStrength);
    // Into a living one it falls in: that one stronger (its spreading goes on).
    for (BloodCloud& c : bloodClouds)
    {
        const float s = bloodStrength(c, cl.time);
        if (s > 0.f && za::abs(c.z - surface.z) < 8.f &&
            glm::distance(c.at, glm::vec2{surface}) < bloodRadius(c, cl.time) * 0.8f + 12.f)
        {
            c.peak     = za::min(s + amount * 0.6f, kMaxBloodStrength);
            c.fadeFrom = cl.time;
            bloodMerged++;
            return;
        }
    }
    // Else in the place of the weakest now (one gone first).
    BloodCloud* slot    = &bloodClouds[0];
    float       weakest = 1e9f;
    for (BloodCloud& c : bloodClouds)
    {
        const float s = bloodStrength(c, cl.time);
        if (s < weakest)
        {
            weakest = s;
            slot    = &c;
        }
    }
    *slot = {glm::vec2{surface}, surface.z, za::clamp(za::sqrt(amount), 0.6f, 1.4f), amount, cl.time, cl.time, cl.worldmodel};
    bloodAdded++;
    if (developer.value >= 2)
    {
        Con_Printf("VR water blood: %.1f %.1f %.1f, %.2f\n", surface.x, surface.y, surface.z, amount);
    }
}

bool addBlood(const glm::vec3& at, float amount, float above, float* surfaceZ)
{
    if (vr_water_blood.value <= 0.f || !cl.worldmodel || amount <= 0.f)
    {
        return false;
    }
    QVR_PROFILE("water blood");
    glm::vec3 surface;
    if (const int c = liquidContents(at))
    {
        if (c == CONTENTS_LAVA)
        {
            return true; // (in a liquid, none on it)
        }
        // Up to the surface, at most 192 units (deeper, or under a ceiling: none on it).
        glm::vec3 wet   = at;
        bool      found = false;
        // NOLINTNEXTLINE(bugprone-float-loop-counter): exact: k/16 start and step, no drift
        for (float d = 16.f; d <= 192.f && !found; d += 16.f)
        {
            const glm::vec3 q = at + glm::vec3{0.f, 0.f, d};
            if (liquidContents(q))
            {
                wet = q;
                continue;
            }
            vec3_t v{q.x, q.y, q.z};
            if (Mod_PointInLeaf(v, cl.worldmodel)->contents != CONTENTS_EMPTY)
            {
                return true;
            }
            surface = halve(wet, q);
            found   = true;
        }
        if (!found)
        {
            return true;
        }
    }
    else
    {
        // A little above a surface: blood falling onto it.
        const glm::vec3 below = at - glm::vec3{0.f, 0.f, above};
        const int       c2    = above > 0.f ? liquidContents(below) : 0;
        if (!c2 || c2 == CONTENTS_LAVA)
        {
            return false;
        }
        surface = halve(below, at);
    }
    if (surfaceZ)
    {
        *surfaceZ = surface.z;
    }
    if (VR_NoLiquidEffects(cl.worldmodel, &surface.x))
    {
        return true;
    }
    addBloodAt(surface, amount);
    return true;
}

bool bloodInLiquid(const glm::vec3& at)
{
    return vr_water_blood.value > 0.f && cl.worldmodel && liquidContents(at) != 0;
}

void bloodTest_f()
{
    vec3_t fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up);
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const float     dist   = Cmd_Argc() > 1 ? static_cast<float>(atof(Cmd_Argv(1))) : 96.f;
    const float     amount = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 1.f;
    // Down from that far ahead (at the eye's height) to the first liquid, 512 units at most.
    const glm::vec3 ahead = eye + glm::vec3{fwd[0], fwd[1], 0.f} * dist;
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
    for (float d = 0.f; d <= 512.f; d += 8.f)
    {
        const glm::vec3 p = ahead - glm::vec3{0.f, 0.f, d};
        if (liquidContents(p))
        {
            const int before = bloodAdded + bloodMerged;
            (void)addBlood(p, amount, 0.f);
            Con_Printf("vr_water_blood_test: %s at %.0f %.0f %.0f\n",
                       bloodAdded + bloodMerged > before ? "a cloud" : "none",
                       static_cast<double>(p.x),
                       static_cast<double>(p.y),
                       static_cast<double>(p.z));
            return;
        }
    }
    Con_Printf("vr_water_blood_test: no liquid below a point %.0f units ahead\n", static_cast<double>(dist));
}

void bloodInfo_f()
{
    int live = 0;
    for (const BloodCloud& c : bloodClouds)
    {
        const float s = bloodStrength(c, cl.time);
        if (s <= 0.f)
        {
            continue;
        }
        live++;
        Con_Printf("  %.0f %.0f %.0f: radius %.1f, strength %.2f, %.1f s old\n",
                   static_cast<double>(c.at.x),
                   static_cast<double>(c.at.y),
                   static_cast<double>(c.z),
                   static_cast<double>(bloodRadius(c, cl.time)),
                   static_cast<double>(s),
                   cl.time - c.born);
    }
    Con_Printf("vr_water_blood_info: %d clouds (%d added, %d merged since the map began)\n", live, bloodAdded, bloodMerged);
}

namespace
{

// gl_shaders.h's LiquidSwell's height and LiquidRipples' (fine 0), from this view's frame data; kind the shaders'.
[[nodiscard]] float swellHeight(float x, float y, int kind)
{
    const float water2w = r_framedata.water2[3];
    if (water2w <= 0.f || kind == 3)
    {
        return 0.f;
    }
    const float     scale      = kind == 1 ? 1.8f : kind == 2 ? 1.2f : 1.f;
    const float     speed      = kind == 1 ? 0.25f : kind == 2 ? 0.4f : 1.f;
    const float     amp        = water2w * (kind == 1 ? 1.3f : kind == 2 ? 0.6f : 1.f);
    constexpr float dirs[3][2] = {{0.96f, 0.28f}, {-0.45f, 0.89f}, {0.6f, -0.8f}};
    constexpr float lens[3]    = {173.f, 109.f, 71.f};
    constexpr float shares[3]  = {0.5f, 0.3f, 0.2f};
    float           h          = 0.f;
    for (int i = 0; i < 3; i++)
    {
        const float k = 6.2831853f / (lens[i] * scale);
        const float t = (dirs[i][0] * x + dirs[i][1] * y) * k + r_framedata.time * za::sqrt(200.f * k) * speed +
                        static_cast<float>(i) * 2.3f;
        h += amp * shares[i] * za::sin(t);
    }
    return h;
}

[[nodiscard]] float rippleHeightAt(float x, float y, float z, int kind)
{
    const int n = static_cast<int>(r_framedata.ripple[0]);
    if (n <= 0 || kind == 3)
    {
        return 0.f;
    }
    const float speed = r_framedata.ripple[1] * (kind == 1 ? 0.35f : kind == 2 ? 0.7f : 1.f);
    const float k     = r_framedata.ripple[2] / (kind == 1 ? 1.5f : 1.f);
    const float amp   = kind == 1 ? 0.6f : kind == 2 ? 0.8f : 1.f;
    const float width = 4.4f / k;
    float       h     = 0.f;
    for (int i = 0; i < n; i++)
    {
        const float* e     = r_framedata.rippleat[i];
        const float  dist  = za::sqrt((x - e[0]) * (x - e[0]) + (y - e[1]) * (y - e[1]));
        const float  front = speed * e[3];
        const float  u     = (dist - front) / width;
        if (za::abs(z - e[2]) > 4.f || za::abs(u) > 3.f)
        {
            continue;
        }
        const float a = amp * r_framedata.rippleamp[i >> 2][i & 3] / za::sqrt(1.f + dist * k * 0.16f);
        h -= a * za::exp(-u * u) * za::cos(k * (dist - 2.f * front));
    }
    return h;
}

// LiquidDisplace's rise at a crossing of the grid (0 off the mesh's level tops), each one worked out once a view in
// the caller's cache (RiseCache: vr_water.hpp). The table doubles (the view's entries moved over) before it would be
// more than half full.
void growRises(RiseCache& c)
{
    za::Vector<RiseCache::Slot> old(c.slots.empty() ? 1024 : c.slots.size() * 2);
    old.swap(c.slots);
    const za::SizeT mask = c.slots.size() - 1;
    for (const RiseCache::Slot& s : old)
    {
        if (s.stamp != c.stamp)
        {
            continue;
        }
        za::SizeT i = gridSlot(s.key, mask);
        while (c.slots[i].stamp == c.stamp)
        {
            i = (i + 1) & mask;
        }
        c.slots[i] = s;
    }
}

[[nodiscard]] float gridRise(long long ix, long long iy, float z, int kind, const glm::vec3& eye, RiseCache& c)
{
    if (c.frame != r_framecount)
    {
        c.frame  = r_framecount;
        c.count  = 0;
        c.others = 0;
        if (++c.stamp == 0) // wrapped (after years of views): every slot emptied once
        {
            za::fill(c.slots, RiseCache::Slot{});
            c.stamp = 1;
        }
    }
    if ((c.count + 1) * 2 > c.slots.size())
    {
        growRises(c);
    }
    const za::U64   key  = gridKey(ix, iy, z);
    const za::SizeT mask = c.slots.size() - 1;
    za::SizeT       i    = gridSlot(key, mask);
    for (; c.slots[i].stamp == c.stamp; i = (i + 1) & mask)
    {
        const RiseCache::Slot& s = c.slots[i];
        if (s.key == key)
        {
            if (s.z == z && s.kind == kind)
            {
                return s.rise;
            }
            c.others++; // (before wavecache this one's rise: vr_particle_lying_test)
        }
    }
    RiseCache::Slot& slot = c.slots[i];
    slot                  = {key, z, kind, c.stamp, 0.f};
    c.count++;
    float&      rise     = slot.rise;
    const float pinValue = gridPin(key);
    if (pinValue == 0.f)
    {
        return rise = 0.f;
    }
    const float x = static_cast<float>(ix) * gridPinCell, y = static_cast<float>(iy) * gridPinCell;
    const float t     = za::clamp((pinValue - 1.f) / 32.f, 0.f, 1.f);
    const float pin   = t * t * (3.f - 2.f * t);
    const float d     = glm::distance(glm::vec3{x, y, z}, eye);
    const float f     = za::clamp((d - 512.f) / 512.f, 0.f, 1.f);
    const float fade  = 1.f - f * f * (3.f - 2.f * f);
    const float swell = swellHeight(x, y, kind) * pin * fade;
    float       rip   = rippleHeightAt(x, y, z, kind) * r_framedata.ripple[3] * pin * fade;
    // kept off the eye as LiquidDisplace keeps it
    const float above = eye.z - z - swell;
    const float room  = za::max(za::abs(above) - 6.f, 0.f) +
                        za::max(glm::distance(glm::vec2{x, y}, glm::vec2{eye}) - 24.f, 0.f);
    rip               = above >= 0.f ? za::min(rip, room) : za::max(rip, -room);
    return rise       = swell + rip;
}

} // namespace

za::SizeT heldBytes(const RiseCache& c)
{
    return mem::heldBytes(c.slots);
}

float surfaceRise(const glm::vec3& p, int contents, const glm::vec3& eye, RiseCache& cache)
{
    if (mesh.framecount != r_framecount || gridPinCell <= 0.f || gridPinCount == 0)
    {
        return 0.f; // the world's liquids are flat this view
    }
    const int       kind = contents == CONTENTS_LAVA ? 1 : contents == CONTENTS_SLIME ? 2 : 4;
    const float     gx = p.x / gridPinCell, gy = p.y / gridPinCell;
    const long long ix = static_cast<long long>(za::floor(gx)), iy = static_cast<long long>(za::floor(gy));
    const float     fx = gx - static_cast<float>(ix), fy = gy - static_cast<float>(iy);
    float*          h = cache.last;
    if (cache.frame != r_framecount || cache.lastStamp != cache.stamp || ix != cache.lastX || iy != cache.lastY ||
        p.z != cache.lastZ || kind != cache.lastKind)
    {
        h[0]            = gridRise(ix, iy, p.z, kind, eye, cache);
        h[1]            = gridRise(ix + 1, iy, p.z, kind, eye, cache);
        h[2]            = gridRise(ix, iy + 1, p.z, kind, eye, cache);
        h[3]            = gridRise(ix + 1, iy + 1, p.z, kind, eye, cache);
        cache.lastX     = ix;
        cache.lastY     = iy;
        cache.lastZ     = p.z;
        cache.lastKind  = kind;
        cache.lastStamp = cache.stamp;
    }
    return (h[0] * (1.f - fx) + h[1] * fx) * (1.f - fy) + (h[2] * (1.f - fx) + h[3] * fx) * fy;
}

bool surfaceFlat()
{
    return mesh.framecount != r_framecount || gridPinCell <= 0.f || gridPinCount == 0;
}

float surfaceCell()
{
    return gridPinCell;
}

void releaseTargets()
{
    for (Distances& d : distances)
    {
        if (d.texture)
        {
            GL_DeleteFramebuffersFunc(1, &d.fbo);
            GL_DeleteNativeTexture(d.texture);
        }
        d = Distances{};
    }
    sizedDistances = SizedDistances{};
    distancesFrame = -1;
}

void sceneDepthChanged()
{
    distancesFrame = -1;
}

void prepare()
{
    const double t0 = Sys_DoubleTime();
    bloodAdded = bloodMerged = 0; // (the clouds of the map before: gone by their world)
    ensureVolume();
    const double t1 = Sys_DoubleTime();
    (void)ensureMesh();
    VR_TimeAdd("liquids: the caustics' volume", t1 - t0); // load timing (vr_startup_times)
    VR_TimeAdd("liquids: the wave mesh", Sys_DoubleTime() - t1);
}

void opaqueSceneDistancesSize(int& width, int& height)
{
    width  = distances[distancesIndex].width;
    height = distances[distancesIndex].height;
}

unsigned opaqueSceneDistances()
{
    // The depth the scene is drawn with (none: the window's own, not a texture): the liquids' when they made it.
    GLuint source       = 0;
    bool   multisampled = false;
    if (GL_NeedsSceneEffects())
    {
        source       = framebufs.scene.depth_stencil_tex;
        multisampled = framebufs.scene.samples > 1;
    }
    else if (GL_NeedsPostprocess() && stereo::directEye() < 2) // (2: an eye's own depth renderbuffer, no texture)
    {
        source = framebufs.composite.depth_stencil_tex;
    }
    return makeDistances(source, multisampled, R_SetupGL);
}

// Its GL programs made now (gfx::precompilePrograms, at start-up), as their first use would: no compile in play.
void precompilePrograms()
{
    makeDistanceProgram(false);
    makeDistanceProgram(true);
}

} // namespace qvr::water

using namespace qvr;

// R_SetupView: this view's liquid settings for the shaders (the frame data), the caustics' volume on unit 7, the
// refraction's sampler on unit 6. With an eye in a liquid and the underwater view on, r_waterwarp's screen warp is
// off (the post-processing wobbles instead) and Quake's colour shift takes the liquid's colour.
extern "C" void VR_WaterView(int contents, int* waterwarp)
{
    water::ensureVolume();
    water::ensureSampler();

    const int actualContents = VR_LiquidContents(cl.worldmodel, r_refdef.vieworg, contents);
    if (actualContents != contents && !worldtrace::isLiquid(actualContents)) // (a flooded crater's: liquid, warped)
    {
        *waterwarp = false;
    }
    contents = water::uiTestWet ? CONTENTS_WATER : actualContents; // (vr_water_ui_test: every view wet, wherever it is)
    if (water::seatTestWet >= 0) // (vr_water_seat_test: the seats in its mask wet, the others dry)
    {
        contents = (water::seatTestWet >> CL_SeatIndex()) & 1 ? CONTENTS_WATER : CONTENTS_EMPTY;
    }
    const bool  liquid     = worldtrace::isLiquid(contents);
    const float underwater = za::clamp(vr_water_underwater.value, 0.f, 2.f);
    water::viewLiquid      = liquid && underwater > 0.f && water::underwaterViewHere() ? contents : 0;
    water::viewTestFrame(contents);
    if (water::viewLiquid)
    {
        *waterwarp               = false;
        const water::Look& look  = water::look();
        cshift_t&          shift = cl.cshifts[CSHIFT_CONTENTS];
        for (int i = 0; i < 3; i++)
        {
            shift.destcolor[i] = look.tint[i];
        }
        shift.percent = static_cast<int>(look.percent * za::min(underwater, 1.f));
        V_CalcBlend();

        lightcache_t cache{};
        vec3_t       p   = {r_origin[0], r_origin[1], r_origin[2]};
        water::viewLight = za::clamp(R_LightPoint(p, 0.f, &cache) / 128.f, 0.15f, 1.5f);
    }
    Fog_SetupFrame(); // again, with the liquid's fog (VR_WaterFog)

    r_framedata.water[0]  = za::clamp(vr_water_waves.value, 0.f, 3.f);
    r_framedata.water[1]  = za::clamp(vr_water_fresnel.value, 0.f, 2.f);
    r_framedata.water[2]  = VR_OpaqueSceneTexture() ? za::clamp(vr_water_refraction.value, 0.f, 3.f) : 0.f;
    r_framedata.water[3]  = za::clamp(vr_water_glints.value, 0.f, 3.f);
    r_framedata.water2[0] = za::clamp(vr_water_lava_glow.value, 0.f, 3.f);
    r_framedata.water2[1] = water::volumeWet ? za::clamp(vr_water_caustics.value, 0.f, 2.f) : 0.f;
    r_framedata.water2[2] = liquid ? 1.f : 0.f; // surfaces seen from inside
    // the geometric waves' height (0 off): the swells in the shading of every liquid, the mesh's vertices raised by them
    r_framedata.water2[3] = vr_water_geo_waves.value > 0.f ? za::clamp(vr_water_geo_amplitude.value, 0.f, 24.f) : 0.f;
    water::fillRipples(); // the splashes' ripples (vr_water_ripples)
    water::fillBlood();   // blood in the liquids (vr_water_blood)
    for (int a = 0; a < 3; a++)
    {
        r_framedata.causticsorigin[a] = water::volumeOrigin[a];
        r_framedata.causticsscale[a]  = water::volumeScale[a];
    }
    r_framedata.causticsorigin[3] = water::volumeCell;
    // The shoreline foam (vr_water_foam); the scene's distances for the refraction and the foam (VR_WaterSceneDepth:
    // made as liquids draw), if the scene's depth can be read.
    r_framedata.water3[0] = za::clamp(vr_water_foam.value, 0.f, 2.f);
    for (int i = 0; i < 3; i++) // each liquid's look (water, lava, slime)
    {
        const water::FoamLook l          = water::foamLook(i);
        const float           look[3][4] = {{l.on ? l.opacity : 0.f, l.frequency, l.strength, l.edge},
                                            {l.color.r, l.color.g, l.color.b, 0.f},
                                            {l.breathe, l.breatheSpeed, l.breatheIrregularity, 0.f}};
        for (int a = 0; a < 4; a++)
        {
            r_framedata.foam[i][a]       = look[0][a];
            r_framedata.foamcolor[i][a]  = look[1][a];
            r_framedata.foambreath[i][a] = look[2][a];
        }
    }
    for (int i = 0; i < 3; i++) // the glints' light (LiquidShade), in the foam colours' spare numbers
    {
        r_framedata.foamcolor[i][3] = water::volumeGeneration.moon[i];
    }
    envmap::waterFrameData(r_framedata.watercube, r_framedata.watercube2, liquid); // the room reflected (vr_envmap.cpp)
    VR_PortalFrameData(r_framedata.portalplane, r_framedata.portalmin, r_framedata.portalmax); // teleporters (vr_portals.cpp)
    gatepicture::frameData(r_framedata.gatepicture); // the hub's gate (vr_gatepicture.cpp)
    r_framedata.teleportlook[0] = vr_teleporters.value > 0.f ? za::clamp(vr_teleporter_surface_size.value, 1.f, 2.f) : 1.f;
    r_framedata.teleportlook[1] = VR_TeleportOpacity();
    // the shimmer over a gate's view fading out over the eye's last units to its plane (LiquidShade; 0: never)
    r_framedata.teleportlook[2] = za::clamp(vr_teleporter_surface_fade.value, 0.f, 4.f) * units::metresToUnits();
    int viewport[4];
    R_SceneViewport(viewport);
    for (int i = 0; i < 4;
         i++) // (LiquidRefract, LiquidSceneDistance: the targets may be larger than it, dynamic resolution's)
    {
        r_framedata.sceneviewport[i] = static_cast<float>(viewport[i]);
    }
    r_framedata.portaluv[2] = static_cast<float>(r_refdef.vrect.width) / za::max(viewport[2], 1);
    r_framedata.portaluv[3] = static_cast<float>(r_refdef.vrect.height) / za::max(viewport[3], 1);
    // (the views through the gates are drawn at their targets' origin, never at glx, gly: vr_stereo.cpp renderPortal)
    r_framedata.portaluv[0] = r_refdef.vrect.x - viewport[0] * r_framedata.portaluv[2];
    r_framedata.portaluv[1] = glheight - r_refdef.vrect.y - r_refdef.vrect.height - viewport[1] * r_framedata.portaluv[3];
    if (portals::viewing())
    {
        // Through a teleporter the depth is oblique (vr_portals.cpp: VR_PortalClip): the scene's distances can't be
        // read from it (opaqueSceneDistances: none), so no refraction or foam there.
        r_framedata.water[2]         = 0.f;
        r_framedata.water3[0]        = 0.f;
        r_framedata.causticsscale[3] = 0.f;
    }
    GLuint sceneColor = 0, sceneDepth = 0;
    int    sceneSamples = 1, sceneViewport[4];
    VR_SceneTarget(&sceneColor, &sceneDepth, &sceneSamples, sceneViewport);
    const bool distancesOk = sceneDepth && !(sceneSamples > 1 ? water::distanceFailedMs : water::distanceFailed);
    r_framedata.causticsscale[3] = (r_framedata.water[2] > 0.f || r_framedata.water3[0] > 0.f) && distancesOk ? 1.f : 0.f;
    GL_BindNative(GL_TEXTURE7, GL_TEXTURE_3D, water::volumeWet ? water::volumeTex : 0);
}

// Fog_SetupFrame: under water, the liquid's fog (the thicker of it and the map's), the sky wholly fogged.
extern "C" void VR_WaterFog(float fog[4], float skyfog[4])
{
    if (!water::viewLiquid)
    {
        return;
    }
    const water::Look& look     = water::look();
    const float        strength = za::clamp(vr_water_underwater.value, 0.f, 2.f);
    const float        light    = look.lit ? water::viewLight : 1.f;
    const float        density  = strength / look.distance; // ApplyFog: 1 - exp2(-(density * distance)^2)
    for (int i = 0; i < 3; i++)
    {
        fog[i] = skyfog[i] = look.fog[i] * light;
    }
    fog[3]    = za::max(fog[3], density * density);
    skyfog[3] = 1.f;
}

// R_UpdateLiquidAlpha (gl_rmisc.c): whether a map's own liquid alphas (worldspawn keys) win over the settings.
extern "C" int VR_MapLiquidAlpha(void)
{
    return vr_map_liquid_alpha.value != 0.f;
}

// R_DrawBrushModels_Water: how far the opaque scene is, to refract by and for the foam, on unit 8 (0: none).
extern "C" unsigned VR_WaterSceneDepth(int translucent)
{
    return water::sceneDistances(translucent != 0);
}


// SCR_UpdateScreen, before the views: a flat screen under water (the post-process warps the window): this frame's 2D
// layers (a seat's HUD and menu in its tile, the shared menu, console and HUD) keep their coverage in the target's
// alpha. Under water by the last view's state, as the post-process's own check (a frame late when it changes:
// harmless). Not with a headset (its eyes draw their UI after the post; the window's mirror is as it was).
// `seats`: the views drawn this frame (more than one: splitscreen's tiles, each warped by its own view's state, the
// post-process on all frame if any seat's view warped last frame: VR_WaterPostProcess).
extern "C" void VR_WaterUiMaskFrame(int seats)
{
    const unsigned last = water::seatFrame++;
    water::seatsSplit   = seats > 1;
    water::seatsWet     = false;
    for (const water::SeatWarp& s : water::seatWarps)
    {
        water::seatsWet = water::seatsWet || water::seatWarped(s, last);
    }
    water::uiMask       = false;
    water::uiMaskWanted = !vrActive() && !water::uiMaskOff && VR_WaterPostProcess() != 0;
}

// A 2D layer's start (after GL_Set2D): `clear`: the viewport's alpha cleared to "nothing drawn" (a flat view's whole
// window, a seat's tile, after its view), then the layer's blend accumulates its coverage there; the post-process
// leaves the covered pixels unwarped (the menu, the console and the HUD are not distorted with the world).
extern "C" void VR_WaterUiMaskBegin(int clear)
{
    water::uiMaskDrawing = water::uiMaskWanted;
    if (!water::uiMaskWanted)
    {
        return;
    }
    water::uiMask = true;
    if (clear)
    {
        glEnable(GL_SCISSOR_TEST);
        glScissor(glx, gly, glwidth, glheight);
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);
        glClearColor(0.f, 0.f, 0.f, 0.f);
        glClear(GL_COLOR_BUFFER_BIT);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glDisable(GL_SCISSOR_TEST);
    }
    GL_ResetState(); // re-applies the blend, now with VR_CanvasBlend's separate alpha
}

// After the 2D layer: the usual blend back (the mask stays for the post-process, which reads it).
extern "C" void VR_WaterUiMaskEnd(void)
{
    if (water::uiMaskDrawing)
    {
        water::uiMaskDrawing = false;
        GL_ResetState();
    }
}

extern "C" int VR_WaterUiMaskOn(void)
{
    return water::uiMaskDrawing;
}

// GL_EndRendering (VR_FrameDrawn): the window as presented: vr_water_ui_test reads it.
extern "C" void VR_WaterUiTestFrame(void)
{
    water::uiTestFrame();
    water::seatTestFrame();
}

// SCR_DrawSeatPass, after a seat's view (its tile the window: glx, gly, glwidth, glheight): its warp for the
// post-process's pass over its tile.
extern "C" void VR_WaterSeatDrawn(int seat)
{
    if (seat < 0 || seat >= MAX_SPLITSEATS)
    {
        return;
    }
    water::SeatWarp& s = water::seatWarps[seat];
    s.frame            = water::seatFrame;
    s.wobble = water::underwaterViewHere() ? water::viewWobble() : glm::vec3{static_cast<float>(cl.time), 0.f, 0.f};
    const float proj[4] = {r_matproj[0], r_matproj[4], r_matproj[1], r_matproj[9]};
    const int   tile[4] = {glx, gly, glwidth, glheight};
    for (int i = 0; i < 4; i++)
    {
        s.proj[i] = proj[i];
        s.tile[i] = tile[i];
    }
    for (int i = 0; i < 3; i++)
    {
        s.fwd[i]  = vpn[i];
        s.left[i] = -vright[i];
        s.up[i]   = vup[i];
    }
}

// GL_PostProcess (its program in use): under water, the wobble and blur (gl_shaders.h), reading the scene smoothly
// on unit 6. Only the scene is in it: the HUD, the menu, the lasers and the wrist's log are drawn over the eye's
// image after it (vr_stereo.cpp), the wrist gadget and the rest of the world wobble.
glm::vec3 qvr::water::viewWobble()
{
    const bool  on     = water::viewLiquid != 0;
    const float wobble = on ? za::clamp(vr_water_wobble.value, 0.f, 3.f) * 0.004f : 0.f;
    // (and standing up under a low ceiling, the eyes past it: vr_lowceil.cpp's smear, the greater)
    const float blur = za::max(on ? za::clamp(vr_water_underwater.value, 0.f, 2.f) * 0.0008f : 0.f,
                               lowceil::blur(V_SeatView()->comfort));
    return {static_cast<float>(cl.time), wobble, blur};
}

// GL_NeedsPostprocess: a flat screen's view under water wobbles in the post-process too (an eye has its target anyway).
extern "C" int VR_WaterPostProcess(void)
{
    if (stereo::isRenderingEye() || !water::underwaterViewHere())
    {
        return 0;
    }
    if (water::seatsSplit) // (the seats' tiles: on or off all frame, every view's target the same)
    {
        return water::seatsWet;
    }
    const glm::vec3 w = water::viewWobble();
    return w.y + w.z > 0.f;
}

// GL_PostProcess (its program in use): the view's warp; splitscreen with a seat's view warped: the draws, one a
// seat's tile (VR_PostProcessWaterTile; scissored: the window drawn once in all), else 0: one draw as before.
extern "C" int VR_PostProcessWater(void)
{
    GL_Uniform4fFunc(15, 0.f, 0.f, 0.f, 0.f); // (WaterTile: the whole view)
    if (!stereo::isRenderingEye() && water::seatsSplit && !water::seatTestNoWarp)
    {
        int  draws = 0, area = 0;
        bool warped = false;
        for (int s = 0; s < MAX_SPLITSEATS; s++)
        {
            const water::SeatWarp& seat = water::seatWarps[s];
            if (seat.frame == water::seatFrame)
            {
                water::seatDraws[1 + draws++] = s;
                area += seat.tile[2] * seat.tile[3];
                warped = warped || water::seatWarped(seat, water::seatFrame);
            }
        }
        if (warped)
        {
            // a part no tile covers (scr_splitlayout 4 with 3 seats): the window first, unwarped
            const bool gap = area < glwidth * glheight;
            if (!gap)
            {
                for (int i = 0; i < draws; i++)
                {
                    water::seatDraws[i] = water::seatDraws[i + 1];
                }
            }
            else
            {
                water::seatDraws[0] = -1;
            }
            water::ensureSampler();
            GL_BindNative(GL_TEXTURE6, GL_TEXTURE_2D, framebufs.composite.color_tex);
            return draws + (gap ? 1 : 0);
        }
    }
    const glm::vec3 w      = water::underwaterViewHere() && !water::seatTestNoWarp
                                 ? water::viewWobble()
                                 : glm::vec3{static_cast<float>(cl.time), 0.f, 0.f};
    const float     wobble = water::seatsSplit ? 0.f : w.y; // (splitscreen: no seat's view warped)
    const float     blur   = water::seatsSplit ? 0.f : w.z;
    GL_Uniform4fFunc(2, w.x, wobble, blur, water::uiMask ? 1.f : 0.f);
    if (wobble + blur <= 0.f)
    {
        return 0;
    }
    water::ensureSampler();
    GL_BindNative(GL_TEXTURE6, GL_TEXTURE_2D, framebufs.composite.color_tex);
    GL_Uniform4fFunc(3, r_matproj[0], r_matproj[4], r_matproj[1], r_matproj[9]);
    GL_Uniform3fFunc(4, vpn[0], vpn[1], vpn[2]);
    GL_Uniform3fFunc(5, -vright[0], -vright[1], -vright[2]);
    GL_Uniform3fFunc(6, vup[0], vup[1], vup[2]);
    return 0;
}

// GL_PostProcess, VR_PostProcessWater's draw i: scissored to its seat's tile, with that seat's view's warp.
extern "C" void VR_PostProcessWaterTile(int i)
{
    const int s = water::seatDraws[za::clamp(i, 0, MAX_SPLITSEATS)];
    glEnable(GL_SCISSOR_TEST);
    if (s < 0)
    {
        glScissor(glx, gly, glwidth, glheight);
        GL_Uniform4fFunc(2, static_cast<float>(cl.time), 0.f, 0.f, water::uiMask ? 1.f : 0.f);
        return;
    }
    const water::SeatWarp& seat = water::seatWarps[s];
    glScissor(seat.tile[0], seat.tile[1], seat.tile[2], seat.tile[3]);
    GL_Uniform4fFunc(2, seat.wobble.x, seat.wobble.y, seat.wobble.z, water::uiMask ? 1.f : 0.f);
    GL_Uniform4fFunc(3, seat.proj[0], seat.proj[1], seat.proj[2], seat.proj[3]);
    GL_Uniform3fFunc(4, seat.fwd[0], seat.fwd[1], seat.fwd[2]);
    GL_Uniform3fFunc(5, seat.left[0], seat.left[1], seat.left[2]);
    GL_Uniform3fFunc(6, seat.up[0], seat.up[1], seat.up[2]);
    GL_Uniform4fFunc(15,
                     static_cast<float>(seat.tile[0] - glx),
                     static_cast<float>(seat.tile[1] - gly),
                     static_cast<float>(seat.tile[2]),
                     static_cast<float>(seat.tile[3]));
}

// R_MarkSurfaces, the view's PVS chosen (null: all): the geometric waves' mesh faces seen in this view (built first if
// need be, as a map's first view is drawn).
extern "C" void VR_WaterMarkVis(const byte* vis)
{
    water::markMesh(vis);
}

// R_DrawBrushModels_Water: nonzero if the world's liquids are drawn from the geometric waves' mesh this view.
extern "C" int VR_WaterMeshActive(void)
{
    return water::mesh.framecount == r_framecount && water::mesh.vbo != 0;
}

// The (first index, count) pairs and per-range Z offsets of the mesh's triangles of the world's texture texnum seen this view.
extern "C" int VR_WaterMeshRanges(int texnum, const unsigned** ranges, const float** zOffsets)
{
    if (texnum < 0 || static_cast<za::SizeT>(texnum) >= water::mesh.texBegin.size())
    {
        return 0;
    }
    const int begin = water::mesh.texBegin[static_cast<za::SizeT>(texnum)];
    *ranges         = water::mesh.ranges.data() + begin;
    if (zOffsets)
    {
        *zOffsets = water::mesh.rangeZ.data() + (begin / 2);
    }
    return (water::mesh.texEnd[static_cast<za::SizeT>(texnum)] - begin) / 2;
}

// Binds the mesh's buffers and points attributes 0-3 as Ironwail's glvert_t and 4 at the pin (GLS_ATTRIBS(5)).
extern "C" void VR_WaterMeshBind(void)
{
    using water::MeshVert;
    GL_BindBuffer(GL_ELEMENT_ARRAY_BUFFER, water::mesh.ibo);
    GL_BindBuffer(GL_ARRAY_BUFFER, water::mesh.vbo);
    GL_VertexAttribPointerFunc(0, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVert), reinterpret_cast<void*>(offsetof(MeshVert, pos)));
    GL_VertexAttribPointerFunc(1, 4, GL_FLOAT, GL_FALSE, sizeof(MeshVert), reinterpret_cast<void*>(offsetof(MeshVert, st)));
    GL_VertexAttribPointerFunc(2, 1, GL_FLOAT, GL_FALSE, sizeof(MeshVert), reinterpret_cast<void*>(offsetof(MeshVert, lmofs)));
    GL_VertexAttribIPointerFunc(3, 4, GL_UNSIGNED_BYTE, sizeof(MeshVert), reinterpret_cast<void*>(offsetof(MeshVert, styles)));
    GL_VertexAttribPointerFunc(4, 1, GL_FLOAT, GL_FALSE, sizeof(MeshVert), reinterpret_cast<void*>(offsetof(MeshVert, pin)));
}
