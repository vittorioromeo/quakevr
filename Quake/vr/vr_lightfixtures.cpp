// vr_lightfixtures.cpp -- a light fixture blasted away switches its lights off (vr_lightfixtures.hpp).

#include "vr_lightfixtures.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "bspfile.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "vr_brushes.hpp"
#include "vr_brushlight.hpp"
#include "vr_carvesupport.hpp"
#include "vr_geomod.hpp"
#include "vr_skyholes.hpp"
#include "vr_worldcells.hpp"
#include "tunables/vr_tunables_geomod.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>

#include <stdlib.h>
#include <string.h>

namespace qvr::lightfixtures
{
namespace
{

constexpr int mostPoints = 8; // a fixture's points towards its corners (its middle besides)

struct Fixture
{
    int                    surface{0};
    glm::dvec3             centre{0.0}, normal{0.0, 0.0, 1.0};
    za::Vector<glm::dvec3> points;            // on its plane
    int                    gone{0};           // (update's: its points gone now)
    glm::dvec3             lo{0.0}, hi{0.0};  // skylight: the surface's bounds
    int                    lights{0}, out{0}; // (update's: the lights it holds, those out)
    bool                   dark{false};       // every one of them out: what is left of it glows no more
};

struct State
{
    const qmodel_t*             world{nullptr};
    bool                        attached{false};
    bool                        fresh{true}; // (reset: every light lit first, all checked)
    za::Vector<Fixture>         fixtures;
    za::Vector<za::Vector<int>> byLight; // a light's fixtures
    za::Vector<int>             mount;   // attachfall: a light's wall torch or standing flame (carvesupport's item; -1)
    za::Vector<za::U8>          forced;  // vr_light_fixtures off/on: 0 as its fixtures say, 1 off, 2 on
    unsigned                    version{0};
    za::U32                     serial{0};
    bool                        forcedChanged{false};
    za::Vector<Off>             off;
    za::Vector<int>             near; // (present's scratch)
    za::Vector<Dark>            dark; // skylight: the fixtures all of whose lights are out
};
State state; // seat-shared: the one world's (as the relight's)

// skylight: a glowing world texture's twin without the glow. texture_t, then its texels, as Mod_LoadTextures lays them
// out (vr_geomod_rock.cpp's storage). Kept for the program's life: a piece's model may hold the pointer past a reset
// (a few kilobytes a broken lamp's texture); one is used again only for the same texture of the same loaded map.
struct Twin
{
    const texture_t*   base{nullptr};
    const gltexture_t* baseGl{nullptr};
    za::Vector<za::U8> storage;
};
za::Vector<za::UniquePtr<Twin>> twins; // seat-shared: the one world's textures
} // namespace

bool lightTexture(const char* name)
{
    return name && name[0] != '*' && q_strncasecmp(name, "sky", 3) != 0 &&
           (q_strcasestr(name, "light") || q_strcasestr(name, "lite"));
}

const za::Vector<Dark>& dark()
{
    return state.dark;
}

bool onDark(const za::Vector<Dark>& dark, const glm::dvec3& p, const glm::dvec3& n)
{
    for (const Dark& d : dark)
    {
        if (glm::dot(d.normal, n) > 0.99 && za::abs(glm::dot(d.normal, p) - d.dist) < 1.0 &&
            glm::all(glm::greaterThan(p, d.lo - 1.0)) && glm::all(glm::lessThan(p, d.hi + 1.0)))
        {
            return true;
        }
    }
    return false;
}

texture_t* unlitTwin(texture_t* t)
{
    if (!t || !t->gltexture || t->width == 0 || t->height == 0)
    {
        return nullptr;
    }
    const bool inAlpha = (t->gltexture->flags & TEXPREF_ALPHABRIGHT) != 0;
    if (!inAlpha && !t->fullbright)
    {
        return nullptr; // (no glow to take away)
    }
    Twin* twin = nullptr;
    for (const za::UniquePtr<Twin>& k : twins)
    {
        if (k->base == t && k->baseGl == t->gltexture &&
            !q_strcasecmp(reinterpret_cast<const texture_t*>(k->storage.data())->name, t->name))
        {
            twin = k.get();
        }
    }
    if (!twin)
    {
        // (the texels: the first mip's, as the bedrock's built-in has them; the twin is uploaded from the map's own,
        // below)
        const za::SizeT texels = static_cast<za::SizeT>(t->width) * t->height;
        twins.pushBack(za::makeUnique<Twin>());
        twin         = twins.back().get();
        twin->base   = t;
        twin->baseGl = t->gltexture;
        twin->storage.resize(sizeof(texture_t) + texels);
        texture_t* made = reinterpret_cast<texture_t*>(twin->storage.data());
        *made           = *t;
        memcpy(made + 1, t + 1, texels);
        made->anim_total      = 0;
        made->anim_next       = nullptr;
        made->alternate_anims = nullptr;
        made->fullbright      = nullptr;
        made->extluma         = false;
        made->surface         = t->surface ? t->surface : t; // (its normal map, heights and detail: the lamp's)
    }
    texture_t* made = reinterpret_cast<texture_t*>(twin->storage.data());
    if (inAlpha)
    {
        // (the map's texels again, every one lit: the palette's glowing colours as plain ones, dark in a dark room)
        char name[sizeof(t->gltexture->name)];
        q_snprintf(name, sizeof(name), "%s_unlit", t->gltexture->name);
        gltexture_t* glt = TexMgr_FindTexture(t->gltexture->owner, name);
        if (!glt)
        {
            glt = TexMgr_LoadImage(t->gltexture->owner,
                                   name,
                                   static_cast<int>(t->width),
                                   static_cast<int>(t->height),
                                   SRC_INDEXED,
                                   reinterpret_cast<byte*>(t + 1),
                                   t->gltexture->source_file,
                                   t->gltexture->source_offset,
                                   t->gltexture->flags & ~static_cast<unsigned>(TEXPREF_ALPHABRIGHT));
        }
        made->gltexture = glt ? glt : t->gltexture;
    }
    else
    {
        made->gltexture = t->gltexture; // (the glow was a texture of its own: left out)
    }
    return made;
}

namespace
{

// A fixture made of world surface `item`.
[[nodiscard]] Fixture makeFixture(const qmodel_t& w, int item)
{
    const msurface_t& s = w.surfaces[w.firstmodelsurface + item];
    Fixture           f;
    f.surface         = item;
    const double side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
    f.normal          = glm::dvec3{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]} * side;
    f.lo              = glm::dvec3{s.mins[0], s.mins[1], s.mins[2]};
    f.hi              = glm::dvec3{s.maxs[0], s.maxs[1], s.maxs[2]};
    za::Vector<glm::dvec3> poly;
    for (int k = 0; k < s.numedges; k++)
    {
        const int    e = w.surfedges[s.firstedge + k];
        const float* v = w.vertexes[e >= 0 ? w.edges[e].v[0] : w.edges[-e].v[1]].position;
        poly.pushBack(glm::dvec3{v[0], v[1], v[2]});
        f.centre += poly.back() / static_cast<double>(s.numedges);
    }
    f.points.pushBack(f.centre);
    const int n    = static_cast<int>(poly.size());
    const int step = za::max((n + mostPoints - 1) / mostPoints, 1);
    for (int k = 0; k < n; k += step)
    {
        f.points.pushBack(f.centre + (poly[static_cast<za::SizeT>(k)] - f.centre) * 0.6);
    }
    return f;
}

// The fixtures of the current world and the lights they hold.
void attach(const qmodel_t& w)
{
    state.attached = true;
    state.fixtures.clear();
    const int lights = brushlight::lightCount();
    state.byLight.assign(static_cast<za::SizeT>(lights), za::Vector<int>{});
    state.forced.assign(static_cast<za::SizeT>(lights), 0);
    state.mount.assign(static_cast<za::SizeT>(lights), -1);
    za::Vector<brushlight::LightView> views(static_cast<za::SizeT>(lights));
    for (int j = 0; j < lights; j++)
    {
        brushlight::LightView& l = views[static_cast<za::SizeT>(j)];
        // (attachfall: a torch's or a flame's light is held by what the torch or the flame is mounted on)
        if (brushlight::lightView(j, l) && !l.generated && !l.sky)
        {
            state.mount[static_cast<za::SizeT>(j)] = carvesupport::itemAt(l.origin);
        }
    }
    const double    reach = za::max(static_cast<double>(vr_geomod_lights_reach.value), 0.0);
    za::Vector<int> fixtureOfSurface(static_cast<za::SizeT>(w.nummodelsurfaces), -1);
    const auto      fixtureAt = [&](int item)
    {
        int& k = fixtureOfSurface[static_cast<za::SizeT>(item)];
        if (k < 0)
        {
            k = static_cast<int>(state.fixtures.size());
            state.fixtures.pushBack(makeFixture(w, item));
        }
        return k;
    };
    for (int i = 0; i < w.nummodelsurfaces; i++)
    {
        const msurface_t& s = w.surfaces[w.firstmodelsurface + i];
        if (!s.texinfo || s.texinfo->texnum < 0 || s.texinfo->texnum >= w.numtextures ||
            !w.textures[s.texinfo->texnum] || !s.plane || s.numedges < 3 ||
            (s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)) || !lightTexture(w.textures[s.texinfo->texnum]->name))
        {
            continue;
        }
        const double     side = (s.flags & SURF_PLANEBACK) ? -1.0 : 1.0;
        const glm::dvec3 n    = glm::dvec3{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]} * side;
        const double     dist = s.plane->dist * side;
        const glm::dvec3 lo{s.mins[0], s.mins[1], s.mins[2]}, hi{s.maxs[0], s.maxs[1], s.maxs[2]};
        for (int j = 0; j < lights; j++)
        {
            const brushlight::LightView& l = views[static_cast<za::SizeT>(j)];
            const double                 d = glm::dot(n, l.origin) - dist;
            if (l.generated || l.sky || d <= 0.0 || d > reach || glm::length(glm::clamp(l.origin, lo, hi) - l.origin) > reach)
            {
                continue;
            }
            state.byLight[static_cast<za::SizeT>(j)].pushBack(fixtureAt(i));
        }
    }
    for (int j = 0; j < lights; j++)
    {
        const brushlight::LightView& l = views[static_cast<za::SizeT>(j)];
        if (l.generated && l.surface >= 0 && l.surface < w.nummodelsurfaces)
        {
            state.byLight[static_cast<za::SizeT>(j)].pushBack(fixtureAt(l.surface));
        }
    }
}

