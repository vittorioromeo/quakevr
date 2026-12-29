// vr_shootlights_server.cpp -- shootlights on the server (vr_shootlights.hpp): the hits added up, the broken lamps in
// order sent to each client, saved and loaded.

#include "vr_shootlights.hpp"
#include "vr_shootlights_internal.hpp"

#include "q_types.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "host.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_proto.h"
#include "vr_geomod.hpp"
#include "vr_geomodtex.hpp"
#include "vr_lightfixtures.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_shared_world.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "vr_trace_server.hpp"
#include "tunables/vr_tunables_shootlights.hpp"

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
    // shootlights6: the brush models no shot meets (vr_shootlights_internal.hpp, "Loose lamps"), found once a host frame
    struct Loose
    {
        int   sub{0};
        Place place;
    };
    za::Vector<Loose> loose;
    int               looseFrame{-1};
};
seat::SharedWorld<Server, seat::Replication::Authoritative> serverState{"shootlights"};

// shootlights6: the brush models this server's map made static (PF_makestatic: their edicts are freed, the clients draw
// them), where each is. Kept through a saved game's load (its map is spawned first), as vr_geomod.cpp's.
struct Statics
{
    za::Vector<Server::Loose> models;
};
seat::SharedWorld<Statics, seat::Replication::Authoritative> staticsState{"shootlights statics"};

[[nodiscard]] za::Vector<Server::Loose>& statics()
{
    return staticsState.get().models;
}

// A saved game's broken lamps, read before its load, made after it.
struct Loaded
{
    int surface, region, ti, tj;
};
za::Vector<Loaded> loaded; // seat-shared: the save being loaded (read before the load's world reset, made after it)

// The server's world model and its model `mi` (shootlights2: its brush models' entities).
[[nodiscard]] qmodel_t* svWorld()
{
    return sv.worldmodel;
}

[[nodiscard]] qmodel_t* modelAt(int mi)
{
    return mi > 0 && mi < MAX_MODELS ? sv.models[mi] : nullptr;
}

[[nodiscard]] Server& srv()
{
    return serverState.get();
}

void breakLamp(int i);

[[nodiscard]] bool ensureServer()
{
    if (!sv.active || !svWorld())
    {
        return false;
    }
    if (!srv().world.current(svWorld()))
    {
        // (shootlights2: a texture's marks changed in the Texture Tweaks -- its lamps found again -- the broken ones
        // kept by their places; a new map: none)
        za::Vector<Loaded> kept;
        if (srv().world.model == svWorld() && !strcmp(srv().world.name, svWorld()->name))
        {
            for (const int i : srv().order)
            {
                const Lamp& l = srv().world.lamps[static_cast<za::SizeT>(i)];
                kept.pushBack(Loaded{l.surface, l.region, l.ti, l.tj});
            }
        }
        const za::U32 epoch = srv().epoch;
        srv()               = Server{};
        srv().epoch         = epoch + 1;
        buildWorld(srv().world, svWorld());
        srv().taken.assign(srv().world.lamps.size(), 0.f);
        srv().broken.assign(srv().world.lamps.size(), 0);
        for (const Loaded& k : kept)
        {
            const int i = srv().world.find(k.surface, k.region, k.ti, k.tj);
            if (i >= 0)
            {
                breakLamp(i);
            }
        }
    }
    return true;
}

[[nodiscard]] bool enabled()
{
    return vr_shootlights.value != 0.f;
}

// "No button should break" (shootlights6): a button's or a switch's own faces are never lamps, whatever their texture's
// mark (the same texture on a wall keeps its mark). func_button, func_axe_button, func_elvtr_button, ...
[[nodiscard]] bool isButton(const edict_t* ent)
{
    return ent && !ent->free && strstr(PR_GetString(ent->v.classname), "button") != nullptr;
}

