// vr_carvesupport_test.cpp -- a torch whose wall and a flame whose pedestal a carve takes, self-test
// (vr_carvesupport.hpp; Misc/quakevr/carvesupport_test.sh). vr_carvesupport_test <phase>, on vrstart, each ending on
// "carvesupport_<phase>: N passed, M failed":
//   find   -- a wall torch still on its wall with its mount, a standing flame (a static entity) with its support.
//   torch  -- the torch's wall bored at the mount (the drill's round
//             hole); then (again each frame) until the torch is off its wall, fallen and its light out: the item gone,
//             the torch a taken one (still lit), lower than it hung, the map light at it switched off.
//   flame  -- a standing flame (a static entity, its crackle, its fire spot); what it stands on bored away; then
//             (again each frame) until it is out: the item gone, its static entity drawn no more, no static sound
//             left there, its map light off, one fire spot fewer.
//   loaded -- after a save and its load: both as they were left (the torch off its wall, not there again; the flame
//             out, silent, unlit, the fire spots as saved).
//   view torch|flame -- the player looking at it (screenshots: before, after).

#include "q_types.h"
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "bspfile.h"
#include "protocol.h"
#include "progs.h"
#include "server.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "console.h"
#include "host.h"
#include "world.h"

#include "vr_blastcarve.hpp"
#include "vr_brushlight.hpp"
#include "vr_carvesupport.hpp"
#include "vr_edictindex.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"

