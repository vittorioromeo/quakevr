// vr_shootlights_server.cpp -- shootlights on the server (vr_shootlights.hpp): the hits added up, the broken lamps in
// order sent to each client, saved and loaded.

#include "vr_shootlights.hpp"
#include "vr_shootlights_internal.hpp"

#include "q_types.h"
#include <string.h>
#include <stdio.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_proto.h"
#include "vr_geomod.hpp"
#include "vr_geomodtex.hpp"
#include "vr_protocol.hpp"
#include "vr_shared_world.hpp"
#include "vr_trace_server.hpp"
#include "tunables/vr_tunables_misc_s.hpp"

namespace qvr::shootlights
{

// ---- The server -----------------------------------------------------------------------------------------------------

namespace
{

struct Pending
{
    int       lamp{-1};
    float     damage{0.f};
    glm::vec3 at{0.f}, normal{0.f};
};

struct Slot
{
    bool    spawned{false};
    int     sent{0}, quietUntil{0};
    za::U32 epoch{0};
};

struct Server
{
    World               world;
    za::Vector<float>   taken;
    za::Vector<za::U8>  broken;
    za::Vector<int>     order; // the broken lamps, as they broke
    za::Vector<Pending> pending;
    za::Vector<Slot>    slots;
    za::U32             epoch{0}; // (mended: each client told to forget them)
};
seat::SharedWorld<Server, seat::Replication::Authoritative> serverState{"shootlights"};

// A saved game's broken lamps, read before its load, made after it.
struct Loaded
{
    int surface, region, ti, tj;
};
za::Vector<Loaded> loaded; // seat-shared: the save being loaded (read before the load's world reset, made after it)

[[nodiscard]] Server& srv()
{
    return serverState.get();
}

[[nodiscard]] bool ensureServer()
{
    if (!sv.active || !sv.worldmodel)
    {
        return false;
    }
    if (!srv().world.current(sv.worldmodel))
    {
        const za::U32 epoch = srv().epoch;
        srv()               = Server{};
        srv().epoch         = epoch + 1;
        buildWorld(srv().world, sv.worldmodel);
        srv().taken.assign(srv().world.lamps.size(), 0.f);
        srv().broken.assign(srv().world.lamps.size(), 0);
    }
    return true;
}

[[nodiscard]] bool enabled()
{
    return vr_shootlights.value != 0.f;
}

[[nodiscard]] float healthOf(const Lamp& l)
{
    const TexLamps&        tl = srv().world.textures[static_cast<za::SizeT>(l.texture)];
    const geomodtex::Marks m  = geomodtex::marksOf(tl.tex ? tl.tex->name : "");
    return za::max(static_cast<float>(vr_shootlights_health.value) * m.lightHealth, 0.01f);
}

// Whether the lamp's place is still the world's own surface (not in a carved box: a piece is drawn there).
[[nodiscard]] bool uncarved(const glm::dvec3& p)
{
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
    {
        if (glm::all(glm::greaterThan(p, boxes[i] - 1.0)) && glm::all(glm::lessThan(p, boxes[i + 1] + 1.0)))
        {
            return false;
        }
    }
    return true;
}

void hitAlong(const glm::dvec3& a, const glm::dvec3& b, float damage)
{
    if (!enabled() || damage <= 0.f || !ensureServer())
    {
        return;
    }
    glm::dvec3 hit{0.0};
    const int  i = lampAlong(srv().world, *sv.worldmodel, a, b, hit);
    if (i < 0 || srv().broken[static_cast<za::SizeT>(i)] || !uncarved(hit))
    {
        return;
    }
    const Lamp& l = srv().world.lamps[static_cast<za::SizeT>(i)];
    if (!markedShootable(srv().world.textures[static_cast<za::SizeT>(l.texture)]))
    {
        return;
    }
    srv().pending.pushBack(Pending{i, damage, glm::vec3{hit}, glm::vec3{l.normal}});
}

void writeKey(sizebuf_t* sb, const Lamp& l)
{
    MSG_WriteShort(sb, l.surface);
    MSG_WriteByte(sb, l.region);
    MSG_WriteShort(sb, l.ti);
    MSG_WriteShort(sb, l.tj);
}

void breakLamp(int i)
{
    if (srv().broken[static_cast<za::SizeT>(i)])
    {
        return;
    }
    srv().broken[static_cast<za::SizeT>(i)] = 1;
    srv().order.pushBack(i);
}

} // namespace

void bullet(const glm::vec3& at, const glm::vec3& dir, float damage)
{
    const glm::vec3 d = glm::dot(dir, dir) > 1e-6f ? glm::normalize(dir) : glm::vec3{0.f, 0.f, -1.f};
    hitAlong(glm::dvec3{at - d * 4.f}, glm::dvec3{at + d * 4.f}, damage);
}

void projectile(const glm::vec3& at, const glm::vec3& dir, float damage)
{
    const glm::vec3 d = glm::dot(dir, dir) > 1e-6f ? glm::normalize(dir) : glm::vec3{0.f, 0.f, -1.f};
    hitAlong(glm::dvec3{at - d * 4.f}, glm::dvec3{at + d * 16.f}, damage);
}

void splash(const glm::vec3& origin, float damage, float radius)
{
    if (!enabled() || damage <= 0.f || !ensureServer() || srv().world.lamps.empty())
    {
        return;
    }
    const glm::dvec3 o{origin};
    const double     share = static_cast<double>(vr_shootlights_splash.value);
    for (za::SizeT i = 0; i < srv().world.lamps.size(); i++)
    {
        const Lamp& l = srv().world.lamps[i];
        if (srv().broken[i] || glm::length(glm::clamp(o, l.lo, l.hi) - o) > radius)
        {
            continue;
        }
        // (Quake's falloff, from the lamp's middle; the blast on its lit side, its line there clear)
        const double points = (static_cast<double>(damage) - 0.5 * glm::length(l.centre - o)) * share;
        if (points <= 0.0 || glm::dot(o - l.centre, l.normal) <= 0.0 ||
            !markedShootable(srv().world.textures[static_cast<za::SizeT>(l.texture)]) || !uncarved(l.centre))
        {
            continue;
        }
        const trace_t tr = worldtrace::serverLine(origin, glm::vec3{l.centre + l.normal * 1.0});
        if (tr.fraction < 0.99f || tr.startsolid)
        {
            continue;
        }
        srv().pending.pushBack(
            Pending{static_cast<int>(i), static_cast<float>(points), glm::vec3{l.centre}, glm::vec3{l.normal}});
    }
}

void serverFrame()
{
    if (!sv.active)
    {
        return;
    }
    if (!srv().pending.empty() && ensureServer())
    {
        // (each lamp's hits this frame added up: one hit or one break sent)
        for (za::SizeT k = 0; k < srv().pending.size(); k++)
        {
            const Pending& p = srv().pending[k];
            if (p.lamp < 0 || static_cast<za::SizeT>(p.lamp) >= srv().broken.size() ||
                srv().broken[static_cast<za::SizeT>(p.lamp)])
            {
                continue;
            }
            float total = 0.f;
            bool  first = true;
            for (za::SizeT q = 0; q < srv().pending.size(); q++)
            {
                if (srv().pending[q].lamp == p.lamp)
                {
                    first = first && q >= k;
                    total += srv().pending[q].damage;
                }
            }
            if (!first)
            {
                continue;
            }
            const Lamp& l = srv().world.lamps[static_cast<za::SizeT>(p.lamp)];
            float&      t = srv().taken[static_cast<za::SizeT>(p.lamp)];
            t += total;
            if (t >= healthOf(l))
            {
                breakLamp(p.lamp);
                for (za::SizeT j = 0; j < srv().world.lamps.size(); j++) // (a band's touching lamps: one light)
                {
                    if (srv().world.lamps[j].cluster == l.cluster)
                    {
                        breakLamp(static_cast<int>(j));
                    }
                }
                continue;
            }
            if (sv.datagram.cursize + 32 > sv.datagram.maxsize)
            {
                continue;
            }
            MSG_WriteByte(&sv.datagram, protocol::svc_quakevr);
            MSG_WriteByte(&sv.datagram, protocol::QVR_SVC_SHOOTLIGHT);
            MSG_WriteByte(&sv.datagram, msgHit);
            writeKey(&sv.datagram, l);
            for (int i = 0; i < 3; i++)
            {
                MSG_WriteCoord(&sv.datagram, p.at[i], sv.protocolflags);
            }
            for (int i = 0; i < 3; i++)
            {
                MSG_WriteChar(&sv.datagram, za::clamp(static_cast<int>(p.normal[i] * 127.f), -127, 127));
            }
            MSG_WriteByte(&sv.datagram, za::clamp(static_cast<int>(total + 0.5f), 0, 255));
            VR_BroadcastMessageEnd(); // a boundary (vr_server.cpp)
        }
    }
    srv().pending.clear();
    // The broken lamps to each client in order (a spawning one all of them, quietly), reliable.
    srv().slots.resize(static_cast<za::SizeT>(za::max(svs.maxclients, 0)));
    for (int i = 0; i < svs.maxclients; i++)
    {
        client_t* c = svs.clients + i;
        Slot&     s = srv().slots[static_cast<za::SizeT>(i)];
        if (!c->active || !c->spawned)
        {
            s = Slot{};
            continue;
        }
        if (!s.spawned || s.epoch != srv().epoch)
        {
            if (c->message.cursize + 4 > c->message.maxsize)
            {
                continue;
            }
            s.spawned    = true;
            s.epoch      = srv().epoch;
            s.sent       = 0;
            s.quietUntil = static_cast<int>(srv().order.size());
            MSG_WriteByte(&c->message, protocol::svc_quakevr);
            MSG_WriteByte(&c->message, protocol::QVR_SVC_SHOOTLIGHT);
            MSG_WriteByte(&c->message, msgClear);
        }
        while (s.sent < static_cast<int>(srv().order.size()) && c->message.cursize + 16 < c->message.maxsize - 64)
        {
            const Lamp& l = srv().world.lamps[static_cast<za::SizeT>(srv().order[static_cast<za::SizeT>(s.sent)])];
            MSG_WriteByte(&c->message, protocol::svc_quakevr);
            MSG_WriteByte(&c->message, protocol::QVR_SVC_SHOOTLIGHT);
            MSG_WriteByte(&c->message, s.sent < s.quietUntil ? msgBrokenQuiet : msgBroken);
            writeKey(&c->message, l);
            s.sent++;
        }
    }
}

void appendSaveLines(za::String& out)
{
    if (!srv().world.current(sv.worldmodel))
    {
        return;
    }
    for (const int i : srv().order)
    {
        const Lamp& l = srv().world.lamps[static_cast<za::SizeT>(i)];
        out += va("// qvrlamp %d %d %d %d\n", l.surface, l.region, l.ti, l.tj);
    }
}

void readSaveLines(const char* text)
{
    loaded.clear();
    for (const char* p = text ? strstr(text, "// qvrlamp ") : nullptr; p; p = strstr(p + 1, "// qvrlamp "))
    {
        Loaded k{};
        if (sscanf(p, "// qvrlamp %d %d %d %d", &k.surface, &k.region, &k.ti, &k.tj) == 4)
        {
            loaded.pushBack(k);
        }
    }
}

void restoreAfterLoad()
{
    if (loaded.empty() || !ensureServer())
    {
        loaded.clear();
        return;
    }
    for (const Loaded& k : loaded)
    {
        const int i = srv().world.find(k.surface, k.region, k.ti, k.tj);
        if (i >= 0)
        {
            breakLamp(i);
        }
    }
    loaded.clear();
}

const World* serverWorld()
{
    return ensureServer() ? &srv().world : nullptr;
}

int serverLamps()
{
    return ensureServer() ? static_cast<int>(srv().world.lamps.size()) : 0;
}

bool serverLamp(int i, LampView& out)
{
    if (!ensureServer() || i < 0 || static_cast<za::SizeT>(i) >= srv().world.lamps.size())
    {
        return false;
    }
    const Lamp& l      = srv().world.lamps[static_cast<za::SizeT>(i)];
    out.surface        = l.surface;
    out.region         = l.region;
    out.ti             = l.ti;
    out.tj             = l.tj;
    out.cluster        = l.cluster;
    out.centre         = l.centre;
    out.normal         = l.normal;
    const TexLamps& tl = srv().world.textures[static_cast<za::SizeT>(l.texture)];
    q_strlcpy(out.texture, tl.tex ? tl.tex->name : "", sizeof(out.texture));
    return true;
}

bool serverBroken(int i)
{
    return ensureServer() && i >= 0 && static_cast<za::SizeT>(i) < srv().broken.size() &&
           srv().broken[static_cast<za::SizeT>(i)];
}

namespace
{

// vr_shootlights [mend]: the map's lamps and the broken ones; mend: all whole again.
void shootlights_f()
{
    if (!ensureServer())
    {
        Con_Printf("vr_shootlights: no server\n");
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "mend"))
    {
        const za::U32 epoch = srv().epoch;
        srv().order.clear();
        srv().broken.assign(srv().world.lamps.size(), 0);
        srv().taken.assign(srv().world.lamps.size(), 0.f);
        srv().epoch = epoch + 1;
        Con_Printf("vr_shootlights: every lamp whole again\n");
        return;
    }
    int textures = 0, on = 0;
    for (const TexLamps& tl : srv().world.textures)
    {
        textures += tl.regions.empty() ? 0 : 1;
        on += markedShootable(tl) ? 1 : 0;
    }
    Con_Printf("vr_shootlights: %d lamps on %d glowing textures (%d shootable), %d broken%s\n",
               static_cast<int>(srv().world.lamps.size()),
               textures,
               on,
               static_cast<int>(srv().order.size()),
               enabled() ? "" : " (vr_shootlights 0: off)");
    for (const TexLamps& tl : srv().world.textures)
    {
        if (!tl.regions.empty())
        {
            Con_Printf("  %-16s %dx%d: %d lamps a tile%s, glow %.0f%%%s\n",
                       tl.tex ? tl.tex->name : "?",
                       tl.W,
                       tl.H,
                       static_cast<int>(tl.regions.size()),
                       tl.regions.size() == 1 && tl.regions[0].band ? " (a band)" : "",
                       static_cast<double>(tl.glow) * 100.0,
                       markedShootable(tl) ? "" : " -- not shootable");
        }
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_shootlights", shootlights_f);
}

} // namespace qvr::shootlights

// SV_Impact: any missile meeting the static world (vr_api_progs.h).
extern "C" void VR_ShootlightsImpact(edict_t* e1, edict_t* e2)
{
    if (!e1 || !e2 || NUM_FOR_EDICT(e2) != 0 || NUM_FOR_EDICT(e1) == 0) // (e2 the world)
    {
        return;
    }
    const int move = static_cast<int>(e1->v.movetype);
    if (move != MOVETYPE_FLYMISSILE && move != MOVETYPE_FLY && move != MOVETYPE_BOUNCE && move != MOVETYPE_TOSS)
    {
        return;
    }
    const glm::vec3 v{e1->v.velocity[0], e1->v.velocity[1], e1->v.velocity[2]};
    if (glm::length(v) < 100.f || NUM_FOR_EDICT(e1) <= svs.maxclients) // (a moving missile, never a player)
    {
        return;
    }
    qvr::shootlights::projectile(glm::vec3{e1->v.origin[0], e1->v.origin[1], e1->v.origin[2]},
                                 v,
                                 static_cast<float>(qvr::vr_shootlights_missile.value));
}