// Whether a fixture's point p (on its plane, facing n) is still there in the carved world.
[[nodiscard]] bool present(const glm::dvec3& p, const glm::dvec3& n, const za::Vector<glm::dvec3>& boxes)
{
    const glm::dvec3 in     = p - n * 0.5;
    bool             inside = false;
    for (za::SizeT i = 0; i + 1 < boxes.size() && !inside; i += 2)
    {
        inside = glm::all(glm::greaterThan(in, boxes[i])) && glm::all(glm::lessThan(in, boxes[i + 1]));
    }
    if (!inside)
    {
        return true; // (the world's own surface, drawn)
    }
    // (inside a promoted box: a runtime piece's face there, as geomod::textureAt finds one)
    cells::listIn(cells::brushIndex(), glm::vec3{p} - 4.f, glm::vec3{p} + 4.f, state.near);
    for (const int id : state.near)
    {
        const brushes::Brush* b = brushes::find(id);
        if (!b)
        {
            continue;
        }
        bool outside = false, on = false;
        for (const brushes::Face& f : b->faces)
        {
            const double s = glm::dot(f.normal, p) - f.dist;
            if (s > 1.0)
            {
                outside = true;
                break;
            }
            on = on || (s > -1.0 && glm::dot(f.normal, n) > 0.99);
        }
        if (!outside && on)
        {
            return true;
        }
    }
    return false;
}

} // namespace