namespace qvr::carvesupport
{
namespace
{

constexpr const char* torchClass = "light_torch_small_walltorch";

struct Case
{
    int       torch{-1}, flame{-1}; // the items
    int       torchEdict{0};
    glm::vec3 torchHome{0.f};
    int       spots{0}; // the fire spots before the flame went out
    bool      sounded{false};
    bool      bored{false}, boreOk{false};
    int       tries{0};
};
Case kase; // seat-shared: the self-test's (kept across the save's load)

[[nodiscard]] float field(edict_t* e, const char* name)
{
    const eval_t* v = GetEdictFieldValueByName(e, name);
    return v ? v->_float : 0.f;
}

// The wall torch edict at `at` (0: none), mounted or not.
[[nodiscard]] int torchAt(const glm::vec3& at)
{
    for (int n = edictindex::nextClassname(0, torchClass); n; n = edictindex::nextClassname(n, torchClass))
    {
        const edict_t* e = EDICT_NUM(n);
        if (glm::distance(glm::vec3{e->v.origin[0], e->v.origin[1], e->v.origin[2]}, at) < 1.f)
        {
            return n;
        }
    }
    return 0;
}

// Seat 0's static entity at `at` (null: none).
[[nodiscard]] const entity_t* staticAt(const glm::vec3& at)
{
    for (int i = 0; i < cl.num_statics; i++)
    {
        const entity_t& e = cl_static_entities[i];
        if (e.model && glm::distance(glm::vec3{e.origin[0], e.origin[1], e.origin[2]}, at) < 1.f)
        {
            return &e;
        }
    }
    return nullptr;
}

// The static sounds at `at` that can be heard.
[[nodiscard]] int soundsAt(const glm::vec3& at)
{
    S_MixJoin();
    int n = 0;
    for (int c = MAX_DYNAMIC_CHANNELS + NUM_AMBIENTS; c < total_channels; c++)
    {
        const channel_t& ch = snd_channels[c];
        n += ch.sfx && ch.master_vol > 0 && glm::distance(glm::vec3{ch.origin[0], ch.origin[1], ch.origin[2]}, at) < 1.f
                 ? 1
                 : 0;
    }
    return n;
}

// Whether the map light at `at` is switched off (false: lit, or no light there).
[[nodiscard]] bool lightOutAt(const glm::vec3& at)
{
    for (int j = 0; j < brushlight::lightCount(); j++)
    {
        brushlight::LightView l;
        if (brushlight::lightView(j, l) && !l.generated && glm::distance(glm::vec3{l.origin}, at) < 1.f)
        {
            return l.off;
        }
    }
    return false;
}

[[nodiscard]] int fireSpots()
{
    const float* n = progs::bindings().fireSpots;
    return n ? static_cast<int>(*n) : -1;
}

// The round hole of `radius` bored into item `v`'s support at its mount.
[[nodiscard]] bool bore(const ItemView& v, const double radius)
{
    const blastcarve::Outcome o = blastcarve::bore(glm::dvec3{v.point - v.into}, glm::dvec3{-v.into}, radius);
    blastcarve::flush();
    Con_Printf("carvesupport: bored %.0f units at %.0f %.0f %.0f: %s\n",
               radius,
               v.point.x - v.into.x,
               v.point.y - v.into.y,
               v.point.z - v.into.z,
               blastcarve::outcomeName(o));
    return o == blastcarve::Outcome::Queued;
}

// The player put where the item is seen (setpos: flat-screen play's view follows it): off its wall, or, for a flame,
// the way round it with the most room; a little above it, looking at it.
void lookAt(const ItemView& v)
{
    edict_t*        player = progs::localPlayer();
    const glm::vec3 eye    = v.origin + glm::vec3{0.f, 0.f, 20.f};
    glm::vec3       cam    = eye;
    float           most   = 0.f;
    for (int k = 0; k < 8 && player; k++)
    {
        const float     a    = glm::radians(45.f * static_cast<float>(k));
        const glm::vec3 back = v.wall ? -v.into : glm::vec3{glm::cos(a), glm::sin(a), 0.f};
        vec3_t          from{eye.x, eye.y, eye.z}, to{eye.x + back.x * 96.f, eye.y + back.y * 96.f, eye.z};
        vec3_t          none{0.f, 0.f, 0.f};
        const trace_t   tr   = SV_Move(from, none, none, to, MOVE_NOMONSTERS, player);
        const float     room = tr.fraction * 96.f;
        if (room > most)
        {
            most = room;
            cam  = eye + back * glm::min(room - 16.f, 44.f); // (near: the map hangs other torches round it)
        }
    }
    const glm::vec3 to = v.origin - cam;
    Cbuf_InsertText(va("setpos %.1f %.1f %.1f %.1f %.1f 0\n",
                       cam.x,
                       cam.y,
                       cam.z - 22.f,
                       -glm::degrees(glm::atan(to.z, glm::length(glm::vec2{to.x, to.y}))),
                       glm::degrees(glm::atan(to.y, to.x))));
}

// Again next frame (false) until `done`; true: done, or out of tries.
[[nodiscard]] bool again(const bool done, const char* phase)
{
    if (!done && ++kase.tries < 400)
    {
        Cbuf_InsertText(va("wait\nvr_carvesupport_test %s\n", phase));
        return false;
    }
    kase.tries = 0;
    return true;
}

QVR_DEBUG_CMD void test_f()
{
    if (Cmd_Argc() < 2 || !sv.active)
    {
        Con_Printf("vr_carvesupport_test <torch|flame|loaded|view torch|view flame> (on vrstart, in a local game)\n");
        return;
    }
    const progs::ServerVm vm;
    const char*           phase = Cmd_Argv(1);
    const char*           name  = va("carvesupport_%s", phase);
    testkit::Tally        t;
    ItemView              v;
    if (!strcmp(phase, "view"))
    {
        if (view(Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "flame") ? kase.flame : kase.torch, v))
        {
            lookAt(v);
        }
        return;
    }
    if (!strcmp(phase, "find"))
    {
        kase = Case{};
        for (int i = 0; i < count(); i++)
        {
            if (!view(i, v) || v.points == 0 || v.gone)
            {
                continue;
            }
            const int e = v.wall ? torchAt(v.origin) : 0;
            if (kase.torch < 0 && e && field(EDICT_NUM(e), "vr_mount") != 0.f)
            {
                kase.torch      = i;
                kase.torchEdict = e;
                kase.torchHome  = v.origin;
            }
            if (kase.flame < 0 && !v.wall && staticAt(v.origin))
            {
                kase.flame = i;
            }
        }
        kase.spots   = fireSpots();
        kase.sounded = view(kase.flame, v) && soundsAt(v.origin) > 0;
        Con_Printf("carvesupport: find -- %d items; torch item %d (edict %d), flame item %d (%s), %d fire spots\n",
                   count(),
                   kase.torch,
                   kase.torchEdict,
                   kase.flame,
                   kase.sounded ? "crackling" : "no sound",
                   kase.spots);
        t.check(kase.torch >= 0, name, "a wall torch on its wall, with a mount");
        t.check(kase.flame >= 0, name, "a standing flame, a static entity, with a support");
        t.check(kase.spots > 0, name, "the map has fire spots");
    }
    else if (!strcmp(phase, "torch"))
    {
        if (!view(kase.torch, v))
        {
            t.check(false, name, "find found a torch");
            t.verdict(name);
            return;
        }
        if (!kase.bored)
        {
            kase.bored  = true;
            kase.boreOk = bore(v, 12.0);
        }
        edict_t*   e    = EDICT_NUM(kase.torchEdict);
        const bool off  = field(e, "vr_mount") == 0.f && field(e, "wt_state") == 1.f;
        const bool fell = e->v.origin[2] < kase.torchHome.z - 8.f;
        if (!again(v.gone && off && fell && lightOutAt(v.origin), "torch"))
        {
            return;
        }
        kase.bored = false;
        Con_Printf("carvesupport: torch -- %s, mount %g, state %g, fire %g, at %.0f %.0f %.0f (hung at %.0f %.0f %.0f)\n",
                   v.gone ? "gone" : "held",
                   field(e, "vr_mount"),
                   field(e, "wt_state"),
                   field(e, "wt_fire"),
                   e->v.origin[0],
                   e->v.origin[1],
                   e->v.origin[2],
                   kase.torchHome.x,
                   kase.torchHome.y,
                   kase.torchHome.z);
        t.check(kase.boreOk, name, "the wall bored at its mount");
        t.check(v.gone, name, "its mount gone");
        t.check(off, name, "the torch off its wall, a taken one");
        t.check(field(e, "wt_fire") > 0.f, name, "still lit");
        t.check(fell, name, "it fell");
        t.check(lightOutAt(v.origin), name, "the map light at its mount out");
    }
    else if (!strcmp(phase, "flame"))
    {
        if (!view(kase.flame, v))
        {
            t.check(false, name, "find found a flame");
            t.verdict(name);
            return;
        }
        if (!kase.bored)
        {
            kase.bored  = true;
            kase.boreOk = bore(v, 20.0);
        }
        const entity_t* s      = staticAt(v.origin);
        const bool      hidden = s && s->alpha == ENTALPHA_ZERO;
        if (!again(v.gone && hidden && lightOutAt(v.origin) && burningSpots() == kase.spots - 1, "flame"))
        {
            return;
        }
        kase.bored = false;
        Con_Printf("carvesupport: flame -- %s, %s, %d sounds there, %d fire spots burning (of %d)\n",
                   v.gone ? "gone" : "held",
                   hidden ? "not drawn" : "drawn",
                   soundsAt(v.origin),
                   burningSpots(),
                   kase.spots);
        t.check(kase.boreOk, name, "what it stands on bored away");
        t.check(v.gone, name, "its support gone");
        t.check(hidden, name, "its flame drawn no more");
        t.check(!kase.sounded || soundsAt(v.origin) == 0, name, "its crackle silenced");
        t.check(lightOutAt(v.origin), name, "its map light out");
        t.check(burningSpots() == kase.spots - 1, name, "one fire spot fewer");
    }
    else if (!strcmp(phase, "loaded"))
    {
        ItemView        f;
        const bool      have   = view(kase.torch, v) && view(kase.flame, f);
        const entity_t* s      = have ? staticAt(f.origin) : nullptr;
        const bool      hidden = s && s->alpha == ENTALPHA_ZERO;
        if (!again(have && v.gone && f.gone && hidden && lightOutAt(v.origin) && lightOutAt(f.origin) && burningSpots() >= 0,
                   "loaded"))
        {
            return;
        }
        const int at = have ? torchAt(v.origin) : 0;
        Con_Printf("carvesupport: loaded -- torch %s (edict at its mount: %d), flame %s, %s, %d sounds, %d fire spots burning\n",
                   have && v.gone ? "gone" : "held",
                   at,
                   have && f.gone ? "gone" : "held",
                   hidden ? "not drawn" : "drawn",
                   have ? soundsAt(f.origin) : -1,
                   burningSpots());
        t.check(have && v.gone && f.gone, name, "both supports gone again");
        t.check(at == 0, name, "no torch on the carved wall again");
        t.check(field(EDICT_NUM(kase.torchEdict), "wt_state") == 1.f, name, "the fallen torch a taken one still");
        t.check(hidden, name, "the flame drawn no more");
        t.check(have && (!kase.sounded || soundsAt(f.origin) == 0), name, "its crackle silenced");
        t.check(have && lightOutAt(v.origin) && lightOutAt(f.origin), name, "both map lights out");
        t.check(burningSpots() == kase.spots - 1, name, "the fire spots as saved");
    }
    else
    {
        Con_Printf("vr_carvesupport_test: no phase %s\n", phase);
        return;
    }
    t.verdict(name);
}

} // namespace

void registerTestCommands()
{
    Cmd_AddCommand("vr_carvesupport_test", test_f);
}

} // namespace qvr::carvesupport
