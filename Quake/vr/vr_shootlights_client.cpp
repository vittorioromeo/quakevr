// vr_shootlights_client.cpp -- shootlights on a client (vr_shootlights.hpp): the server's hits and broken lamps read,
// the glass and the sounds, the lamps drawn dark or flickering, and how much each light dims (lightfixtures' question).

#include "vr_shootlights.hpp"
#include "vr_shootlights_internal.hpp"

#include "q_types.h"
#include <stdlib.h>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "host.h"
#include "gl_model.h"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_brushes.hpp"
#include "vr_brushlight.hpp"
#include "vr_carvesupport.hpp"
#include "vr_coil.hpp"
#include "vr_geomod.hpp"
#include "vr_geomodtex.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_random.hpp"
#include "vr_trace_client.hpp"
#include "vr_api_render.h"
#include "vr_profile.h"
#include "sys.h"
#include "tunables/vr_tunables_shootlights.hpp"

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
    int          crack{-1}; // (a broken screen's: which of its pictures; -1 the dead glass of a lamp)
    gfx::Texture tex{0};
};

// A glass sound or burst started this frame (shootlights2: a break's never cut by a hit's).
struct Heard
{
    glm::vec3 at{0.f};
    bool      broke{false};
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
    za::Vector<double>          dim;
    za::U32                     dimSerial{0xffffffffu};
    za::Vector<double>          gain;                   // (shootlights5: each light's Light Strength)
    unsigned                    gainMarks{0xffffffffu}; // (geomodtex::generation when found)
    za::Vector<Mask>            masks;
    double                      soundTime{-1.0};
    za::Vector<Heard>           heard, burst; // (this frame's sounds, bursts)
    za::U32                     rng{0x2545f491u};
    // draw's scratch: a carved lamp's pieces, the brush models' places this frame
    za::Vector<za::Vector<glm::vec3>> piecePos, pieceNext;
    za::Vector<za::Vector<glm::vec2>> pieceUv, pieceUvNext;
    za::Vector<Place>                 subPlaces;
    // shootlights3: a broken lamp's pieces where a carve's box covers it (its face still there: a piece's), kept until
    // the carves change (geomod::version) or their pieces do (brushes::worldPieceSerial: a line meets a piece only once
    // its model is made, a frame or more after its box; shootlights6: asked again each second until then)
    struct Carved
    {
        int                               lamp{-1};
        za::Vector<za::Vector<glm::vec3>> pos;
        za::Vector<za::Vector<glm::vec2>> uv;
    };
    za::Vector<Carved> carved;
    unsigned           carvedVersion{0};
    za::U32            carvedPieces{0};
    // shootlights6: the map's static brush models' places, by their number (cl_static_entities)
    za::Vector<Place> statics;
    int               staticCount{-1};
    za::SizeT         aheadNext{0}; // makeAhead's next lamp, its time so far (ms)
    double            aheadMs{0.0};
    double            aheadBytes{0.0}; // AQPROBE
};
Client client;  // seat-shared: the one map's
Counts counted; // seat-shared: since start-up (tests)

za::Vector<gfx::Vertex> vertices; // seat-shared: draw's scratch

// The client's world (one read).
[[nodiscard]] const qmodel_t* worldNow()
{
    return cl.worldmodel;
}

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
    if (!worldNow())
    {
        return false;
    }
    if (!client.world.current(worldNow()))
    {
        // (a texture's marks changed: its lamps found again; the server sends the broken ones again -- its epoch)
        clientWorldReset();
        buildWorld(client.world, worldNow());
        client.broken.assign(client.world.lamps.size(), 0);
    }
    return true;
}

// The brush models' places as last drawn (VR_ShootlightsBrushEntities, each frame's opaque pass).
void placeSubsImpl(entity_t** ents, int count)
{
    const za::SizeT need = static_cast<za::SizeT>(za::max(client.world.numSubmodels, 1));
    if (client.subPlaces.size() != need)
    {
        client.subPlaces.assign(need, Place{});
    }
    for (int e = 0; e < count; e++)
    {
        const entity_t* ent = ents[e];
        if (!ent || !ent->model || ent->model->type != mod_brush || ent->model->name[0] != '*')
        {
            continue;
        }
        const int sub = atoi(ent->model->name + 1);
        if (sub > 0 && static_cast<za::SizeT>(sub) < client.subPlaces.size())
        {
            Place& p = client.subPlaces[static_cast<za::SizeT>(sub)];
            p        = placeOf(ent->origin, ent->angles);
            p.frame  = host_framecount;
            p.carves = VR_GeomodCarvedBModel(ent) != 0;
        }
    }
}

// The static brush models' places found again when the map has more of them (its signon's messages).
void findStatics()
{
    if (client.staticCount == cl.num_statics)
    {
        return;
    }
    client.staticCount = cl.num_statics;
    client.lightsMade  = false; // (their lamps have lights too)
    client.statics.assign(static_cast<za::SizeT>(za::max(client.world.numSubmodels, 1)), Place{});
    for (int i = 0; i < cl.num_statics; i++)
    {
        const entity_t& e = cl_static_entities[i];
        if (!e.model || e.model->type != mod_brush || e.model->name[0] != '*')
        {
            continue;
        }
        const int sub = atoi(e.model->name + 1);
        if (sub > 0 && static_cast<za::SizeT>(sub) < client.statics.size())
        {
            client.statics[static_cast<za::SizeT>(sub)] = placeOf(e.origin, e.angles);
        }
    }
}

