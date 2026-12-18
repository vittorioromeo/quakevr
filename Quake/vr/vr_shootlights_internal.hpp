// vr_shootlights_internal.hpp -- shootlights' lamps of a world, shared by its server and client halves
// (vr_shootlights.cpp, vr_shootlights_client.cpp; vr_shootlights.hpp says what they are).
#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"

struct qmodel_s;
struct texture_s;

namespace qvr::shootlights
{

inline constexpr za::U8 noRegion = 255;

// QVR_SVC_SHOOTLIGHT's kinds: [byte kind] then, but for msgClear, [short surface][byte region][short tile s][short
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
    za::Vector<za::U8> mask;
};

// A texture's regions: each texel's (label: noRegion none), its share of glowing texels.
struct TexLamps
{
    const ::texture_s* tex{nullptr};
    int                W{0}, H{0};
    float              glow{0.f};
    za::Vector<za::U8> label;
    za::Vector<Region> regions;
};

// A lamp: region `region` of texture `texture` (the world's number) at tile ti, tj of world surface `surface`.
struct Lamp
{
    int                   surface{-1}, region{0}, ti{0}, tj{0}, texture{0};
    int                   cluster{0}; // (a band's touching lamps share one: its first's)
    glm::dvec3            centre{0.0}, normal{0.0, 0.0, 1.0}, lo{0.0}, hi{0.0};
    za::Vector<glm::vec3> poly; // the region's box on the face, cut to it (world)
    za::Vector<glm::vec2> uv;   // ... its places in the region's box (0..1)
};

struct World
{
    const ::qmodel_s*    model{nullptr};
    char                 name[64]{};
    int                  surfaces{0};
    za::Vector<TexLamps> textures; // by the world's texture number
    za::Vector<Lamp>     lamps;    // by surface
    za::Vector<int>      first;    // a surface's first lamp (surfaces + 1)

    [[nodiscard]] const Region& region(const Lamp& l) const;
    [[nodiscard]] bool          current(const ::qmodel_s* m) const;
    [[nodiscard]] int           find(int surface, int region, int ti, int tj) const;
};

void buildWorld(World& w, const ::qmodel_s* m);
void findRegions(const ::texture_s* t, TexLamps& out);
// The lamp the line a -> b meets first on world `m` (its glowing texels; -1 none) and where.
[[nodiscard]] int lampAlong(const World& w, const ::qmodel_s& m, const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit);
// Shootable unmarked: glowing, not animated, the glow under three quarters of it.
[[nodiscard]] bool autoShootable(const TexLamps& tl);
// Whether a shot breaks its lamps: its mark (Texture Tweaks), or auto.
[[nodiscard]] bool markedShootable(const TexLamps& tl);
// The server's world's lamps (the tests'; null: no server).
[[nodiscard]] const World* serverWorld();

} // namespace qvr::shootlights
