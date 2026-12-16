// vr_agoffgrip.cpp -- see vr_agoffgrip.hpp.

#include "vr_agoffgrip.hpp"
#include "vr_process.hpp"

#include "cvar_type.h"
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "vr_agpose.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace qvr
{
namespace
{

// vr_agrunt_offgrips: entries ended by ';', a weapon by its Weapon Offsets id (kept as written: one of a mod not
// loaded stays in the text):
//   w <kind> <weapon> <nth>                      the weapon's pick for that kind
//   p <code> <weapon> <nth>                      a pose's own (0: Auto for that pose)
//   k <code> <weapon> <nth> x y z rx ry rz       key `code`'s grip offset on hotspot `nth` (2..)
struct OffGripEntry
{
    char      type{'w'};
    int       at{0}; // the kind (w), the key's code (p, k)
    char      weapon[32]{};
    int       nth{0};
    glm::vec3 pos{0.f}, turn{0.f};
};

struct OffGripState
{
    za::Vector<OffGripEntry> entries;
    za::String               parsed;      // the cvar's text the entries were read from
    bool                     read{false}; // ... read at all (an empty text too)
    int                      studioKind{-1}, studioClass{-1}, studioSlot{-1}, studioCount{0};
    int                      studioFrame{-1}; // (the frame it was told: stale after a few, the studio closed)
};
mem::Process<OffGripState> offGripState; // seat-shared: the config's text and the one studio's subject

[[nodiscard]] const char* weaponId(int slot)
{
    const cvar_t* c = slot >= 0 && slot < weapons::numSlots ? weapons::cvar(slot, weapons::Key::ID) : nullptr;
    return c && c->string ? c->string : "";
}

void offGripParse()
{
    OffGripState& s    = offGripState;
    const char*   text = vr_agrunt_offgrips.string ? vr_agrunt_offgrips.string : "";
    if (s.read && ZA_STRCMP(text, s.parsed.cStr()) == 0)
    {
        return;
    }
    s.read   = true;
    s.parsed = za::String{text};
    s.entries.clear();
    const char* p = text;
    while (*p)
    {
        const char* end = p;
        while (*end && *end != ';')
        {
            end++;
        }
        // (its words: the type, the kind or code, the weapon, the hotspot, a key's six numbers)
        char word[10][32];
        int  got = 0;
        for (const char* w = p; w < end && got < 10;)
        {
            while (w < end && *w == ' ')
            {
                w++;
            }
            const char* e = w;
            while (e < end && *e != ' ')
            {
                e++;
            }
            if (e > w)
            {
                q_strlcpy(word[got++], w, za::min(sizeof(word[0]), static_cast<size_t>(e - w) + 1));
            }
            w = e;
        }
        OffGripEntry e;
        float        v[6] = {0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
        if (got >= 4)
        {
            e.type = word[0][0];
            e.at   = Q_atoi(word[1]);
            q_strlcpy(e.weapon, word[2], sizeof(e.weapon));
            e.nth = Q_atoi(word[3]);
            for (int i = 4; i < got; i++)
            {
                v[i - 4] = Q_atof(word[i]);
            }
        }
        const bool key = e.type == 'k';
        if ((e.type == 'w' || e.type == 'p' || key) && got >= (key ? 10 : 4))
        {
            e.pos  = glm::vec3{v[0], v[1], v[2]};
            e.turn = glm::vec3{v[3], v[4], v[5]};
            s.entries.pushBack(e);
        }
        p = *end ? end + 1 : end;
    }
}

void offGripWrite()
{
    OffGripState& s = offGripState;
    za::String    out;
    for (const OffGripEntry& e : s.entries)
    {
        if (e.type == 'k')
        {
            out += va("k %d %s %d %.2f %.2f %.2f %.1f %.1f %.1f;",
                      e.at,
                      e.weapon,
                      e.nth,
                      static_cast<double>(e.pos.x),
                      static_cast<double>(e.pos.y),
                      static_cast<double>(e.pos.z),
                      static_cast<double>(e.turn.x),
                      static_cast<double>(e.turn.y),
                      static_cast<double>(e.turn.z));
        }
        else
        {
            out += va("%c %d %s %d;", e.type, e.at, e.weapon, e.nth);
        }
    }
    s.parsed = out;
    Cvar_SetQuick(&vr_agrunt_offgrips, out.cStr());
}

// The entry of `type` at `at` for weapon `slot` (a key's: on hotspot `nth` too); null none.
[[nodiscard]] OffGripEntry* offGripFind(char type, int at, int slot, int nth)
{
    const char* id = weaponId(slot);
    if (!*id)
    {
        return nullptr;
    }
    offGripParse();
    for (OffGripEntry& e : offGripState.entries)
    {
        if (e.type == type && e.at == at && (type != 'k' || e.nth == nth) && ZA_STRCMP(e.weapon, id) == 0)
        {
            return &e;
        }
    }
    return nullptr;
}

// ... dropped (`drop`), or made / changed.
void offGripPut(char type, int at, int slot, int nth, bool drop, const glm::vec3& pos, const glm::vec3& turn)
{
    const char* id = weaponId(slot);
    if (!*id)
    {
        return;
    }
    OffGripState& s = offGripState;
    OffGripEntry* e = offGripFind(type, at, slot, nth);
    if (drop)
    {
        if (e)
        {
            s.entries.erase(s.entries.begin() + (e - s.entries.data()));
            offGripWrite();
        }
        return;
    }
    if (!e)
    {
        OffGripEntry n;
        n.type = type;
        n.at   = at;
        q_strlcpy(n.weapon, id, sizeof(n.weapon));
        s.entries.pushBack(n);
        e = &s.entries.back();
    }
    e->nth  = nth;
    e->pos  = pos;
    e->turn = turn;
    offGripWrite();
}

void offGrip_f()
{
    const int   argc = Cmd_Argc();
    const char* a    = argc > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(a, "set") && argc >= 5)
    {
        agoffgrip::setPick(Q_atoi(Cmd_Argv(2)), Q_atoi(Cmd_Argv(3)), Q_atoi(Cmd_Argv(4)));
    }
    else if (!ZA_STRCMP(a, "pose") && argc >= 5)
    {
        agoffgrip::setPosePick(Q_atoi(Cmd_Argv(2)), Q_atoi(Cmd_Argv(3)), Q_atoi(Cmd_Argv(4)));
    }
    else if (!ZA_STRCMP(a, "reset"))
    {
        Cvar_SetQuick(&vr_agrunt_offgrips, "");
    }
    else
    {
        za::String out;
        const int  n = agoffgrip::dumpText(out);
        Con_Printf("%s", out.cStr());
        Con_Printf("vr_agrunt_offgrip set <kind> <slot> <nth, 0 Auto> | pose <code> <slot> <nth, -1 none> | reset: %d entries\n",
                   n);
    }
}

} // namespace

namespace agoffgrip
{

int pick(int kind, int slot)
{
    const OffGripEntry* e = offGripFind('w', kind, slot, 0);
    return e ? e->nth : 0;
}

void setPick(int kind, int slot, int nth)
{
    if (kind < 0 || kind >= agpose::numKinds)
    {
        return;
    }
    offGripPut('w', kind, slot, nth, nth <= 0, glm::vec3{0.f}, glm::vec3{0.f});
}

int overrideCode(int code)
{
    const int pose   = agpose::poseOf(code);
    const int stance = pose == agpose::Run      ? static_cast<int>(agpose::Carry)
                       : pose == agpose::Carry  ? pose
                       : pose == agpose::Pickup ? pose
                       : pose == agpose::Cast   ? pose
                                                : static_cast<int>(agpose::Aim);
    return agpose::code(agpose::kindOf(code), agpose::classOf(code), stance, 0);
}

bool posePick(int code, int slot, int& nth)
{
    const OffGripEntry* e = code >= 0 ? offGripFind('p', overrideCode(code), slot, 0) : nullptr;
    nth                   = e ? e->nth : 0;
    return e != nullptr;
}

void setPosePick(int code, int slot, int nth)
{
    if (code >= 0)
    {
        offGripPut('p', overrideCode(code), slot, za::max(nth, 0), nth < 0, glm::vec3{0.f}, glm::vec3{0.f});
    }
}

int inEffect(int kind, int slot, int code, int count, bool* missing)
{
    if (missing)
    {
        *missing = false;
    }
    offGripParse();
    if (count < 2 || slot < 0 || offGripState.entries.empty())
    {
        return 1; // (one hotspot, or no pick anywhere: Auto, nothing looked up)
    }
    int nth = 0;
    if (!posePick(code, slot, nth))
    {
        nth = pick(kind, slot);
    }
    if (nth > count)
    {
        if (missing)
        {
            *missing = true;
        }
        return 1;
    }
    return nth <= 0 ? 1 : nth;
}

bool keyGrip(int code, int slot, int nth, glm::vec3& pos, glm::vec3& turn)
{
    const OffGripEntry* e = offGripFind('k', code, slot, nth);
    pos                   = e ? e->pos : glm::vec3{0.f};
    turn                  = e ? e->turn : glm::vec3{0.f};
    return e != nullptr;
}

void setKeyGrip(int code, int slot, int nth, const glm::vec3& pos, const glm::vec3& turn)
{
    const bool zero = za::abs(pos.x) + za::abs(pos.y) + za::abs(pos.z) < 0.005f &&
                      za::abs(turn.x) + za::abs(turn.y) + za::abs(turn.z) < 0.05f;
    glm::vec3  wasPos, wasTurn;
    const bool had = keyGrip(code, slot, nth, wasPos, wasTurn);
    if ((zero && !had) || (had && !zero && wasPos == pos && wasTurn == turn))
    {
        return;
    }
    offGripPut('k', code, slot, nth, zero, pos, turn);
}

void setStudio(int kind, int klass, int slot, int count)
{
    OffGripState& s = offGripState;
    s.studioKind    = kind;
    s.studioClass   = klass;
    s.studioSlot    = slot;
    s.studioCount   = count;
    s.studioFrame   = host_framecount;
}

bool studioAlt(int code, int& slot, int& nth)
{
    const OffGripState& s = offGripState;
    if (s.studioSlot < 0 || s.studioCount < 2 || code < 0 || host_framecount - s.studioFrame > 5 ||
        agpose::kindOf(code) != s.studioKind || agpose::classOf(code) != s.studioClass)
    {
        return false;
    }
    slot = s.studioSlot;
    nth  = inEffect(s.studioKind, s.studioSlot, code, s.studioCount, nullptr);
    return nth >= 2;
}

int dumpText(za::String& out)
{
    offGripParse();
    const OffGripState& s = offGripState;
    out += va("// vr_cvars.inc, vr_agrunt_offgrips' default (the off hand's two-handed hotspots; empty: Auto): \"%s\"\n",
              s.parsed.cStr());
    for (const OffGripEntry& e : s.entries)
    {
        if (e.type == 'w')
        {
            out += va("//   %s holds %s at its two-handed hotspot %d\n", agpose::kindName(e.at), e.weapon, e.nth);
        }
        else if (e.type == 'p')
        {
            out += va("//   pose %d (%s, %s): %s at its two-handed hotspot %d (0: Auto)\n",
                      e.at,
                      agpose::kindName(agpose::kindOf(e.at)),
                      agpose::classTitle(agpose::classOf(e.at)),
                      e.weapon,
                      e.nth);
        }
        else
        {
            out += va("//   key %d on %s's hotspot %d: grip offset %.2f %.2f %.2f turn %.1f %.1f %.1f\n",
                      e.at,
                      e.weapon,
                      e.nth,
                      static_cast<double>(e.pos.x),
                      static_cast<double>(e.pos.y),
                      static_cast<double>(e.pos.z),
                      static_cast<double>(e.turn.x),
                      static_cast<double>(e.turn.y),
                      static_cast<double>(e.turn.z));
        }
    }
    return static_cast<int>(s.entries.size());
}

void registerCommands()
{
    Cmd_AddCommand("vr_agrunt_offgrip", offGrip_f);
}

} // namespace agoffgrip
} // namespace qvr