// Lamp `l`'s place now: the world's own, or its brush model's as last drawn, a static one's (false: none). `drawn`:
// only one drawn this frame or the last (shootlights6: a removed entity's dark lamp stayed in the air; another eye,
// seat or view of the same frame draws it again).
[[nodiscard]] bool placeOfLamp(const Lamp& l, Place& out, bool drawn)
{
    if (l.sub == 0)
    {
        out = Place{};
        return true;
    }
    const za::SizeT sub = static_cast<za::SizeT>(l.sub);
    out                 = sub < client.subPlaces.size() ? client.subPlaces[sub] : Place{};
    if (drawn)
    {
        return out.found && host_framecount - out.frame <= 1;
    }
    if (!out.found && sub < client.statics.size())
    {
        out = client.statics[sub];
    }
    return out.found;
}

// A glass sound at `at`. A break's always (but one by another this frame: a band's lamps breaking together); a hit's
// at most 2 a frame, none by another sound this frame (shootlights2: a blast's pellets on the lamps beside a breaking
// one never take its smash's place).
void newFrame()
{
    const double now = cl.time;
    if (client.soundTime != now)
    {
        client.soundTime = now;
        client.heard.clear();
        client.burst.clear();
    }
}

void glassSound(bool broke, const glm::vec3& at)
{
    newFrame();
    int hits = 0;
    for (const Heard& h : client.heard)
    {
        if ((broke ? h.broke : true) && glm::length(h.at - at) < (broke ? 48.f : 96.f))
        {
            return;
        }
        hits += h.broke ? 0 : 1;
    }
    if (!broke && hits >= 2)
    {
        return;
    }
    client.heard.pushBack(Heard{at, broke});
    counted.sounds++;
    counted.breakSounds += broke ? 1 : 0;
    sfx_t* sfx = S_PrecacheSound(
        va("vr/glass_%s%d.wav", broke ? "break" : "hit", 1 + static_cast<int>(vrand::xorshift01(client.rng) * 2.999f)));
    if (sfx)
    {
        vec3_t      o{at.x, at.y, at.z};
        const float vol = za::clamp(static_cast<float>(
                                        broke ? vr_shootlights_break_volume.value : vr_shootlights_hit_volume.value),
                                    0.f,
                                    1.f);
        S_StartSoundPitch(-1,
                          0,
                          sfx,
                          o,
                          vol * (broke ? 1.f : 0.85f + 0.15f * vrand::xorshift01(client.rng)),
                          za::clamp(static_cast<float>(vr_shootlights_attenuation.value), 0.05f, 4.f),
                          0.94f + 0.12f * vrand::xorshift01(client.rng));
    }
}

// The glass a hit or a break throws (a break's burst smaller by another one this frame: a band's lamps).
void glassBurst(const glm::vec3& at, const glm::vec3& n, int count, bool broke)
{
    newFrame();
    for (const Heard& b : client.burst)
    {
        if (broke && b.broke && glm::length(b.at - at) < 48.f)
        {
            count /= 3;
        }
    }
    client.burst.pushBack(Heard{at, broke});
    count = static_cast<int>(
        static_cast<float>(count) * za::clamp(static_cast<float>(vr_shootlights_glass.value), 0.f, 10.f));
    if (count > 0)
    {
        (void)particles::spawn(at + n * 1.f, n, particles::Preset::GlassShards, count);
    }
}

