#pragma once

// vr_brushes_internal.hpp -- what vr_brushes.cpp (see vr_brushes.hpp) shares with its parts: the brush model
// (vr_brushes_model.cpp), the brush and its text (vr_brushes_text.cpp) and the diagnostics (vr_brushes_diag.cpp).
// Internal: included by those alone. What was the file's anonymous namespace and both use is namespace
// brushes::detail: its types here, its functions declared here and defined in the file that owns them.

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "q_defs.h"
#include "gl_model.h"
#include "vr_brushes.hpp"

#include "vr_box3d.hpp"
#include "vr_brushbake.hpp"
#include "vr_brushlight.hpp"
#include "vr_decals.hpp"
#include "vr_files.hpp"
#include "vr_held.hpp"
#include "vr_ledges.hpp"
#include "vr_mem.hpp"
#include "vr_modelcollide.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <stdio.h>
#include <stdlib.h>

namespace qvr::brushes::detail
{

// ---------------------------------------------------------------------------------------------------------------------
// Polygons from planes.

using Winding = za::SmallVector<glm::dvec3, 16>;

inline constexpr double onEpsilon   = 1e-6; // a point this near a plane is on it
inline constexpr double weldEpsilon = 1e-4; // corners this near a 1/256 grid point are put on it
inline constexpr double worldExtent = 32768.0;
inline constexpr float  distEpsilon = 0.03125f; // Quake's back-off from a plane hit (DIST_EPSILON)

// vr_brushes_model.cpp.
[[nodiscard]] Winding baseWinding(const glm::dvec3& n, double d);
void                  clipWinding(Winding& w, const glm::dvec3& n, double d); // the part behind (dot(p, n) <= d) kept
bool                  polygons(const Brush& b, za::Vector<Winding>& out);
[[nodiscard]] texture_t* worldTexture(const char* name);
void                     bevels(const za::Vector<Winding>& polys,
                                const glm::dvec3&          origin,
                                const glm::dvec3&          lo,
                                const glm::dvec3&          hi,
                                za::Vector<glm::dvec4>&    planes);

struct Built
{
    za::Vector<mplane_t>    planes;
    za::Vector<mclipnode_t> clipnodes[3];
    za::Vector<mnode_t>     nodes;
    mleaf_t                 leafs[2]{}; // solid, empty
    za::Vector<mvertex_t>   vertexes;
    za::Vector<medge_t>     edges;
    za::Vector<int>         surfedges;
    za::Vector<mtexinfo_t>  texinfo;
    za::Vector<msurface_t>  surfaces;
    za::Vector<int>         surfaceFace; // each surface's face in the brush
    za::Vector<texture_t*>  textures;
    za::Vector<int>         used;
    za::Vector<glm::vec4>   clipPlanes;   // the faces (hull 0's planes, outward) and the bevels a box swept at it needs
    za::Vector<glm::dvec4> hullPlanes[3]; // each hull's planes (outward, model space: its chain's; the bake's submodels)
    glm::vec3       origin{0.f};          // the entity's (model space = world - origin)
    glm::vec3       mins{0.f}, maxs{0.f};
    int             texofs[TEXTYPE_COUNT + 1]{};
    bool            worldSpace{false}; // geomodcap2: built in world space (origin 0): a group's member (merge)
    za::Vector<int> partTextures;      // geomodcap2: a group's (merge): each part's first texture in `textures`
};

// Made from the brush (null: an empty model). `worldSpace`: its model space the world's (origin 0: a group's member).
void build(const Brush* b, Built& out, bool worldSpace = false);
// carvefast2: the same off the main thread: its textures from `table` only (brushes::noteTextures); false, `out`
// empty: a face's texture is not in it (built on the main thread then).
[[nodiscard]] bool buildPooled(const Brush& b, Built& out, bool worldSpace, const TextureTable& table);
// geomodcap2: a group's model made from its members' (each built in world space): their planes, vertices, edges,
// textures and surfaces one after another (texofs and used left to the group's draw commands), and each hull a tree of
// axial splits over the members' bounds (grown by the hull's box) down to a few members a leaf, a leaf's members'
// chains in turn (a member's outside leading into the next one's: the leaf's solid is their union). No nodes (hull 0's
// clipnodes do its traces), no clip planes (clipBox walks the members).
void merge(const za::Vector<const Built*>& parts, Built& out); // (hull 0's clipnodes only: geomoddraw)
// carvefast4: merge in its two halves, so a swap's commit finds its groups' models made (the job pool's, while the
// swap's pieces are prepared). mergeBody: all but the surfaces (any thread: it reads only what a Built never changes
// once built -- not its surfaces, whose vbo_firstvert the upload writes); mergeSurfaces: the surfaces as they are now
// (the main thread's, at the commit). merge is the two in turn: the same model either way.
struct MergeLinks
{
    za::Vector<int> planeBase, surfedgeBase, texinfoBase; // each part's first plane, surfedge and texinfo in the model
};
void               mergeBody(const za::Vector<const Built*>& parts, Built& out, MergeLinks& links);
void               mergeSurfaces(const za::Vector<const Built*>& parts, Built& out, const MergeLinks& links);
void               apply(qmodel_t* mod, Built* b, int sortId);
bool               parseVec(int first, glm::dvec3& v);
[[nodiscard]] bool serverReady();

} // namespace qvr::brushes::detail