// Brush model `sub`'s entity's place now (not found: none of the map's entities holds it, nor was it made static) and
// its entity (`owner`; null: static).
[[nodiscard]] Place subPlace(int sub, const edict_t** owner = nullptr)
{
    Place found;
    progs::forEachEdict(1,
                        [&](edict_t* ed)
    {
        const qmodel_t* m = modelAt(static_cast<int>(ed->v.modelindex));
        if (!found.found && m && m->name[0] == '*' && atoi(m->name + 1) == sub)
        {
            found = placeOf(ed->v.origin, ed->v.angles);
            if (owner)
            {
                *owner = ed;
            }
        }
    });
    for (za::SizeT i = 0; i < statics().size() && !found.found; i++)
    {
        if (statics()[i].sub == sub)
        {
            found = statics()[i].place;
        }
    }
    return found;
}

// The brush model `ent` draws (0: the world or none; -1 not a brush model's).
[[nodiscard]] int subOf(const edict_t* ent)
{
    if (!ent || NUM_FOR_EDICT(const_cast<edict_t*>(ent)) == 0)
    {
        return 0;
    }
    const qmodel_t* m = ent->free ? nullptr : modelAt(static_cast<int>(ent->v.modelindex));
    return m && m->name[0] == '*' ? atoi(m->name + 1) : -1;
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

// Whether a hit on lamp `i` counts: whole, its texture's lamps breakable.
[[nodiscard]] bool takesHits(int i)
{
    const Lamp& l = srv().world.lamps[static_cast<za::SizeT>(i)];
    return !srv().broken[static_cast<za::SizeT>(i)] &&
           markedShootable(srv().world.textures[static_cast<za::SizeT>(l.texture)]);
}

// The brush models no shot meets, now: the map's static ones and the entities of no substance (SOLID_NOT).
[[nodiscard]] const za::Vector<Server::Loose>& looseSubs()
{
    Server& s = srv();
    if (s.looseFrame == host_framecount || !s.world.hasSubLamps)
    {
        return s.loose;
    }
    s.looseFrame = host_framecount;
    s.loose      = statics();
    progs::forEachEdict(1,
                        [&](edict_t* ed)
    {
        if (static_cast<int>(ed->v.solid) == SOLID_NOT && ed->alpha != ENTALPHA_ZERO)
        {
            const int sub = subOf(ed);
            if (sub > 0 && !isButton(ed)) // (the name looked at only for a brush model's)
            {
                s.loose.pushBack(Server::Loose{sub, placeOf(ed->v.origin, ed->v.angles)});
            }
        }
    });
    return s.loose;
}

// The first whole loose lamp the line a -> b goes through, with nothing between it and b; -1 none.
[[nodiscard]] int looseHit(const glm::dvec3& a, const glm::dvec3& b, glm::dvec3& hit, glm::dvec3& normal)
{
    int        found = -1;
    double     best  = 2.0;
    const auto look  = [&](int sub, const Place& p)
    {
        const glm::dmat3 back = glm::transpose(p.turn);
        glm::dvec3       h{0.0};
        double           t = 2.0;
        const int i = looseAlong(srv().world, *svWorld(), sub, back * (a - p.origin), back * (b - p.origin), &takesHits, t, h);
        if (i >= 0 && t < best && (sub > 0 || uncarved(h)))
        {
            best   = t;
            found  = i;
            hit    = p.turn * h + p.origin;
            normal = p.turn * srv().world.lamps[static_cast<za::SizeT>(i)].normal;
        }
    };
    look(0, Place{});
    for (const Server::Loose& l : looseSubs())
    {
        look(l.sub, l.place);
    }
    if (found >= 0)
    {
        // (passing nothing: as the world it would go through the carved pieces and the shut doors, the world's own)
        const trace_t tr = worldtrace::serverLine(glm::vec3{hit + normal * 0.5}, glm::vec3{b}, nullptr);
        if (tr.startsolid || tr.fraction < 0.99f)
        {
            return -1;
        }
    }
    return found;
}

// How far back from `at` (the hit) against `d` the shot came, as far as its line is looked through for loose lamps: from
// a player's or a monster's own shot, all the way to them; else (a nail, a thrown thing) vr_shootlights_loose units.
[[nodiscard]] double cameFrom(const glm::vec3& at, const glm::vec3& d)
{
    const double   near = za::max(static_cast<double>(vr_shootlights_loose.value), 0.0);
    const edict_t* self = PROG_TO_EDICT(pr_global_struct->self);
    if (near <= 0.0 || NUM_FOR_EDICT(const_cast<edict_t*>(self)) == 0 || self->free ||
        !(static_cast<int>(self->v.flags) & (FL_CLIENT | FL_MONSTER)))
    {
        return near;
    }
    const glm::vec3 to    = at - glm::vec3{self->v.origin[0], self->v.origin[1], self->v.origin[2]};
    const float     along = glm::dot(to, d);
    // (a hand's or a gun's line passes beside their middle: by an arm's length and the eyes' height at most)
    return along > 0.f && glm::length(to - d * along) < 96.f ? static_cast<double>(along) : near;
}

void hitAlong(const glm::dvec3& a, const glm::dvec3& b, float damage, const edict_t* ent)
{
    const int sub = subOf(ent);
    if (!enabled() || damage <= 0.f || sub < 0 || isButton(ent) || !ensureServer())
    {
        return;
    }
    glm::dvec3 hit{0.0};
    int        i = -1;
    glm::dmat3 turn{1.0};
    if (sub == 0)
    {
        i = lampAlong(srv().world, *svWorld(), a, b, hit);
        if (i >= 0 && !uncarved(hit))
        {
            return;
        }
    }
    else
    {
        // (a brush model's: the line in its own places, the hit back in the world's)
        const Place      p    = placeOf(ent->v.origin, ent->v.angles);
        const glm::dmat3 back = glm::transpose(p.turn);
        i    = lampOnSub(srv().world, *svWorld(), sub, back * (a - p.origin), back * (b - p.origin), hit);
        hit  = p.turn * hit + p.origin;
        turn = p.turn;
    }
    if (i < 0 || srv().broken[static_cast<za::SizeT>(i)])
    {
        return;
    }
    const Lamp& l = srv().world.lamps[static_cast<za::SizeT>(i)];
    if (!markedShootable(srv().world.textures[static_cast<za::SizeT>(l.texture)]))
    {
        return;
    }
    srv().pending.pushBack(Pending{i, damage, glm::vec3{hit}, glm::vec3{turn * l.normal}});
}

// A hit at `at` along `d` (unit): the loose lamps it came through from `back` units before it, the nearest to where it
// came from; else the lamp at its end (`ahead`: how far on it is looked for).
void hitAt(const glm::vec3& at, const glm::vec3& d, double back, float ahead, float damage, const edict_t* ent)
{
    if (!enabled() || damage <= 0.f || !ensureServer())
    {
        return;
    }
    glm::dvec3       hit{0.0}, normal{0.0};
    const glm::dvec3 end{at - d * 0.25f}; // (short of the wall it met)
    const int        i = back > 0.0 ? looseHit(glm::dvec3{at} - glm::dvec3{d} * back, end, hit, normal) : -1;
    if (i >= 0)
    {
        srv().pending.pushBack(Pending{i, damage, glm::vec3{hit}, glm::vec3{normal}});
        return;
    }
    hitAlong(glm::dvec3{at - d * 4.f}, glm::dvec3{at + d * ahead}, damage, ent);
}

[[nodiscard]] glm::vec3 unit(const glm::vec3& dir)
{
    return glm::dot(dir, dir) > 1e-6f ? glm::normalize(dir) : glm::vec3{0.f, 0.f, -1.f};
}

void writeKey(sizebuf_t* sb, const Lamp& l)
{
    MSG_WriteLong(sb, l.surface); // (shootlights6: the rerelease's maps have more than 65535 surfaces)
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

void bullet(const glm::vec3& at, const glm::vec3& dir, float damage, const edict_s* ent)
{
    const glm::vec3 d = unit(dir);
    hitAt(at, d, cameFrom(at, d), 4.f, damage, ent);
}

bool melee(const glm::vec3& at, const glm::vec3& normal, float damage, const edict_s* ent)
{
    const auto before = srv().pending.size();
    bullet(at, -normal, damage * vr_shootlights_melee.value, ent);
    return srv().pending.size() > before;
}

void projectile(const glm::vec3& at, const glm::vec3& dir, float damage, const edict_s* ent)
{
    const glm::vec3 d = unit(dir);
    hitAt(at, d, cameFrom(at, d), 16.f, damage, ent);
}

void splash(const glm::vec3& origin, float damage, float radius)
{
    if (!enabled() || damage <= 0.f || !ensureServer() || srv().world.lamps.empty())
    {
        return;
    }
    const glm::dvec3 o{origin};
    const double     share = static_cast<double>(vr_shootlights_splash.value);
    // lightsroom: glass breaks near the blast only. Quake's falloff (damage - distance / 2) left 40 points and more at
    // the edge of a rocket's 160 units, twice a lamp's health: one rocket broke every lamp in sight in a room.
    const double       reach    = static_cast<double>(radius) * static_cast<double>(vr_shootlights_blast_reach.value);
    const za::SizeT    subCount = static_cast<za::SizeT>(za::max(srv().world.numSubmodels, 1));
    za::Vector<Place>  places(subCount);                        // (the brush models' places, asked once each)
    za::Vector<za::U8> asked(subCount, 0), passes(subCount, 0); // (passes: no shot meets it)
    for (za::SizeT i = 0; i < srv().world.lamps.size(); i++)
    {
        const Lamp& l  = srv().world.lamps[i];
        glm::dvec3  lo = l.lo, hi = l.hi, centre = l.centre, normal = l.normal;
        if (l.sub > 0 && static_cast<za::SizeT>(l.sub) < places.size())
        {
            if (!asked[static_cast<za::SizeT>(l.sub)])
            {
                asked[static_cast<za::SizeT>(l.sub)]  = 1;
                const edict_t* owner                  = nullptr;
                places[static_cast<za::SizeT>(l.sub)] = subPlace(l.sub, &owner);
                passes[static_cast<za::SizeT>(l.sub)] = !owner || static_cast<int>(owner->v.solid) == SOLID_NOT;
                if (isButton(owner))
                {
                    places[static_cast<za::SizeT>(l.sub)].found = false;
                }
            }
            const Place& p = places[static_cast<za::SizeT>(l.sub)];
            if (!p.found)
            {
                continue;
            }
            centre                = p.turn * l.centre + p.origin;
            normal                = p.turn * l.normal;
            const glm::dvec3 half = (l.hi - l.lo) * 0.5;
            lo                    = centre - glm::dvec3{glm::length(half)};
            hi                    = centre + glm::dvec3{glm::length(half)};
        }
        const double away = glm::length(glm::clamp(o, lo, hi) - o);
        if (srv().broken[i] || away > static_cast<double>(radius) || away >= reach)
        {
            continue;
        }
        // (all of it at the lamp, none at `reach`, from the lamp's nearest point: a long band by its end too; the blast
        // on its lit side, its line there clear)
        const double points = static_cast<double>(damage) * (1.0 - away / reach) * share;
        // (shootlights6: a loose lamp from behind too: the blast went off on the beam it hangs under)
        const bool   loose = l.sub > 0 && static_cast<za::SizeT>(l.sub) < passes.size()
                                 ? passes[static_cast<za::SizeT>(l.sub)] != 0
                                 : l.loose;
        const double front = glm::dot(o - centre, normal);
        if (points <= 0.0 || (front <= 0.0 && !loose) ||
            !markedShootable(srv().world.textures[static_cast<za::SizeT>(l.texture)]) || (l.sub == 0 && !uncarved(centre)))
        {
            continue;
        }
        const trace_t tr = worldtrace::serverLine(origin, glm::vec3{centre + normal * (front > 0.0 ? 1.0 : -1.0)}, nullptr);
        if (tr.fraction < 0.99f || tr.startsolid)
        {
            continue;
        }
        srv().pending.pushBack(
            Pending{static_cast<int>(i), static_cast<float>(points), glm::vec3{centre}, glm::vec3{normal}});
    }
}

void strike(const glm::vec3& at, const glm::vec3& dir, float damage, const edict_s* ent, float radius)
{
    const double near = za::max(static_cast<double>(vr_shootlights_loose.value), 0.0);
    hitAt(at, unit(dir), near, 4.f, damage, ent);
    const int sub = subOf(ent);
    if (!enabled() || damage <= 0.f || sub < 0 || radius <= 0.f || isButton(ent) || !ensureServer() ||
        srv().world.lamps.empty())
    {
        return;
    }
    const glm::dvec3 d = glm::dot(dir, dir) > 1e-6f ? glm::normalize(glm::dvec3{dir}) : glm::dvec3{0.0, 0.0, -1.0};
    const Place      p = sub > 0 ? placeOf(ent->v.origin, ent->v.angles) : Place{};
    // (in the model's own places: its lamps' boxes are)
    const glm::dmat3 back  = sub > 0 ? glm::transpose(p.turn) : glm::dmat3{1.0};
    const glm::dvec3 o     = sub > 0 ? back * (glm::dvec3{at} - p.origin) : glm::dvec3{at};
    const glm::dvec3 dd    = back * d;
    const double     reach = static_cast<double>(radius);
    for (za::SizeT i = 0; i < srv().world.lamps.size(); i++)
    {
        const Lamp& l = srv().world.lamps[i];
        if (l.sub != sub || glm::dot(l.normal, dd) > -0.5)
        {
            continue;
        }
        // (shootlights6: a loose lamp, where the blow went through its face on the way to what it met)
        const double     off  = glm::dot(o - l.centre, l.normal);
        const double     gone = l.loose && off < -4.0 ? off / glm::dot(l.normal, dd) : 0.0;
        const glm::dvec3 on   = o - dd * gone;
        if ((gone > 0.0 ? gone > near : za::abs(off) > 4.0) || glm::length(glm::clamp(on, l.lo, l.hi) - on) > reach ||
            !takesHits(static_cast<int>(i)) || (sub == 0 && !uncarved(l.centre)))
        {
            continue;
        }
        const bool queued = za::anyOf(srv().pending.begin(), srv().pending.end(), [&](const Pending& q) {
            return q.lamp == static_cast<int>(i);
        });
        if (!queued) // (the bullet's own lamp: hit once)
        {
            const glm::dvec3 c = sub > 0 ? p.turn * l.centre + p.origin : l.centre;
            const glm::dvec3 n = sub > 0 ? p.turn * l.normal : l.normal;
            srv().pending.pushBack(Pending{static_cast<int>(i), damage, glm::vec3{c}, glm::vec3{n}});
        }
    }
}

void serverFrame()
{
    if (!sv.active || !ensureServer()) // (each frame: a texture's marks changed, its lamps found again at once)
    {
        return;
    }
    if (!srv().pending.empty())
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
        while (s.sent < static_cast<int>(srv().order.size()) && c->message.cursize + 18 < c->message.maxsize - 64)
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
    if (!srv().world.current(svWorld()))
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
        if (i < 0)
        {
            continue;
        }
        const edict_t* owner = nullptr;
        const int      sub   = srv().world.lamps[static_cast<za::SizeT>(i)].sub;
        if (sub > 0)
        {
            (void)subPlace(sub, &owner);
        }
        if (!isButton(owner)) // (a button broken in an older save: whole again)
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
    const Lamp& l = srv().world.lamps[static_cast<za::SizeT>(i)];
    out.surface   = l.surface;
    out.region    = l.region;
    out.ti        = l.ti;
    out.tj        = l.tj;
    out.cluster   = l.cluster;
    out.sub       = l.sub;
    out.weight    = l.weight;
    out.centre    = l.centre;
    out.normal    = l.normal;
    if (l.sub > 0) // (a brush model's: where its entity has it now)
    {
        const Place p = subPlace(l.sub);
        out.centre    = p.turn * l.centre + p.origin;
        out.normal    = p.turn * l.normal;
    }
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

// vr_shootlights_lamps aim [x y z pitch yaw]: what the player's head and main hand point at, or that view (2048 units;
// shootlights6: a save's own view): the entity, the surface's texture,
// its lamps, the lamp there and whether a shot breaks it (shootlights2: his saves' lamps that would not break).
void aim()
{
    const progs::ServerVm vm; // (the server's traces)
    edict_t*              player = progs::placementPlayer(Cmd_LocalSeat());
    if (!player)
    {
        Con_Printf("vr_shootlights_lamps aim: no player\n");
        return;
    }
    const progs::FieldOffsets& f = progs::fields();
    // (the light textures' surfaces near the player: the world's and the brush models', their lamps)
    const glm::dvec3 me{player->v.origin[0], player->v.origin[1], player->v.origin[2]};
    const qmodel_t*  w = svWorld();
    for (int i = 0; i < w->numsurfaces; i++)
    {
        const msurface_t& s   = w->surfaces[i];
        const texture_t*  tex = s.texinfo && s.texinfo->texnum >= 0 && s.texinfo->texnum < w->numtextures
                                    ? w->textures[s.texinfo->texnum]
                                    : nullptr;
        if (!tex || !lightfixtures::lightTexture(tex->name))
        {
            continue;
        }
        glm::dvec3 lo{s.mins[0], s.mins[1], s.mins[2]}, hi{s.maxs[0], s.maxs[1], s.maxs[2]};
        int        sub = 0;
        for (int k = 1; k < w->numsubmodels; k++)
        {
            const dmodel_t& d = w->submodels[k];
            if (i >= d.firstface && i < d.firstface + d.numfaces)
            {
                sub = k;
                break;
            }
        }
        if (sub > 0)
        {
            const Place p = subPlace(sub);
            if (!p.found)
            {
                continue;
            }
            const glm::dvec3 mid = p.turn * ((lo + hi) * 0.5) + p.origin;
            const glm::dvec3 ext = (hi - lo) * 0.5;
            const glm::dvec3
                wExt{za::abs(p.turn[0][0]) * ext.x + za::abs(p.turn[1][0]) * ext.y + za::abs(p.turn[2][0]) * ext.z,
                     za::abs(p.turn[0][1]) * ext.x + za::abs(p.turn[1][1]) * ext.y + za::abs(p.turn[2][1]) * ext.z,
                     za::abs(p.turn[0][2]) * ext.x + za::abs(p.turn[1][2]) * ext.y + za::abs(p.turn[2][2]) * ext.z};
            lo = mid - wExt;
            hi = mid + wExt;
        }
        if (glm::length(glm::clamp(me, lo, hi) - me) > 320.0)
        {
            continue;
        }
        const int lamps = srv().world.first[static_cast<za::SizeT>(i) + 1] - srv().world.first[static_cast<za::SizeT>(i)];
        Con_Printf("vr_shootlights_lamps near: surface %d \"%s\" model %d at %.0f %.0f %.0f: %d lamps\n",
                   i,
                   tex->name,
                   sub,
                   (lo.x + hi.x) * 0.5,
                   (lo.y + hi.y) * 0.5,
                   (lo.z + hi.z) * 0.5,
                   lamps);
    }
    const bool given = Cmd_Argc() >= 7;
    for (int k = 0; k < (given ? 1 : 2); k++)
    {
        glm::vec3 from{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.view_ofs[2]};
        vec3_t    ang{player->v.v_angle[0], player->v.v_angle[1], player->v.v_angle[2]};
        if (given)
        {
            const auto arg = [](int i) { return static_cast<float>(atof(Cmd_Argv(i))); };
            from           = glm::vec3{arg(2), arg(3), arg(4)};
            ang[0]         = arg(5);
            ang[1]         = arg(6);
            ang[2]         = 0.f;
        }
        if (k == 1)
        {
            if (f.handpos < 0 || f.handrot < 0)
            {
                continue;
            }
            from                = progs::fieldVec(player, f.handpos);
            const glm::vec3 rot = progs::fieldVec(player, f.handrot);
            ang[0]              = rot.x;
            ang[1]              = rot.y;
            ang[2]              = rot.z;
        }
        vec3_t fwd, right, up;
        AngleVectors(ang, fwd, right, up);
        const glm::vec3 to = from + glm::vec3{fwd[0], fwd[1], fwd[2]} * 2048.f;
        const trace_t   tr = worldtrace::serverLine(from, to, player, MOVE_NOMONSTERS);
        const glm::vec3 end{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        const edict_t*  hitEnt = tr.ent ? tr.ent : EDICT_NUM(0);
        const int       sub    = subOf(hitEnt);
        glm::dvec3      through{0.0}, facing{0.0};
        const int loose = looseHit(glm::dvec3{from}, glm::dvec3{end - glm::normalize(to - from) * 0.25f}, through, facing);
        if (loose >= 0)
        {
            const Lamp&     l  = srv().world.lamps[static_cast<za::SizeT>(loose)];
            const TexLamps& tl = srv().world.textures[static_cast<za::SizeT>(l.texture)];
            Con_Printf("vr_shootlights_lamps aim %s: through loose lamp %d (surface %d \"%s\", model %d) at %.0f %.0f %.0f\n",
                       k ? "hand" : "head",
                       loose,
                       l.surface,
                       tl.tex ? tl.tex->name : "-",
                       l.sub,
                       through.x,
                       through.y,
                       through.z);
        }
        if (isButton(hitEnt))
        {
            Con_Printf("vr_shootlights_lamps aim %s: a button: never broken\n", k ? "hand" : "head");
        }
        const glm::vec3 d = glm::normalize(to - from);
        glm::dvec3      a{end - d * 4.f}, b{end + d * 4.f}, hit{0.0};
        if (sub > 0)
        {
            const Place      p    = placeOf(hitEnt->v.origin, hitEnt->v.angles);
            const glm::dmat3 back = glm::transpose(p.turn);
            a                     = back * (a - p.origin);
            b                     = back * (b - p.origin);
        }
        const int         item = sub < 0 ? -1 : surfaceOn(srv().world, *svWorld(), sub, a, b, hit, false);
        const int         lamp = item < 0 ? -1
                                          : (sub == 0 ? lampAlong(srv().world, *svWorld(), a, b, hit)
                                                      : lampOnSub(srv().world, *svWorld(), sub, a, b, hit));
        const msurface_t* s    = item >= 0 ? &svWorld()->surfaces[item] : nullptr;
        const TexLamps*   tl   = s && s->texinfo && s->texinfo->texnum >= 0 &&
                                         s->texinfo->texnum < static_cast<int>(srv().world.textures.size())
                                     ? &srv().world.textures[static_cast<za::SizeT>(s->texinfo->texnum)]
                                     : nullptr;
        Con_Printf(
            "vr_shootlights_lamps aim %s: at %.0f %.0f %.0f, entity %d (%s, model %d), surface %d \"%s\": %d lamps a tile "
            "(cut %d, grow %d), lamp %d%s%s\n",
            k ? "hand" : "head",
            static_cast<double>(end.x),
            static_cast<double>(end.y),
            static_cast<double>(end.z),
            NUM_FOR_EDICT(const_cast<edict_t*>(hitEnt)),
            PR_GetString(hitEnt->v.classname),
            sub,
            item,
            tl && tl->tex ? tl->tex->name : "-",
            tl ? static_cast<int>(tl->regions.size()) : 0,
            tl ? tl->cut : 0,
            tl ? tl->grow : 0,
            lamp,
            tl && markedShootable(*tl) ? "" : " (not shootable)",
            lamp >= 0 && srv().broken[static_cast<za::SizeT>(lamp)] ? " broken" : "");
        // (what else the line passes: an entity no shot meets -- a light's model, a wall of no substance)
        progs::forEachEdict(1,
                            [&](edict_t* ed)
        {
            const qmodel_t* m = modelAt(static_cast<int>(ed->v.modelindex));
            if (!m || ed == player)
            {
                return;
            }
            const glm::vec3 lo{ed->v.absmin[0], ed->v.absmin[1], ed->v.absmin[2]};
            const glm::vec3 hi{ed->v.absmax[0], ed->v.absmax[1], ed->v.absmax[2]};
            for (float at = 0.f; at < glm::length(end - from) + 8.f; at += 1.f)
            {
                const glm::vec3 p = from + d * at;
                if (glm::all(glm::greaterThan(p, lo)) && glm::all(glm::lessThan(p, hi)))
                {
                    Con_Printf("vr_shootlights_lamps aim: passes entity %d (%s, %s, solid %d) at %.0f\n",
                               NUM_FOR_EDICT(ed),
                               PR_GetString(ed->v.classname),
                               m->name,
                               static_cast<int>(ed->v.solid),
                               static_cast<double>(at));
                    break;
                }
            }
        });
    }
}

// vr_shootlights_lamps [mend|aim]: the map's lamps and the broken ones; mend: all whole again; aim: what you point at.
void shootlights_f()
{
    if (!ensureServer())
    {
        Con_Printf("vr_shootlights_lamps: no server\n");
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "aim"))
    {
        aim();
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "mend"))
    {
        const za::U32 epoch = srv().epoch;
        srv().order.clear();
        srv().broken.assign(srv().world.lamps.size(), 0);
        srv().taken.assign(srv().world.lamps.size(), 0.f);
        srv().epoch = epoch + 1;
        Con_Printf("vr_shootlights_lamps: every lamp whole again\n");
        return;
    }
    int textures = 0, on = 0;
    for (const TexLamps& tl : srv().world.textures)
    {
        textures += tl.regions.empty() ? 0 : 1;
        on += markedShootable(tl) ? 1 : 0;
    }
    Con_Printf("vr_shootlights_lamps: %d lamps on %d glowing textures (%d shootable), %d broken%s\n",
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
    Cmd_AddCommand("vr_shootlights_lamps", shootlights_f); // (vr_shootlights: the switch, a cvar)
}

} // namespace qvr::shootlights

// SV_Impact: any missile meeting the static world (vr_api_progs.h).
extern "C" void VR_ShootlightsImpact(edict_t* e1, edict_t* e2)
{
    if (!e1 || !e2 || NUM_FOR_EDICT(e1) == 0 ||
        static_cast<int>(e2->v.solid) != SOLID_BSP) // (e2 the world or a brush model's entity)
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
    using namespace qvr::shootlights;
    hitAt(glm::vec3{e1->v.origin[0], e1->v.origin[1], e1->v.origin[2]}, // (no one's shot: `self` is not the missile's)
          unit(v),
          static_cast<double>(qvr::vr_shootlights_loose.value),
          16.f,
          static_cast<float>(qvr::vr_shootlights_missile.value),
          e2);
}

// PF_makestatic, before the edict is freed (vr_api_progs.h): a brush model the clients draw and no shot meets.
extern "C" void VR_ShootlightsNoteStatic(const edict_t* ent)
{
    using namespace qvr::shootlights;
    const int sub = subOf(ent);
    if (sub > 0 && !isButton(ent))
    {
        statics().pushBack(Server::Loose{sub, placeOf(ent->v.origin, ent->v.angles)});
    }
}