// The lights each lamp belongs to (brushlight's lights read: lightfixtures' frame prepared them). A brush model's
// lamps (a door's, a rising pillar's) move: no light of the map's is theirs; but a static one's (shootlights6) stay.
// mpdoorsad: each texture's marks asked once, a light looks only at the lamps in its reach (by x) and at its own
// clusters. Every light by every lamp, the marks asked for each pair, froze a client for 3.4 s on ad_sepulcher.
void makeLights()
{
    const int lights = brushlight::lightCount();
    findStatics();
    if (client.lightsMade || lights <= 0)
    {
        return;
    }
    client.lightsMade = true;
    client.dimSerial  = client.serial - 1; // (what hangs on them made again)
    client.gainMarks  = geomodtex::generation() - 1;
    const World& w    = client.world;
    client.lampsOfLight.assign(static_cast<za::SizeT>(lights), za::Vector<int>{});
    client.lightsOfLamp.assign(w.lamps.size(), za::Vector<int>{});
    const double reach = za::max(static_cast<double>(vr_shootlights_reach.value), 1.0);
    const double own   = za::max(static_cast<double>(vr_shootlights_own.value), 1.0);

    za::Vector<za::U8> shootable(w.textures.size(), 0);
    for (za::SizeT k = 0; k < w.textures.size(); k++)
    {
        shootable[k] = markedShootable(w.textures[k]) ? 1 : 0;
    }
    // The shootable lamps: each cluster's, by number, and those with a place (the world's, a static model's), by x.
    struct Placed
    {
        glm::dvec3 centre{0.0}, normal{0.0};
        double     reach{0.0}; // (how far off a light may be its)
        int        lamp{-1};
    };
    za::Vector<Placed>          placed;
    za::Vector<za::Vector<int>> inCluster(w.lamps.size());
    for (za::SizeT i = 0; i < w.lamps.size(); i++)
    {
        const Lamp& m = w.lamps[i];
        if (!shootable[static_cast<za::SizeT>(m.texture)])
        {
            continue;
        }
        inCluster[static_cast<za::SizeT>(m.cluster)].pushBack(static_cast<int>(i));
        const Place p = m.sub > 0 ? client.statics[static_cast<za::SizeT>(m.sub)] : Place{};
        if (m.sub == 0 || p.found)
        {
            // (a screen seldom is what lights the room: only a light right in front of it is its)
            const double most = w.region(m).screen ? za::min(static_cast<double>(vr_shootlights_screen_reach.value), reach)
                                                   : reach;
            placed.pushBack(Placed{p.turn * m.centre + p.origin, p.turn * m.normal, most, static_cast<int>(i)});
        }
    }
    za::quickSort(placed.begin(), placed.end(), [](const Placed& a, const Placed& b) { return a.centre.x < b.centre.x; });

    za::Vector<int> near;                        // (places in `placed`)
    za::Vector<int> takenBy(w.lamps.size(), -1); // (the last light that took the lamp)
    for (int j = 0; j < lights; j++)
    {
        brushlight::LightView l;
        if (!brushlight::lightView(j, l) || l.sky)
        {
            continue;
        }
        if (!l.generated && carvesupport::itemAt(l.origin) >= 0)
        {
            continue; // (a torch's or a flame's own light: it burns on when the lamps by it are shot out)
        }
        za::Vector<int>& mine = client.lampsOfLight[static_cast<za::SizeT>(j)];
        if (l.generated)
        {
            for (int i = l.surface >= 0 && l.surface < w.surfaces ? w.first[static_cast<za::SizeT>(l.surface)] : 0;
                 l.surface >= 0 && l.surface < w.surfaces && i < w.first[static_cast<za::SizeT>(l.surface) + 1];
                 i++)
            {
                if (shootable[static_cast<za::SizeT>(w.lamps[static_cast<za::SizeT>(i)].texture)])
                {
                    mine.pushBack(i);
                }
            }
        }
        else
        {
            const double from = l.origin.x - reach - 1.0, to = l.origin.x + reach + 1.0;
            za::SizeT    lo = 0, hi = placed.size();
            while (lo < hi)
            {
                const za::SizeT mid = (lo + hi) / 2;
                if (placed[mid].centre.x < from)
                {
                    lo = mid + 1;
                }
                else
                {
                    hi = mid;
                }
            }
            double nearest = 1e30;
            near.clear();
            for (za::SizeT k = lo; k < placed.size() && placed[k].centre.x <= to; k++)
            {
                const glm::dvec3 away = l.origin - placed[k].centre;
                const double     d    = glm::length(away);
                if (d <= placed[k].reach && glm::dot(away, placed[k].normal) > 0.0)
                {
                    near.pushBack(static_cast<int>(k));
                    nearest = za::min(nearest, d);
                }
            }
            for (const int k : near)
            {
                const Placed& m = placed[static_cast<za::SizeT>(k)];
                if (glm::length(l.origin - m.centre) <= nearest * own + 8.0)
                {
                    mine.pushBack(m.lamp);
                }
            }
            za::quickSort(mine.begin(), mine.end(), [](int a, int b) { return a < b; });
        }
        // (a band's touching lamps: all of them, its one light)
        for (const int i : mine)
        {
            takenBy[static_cast<za::SizeT>(i)] = j;
        }
        const za::SizeT direct = mine.size();
        for (za::SizeT k = 0; k < direct; k++)
        {
            for (const int i : inCluster[static_cast<za::SizeT>(w.lamps[static_cast<za::SizeT>(mine[k])].cluster)])
            {
                if (takenBy[static_cast<za::SizeT>(i)] != j)
                {
                    takenBy[static_cast<za::SizeT>(i)] = j;
                    mine.pushBack(i);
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
        if (m.texture == l.texture && m.region == l.region && m.crack < 0)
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
    client.aheadBytes += static_cast<double>(g.w) * g.h * 4.0; // AQPROBE
    client.masks.pushBack(m);
    return m.tex;
}

constexpr int crackPictures = 4; // a screen's broken pictures, its glass each time cracked elsewhere

// A broken computer screen's glass: all of the screen, dead and near black, cracks running out from where it gave way
// (grey: the light on them is the vertices' colour).
[[nodiscard]] gfx::Texture crackedOf(const Lamp& l)
{
    const int which = static_cast<int>((static_cast<za::U32>(l.cluster) * 2654435761u >> 16) % crackPictures);
    for (const Mask& m : client.masks)
    {
        if (m.texture == l.texture && m.region == l.region && m.crack == which)
        {
            return m.tex;
        }
    }
    const Region&     g     = client.world.region(l);
    const int         scale = za::clamp(192 / za::max(za::max(g.w, g.h), 1), 1, 4); // (finer than the wall's texels)
    const int         W = g.w * scale, H = g.h * scale;
    za::U32           rng = 0x9e3779b9u ^ static_cast<za::U32>((l.texture * 31 + l.region) * crackPictures + which + 1);
    const auto        in  = [&](float lo, float hi) { return lo + (hi - lo) * vrand::xorshift01(rng); };
    za::Vector<float> shade(static_cast<za::SizeT>(W) * static_cast<za::SizeT>(H), 0.f);
    const glm::vec2   size{static_cast<float>(W), static_cast<float>(H)};
    const auto        line = [&](const glm::vec2& a, const glm::vec2& b, float from, float to)
    {
        const int steps = static_cast<int>(glm::length(b - a) * 2.f) + 1;
        for (int k = 0; k <= steps; k++)
        {
            const float     t = static_cast<float>(k) / static_cast<float>(steps);
            const glm::vec2 p = a + (b - a) * t;
            const int       x = static_cast<int>(za::floor(p.x)), y = static_cast<int>(za::floor(p.y));
            if (x >= 0 && y >= 0 && x < W && y < H)
            {
                float& s = shade[static_cast<za::SizeT>(y * W + x)];
                s        = za::max(s, from + (to - from) * t);
            }
        }
    };
    const glm::vec2                   middle = size * glm::vec2{in(0.3f, 0.7f), in(0.3f, 0.7f)};
    const int                         rays   = 7 + static_cast<int>(in(0.f, 3.99f));
    const float                       reach = glm::length(size), step = glm::min(size.x, size.y) * 0.16f;
    za::Vector<za::Vector<glm::vec2>> ways(static_cast<za::SizeT>(rays));
    for (int r = 0; r < rays; r++)
    {
        float turn = (static_cast<float>(r) + in(-0.35f, 0.35f)) * 6.2831853f / static_cast<float>(rays);
        za::Vector<glm::vec2>& way = ways[static_cast<za::SizeT>(r)];
        way.pushBack(middle);
        for (float gone = 0.f; gone < reach && way.size() < 40;)
        {
            const float     length = step * in(0.7f, 1.5f);
            const glm::vec2 to     = way.back() + glm::vec2{za::cos(turn), za::sin(turn)} * length;
            line(way.back(),
                 to,
                 za::max(1.f - gone / reach * 1.2f, 0.25f),
                 za::max(1.f - (gone + length) / reach * 1.2f, 0.25f));
            way.pushBack(to);
            gone += length;
            turn += in(-0.3f, 0.3f);
        }
    }
    for (int ring = 1; ring <= 3; ring++) // (the web between them, broken here and there)
    {
        for (int r = 0; r < rays; r++)
        {
            const za::Vector<glm::vec2>& a = ways[static_cast<za::SizeT>(r)];
            const za::Vector<glm::vec2>& b = ways[static_cast<za::SizeT>((r + 1) % rays)];
            const za::SizeT              k = static_cast<za::SizeT>(ring == 3 ? 4 : ring);
            if (in(0.f, 1.f) < 0.75f && k < a.size() && k < b.size())
            {
                line(a[k], b[k], 0.8f - 0.18f * static_cast<float>(ring), 0.7f - 0.18f * static_cast<float>(ring));
            }
        }
    }
    za::Vector<za::U8> rgba(shade.size() * 4, 0);
    for (int y = 0; y < H; y++)
    {
        for (int x = 0; x < W; x++)
        {
            const za::SizeT i = static_cast<za::SizeT>(y * W + x);
            if (!g.mask[static_cast<za::SizeT>((y / scale) * g.w + x / scale)])
            {
                continue;
            }
            // (dead glass: a little paler towards its top, as a tube's)
            const float glass = 0.035f + 0.03f * (1.f - static_cast<float>(y) / static_cast<float>(H)) + in(-0.012f, 0.012f);
            const za::U8 v  = static_cast<za::U8>(za::clamp(za::max(glass, shade[i] * 0.62f), 0.f, 1.f) * 255.f);
            rgba[i * 4 + 0] = v;
            rgba[i * 4 + 1] = v;
            rgba[i * 4 + 2] = static_cast<za::U8>(za::min(static_cast<int>(v) + v / 10, 255));
            rgba[i * 4 + 3] = 255;
        }
    }
    Mask m;
    m.texture = l.texture;
    m.region  = l.region;
    m.crack   = which;
    m.tex     = gfx::createTexture(W, H, rgba.data(), false, "shootlights screen");
    client.aheadBytes += static_cast<double>(W) * H * 4.0; // AQPROBE
    client.masks.pushBack(m);
    return m.tex;
}

// Every lamp's dead glass and every screen's broken picture made ahead, AHEAD_MS of a frame's at a time from the load
// on (each is the lamp's own, whenever it breaks): a blast breaking a room's screens made theirs in its frame
// (astraquest: 3 ms more on the Quest 3, the first time only).
constexpr double AHEAD_MS = 0.5;
void             makeAhead()
{
    const za::Vector<Lamp>& lamps = client.world.lamps;
    if (client.aheadNext >= lamps.size())
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    double       t  = t0;
    while (client.aheadNext < lamps.size() && t - t0 < AHEAD_MS * 0.001)
    {
        const Lamp& l = lamps[client.aheadNext++];
        if (client.aheadNext % 50 == 0) // AQPROBE
            Con_Printf("AQPROBE ahead %d of %d, %d pictures, %.1f ms\n",
                       static_cast<int>(client.aheadNext),
                       static_cast<int>(lamps.size()),
                       static_cast<int>(client.masks.size()),
                       client.aheadMs);
        const za::SizeT made = client.masks.size();
        (void)maskOf(l);
        if (client.world.region(l).screen)
        {
            (void)crackedOf(l);
        }
        if (client.masks.size() != made)
        {
            t = Sys_DoubleTime();
        }
    }
    client.aheadMs += (t - t0) * 1000.0;
    if (client.aheadNext >= lamps.size())
    {
        Con_Printf("shootlights: %d pictures made ahead, %.1f ms in all, %.0f KB\n",
                   static_cast<int>(client.masks.size()),
                   client.aheadMs,
                   client.aheadBytes / 1024.0);
    }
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

// `poly` (its places `uv` alongside) cut to the side of the plane dot(p, axis) = c where dot(p, axis) >= c.
void clipHalf(const za::Vector<glm::vec3>& poly,
              const za::Vector<glm::vec2>& uv,
              const glm::vec3&             axis,
              float                        c,
              za::Vector<glm::vec3>&       outPos,
              za::Vector<glm::vec2>&       outUv)
{
    outPos.clear();
    outUv.clear();
    const za::SizeT n = poly.size();
    for (za::SizeT v = 0; v < n; v++)
    {
        const glm::vec3& p  = poly[v];
        const glm::vec3& q  = poly[(v + 1) % n];
        const float      dp = glm::dot(p, axis) - c, dq = glm::dot(q, axis) - c;
        if (dp >= 0.f)
        {
            outPos.pushBack(p);
            outUv.pushBack(uv[v]);
        }
        if ((dp >= 0.f) != (dq >= 0.f))
        {
            const float t = dp / (dp - dq);
            outPos.pushBack(p + (q - p) * t);
            outUv.pushBack(uv[v] + (uv[(v + 1) % n] - uv[v]) * t);
        }
    }
}

// The parts of `poly` (in a carve's box) where the lamp's face is still there (a piece's: the promoted wall, not the
// crater): cells of 2 units on its plane, each kept when a line through its middle meets a face facing as the lamp
// within a unit of its plane (the client's carved world). Into `pos`/`uv`.
void presentCells(const za::Vector<glm::vec3>&       poly,
                  const za::Vector<glm::vec2>&       uv,
                  const glm::vec3&                   n,
                  za::Vector<za::Vector<glm::vec3>>& pos,
                  za::Vector<za::Vector<glm::vec2>>& uvs)
{
    constexpr float cell = 2.f;
    if (poly.size() < 3)
    {
        return;
    }
    const glm::vec3 e        = poly[1] - poly[0];
    const glm::vec3 fallback = za::abs(n.x) > 0.9f ? glm::vec3{0.f, 1.f, 0.f} : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 t1       = glm::length(e) > 1e-4f ? glm::normalize(e) : fallback;
    const glm::vec3 t2       = glm::normalize(glm::cross(n, t1));
    float           lo1 = 1e30f, hi1 = -1e30f, lo2 = 1e30f, hi2 = -1e30f;
    for (const glm::vec3& p : poly)
    {
        lo1 = za::min(lo1, glm::dot(p, t1));
        hi1 = za::max(hi1, glm::dot(p, t1));
        lo2 = za::min(lo2, glm::dot(p, t2));
        hi2 = za::max(hi2, glm::dot(p, t2));
    }
    za::Vector<glm::vec3> a, b, c, d;
    za::Vector<glm::vec2> au, bu, cu, du;
    for (float s = lo1; s < hi1; s += cell)
    {
        clipHalf(poly, uv, t1, s, a, au);
        clipHalf(a, au, -t1, -(s + cell), b, bu);
        for (float r = lo2; r < hi2 && b.size() >= 3; r += cell)
        {
            clipHalf(b, bu, t2, r, c, cu);
            clipHalf(c, cu, -t2, -(r + cell), d, du);
            if (d.size() < 3)
            {
                continue;
            }
            glm::vec3 mid{0.f};
            for (const glm::vec3& p : d)
            {
                mid += p / static_cast<float>(d.size());
            }
            const trace_t tr = worldtrace::worldOnly(mid + n * 2.f, mid - n * 2.f);
            if (!tr.startsolid && tr.fraction > 0.25f && tr.fraction < 0.75f &&
                glm::dot(glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]}, n) > 0.95f)
            {
                pos.pushBack(d);
                uvs.pushBack(du);
            }
        }
    }
}

// The pieces of a lamp's polygon outside the carved boxes, and those in a box where its face is still there
// (shootlights2/3: what is left of a broken lamp in a carve stays dark, the promoted wall around a crater too).
// Returns false if completely carved away; on true, either sets outPos/outUv to the cached carved polygons or leaves
// them null when the lamp is uncarved (caller reads l.poly / l.uv directly with zero copies).
[[nodiscard]] bool uncarvedPieces(int                                       lampIndex,
                                  const Lamp&                               l,
                                  const za::Vector<glm::dvec3>&             boxes,
                                  const za::Vector<za::Vector<glm::vec3>>*& outPos,
                                  const za::Vector<za::Vector<glm::vec2>>*& outUv)
{
    outPos = nullptr;
    outUv  = nullptr;
    if (client.carvedVersion != geomod::version() || client.carvedPieces != brushes::worldPieceSerial())
    {
        client.carved.clear();
        client.carvedVersion = geomod::version();
        client.carvedPieces  = brushes::worldPieceSerial();
    }
    for (const Client::Carved& c : client.carved)
    {
        if (c.lamp == lampIndex)
        {
            outPos = &c.pos;
            outUv  = &c.uv;
            return !c.pos.empty();
        }
    }
    bool touched = false;
    for (za::SizeT b = 0; b + 1 < boxes.size(); b += 2)
    {
        const glm::dvec3 lo = boxes[b] - 0.5, hi = boxes[b + 1] + 0.5;
        if (!glm::any(glm::greaterThan(lo, l.hi)) && !glm::any(glm::lessThan(hi, l.lo)))
        {
            touched = true;
            break;
        }
    }
    if (!touched)
    {
        return !l.poly.empty();
    }
    za::Vector<za::Vector<glm::vec3>> keptPos;
    za::Vector<za::Vector<glm::vec2>> keptUv;
    client.piecePos.clear();
    client.pieceUv.clear();
    client.piecePos.pushBack(l.poly);
    client.pieceUv.pushBack(l.uv);
    for (za::SizeT b = 0; b + 1 < boxes.size(); b += 2)
    {
        const glm::dvec3 lo = boxes[b] - 0.5, hi = boxes[b + 1] + 0.5;
        if (glm::any(glm::greaterThan(lo, l.hi)) || glm::any(glm::lessThan(hi, l.lo)))
        {
            continue;
        }
        client.pieceNext.clear();
        client.pieceUvNext.clear();
        for (za::SizeT k = 0; k < client.piecePos.size(); k++)
        {
            za::Vector<glm::vec3> inside   = client.piecePos[k];
            za::Vector<glm::vec2> insideUv = client.pieceUv[k];
            // (each side: the part beyond it kept, the part within it cut on by the next side)
            for (int side = 0; side < 6 && inside.size() >= 3; side++)
            {
                const int             axis  = side / 2;
                const double          plane = side % 2 ? hi[axis] : lo[axis];
                const double          sign  = side % 2 ? 1.0 : -1.0; // (outside: beyond the plane)
                za::Vector<glm::vec3> out, in;
                za::Vector<glm::vec2> outUv, inUv;
                const za::SizeT       n = inside.size();
                for (za::SizeT v = 0; v < n; v++)
                {
                    const glm::vec3& p  = inside[v];
                    const glm::vec3& q  = inside[(v + 1) % n];
                    const double     dp = (p[axis] - plane) * sign, dq = (q[axis] - plane) * sign;
                    if (dp > 0.0)
                    {
                        out.pushBack(p);
                        outUv.pushBack(insideUv[v]);
                    }
                    else
                    {
                        in.pushBack(p);
                        inUv.pushBack(insideUv[v]);
                    }
                    if ((dp > 0.0) != (dq > 0.0))
                    {
                        const float     t  = static_cast<float>(dp / (dp - dq));
                        const glm::vec3 x  = p + (q - p) * t;
                        const glm::vec2 xu = insideUv[v] + (insideUv[(v + 1) % n] - insideUv[v]) * t;
                        out.pushBack(x);
                        outUv.pushBack(xu);
                        in.pushBack(x);
                        inUv.pushBack(xu);
                    }
                }
                if (out.size() >= 3)
                {
                    client.pieceNext.pushBack(out);
                    client.pieceUvNext.pushBack(outUv);
                }
                inside.swap(in);
                insideUv.swap(inUv);
            }
            // (what is in the box: the cells of it whose face is still there)
            presentCells(inside, insideUv, glm::vec3{l.normal}, keptPos, keptUv);
        }
        client.piecePos.swap(client.pieceNext);
        client.pieceUv.swap(client.pieceUvNext);
    }
    for (za::SizeT k = 0; k < keptPos.size(); k++)
    {
        client.piecePos.pushBack(keptPos[k]);
        client.pieceUv.pushBack(keptUv[k]);
    }
    client.carved.pushBack(Client::Carved{lampIndex, client.piecePos, client.pieceUv});
    outPos = &client.carved.back().pos;
    outUv  = &client.carved.back().uv;
    return !outPos->empty();
}

} // namespace

void parse()
{
    const int kind = MSG_ReadByte();
    if (kind == msgClear)
    {
        if (CL_SeatIndex() != 0)
        {
            return; // (splitscreen: secondary seat shares client.broken with seat 0)
        }
        if (ensureClient())
        {
            client.broken.assign(client.world.lamps.size(), 0);
            client.brokenCount = 0;
            client.flickers.clear();
            client.serial++;
        }
        return;
    }
    const int surface = MSG_ReadLong(); // (shootlights6: the rerelease's maps have more than 65535 surfaces)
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
    const Lamp& l = client.world.lamps[static_cast<za::SizeT>(i)];
    if (kind == msgHit)
    {
        if (repeat || client.broken[static_cast<za::SizeT>(i)])
        {
            return;
        }
        counted.hits++;
        bool refreshed = false;
        for (Flicker& f : client.flickers)
        {
            if (f.lamp == i)
            {
                f.start   = cl.time;
                refreshed = true;
                break;
            }
        }
        if (!refreshed)
        {
            client.flickers.pushBack(Flicker{i, cl.time});
        }
        glassBurst(at, n, za::clamp(static_cast<int>(6.f + damage), 6, 24), false);
        glassSound(false, at);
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
    findStatics();
    Place p;
    if (!placeOfLamp(l, p, false))
    {
        return;
    }
    const glm::vec3 c{p.turn * l.centre + p.origin}, ln{p.turn * l.normal};
    if (client.world.region(l).screen)
    {
        // (glass off all of it, not its middle alone; its inside shorting, once a screen)
        const int parts = 1 + static_cast<int>(l.poly.size());
        glassBurst(c, ln, 60 / parts, true);
        for (const glm::vec3& v : l.poly)
        {
            glassBurst(glm::vec3{p.turn * glm::dvec3{glm::mix(glm::vec3{l.centre}, v, 0.55f)} + p.origin}, ln, 180 / parts, true);
        }
        const int sparks = static_cast<int>(za::clamp(static_cast<float>(vr_shootlights_screen_sparks.value), 0.f, 200.f));
        if (sparks > 0 && l.cluster == i)
        {
            (void)particles::spawn(c + ln * 1.f, ln, particles::Preset::ElectricSparks, sparks);
        }
    }
    else
    {
        glassBurst(c, ln, 45, true);
    }
    glassSound(true, c);
}

void draw()
{
    if (ensureClient()) // (the map's lamps found at its first frame: their pictures made ahead)
    {
        makeAhead();
    }
    if (!worldNow() || (client.brokenCount == 0 && client.flickers.empty()) || !client.world.current(worldNow()))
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
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    const gfx::State              glassState{.shade      = gfx::Shade::Texture,
                                             .blend      = gfx::Blend::Premultiplied,
                                             .depthTest  = true,
                                             .depthWrite = false};
    const auto                    drawLamp = [&](int i, float k)
    {
        const Lamp& l = client.world.lamps[static_cast<za::SizeT>(i)];
        Place       p;
        if (l.poly.size() < 3 || !placeOfLamp(l, p, true))
        {
            return;
        }
        // (carved there: only what is left of it outside the boxes -- a piece is drawn in the carve itself)
        const za::Vector<za::Vector<glm::vec3>>* piecePos = nullptr;
        const za::Vector<za::Vector<glm::vec2>>* pieceUv  = nullptr;
        if ((l.sub == 0 || p.carves) && !uncarvedPieces(i, l, boxes, piecePos, pieceUv))
        {
            return;
        }
        const bool         screen = client.world.region(l).screen && client.broken[static_cast<za::SizeT>(i)];
        const double       aqT0   = Sys_DoubleTime();    // AQPROBE
        const za::SizeT    aqM    = client.masks.size(); // AQPROBE
        const gfx::Texture tex    = screen ? crackedOf(l) : maskOf(l);
        if (client.masks.size() != aqM) // AQPROBE
            VR_PerfEvent(VR_PERF_WORK, (Sys_DoubleTime() - aqT0) * 1000.0, screen ? "aq screen image" : "aq lamp image");
        if (!tex)
        {
            return;
        }
        vertices.clear();
        const glm::dvec3 normal = p.turn * l.normal;
        const glm::vec3  lift   = glm::vec3{normal} * 0.08f;
        const glm::vec4 colour = screen ? glm::vec4{glm::min(coil::lightAt(
                                                                 glm::vec3{p.turn * l.centre + p.origin + normal * 4.0}),
                                                             glm::vec3{1.3f}),
                                                    1.f - dark}
                                        : glm::vec4{dark * k, dark * k, dark * k, k};
        const auto emitPoly = [&](const za::Vector<glm::vec3>& poly, const za::Vector<glm::vec2>& uv)
        {
            const auto corner = [&](za::SizeT v)
            {
                gfx::Vertex x;
                x.pos   = glm::vec3{p.turn * glm::dvec3{poly[v]} + p.origin} + lift;
                x.uv    = uv[v];
                x.color = colour;
                vertices.pushBack(x);
            };
            for (za::SizeT v = 1; v + 1 < poly.size(); v++)
            {
                corner(0);
                corner(v);
                corner(v + 1);
            }
        };
        if (piecePos)
        {
            for (za::SizeT q = 0; q < piecePos->size(); q++)
            {
                emitPoly((*piecePos)[q], (*pieceUv)[q]);
            }
        }
        else
        {
            emitPoly(l.poly, l.uv);
        }
        if (vertices.empty())
        {
            return;
        }
        gfx::draw(vertices, gfx::sceneViewProjection(), screen ? glassState : state, tex);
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

double lightDim(int light)
{
    if (client.brokenCount == 0 || !client.world.current(worldNow()))
    {
        return 0.0;
    }
    makeLights();
    if (light < 0 || static_cast<za::SizeT>(light) >= client.lampsOfLight.size())
    {
        return 0.0;
    }
    if (client.dimSerial != client.serial)
    {
        client.dimSerial = client.serial;
        client.dim.assign(client.lampsOfLight.size(), 0.0);
        for (za::SizeT j = 0; j < client.lampsOfLight.size(); j++)
        {
            // (shootlights2: each broken lamp takes its glowing area's share of the light; all broken: out)
            double all = 0.0, gone = 0.0;
            int    n = 0, out = 0;
            for (const int i : client.lampsOfLight[j])
            {
                const double w = za::max(client.world.lamps[static_cast<za::SizeT>(i)].weight, 1e-6);
                all += w;
                n++;
                if (client.broken[static_cast<za::SizeT>(i)])
                {
                    gone += w;
                    out++;
                }
            }
            client.dim[j] = n == 0 ? 0.0 : (out == n ? 1.0 : za::clamp(gone / all, 0.0, 0.999));
        }
    }
    return client.dim[static_cast<za::SizeT>(light)];
}

double lightGain(int light)
{
    if (!ensureClient())
    {
        return 1.0;
    }
    makeLights();
    if (light < 0 || static_cast<za::SizeT>(light) >= client.lampsOfLight.size())
    {
        return 1.0;
    }
    if (client.gainMarks != geomodtex::generation())
    {
        client.gainMarks     = geomodtex::generation();
        const World&       w = client.world;
        za::Vector<double> strength(w.textures.size(), 1.0);
        bool               any = false;
        for (za::SizeT k = 0; k < w.textures.size(); k++)
        {
            const ::texture_s* t = w.textures[k].tex;
            strength[k]          = t ? static_cast<double>(geomodtex::marksOf(t->name).lightStrength) : 1.0;
            any                  = any || za::abs(strength[k] - 1.0) > 1e-4;
        }
        client.gain.assign(client.lampsOfLight.size(), 1.0);
        for (za::SizeT j = 0; any && j < client.lampsOfLight.size(); j++)
        {
            // (its lamps' area's mean: a light between a strong lamp and a plain one, half way)
            double all = 0.0, sum = 0.0;
            for (const int i : client.lampsOfLight[j])
            {
                const Lamp&  l  = w.lamps[static_cast<za::SizeT>(i)];
                const double wt = za::max(l.weight, 1e-6);
                all += wt;
                sum += wt * strength[static_cast<za::SizeT>(l.texture)];
            }
            client.gain[j] = all > 0.0 ? sum / all : 1.0;
        }
    }
    return client.gain[static_cast<za::SizeT>(light)];
}

za::U32 serial()
{
    return client.serial;
}

void brokenRects(za::Vector<DarkRect>& out)
{
    out.clear();
    if (client.brokenCount == 0 || !client.world.current(worldNow()))
    {
        return;
    }
    for (za::SizeT i = 0; i < client.broken.size(); i++)
    {
        const Lamp& l = client.world.lamps[i];
        if (client.broken[i] && l.sub == 0)
        {
            out.pushBack(DarkRect{l.normal, glm::dot(l.normal, l.centre), l.lo, l.hi});
        }
    }
}

double clientDarkArea(int i)
{
    if (!clientBroken(i))
    {
        return 0.0;
    }
    const Lamp&                              l        = client.world.lamps[static_cast<za::SizeT>(i)];
    const za::Vector<za::Vector<glm::vec3>>* piecePos = nullptr;
    const za::Vector<za::Vector<glm::vec2>>* pieceUv  = nullptr;
    Place                                    p;
    if (l.poly.size() < 3 || !placeOfLamp(l, p, true) ||
        ((l.sub == 0 || p.carves) && !uncarvedPieces(i, l, geomod::boxList(), piecePos, pieceUv)))
    {
        return 0.0;
    }
    double     area    = 0.0;
    const auto addPoly = [&](const za::Vector<glm::vec3>& poly)
    {
        for (za::SizeT v = 1; v + 1 < poly.size(); v++)
        {
            area += 0.5 * static_cast<double>(glm::length(glm::cross(poly[v] - poly[0], poly[v + 1] - poly[0])));
        }
    };
    if (piecePos)
    {
        for (const za::Vector<glm::vec3>& poly : *piecePos)
        {
            addPoly(poly);
        }
    }
    else
    {
        addPoly(l.poly);
    }
    return area;
}

bool clientBroken(int i)
{
    return client.world.current(worldNow()) && i >= 0 && static_cast<za::SizeT>(i) < client.broken.size() &&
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

// shootlights2: the brush models drawn this frame (gl_rmain.c): where each is.
extern "C" void VR_ShootlightsBrushEntities(entity_t** ents, int count)
{
    if (qvr::shootlights::client.world.current(qvr::shootlights::worldNow()) && qvr::shootlights::client.world.hasSubLamps)
    {
        qvr::shootlights::placeSubsImpl(ents, count);
    }
}