void reset()
{
    state = State{};
}

bool isTwin(const texture_t* t)
{
    for (const za::UniquePtr<Twin>& k : twins)
    {
        if (reinterpret_cast<const texture_t*>(k->storage.data()) == t)
        {
            return true;
        }
    }
    return false;
}

namespace
{

// The current world's fixtures found (main thread); false: no world.
bool ensure()
{
    const qmodel_t* w = cl.worldmodel;
    if (!w)
    {
        return false;
    }
    if (w != state.world)
    {
        state       = State{};
        state.world = w;
    }
    if (!state.attached)
    {
        attach(*w);
    }
    return true;
}

} // namespace

void prepare()
{
    (void)ensure();
}

bool busy()
{
    return !state.off.empty() || state.forcedChanged;
}

bool update(za::Vector<int>& changed)
{
    changed.clear();
    if (!ensure())
    {
        return false;
    }
    const unsigned version = geomod::version();
    const za::U32  serial  = brushes::editSerial();
    if (!state.fresh && !state.forcedChanged && version == state.version && serial == state.serial)
    {
        return false;
    }
    if (geomod::staging())
    {
        return false; // (a carve's pieces made on the pool, which may read the lights: the next frame)
    }
    state.version       = version;
    state.serial        = serial;
    state.forcedChanged = false;
    const bool fresh    = state.fresh;
    state.fresh         = false;
    (void)carvesupport::refresh(); // (the torches' and flames' mounts as the carved world is now)
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    for (Fixture& f : state.fixtures)
    {
        f.gone = 0;
        for (const glm::dvec3& p : f.points)
        {
            f.gone += present(p, f.normal, boxes) ? 0 : 1;
        }
    }
    const bool   enabled = vr_geomod_lights.value != 0.f;
    const double broken  = static_cast<double>(vr_geomod_lights_broken.value);
    state.off.clear();
    for (Fixture& f : state.fixtures)
    {
        f.lights = f.out = 0;
    }
    for (za::SizeT j = 0; j < state.byLight.size(); j++)
    {
        int total = 0, gone = 0;
        for (const int k : state.byLight[j])
        {
            const Fixture& f = state.fixtures[static_cast<za::SizeT>(k)];
            total += static_cast<int>(f.points.size());
            gone += f.gone;
        }
        bool off = enabled && total > 0 && static_cast<double>(gone) >= broken * static_cast<double>(total) - 1e-9;
        off      = off || (enabled && carvesupport::gone(state.mount[j])); // (its torch fell, its flame went out)
        off      = state.forced[j] == 1 ? true : (state.forced[j] == 2 ? false : off);
        brushlight::LightView l;
        if (!brushlight::lightView(static_cast<int>(j), l) || l.sky) // (skylight: a hole's slot: vr_skyholes.cpp's)
        {
            continue;
        }
        if (fresh && l.off)
        {
            brushlight::setLightOff(static_cast<int>(j), false); // (a reset: as compiled first)
            l.off = false;
        }
        if (off)
        {
            state.off.pushBack(Off{l.origin, l.reach});
        }
        if (off != l.off)
        {
            brushlight::setLightOff(static_cast<int>(j), off);
            changed.pushBack(static_cast<int>(j));
        }
        for (const int k : state.byLight[j])
        {
            Fixture& f = state.fixtures[static_cast<za::SizeT>(k)];
            f.lights++;
            f.out += off ? 1 : 0;
        }
    }
    // skylight: the fixtures gone dark or lit again: what is left of each drawn without / with its glow
    state.dark.clear();
    za::Vector<int> turned;
    for (za::SizeT k = 0; k < state.fixtures.size(); k++)
    {
        Fixture&   f    = state.fixtures[k];
        const bool dark = f.lights > 0 && f.out == f.lights;
        if (dark != f.dark)
        {
            f.dark = dark;
            turned.pushBack(static_cast<int>(k));
        }
        if (dark)
        {
            state.dark.pushBack(Dark{f.normal, glm::dot(f.normal, f.centre), f.lo, f.hi});
        }
    }
    for (const int k : turned)
    {
        const Fixture& f = state.fixtures[static_cast<za::SizeT>(k)];
        (void)brushes::retexture(glm::vec3{f.lo} - 1.f, glm::vec3{f.hi} + 1.f);
    }
    return !changed.empty();
}

