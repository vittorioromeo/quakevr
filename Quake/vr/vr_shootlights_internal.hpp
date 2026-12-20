// vr_shootlights_internal.hpp -- shootlights' lamps of a world, shared by its server and client halves
// (vr_shootlights.cpp, vr_shootlights_client.cpp; vr_shootlights.hpp says what they are).
#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"

struct qmodel_s;
struct texture_s;

namespace qvr::shootlights
{

inline constexpr za::U8 noRegion = 255;

// QVR_SVC_SHOOTLIGHT's kinds: [byte kind] then, but for msgClear, [long surface][byte region][short tile s][short
// tile t]; a hit then [coord3 where][char3 the surface's normal * 127][byte damage].
inline constexpr int msgHit         = 1; // unreliable, to all: glass chips, a tink, the lamp flickering
inline constexpr int msgBroken      = 2; // reliable: broken now (a burst of glass, its break)
inline constexpr int msgBrokenQuiet = 3; // reliable: broken before this client came (a join, a load): dark, silent
inline constexpr int msgClear       = 4; // reliable: every lamp whole (a client's first; vr_shootlights mend)

// A glowing region of a texture: its box in the tile (x0, y0 on; it may run past the tile's edge, round to its start),
// its texels within the box (mask, w x h), their middle (cs, ct from the box's corner); a band: across the whole tile.
struct Region
{
    int                x0{0}, y0{0}, w{0}, h{0}, texels{0};
    double             cs{0.0}, ct{0.0};
    bool               band{false};
    bool               screen{false}; // (a computer screen: screens.txt's area, whole)
    za::Vector<za::U8> mask;
};

// A texture's regions: each texel's (label: noRegion none), its share of glowing texels; what counted as lamp (cut:
// 0 fullbright only, else that brightness too) and how far each lamp grew (shootlights2).
struct TexLamps
{
    const ::texture_s* tex{nullptr};
    int                W{0}, H{0}, cut{0}, grow{0};
    float              glow{0.f};
    bool               painted{false}; // (shootlights5: its lamps painted by hand)
    bool               screens{false}; // (some of its regions are computer screens: after its lamps)
    za::Vector<za::U8> label;
    za::Vector<Region> regions;
};

// A lamp: region `region` of texture `texture` (the world's number) at tile ti, tj of surface `surface` (the bsp's
// number: the world's first, then its brush models'), on brush model `sub` (0 the world; else "*sub": a door, a lift,
// a rising pillar -- its places then the model's own, moved with its entity).
struct Lamp
{
    int                   surface{-1}, region{0}, ti{0}, tj{0}, texture{0}, sub{0};
    int                   cluster{0};   // (a band's touching lamps share one, and a screen's over split faces: one's)
    double                weight{1.0};  // its glowing texels on the face (a light's share: shootlights2)
    bool                  loose{false}; // (shootlights6: the world's, nothing solid behind its face: "Loose lamps")
    glm::dvec3            centre{0.0}, normal{0.0, 0.0, 1.0}, lo{0.0}, hi{0.0};
    za::Vector<glm::vec3> poly; // the region's box on the face, cut to it (world)
    za::Vector<glm::vec2> uv;   // ... its places in the region's box (0..1)
};

struct World
{
    const ::qmodel_s*    model{nullptr};
    char                 name[64]{};
    int                  surfaces{0};
    unsigned             marks{0};           // (geomodtex::generation when found)
    za::Vector<TexLamps> textures;           // by the world's texture number
    za::Vector<Lamp>     lamps;              // by surface
    za::Vector<int>      first;              // a surface's first lamp (surfaces + 1)
    za::Vector<int>      looseFaces;         // the world's surfaces with a loose lamp
    int                  numSubmodels{0};    // world's submodel count (for sub-place indexing)
    bool                 hasSubLamps{false}; // true if any lamp lies on a brush submodel (sub > 0)

    [[nodiscard]] const Region& region(const Lamp& l) const;
    [[nodiscard]] bool          current(const ::qmodel_s* m) const;
    [[nodiscard]] int           find(int surface, int region, int ti, int tj) const;
};

// A brush model's place: world = turn * model + origin (its entity's angles and origin, as the renderer turns it).
struct Place
{
    glm::dmat3 turn{1.0};
    glm::dvec3 origin{0.0};
    bool       found{false};
    bool       carves{false}; // (the client's: its faces give way in the carves' boxes as the world's)
    int        frame{-1000};  // (the client's: the host frame it was drawn in)
};
[[nodiscard]] Place placeOf(const float* origin, const float* angles);

void buildWorld(World& w, const ::qmodel_s* m);
// (usePaint false: its painted lamps left out; screens false: its computer screens)
void findRegions(const ::texture_s* t, TexLamps& out, bool usePaint = true, bool screens = true);
// The lamp the line a -> b meets first on world `m` (its glowing texels; -1 none) and where.
[[nodiscard]] int lampAlong(const World& w, const ::qmodel_s& m, const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit);
// The surface (the bsp's number) of model `sub` (0 the world) the line meets first (with lamps only: lampsOnly, on a
// brush model) and where; -1 none.
[[nodiscard]] int surfaceOn(const World&      w,
                            const ::qmodel_s& m,
                            int               sub,
                            const glm::dvec3& a,
                            const glm::dvec3& b,
                            glm::dvec3&       hit,
                            bool              lampsOnly);
// ... on brush model `sub` (a and b in its own places).
[[nodiscard]] int lampOnSub(const World& w, const ::qmodel_s& m, int sub, const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit);
// Loose lamps (shootlights6, his saves lightbug3 to 7): a light's face a shot goes through, to stop on the wall or the
// beam behind it. A fixture drawn with nothing solid in it (its world faces' backs are open: Lamp::loose), or a brush
// model no shot meets (func_illusionary, made static at the map's start). The first front face of model `sub` (0: the
// world's loose faces) with a lamp `takes` accepts that the line a -> b goes through (a and b in its own places), `t`
// along it (0..1) and where; -1 none.
[[nodiscard]] int looseAlong(
    const World&               w,
    const ::qmodel_s&          m,
    int                        sub,
    const glm::dvec3&          a,
    const glm::dvec3&          b,
    za::FunctionRef<bool(int)> takes,
    double&                    t,
    glm::dvec3&                hit);
// Shootable unmarked: glowing, the glow under three quarters of it; animated: a light texture's (lightfixtures).
[[nodiscard]] bool autoShootable(const TexLamps& tl);
// Whether a shot breaks its lamps: its mark (Texture Tweaks), or auto.
[[nodiscard]] bool markedShootable(const TexLamps& tl);
// The server's world's lamps (the tests'; null: no server).
[[nodiscard]] const World* serverWorld();

} // namespace qvr::shootlights
