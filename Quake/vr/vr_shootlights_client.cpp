// vr_shootlights_client.cpp -- shootlights on a client (vr_shootlights.hpp): the server's hits and broken lamps read,
// the glass and the sounds, the lamps drawn dark or flickering, and which lights are out (lightfixtures' question).

#include "vr_shootlights.hpp"
#include "vr_shootlights_internal.hpp"

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_brushlight.hpp"
#include "vr_geomod.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_random.hpp"
#include "tunables/vr_tunables_misc_s.hpp"

namespace qvr::shootlights
{
namespace
{

struct Flicker
{
    int    lamp{-1};
    double start{0.0};
};

struct Mask
{
    int          texture{-1}, region{-1};
    gfx::Texture tex{0};
};

struct Client
{
    World                       world;
    za::Vector<za::U8>          broken;
    int                         brokenCount{0};
    za::Vector<Flicker>         flickers;
    za::U32                     serial{0};
    bool                        lightsMade{false};
    za::Vector<za::Vector<int>> lampsOfLight, lightsOfLamp;
    za::Vector<za::U8>          out;
    za::U32                     outSerial{0xffffffffu};
    za::Vector<Mask>            masks;
    double                      soundTime{-1.0};
    int                         soundsNow{0};
    glm::vec3                   soundAt[4]{};
    za::U32                     rng{0x2545f491u};
};
Client client;  // seat-shared: the one map's
Counts counted; // seat-shared: since start-up (tests)

za::Vector<gfx::Vertex> vertices; // seat-shared: draw's scratch

void clientWorldReset()
{
    for (const Mask& m : client.masks)
    {
        if (m.tex)
        {
            gfx::destroyTexture(m.tex);
        }
    }
    client = Client{};
}
mem::Reset clientReset{"shootlights", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientWorldReset};

[[nodiscard]] bool ensureClient()
{
    if (!cl.worldmodel)
    {
        return false;
    }
    if (!client.world.current(cl.worldmodel))
    {
        clientWorldReset();
        buildWorld(client.world, cl.worldmodel);
        client.broken.assign(client.world.lamps.size(), 0);
    }
    return true;
}

// A glass sound at `at` (at most 2 a frame, none within 96 units of one this frame).
void glassSound(const char* kind, const glm::vec3& at, float vol)
{
    if (client.soundTime != cl.time)
    {
        client.soundTime = cl.time;
        client.soundsNow = 0;
    }
    for (int i = 0; i < client.soundsNow; i++)
    {
        if (glm::length(client.soundAt[i] - at) < 96.f)
        {
            return;
        }
    }
    if (client.soundsNow >= 2)
    {
        return;
    }
    client.soundAt[client.soundsNow++] = at;
    counted.sounds++;
    sfx_t* sfx = S_PrecacheSound(
        va("vr/glass_%s%d.wav", kind, 1 + static_cast<int>(vrand::xorshift01(client.rng) * 2.999f)));
    if (sfx)
    {
        vec3_t o{at.x, at.y, at.z};
        S_StartSoundPitch(-1,
                          0,
                          sfx,
                          o,
                          vol * (0.85f + 0.15f * vrand::xorshift01(client.rng)),
                          1.f,
                          0.94f + 0.12f * vrand::xorshift01(client.rng));
    }
}

// The lights each lamp belongs to (brushlight's lights read: lightfixtures' frame prepared them).
void makeLights()
{
    const int lights = brushlight::lightCount();
    if (client.lightsMade || lights <= 0)
    {
        return;
    }
    client.lightsMade = true;
    const World& w    = client.world;
    client.lampsOfLight.assign(static_cast<za::SizeT>(lights), za::Vector<int>{});
    client.lightsOfLamp.assign(w.lamps.size(), za::Vector<int>{});
    const double    reach = za::max(static_cast<double>(vr_shootlights_reach.value), 1.0);
    const double    own   = za::max(static_cast<double>(vr_shootlights_own.value), 1.0);
    za::Vector<int> near;
    for (int j = 0; j < lights; j++)
    {
        brushlight::LightView l;
        if (!brushlight::lightView(j, l) || l.sky)
        {
            continue;
        }
        za::Vector<int>& mine = client.lampsOfLight[static_cast<za::SizeT>(j)];
        if (l.generated)
        {
            for (int i = l.surface >= 0 && l.surface < w.surfaces ? w.first[static_cast<za::SizeT>(l.surface)] : 0;
                 l.surface >= 0 && l.surface < w.surfaces && i < w.first[static_cast<za::SizeT>(l.surface) + 1];
                 i++)
            {
                mine.pushBack(i);
            }
        }
        else
        {
            double nearest = 1e30;
            near.clear();
            for (za::SizeT i = 0; i < w.lamps.size(); i++)
            {
                const Lamp&  m = w.lamps[i];
                const double d = glm::length(l.origin - m.centre);
                if (d <= reach && glm::dot(l.origin - m.centre, m.normal) > 0.0)
                {
                    near.pushBack(static_cast<int>(i));
                    nearest = za::min(nearest, d);
                }
            }
            for (const int i : near)
            {
                if (glm::length(l.origin - w.lamps[static_cast<za::SizeT>(i)].centre) <= nearest * own + 8.0)
                {
                    mine.pushBack(i);
                }
            }
        }
        // (a band's touching lamps: all of them, its one light)
        const za::SizeT direct = mine.size();
        for (za::SizeT k = 0; k < direct; k++)
        {
            const int cluster = w.lamps[static_cast<za::SizeT>(mine[k])].cluster;
            for (za::SizeT i = 0; i < w.lamps.size(); i++)
            {
                if (w.lamps[i].cluster == cluster && static_cast<int>(i) != mine[k])
                {
                    bool had = false;
                    for (const int q : mine)
                    {
                        had = had || q == static_cast<int>(i);
                    }
                    if (!had)
                    {
                        mine.pushBack(static_cast<int>(i));
                    }
                }
            }
        }
        for (const int i : mine)
        {
            client.lightsOfLamp[static_cast<za::SizeT>(i)].pushBack(j);
        }
    }
}

[[nodiscard]] gfx::Texture maskOf(const Lamp& l)
{
    for (const Mask& m : client.masks)
    {
        if (m.texture == l.texture && m.region == l.region)
        {
            return m.tex;
        }
    }
    const Region&      g = client.world.region(l);
    za::Vector<za::U8> rgba(static_cast<za::SizeT>(g.w) * static_cast<za::SizeT>(g.h) * 4, 0);
    za::U32            h = 0x9e3779b9u * static_cast<za::U32>(l.texture * 31 + l.region + 7);
    for (za::SizeT i = 0; i < g.mask.size(); i++)
    {
        h ^= h << 13;
        h ^= h >> 17;
        h ^= h << 5;
        if (g.mask[i])
        {
            // (the dead glass mottled: some texels darker, as cracked)
            const za::U8 v  = static_cast<za::U8>(255 - (h % 5 == 0 ? 120 : static_cast<int>(h % 50)));
            rgba[i * 4 + 0] = v;
            rgba[i * 4 + 1] = v;
            rgba[i * 4 + 2] = v;
            rgba[i * 4 + 3] = 255;
        }
    }
    Mask m;
    m.texture = l.texture;
    m.region  = l.region;
    m.tex     = gfx::createTexture(g.w, g.h, rgba.data(), false, "shootlights lamp");
    client.masks.pushBack(m);
    return m.tex;
}

// A flickering lamp's darkening (0 none .. 1 dark) `t` seconds after its hit (-1: done).
[[nodiscard]] float flickerAt(int lamp, double t)
{
    const double length = za::max(static_cast<double>(vr_shootlights_flicker.value), 0.05);
    if (t < 0.0 || t > length)
    {
        return -1.f;
    }
    const za::U32 step = static_cast<za::U32>(t * 24.0) * 2654435761u + static_cast<za::U32>(lamp) * 40503u;
    const float   fade = static_cast<float>(1.0 - t / length);
    return ((step >> 7) & 1u ? 0.9f : 0.3f) * fade;
}

} // namespace

void parse()
{
    const int kind = MSG_ReadByte();
    if (kind == msgClear)
    {
        if (ensureClient())
        {
            client.broken.assign(client.world.lamps.size(), 0);
            client.brokenCount = 0;
            client.flickers.clear();
            client.serial++;
        }
        return;
    }
    const int surface = MSG_ReadShort();
    const int region  = MSG_ReadByte();
    const int ti      = MSG_ReadShort();
    const int tj      = MSG_ReadShort();
    glm::vec3 at{0.f}, n{0.f, 0.f, 1.f};
    float     damage = 0.f;
    if (kind == msgHit)
    {
        for (int i = 0; i < 3; i++)
        {
            at[i] = MSG_ReadCoord(cl.protocolflags);
        }
        for (int i = 0; i < 3; i++)
        {
            n[i] = static_cast<float>(MSG_ReadChar()) / 127.f;
        }
        damage = static_cast<float>(MSG_ReadByte());
    }
    const bool repeat = CL_SeatFxRepeat() != 0; // (splitscreen: another seat read it already)
    if (!ensureClient())
    {
        return;
    }
    const int i = client.world.find(surface, region, ti, tj);
    if (i < 0)
    {
        return;
    }
    const Lamp&     l = client.world.lamps[static_cast<za::SizeT>(i)];
    const glm::vec3 c{l.centre}, ln{l.normal};
    if (kind == msgHit)
    {
        if (repeat || client.broken[static_cast<za::SizeT>(i)])
        {
            return;
        }
        counted.hits++;
        client.flickers.pushBack(Flicker{i, cl.time});
        (void)particles::spawn(at + n * 1.f,
                               n,
                               particles::Preset::GlassShards,
                               za::clamp(static_cast<int>(6.f + damage), 6, 24));
        glassSound("hit", at, 0.75f);
        return;
    }
    if (client.broken[static_cast<za::SizeT>(i)])
    {
        return;
    }
    client.broken[static_cast<za::SizeT>(i)] = 1;
    client.brokenCount++;
    client.serial++;
    if (kind == msgBrokenQuiet)
    {
        counted.quiet++;
        return;
    }
    counted.breaks++;
    (void)particles::spawn(c + ln * 1.f, ln, particles::Preset::GlassShards, 40);
    glassSound("break", c, 1.f);
}

void draw()
{
    if (!cl.worldmodel || (client.brokenCount == 0 && client.flickers.empty()) || !client.world.current(cl.worldmodel))
    {
        return;
    }
    const float dark = za::clamp(static_cast<float>(vr_shootlights_dark.value), 0.f, 1.f);
    for (za::SizeT k = 0; k < client.flickers.size();)
    {
        if (flickerAt(client.flickers[k].lamp, cl.time - client.flickers[k].start) < 0.f)
        {
            client.flickers.eraseAt(k);
            continue;
        }
        k++;
    }
    const gfx::State state{.shade = gfx::Shade::Texture, .blend = gfx::Blend::Modulate, .depthTest = true, .depthWrite = false};
    const auto drawLamp = [&](int i, float k)
    {
        const Lamp& l = client.world.lamps[static_cast<za::SizeT>(i)];
        if (l.poly.size() < 3)
        {
            return;
        }
        // (carved there: a piece is drawn in its place)
        const za::Vector<glm::dvec3>& boxes = geomod::boxList();
        for (za::SizeT b = 0; b + 1 < boxes.size(); b += 2)
        {
            if (glm::all(glm::greaterThan(l.centre, boxes[b] - 1.0)) &&
                glm::all(glm::lessThan(l.centre, boxes[b + 1] + 1.0)))
            {
                return;
            }
        }
        const gfx::Texture tex = maskOf(l);
        if (!tex)
        {
            return;
        }
        vertices.clear();
        const glm::vec3 lift = glm::vec3{l.normal} * 0.08f;
        const glm::vec4 colour{dark * k, dark * k, dark * k, k};
        const auto      corner = [&](za::SizeT q)
        {
            gfx::Vertex x;
            x.pos   = l.poly[q] + lift;
            x.uv    = l.uv[q];
            x.color = colour;
            vertices.pushBack(x);
        };
        for (za::SizeT v = 1; v + 1 < l.poly.size(); v++)
        {
            corner(0);
            corner(v);
            corner(v + 1);
        }
        gfx::draw(vertices, gfx::sceneViewProjection(), state, tex);
        counted.drawn++;
    };
    for (za::SizeT i = 0; i < client.broken.size(); i++)
    {
        if (client.broken[i])
        {
            drawLamp(static_cast<int>(i), 1.f);
        }
    }
    for (const Flicker& f : client.flickers)
    {
        if (!client.broken[static_cast<za::SizeT>(f.lamp)])
        {
            drawLamp(f.lamp, flickerAt(f.lamp, cl.time - f.start));
        }
    }
}

bool lightOut(int light)
{
    if (client.brokenCount == 0 || !client.world.current(cl.worldmodel))
    {
        return false;
    }
    makeLights();
    if (light < 0 || static_cast<za::SizeT>(light) >= client.lampsOfLight.size())
    {
        return false;
    }
    if (client.outSerial != client.serial)
    {
        client.outSerial   = client.serial;
        const double share = za::clamp(static_cast<double>(vr_shootlights_out.value), 0.0, 1.0);
        client.out.assign(client.lampsOfLight.size(), 0);
        for (za::SizeT j = 0; j < client.lampsOfLight.size(); j++)
        {
            // (out once this share of its lamps is broken, one at least)
            const int n      = static_cast<int>(client.lampsOfLight[j].size());
            const int needed = za::max(1, static_cast<int>(za::ceil(share * n - 1e-6)));
            int       broken = 0;
            for (const int i : client.lampsOfLight[j])
            {
                broken += client.broken[static_cast<za::SizeT>(i)] ? 1 : 0;
            }
            client.out[j] = n > 0 && broken >= needed ? 1 : 0;
        }
    }
    return client.out[static_cast<za::SizeT>(light)] != 0;
}

za::U32 serial()
{
    return client.serial;
}

bool clientBroken(int i)
{
    return client.world.current(cl.worldmodel) && i >= 0 && static_cast<za::SizeT>(i) < client.broken.size() &&
           client.broken[static_cast<za::SizeT>(i)];
}

void lightsOfLamp(int i, int* out, int max, int& n)
{
    n = 0;
    if (!ensureClient())
    {
        return;
    }
    makeLights();
    if (i < 0 || static_cast<za::SizeT>(i) >= client.lightsOfLamp.size())
    {
        return;
    }
    for (const int j : client.lightsOfLamp[static_cast<za::SizeT>(i)])
    {
        if (n < max)
        {
            out[n++] = j;
        }
    }
}

const Counts& counts()
{
    return counted;
}

namespace
{
void seen_f()
{
    // (the lamps by number: the same world gives the same numbers on every machine)
    za::U32 sign  = 2166136261u;
    int     count = 0;
    for (za::SizeT i = 0; i < client.broken.size(); i++)
    {
        if (clientBroken(static_cast<int>(i)))
        {
            sign = (sign ^ static_cast<za::U32>(i)) * 16777619u;
            count++;
        }
    }
    const bool here = !client.broken.empty();
    Con_Printf("shootlights_seen: %d broken, sign %08x%s\n", here ? count : 0, here ? sign : 0u, here ? "" : " (no world)");
}
} // namespace

void registerClientCommands()
{
    Cmd_AddCommand("vr_shootlights_seen", seen_f);
}

} // namespace qvr::shootlights