const za::Vector<Off>& offLights()
{
    return state.off;
}

int fixtureOf(int light, glm::dvec3& centre, glm::dvec3& normal)
{
    if (!ensure() || light < 0 || static_cast<za::SizeT>(light) >= state.byLight.size() ||
        state.byLight[static_cast<za::SizeT>(light)].empty())
    {
        return 0;
    }
    const za::Vector<int>& list = state.byLight[static_cast<za::SizeT>(light)];
    const Fixture&         f    = state.fixtures[static_cast<za::SizeT>(list[0])];
    centre                      = f.centre;
    normal                      = f.normal;
    return static_cast<int>(list.size());
}

namespace
{

// vr_light_fixtures [off|on|auto all|<light>|near x y z r]: the fixtures, the lights they hold, which are out; or
// lights forced off or on (the relight's timing: a room's, the map's), "auto" as their fixtures say again.
void fixtures_f()
{
    if (!ensure())
    {
        Con_Printf("vr_light_fixtures: no map\n");
        return;
    }
    if (Cmd_Argc() >= 3)
    {
        const char*  how  = Cmd_Argv(1);
        const za::U8 mark = !q_strcasecmp(how, "off") ? 1 : (!q_strcasecmp(how, "on") ? 2 : 0);
        const bool   all  = !q_strcasecmp(Cmd_Argv(2), "all");
        const bool   near = !q_strcasecmp(Cmd_Argv(2), "near") && Cmd_Argc() >= 7;
        glm::dvec3   p{0.0};
        double       r = 0.0;
        if (near)
        {
            p = glm::dvec3{atof(Cmd_Argv(3)), atof(Cmd_Argv(4)), atof(Cmd_Argv(5))};
            r = atof(Cmd_Argv(6));
        }
        const int one = all || near ? -1 : atoi(Cmd_Argv(2));
        int       n   = 0;
        for (za::SizeT j = 0; j < state.forced.size(); j++)
        {
            brushlight::LightView l;
            if (!brushlight::lightView(static_cast<int>(j), l))
            {
                continue;
            }
            if (all || static_cast<int>(j) == one || (near && glm::length(l.origin - p) <= r))
            {
                state.forced[j] = mark;
                n++;
            }
        }
        state.forcedChanged = true;
        Con_Printf("vr_light_fixtures: %d lights %s\n",
                   n,
                   mark == 1 ? "forced off" : (mark == 2 ? "forced on" : "as their fixtures"));
        return;
    }
    int held = 0, out = 0, generated = 0;
    for (za::SizeT j = 0; j < state.byLight.size(); j++)
    {
        brushlight::LightView l;
        if (state.byLight[j].empty() || !brushlight::lightView(static_cast<int>(j), l))
        {
            continue;
        }
        held++;
        out += l.off ? 1 : 0;
        generated += l.generated ? 1 : 0;
    }
    Con_Printf("vr_light_fixtures: %d fixture surfaces, %d of %d lights held by one (%d \"_surface\"), %d out\n",
               static_cast<int>(state.fixtures.size()),
               held,
               static_cast<int>(state.byLight.size()),
               generated,
               out);
    // skylight: the dark ones, and what is left of them drawn without glow (the pieces' faces with an unlit twin)
    Con_Printf("vr_light_fixtures: %d fixtures dark, %d faces of the pieces left drawn without glow\n",
               static_cast<int>(state.dark.size()),
               brushes::facesWith(&isTwin));
    skyholes::print();
    for (za::SizeT j = 0; j < state.byLight.size(); j++)
    {
        brushlight::LightView l;
        if (state.byLight[j].empty() || !brushlight::lightView(static_cast<int>(j), l) || (!l.off && out > 0))
        {
            continue;
        }
        const Fixture& f = state.fixtures[static_cast<za::SizeT>(state.byLight[j][0])];
        Con_Printf("  light %d at %.0f %.0f %.0f (%.0f, reach %.0f)%s: %d fixtures, the first at %.0f %.0f %.0f\n",
                   static_cast<int>(j),
                   l.origin.x,
                   l.origin.y,
                   l.origin.z,
                   l.value,
                   l.reach,
                   l.off ? " OUT" : "",
                   static_cast<int>(state.byLight[j].size()),
                   f.centre.x,
                   f.centre.y,
                   f.centre.z);
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_light_fixtures", fixtures_f);
    registerTestCommands();
}

} // namespace qvr::lightfixtures
