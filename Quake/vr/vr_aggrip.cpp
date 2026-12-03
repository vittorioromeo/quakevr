// vr_aggrip.cpp -- armed monsters' grip offsets (vr_aggrip.hpp).

#include "vr_aggrip.hpp"
#include "cvar_type.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "vr_rigpose.hpp"
#include "vr_agarms.hpp"
#include "vr_agpose.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "vr_weapons.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/String/String.hpp"


#include <stdio.h>
#include <stdlib.h>

using namespace qvr;

namespace
{

// The shipped grip offsets (vr_agrunt_grip_dump prints rows to paste here): each kind's hands' grip frames for every
// weapon (the weapon's entity frame is the hand's, as your controller's is: its Weapon Offsets draw it off that), on
// top of each hand's rest grip frame (its middle, turned as the rest pose's gun). The Grip Editor's "All Weapons"
// entries; a weapon's own (vr_agrunt_grips' rows) go on top of these.
struct GlobalRow
{
    int   kind;
    int   hand;
    float x, y, z, pitch, yaw, roll;
};
constexpr GlobalRow globalDefaults[] = {
    // (Vittorio's, set in the Pose Studio: proposed_defaults/agrunt_grips_2026-10-24_13-33-26.txt; the grunt's Main and
    // the enforcer's Off from his vr_agrunt_grips of 14:24, Misc/quakevr/pose_defaults.py; the grunt's Main and Second
    // and the enforcer's Second from his vr_agrunt_grips of 2026-10-25 17:50, approved 2026-10-25)
    {0, aggrip::Main, -1.13f, 0.16f, 2.71f, -19.0f, -87.8f, -5.2f},
    {0, aggrip::Off, 3.56f, -0.32f, -0.81f, 10.0f, -78.5f, -81.2f}, // (the left hand's rest hold is under a barrel: a pistol grip turned into it)
    {0, aggrip::Second, -3.21f, -0.55f, -0.56f, -35.4f, 27.2f, -24.5f},
    {1, aggrip::Main, 1.96f, -0.45f, 3.23f, 15.0f, -56.8f, -2.7f},
    {1, aggrip::Off, 0.89f, -0.53f, -2.72f, -11.5f, -87.1f, -153.0f},
    {1, aggrip::Second, 12.09f, 9.17f, -0.14f, -39.5f, 9.1f, 33.2f},
    // (the armed knight (agent/knightpose): his hands' grip frames are turned as his rest pose's sword, so with no Second
    // row his off hand on a gun's second grip was turned 166 degrees off his forearm, never taken (vr_agarms_wrist): the
    // turn that leaves his wrist straight on the shotgun's fore-end in Aim (5 degrees; the grunt's tuned one 32))
    {2, aggrip::Second, 0.f, 0.f, 0.f, -54.5f, 176.5f, 74.0f},
    // (the armed death knight (agent/dknight): the same, read off his own rig: with no row his wrist bent 93 degrees on
    // the shotgun's fore-end in Aim; this turn (a search over the three angles, vr_agrunt_ik_debug 4) leaves it 1-3)
    {3, aggrip::Second, -3.40f, -2.15f, -1.60f, 95.6f, 4.8f, -27.0f},
    // (Vittorio's of 2026-10-31, set in the Rig Studio: the knight's Main and Off, the death knight's Main)
    {2, aggrip::Main, -1.88f, 1.29f, 0.72f, -10.5f, 76.4f, -65.3f},
    {2, aggrip::Off, 3.05f, 1.10f, -0.15f, 31.0f, 113.5f, 119.7f},
    {3, aggrip::Main, 2.60f, 1.00f, 1.95f, 12.0f, -56.0f, -38.0f},
    {3, aggrip::Off, -2.57f, 0.34f, -1.72f, 14.3f, -125.6f, 134.3f},
    {4, aggrip::Main, -0.30f, 2.45f, -2.25f, 77.0f, -7.8f, -114.2f},
    {4, aggrip::Off, 0.50f, -0.15f, 2.75f, 0.0f, -32.8f, 0.0f},
    {4, aggrip::Second, -2.40f, -2.40f, -1.20f, 0.0f, 0.0f, 0.0f},
    // (AD's crossbow knight: his own since unsharead (2026-12-03), the death guard's as they were, shared until then)
    {5, aggrip::Main, -0.30f, 2.45f, -2.25f, 77.0f, -7.8f, -114.2f},
    {5, aggrip::Off, 0.50f, -0.15f, 2.75f, 0.0f, -32.8f, 0.0f},
    {5, aggrip::Second, -2.40f, -2.40f, -1.20f, -2.2f, -0.5f, -40.2f},
};

// A kind with no Main or Off row of its own above ships the hand's row of the kind it ships its poses from
// (agpose::shippedKind: the knights the grunt's), fitted to its hand: turned by its fit below (the weapon kept where it
// is on the hand, not on the rest weapon: the knights' grip frames are turned as their rest swords, the grunt's as its
// rifle). Each fit is vr_agrunt_grip_fit's (the turn from the grunt's hand at rest to this kind's: each hand's frame from
// its wrist to its middle and its elbow's hinge; rows to paste here). The Grip Editor's entries go on top as for any kind.
struct FitRow
{
    int   kind;
    int   hand;
    float pitch, yaw, roll;
};
constexpr FitRow gripFits[] = {
    {2, aggrip::Main, -10.4f, 106.5f, 66.0f},
    {2, aggrip::Off, -27.8f, 89.6f, 127.3f},
    {3, aggrip::Main, 32.1f, -80.3f, -92.9f},
    {3, aggrip::Off, 38.8f, 163.8f, 160.4f},
};

// A weapon's own shipped grips (its weapon id: Weapon Offsets' ID), on top of its kind's "All Weapons" one; the Grip
// Editor's entries of that weapon replace them (vr_agrunt_grip_dump prints rows to paste here).
struct Row
{
    int         kind;
    const char* weapon;
    int         hand;
    float       x, y, z, pitch, yaw, roll;
};
constexpr Row defaults[] = {
    {0, "progs/w_dcrossbow.mdl#gun", aggrip::Second, 5.25f, 0.00f, -5.35f, 0.0f, 0.0f, 0.0f},
    {1, "progs/v_chainsaw.mdl", aggrip::Second, -11.70f, -1.20f, 11.40f, -6.0f, -57.2f, -3.2f},
    // (Vittorio's of 2026-10-31: the knight's sword's second grip, his laser cannon's)
    {2, "progs/sword.mdl#melee", aggrip::Second, -8.50f, -5.45f, -3.65f, 0.0f, 0.0f, 0.0f},
    {2, "progs/v_laserg.mdl", aggrip::Main, -0.40f, 0.50f, 0.00f, -22.8f, 29.5f, 0.0f},
};

struct Override
{
    int            kind{0};
    int            slot{-1};
    int            hand{0};
    aggrip::Offset o;
};

constexpr int maxOverrides = 128;
constexpr int textSize     = 8192;

struct Key
{
    int                kind{-1};
    int                slot{-1};
    int                hand{-1};
    [[nodiscard]] bool operator==(const Key& k) const
    {
        return kind == k.kind && slot == k.slot && hand == k.hand;
    }
};

struct AggripState
{
    Override over[maxOverrides];
    int      numOver{0};
    char     parsed[textSize]{}; // the vr_agrunt_grips text parsed into `over`
    bool     everParsed{false};
    // the editor
    Key   loaded;
    float sliders[6]{};
    int   subjectFrame{-1};
    float subjectDist{1e30f};
    int   subjectKind{-1}, subjectSlot{-1}, subjectSlotL{-1};
    Key   subject;     // the last frame's
    char  line[256]{}; // subjectLine's
    // the Pose Studio's entry being dragged (setPreview)
    Key            preview;
    aggrip::Offset previewOffset;
};
AggripState aggripState;

cvar_t* const sliderCvars[6] =
    {&vr_agrunt_grip_x, &vr_agrunt_grip_y, &vr_agrunt_grip_z, &vr_agrunt_grip_pitch, &vr_agrunt_grip_yaw, &vr_agrunt_grip_roll};

[[nodiscard]] const char* slotId(int slot)
{
    if (slot == aggrip::allWeapons)
    {
        return "*";
    }
    const cvar_t* c = slot >= 0 && slot < weapons::numSlots ? weapons::cvar(slot, weapons::Key::ID) : nullptr;
    return c && c->string ? c->string : "-1";
}

// AD's two knights (the death guard, agpose::adKnight; the crossbow knight, agpose::adCrossbow): their own grips, no
// fit from the knight's (defaultOf).
[[nodiscard]] bool isAdKind(int kind)
{
    return kind == agpose::adKnight || kind == agpose::adCrossbow;
}

// unsharead (2026-12-03): the crossbow knight took the death guard's grips until then (one set for both). A
// vr_agrunt_grips text written since starts with this mark whenever it has an entry of either; one without it (written
// before) has each death guard entry copied to the crossbow knight once (where he has none), so both hold as they did,
// and is written back marked: one way, nothing lost. (An older build skips the mark as an unreadable entry.)
constexpr const char adSplitMark[] = "adsplit;";

void write();

void migrateAdSplit()
{
    if (ZA_STRNCMP(aggripState.parsed, adSplitMark, sizeof(adSplitMark) - 1) == 0)
    {
        return;
    }
    const int n      = aggripState.numOver;
    int       copied = 0;
    for (int i = 0; i < n && aggripState.numOver < maxOverrides; i++)
    {
        const Override o = aggripState.over[i];
        if (o.kind != agpose::adKnight)
        {
            continue;
        }
        bool has = false;
        for (int j = 0; j < n; j++)
        {
            const Override& c = aggripState.over[j];
            has               = has || (c.kind == agpose::adCrossbow && c.slot == o.slot && c.hand == o.hand);
        }
        if (!has)
        {
            Override c                              = o;
            c.kind                                  = agpose::adCrossbow;
            aggripState.over[aggripState.numOver++] = c;
            copied++;
        }
    }
    if (copied > 0)
    {
        Con_DPrintf("aggrip: %d death guard grips copied to the crossbow knight (unsharead)\n", copied);
        write();
    }
}

void aggripParse()
{
    if (aggripState.everParsed && ZA_STRCMP(aggripState.parsed, vr_agrunt_grips.string) == 0)
    {
        return;
    }
    aggripState.everParsed = true;
    aggripState.loaded = Key{}; // (the Grip Editor's sliders reloaded: the text changed under them, an undo, the Pose Studio)
    q_strlcpy(aggripState.parsed, vr_agrunt_grips.string, sizeof(aggripState.parsed));
    aggripState.numOver = 0;
    const char* p       = aggripState.parsed;
    while (*p && aggripState.numOver < maxOverrides)
    {
        char     id[256];
        Override o;
        int      used = 0;
        if (sscanf(p,
                   " %d %255s %d %f %f %f %f %f %f%n",
                   &o.kind,
                   id,
                   &o.hand,
                   &o.o.pos.x,
                   &o.o.pos.y,
                   &o.o.pos.z,
                   &o.o.angles.x,
                   &o.o.angles.y,
                   &o.o.angles.z,
                   &used) == 9)
        {
            o.slot = ZA_STRCMP(id, "*") == 0 ? aggrip::allWeapons : weapons::slotForName(id);
            if ((o.slot >= 0 || o.slot == aggrip::allWeapons) && o.kind >= 0 && o.kind < aggrip::numKinds &&
                o.hand >= 0 && o.hand < aggrip::NumHands)
            {
                aggripState.over[aggripState.numOver++] = o;
            }
            p += used;
        }
        const char* semi = ZA_STRCHR(p, ';');
        if (!semi)
        {
            break;
        }
        p = semi + 1;
    }
    migrateAdSplit();
}

void write()
{
    char text[textSize];
    text[0] = 0;
    for (int i = 0; i < aggripState.numOver; i++)
    {
        if (isAdKind(aggripState.over[i].kind))
        {
            q_strlcpy(text, adSplitMark, sizeof(text)); // (see adSplitMark)
            break;
        }
    }
    for (int i = 0; i < aggripState.numOver; i++)
    {
        const Override& o = aggripState.over[i];
        char            row[512];
        q_snprintf(row,
                   sizeof(row),
                   "%d %s %d %g %g %g %g %g %g;",
                   o.kind,
                   slotId(o.slot),
                   o.hand,
                   o.o.pos.x,
                   o.o.pos.y,
                   o.o.pos.z,
                   o.o.angles.x,
                   o.o.angles.y,
                   o.o.angles.z);
        q_strlcat(text, row, sizeof(text));
    }
    Cvar_SetQuick(&vr_agrunt_grips, text);
    aggripParse();
}

[[nodiscard]] bool defaultOf(int kind, int slot, int hand, aggrip::Offset& out)
{
    if (slot == aggrip::allWeapons)
    {
        for (const GlobalRow& r : globalDefaults)
        {
            if (r.kind == kind && r.hand == hand)
            {
                out.pos    = {r.x, r.y, r.z};
                out.angles = {r.pitch, r.yaw, r.roll};
                return true;
            }
        }
        // (AD's knights (adposekind): none, their own zero default: they hold their weapons as their rest frame does,
        // as they did on the knight's kind with his shipped grips taken off (adrigfix's gripRigidOf); the knight's
        // would turn their weapons up to 49 degrees, made for his own rest sword)
        const int from = isAdKind(kind) ? kind : agpose::shippedKind(kind);
        if (from == kind || hand == aggrip::Second || !defaultOf(from, slot, hand, out))
        {
            return false;
        }
        for (const FitRow& f : gripFits)
        {
            if (f.kind == kind && f.hand == hand)
            {
                const rigpose::Rigid fit = aggrip::toRigid(
                    aggrip::Offset{glm::vec3{0.f}, glm::vec3{f.pitch, f.yaw, f.roll}});
                const rigpose::Rigid o = aggrip::toRigid(out);
                out = aggrip::fromRigid(rigpose::Rigid{glm::normalize(fit.rot * o.rot), fit.rot * o.pos});
            }
        }
        return true;
    }
    const char* id = slot >= 0 ? slotId(slot) : nullptr;
    for (const Row& r : defaults)
    {
        if (id && r.kind == kind && r.hand == hand && ZA_STRCMP(r.weapon, id) == 0)
        {
            out.pos    = {r.x, r.y, r.z};
            out.angles = {r.pitch, r.yaw, r.roll};
            return true;
        }
    }
    return false; // (a weapon with no row: its kind's "All Weapons" one alone)
}

[[nodiscard]] const char* handName(int hand)
{
    return hand == aggrip::Main ? "Main" : hand == aggrip::Off ? "Off" : "Second";
}

void dumpInto(za::String& out, bool all)
{
    aggripParse();
    out += va("// vr_agrunt_grip_dump%s: rows for vr_aggrip.cpp's defaults (kind -1 both kinds)\n", all ? " all" : "");
    for (int i = 0; i < aggripState.numOver; i++)
    {
        const Override& o = aggripState.over[i];
        if (o.slot == aggrip::allWeapons)
        {
            out += va("    {%d, aggrip::%s, %.2ff, %.2ff, %.2ff, %.1ff, %.1ff, %.1ff}, // (globalDefaults: every weapon)\n",
                      o.kind,
                      handName(o.hand),
                      o.o.pos.x,
                      o.o.pos.y,
                      o.o.pos.z,
                      o.o.angles.x,
                      o.o.angles.y,
                      o.o.angles.z);
            continue;
        }
        out += va("    {%d, \"%s\", aggrip::%s, %.2ff, %.2ff, %.2ff, %.1ff, %.1ff, %.1ff},\n",
                  o.kind,
                  slotId(o.slot),
                  handName(o.hand),
                  o.o.pos.x,
                  o.o.pos.y,
                  o.o.pos.z,
                  o.o.angles.x,
                  o.o.angles.y,
                  o.o.angles.z);
    }
    if (all)
    {
        for (const GlobalRow& r : globalDefaults)
        {
            out += va("    {%d, aggrip::%s, %.2ff, %.2ff, %.2ff, %.1ff, %.1ff, %.1ff}, // (default: every weapon)\n",
                      r.kind,
                      handName(r.hand),
                      r.x,
                      r.y,
                      r.z,
                      r.pitch,
                      r.yaw,
                      r.roll);
        }
        for (const Row& r : defaults)
        {
            out += va("    {%d, \"%s\", aggrip::%s, %.2ff, %.2ff, %.2ff, %.1ff, %.1ff, %.1ff}, // (default)\n",
                      r.kind,
                      r.weapon,
                      handName(r.hand),
                      r.x,
                      r.y,
                      r.z,
                      r.pitch,
                      r.yaw,
                      r.roll);
        }
    }
    if (aggripState.numOver == 0 && !all)
    {
        out += "// (no changes from the defaults; vr_agrunt_grip_dump all prints those)\n";
    }
}

// vr_agrunt_grip_dump effective: every kind's hands' grips in effect (archived, else default), raw: each kind and
// hand's All Weapons one, then every weapon slot's own that is not zero; the same lines whether archived or shipped.
void dumpEffective()
{
    for (int k = 0; k < aggrip::numKinds; k++)
    {
        for (int h = 0; h < aggrip::NumHands; h++)
        {
            const aggrip::Offset g = aggrip::global(k, h);
            Con_Printf("grip %d * %d %g %g %g %g %g %g\n",
                       k,
                       h,
                       g.pos.x,
                       g.pos.y,
                       g.pos.z,
                       g.angles.x,
                       g.angles.y,
                       g.angles.z);
            for (int s = 0; s < weapons::numSlots; s++)
            {
                const aggrip::Offset o = aggrip::offset(k, s, h);
                if (o.pos != glm::vec3{0.f} || o.angles != glm::vec3{0.f})
                {
                    Con_Printf("grip %d %s %d %g %g %g %g %g %g\n",
                               k,
                               slotId(s),
                               h,
                               o.pos.x,
                               o.pos.y,
                               o.pos.z,
                               o.angles.x,
                               o.angles.y,
                               o.angles.z);
                }
            }
        }
    }
    Con_Printf("vr_agrunt_grip_dump effective: done\n");
}

void dump_f()
{
    if (Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "effective") == 0)
    {
        dumpEffective();
        return;
    }
    za::String text;
    dumpInto(text, Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "all") == 0);
    Con_Printf("%s", text.cStr());
}

// vr_agrunt_grip_fit: gripFits' rows from the hands at rest of every kind drawn so far (each kind that ships another's
// poses, against that kind): the turn that keeps the weapon where it is on the hand (`aggrip fit: <kind> <hand>:
// <row>`; a kind not drawn yet: `... not drawn`).
void fit_f()
{
    for (int kind = 0; kind < aggrip::numKinds; kind++)
    {
        const int from = isAdKind(kind) ? kind : agpose::shippedKind(kind); // (AD's: no fit, defaultOf)
        for (int hand = aggrip::Main; hand <= aggrip::Off && from != kind; hand++)
        {
            glm::quat aK, gK, aF, gF;
            if (!agarms::restHand(kind, hand, aK, gK) || !agarms::restHand(from, hand, aF, gF))
            {
                Con_Printf("aggrip fit: %d %s: kind %d or %d not drawn\n", kind, handName(hand), kind, from);
                continue;
            }
            const glm::quat      fit = glm::normalize(glm::inverse(gK) * aK * glm::inverse(aF) * gF);
            const aggrip::Offset o   = aggrip::fromRigid(rigpose::Rigid{fit, glm::vec3{0.f}});
            Con_Printf("aggrip fit: %d %s:     {%d, aggrip::%s, %.1ff, %.1ff, %.1ff},\n",
                       kind,
                       handName(hand),
                       kind,
                       handName(hand),
                       o.angles.x,
                       o.angles.y,
                       o.angles.z);
        }
    }
}

// vr_agrunt_grip_reset: the edited entry back to its default (all: every change dropped).
void reset_f()
{
    aggripParse();
    const bool all  = Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "all") == 0;
    int        kept = 0;
    for (int i = 0; i < aggripState.numOver; i++)
    {
        const Override& o = aggripState.over[i];
        if (!all && !(Key{o.kind, o.slot, o.hand} == aggripState.loaded))
        {
            aggripState.over[kept++] = o;
        }
    }
    aggripState.numOver = kept;
    write();
    aggripState.loaded = Key{}; // (reloaded next frame)
}

} // namespace

namespace qvr::aggrip
{

Offset global(int kind, int hand)
{
    return offset(kind, allWeapons, hand);
}

Offset shipped(int kind, int slot, int hand)
{
    Offset d;
    (void)defaultOf(kind, slot, hand, d);
    return d;
}

Offset offset(int kind, int slot, int hand)
{
    aggripParse();
    if (Key{kind, slot, hand} == aggripState.preview)
    {
        return aggripState.previewOffset;
    }
    for (int i = 0; i < aggripState.numOver; i++)
    {
        const Override& o = aggripState.over[i];
        if (o.kind == kind && o.slot == slot && o.hand == hand)
        {
            return o.o;
        }
    }
    Offset d;
    (void)defaultOf(kind, slot, hand, d);
    return d;
}

void noteSubject(int kind, int slot, int slotL, float dist)
{
    if (aggripState.subjectFrame != host_framecount)
    {
        aggripState.subjectFrame = host_framecount;
        aggripState.subjectDist  = 1e30f;
    }
    if (dist < aggripState.subjectDist)
    {
        aggripState.subjectDist  = dist;
        aggripState.subjectKind  = kind;
        aggripState.subjectSlot  = slot;
        aggripState.subjectSlotL = slotL;
    }
}

void frame()
{
    aggripParse();
    const int hand = za::clamp(static_cast<int>(vr_agrunt_grip_hand.value), 0, static_cast<int>(NumHands) - 1);
    if (aggripState.subjectFrame == host_framecount && aggripState.subjectKind >= 0)
    {
        const int slot      = hand == Off ? aggripState.subjectSlotL : aggripState.subjectSlot;
        aggripState.subject = Key{aggripState.subjectKind, vr_agrunt_grip_scope.value == 0.f ? allWeapons : slot, hand};
    }
    const Key key = aggripState.subject;
    if (key.kind < 0 || (key.slot < 0 && key.slot != allWeapons))
    {
        return;
    }
    if (!(key == aggripState.loaded))
    {
        const Offset o    = offset(key.kind, key.slot, key.hand);
        const float  v[6] = {o.pos.x, o.pos.y, o.pos.z, o.angles.x, o.angles.y, o.angles.z};
        for (int i = 0; i < 6; i++)
        {
            aggripState.sliders[i] = v[i];
            Cvar_SetValueQuick(sliderCvars[i], v[i]);
        }
        aggripState.loaded = key;
        return;
    }
    bool changed = false;
    for (int i = 0; i < 6; i++)
    {
        changed = changed || sliderCvars[i]->value != aggripState.sliders[i];
    }
    if (!changed)
    {
        return;
    }
    for (int i = 0; i < 6; i++)
    {
        aggripState.sliders[i] = sliderCvars[i]->value;
    }
    int at = -1;
    for (int i = 0; i < aggripState.numOver; i++)
    {
        if (Key{aggripState.over[i].kind, aggripState.over[i].slot, aggripState.over[i].hand} == key)
        {
            at = i;
        }
    }
    if (at < 0 && aggripState.numOver < maxOverrides)
    {
        at = aggripState.numOver++;
    }
    if (at < 0)
    {
        return;
    }
    Override& o = aggripState.over[at];
    o.kind      = key.kind;
    o.slot      = key.slot;
    o.hand      = key.hand;
    o.o.pos     = {aggripState.sliders[0], aggripState.sliders[1], aggripState.sliders[2]};
    o.o.angles  = {aggripState.sliders[3], aggripState.sliders[4], aggripState.sliders[5]};
    write();
}

const char* subjectLine()
{
    const Key k = aggripState.subject;
    if (k.kind < 0 || (k.slot < 0 && k.slot != allWeapons))
    {
        q_snprintf(aggripState.line, sizeof(aggripState.line), "No armed grunt near (spawn one)");
        return aggripState.line;
    }
    q_snprintf(aggripState.line,
               sizeof(aggripState.line),
               "%s: %s, %s",
               agpose::kindTitle(k.kind),
               k.slot == allWeapons ? "every weapon" : slotId(k.slot),
               k.hand == Main  ? "main hand"
               : k.hand == Off ? "off hand (dual)"
                               : "off hand on its second grip");
    return aggripState.line;
}

void setPreview(int kind, int slot, int hand, const Offset& o)
{
    aggripState.preview       = Key{kind, slot, hand};
    aggripState.previewOffset = o;
}

void clearPreview()
{
    aggripState.preview = Key{};
}

void set(int kind, int slot, int hand, const Offset& o)
{
    aggripParse();
    const Key  key{kind, slot, hand};
    Offset     d;
    const bool hasDefault = defaultOf(kind, slot, hand, d);
    const auto within     = [](const glm::vec3& a, const glm::vec3& b, float eps)
    { return za::abs(a.x - b.x) <= eps && za::abs(a.y - b.y) <= eps && za::abs(a.z - b.z) <= eps; };
    // (rounded as the dump prints them: hundredths of a unit, tenths of a degree)
    Offset r;
    for (int i = 0; i < 3; i++)
    {
        r.pos[i] = static_cast<float>(static_cast<int>(o.pos[i] * 100.f + (o.pos[i] < 0.f ? -0.5f : 0.5f))) / 100.f;
        r.angles[i] = static_cast<float>(static_cast<int>(o.angles[i] * 10.f + (o.angles[i] < 0.f ? -0.5f : 0.5f))) / 10.f;
    }
    const bool isDefault = within(r.pos, hasDefault ? d.pos : glm::vec3{0.f}, 0.005f) &&
                           within(r.angles, hasDefault ? d.angles : glm::vec3{0.f}, 0.05f);
    int        kept      = 0;
    for (int i = 0; i < aggripState.numOver; i++)
    {
        if (!(Key{aggripState.over[i].kind, aggripState.over[i].slot, aggripState.over[i].hand} == key))
        {
            aggripState.over[kept++] = aggripState.over[i];
        }
    }
    aggripState.numOver = kept;
    if (!isDefault && aggripState.numOver < maxOverrides)
    {
        Override& n = aggripState.over[aggripState.numOver++];
        n.kind      = kind;
        n.slot      = slot;
        n.hand      = hand;
        n.o         = r;
    }
    write();
}

int dropDefaultEqual()
{
    aggripParse();
    int  entries = 0; // (each ';'-ended, and a last one without)
    bool open    = false;
    for (const char* p = vr_agrunt_grips.string; p && *p; p++)
    {
        if (*p == ';')
        {
            entries++;
            open = false;
        }
        else if (*p != ' ')
        {
            open = true;
        }
    }
    entries += open ? 1 : 0;
    if (entries != aggripState.numOver)
    {
        return 0;
    }
    int kept = 0;
    for (int i = 0; i < aggripState.numOver; i++)
    {
        const Override& o = aggripState.over[i];
        Offset          d;
        const bool      hasDefault = defaultOf(o.kind, o.slot, o.hand, d);
        const glm::vec3 dp         = hasDefault ? d.pos : glm::vec3{0.f};
        const glm::vec3 da         = hasDefault ? d.angles : glm::vec3{0.f};
        bool            equal      = true;
        for (int a = 0; a < 3; a++)
        {
            equal = equal && za::abs(o.o.pos[a] - dp[a]) <= 0.005f && za::abs(o.o.angles[a] - da[a]) <= 0.05f;
        }
        if (!equal)
        {
            aggripState.over[kept++] = o;
        }
    }
    const int dropped = aggripState.numOver - kept;
    if (dropped > 0)
    {
        aggripState.numOver = kept;
        write();
    }
    return dropped;
}

void resetEntries(int kind, int slot)
{
    aggripParse();
    int kept = 0;
    for (int i = 0; i < aggripState.numOver; i++)
    {
        if (!(aggripState.over[i].kind == kind && aggripState.over[i].slot == slot))
        {
            aggripState.over[kept++] = aggripState.over[i];
        }
    }
    aggripState.numOver = kept;
    write();
}

int copyKind(int from, int to)
{
    aggripParse();
    if (from < 0 || from >= numKinds || to < 0 || to >= numKinds || from == to)
    {
        return 0;
    }
    Override copied[maxOverrides];
    int      numCopied = 0;
    int      kept      = 0;
    for (int i = 0; i < aggripState.numOver; i++)
    {
        const Override o = aggripState.over[i];
        if (o.kind == from && numCopied < maxOverrides)
        {
            Override c = o;
            c.kind     = to;
            if (o.slot == allWeapons)
            {
                Offset dFrom, dTo;
                const rigpose::Rigid df = defaultOf(from, allWeapons, o.hand, dFrom) ? toRigid(dFrom) : rigpose::Rigid{};
                const rigpose::Rigid dt = defaultOf(to, allWeapons, o.hand, dTo) ? toRigid(dTo) : rigpose::Rigid{};
                const rigpose::Rigid t  = toRigid(o.o);
                // (T_to = D_to * D_from^-1 * T_from)
                const glm::quat      dfInv = glm::inverse(df.rot);
                const rigpose::Rigid change{dfInv * t.rot, dfInv * (t.pos - df.pos)};
                c.o = fromRigid(rigpose::Rigid{glm::normalize(dt.rot * change.rot), dt.rot * change.pos + dt.pos});
            }
            copied[numCopied++] = c;
        }
        if (o.kind != to)
        {
            aggripState.over[kept++] = o;
        }
    }
    aggripState.numOver = kept;
    for (int i = 0; i < numCopied && aggripState.numOver < maxOverrides; i++)
    {
        aggripState.over[aggripState.numOver++] = copied[i];
    }
    write();
    return numCopied;
}

void dumpText(za::String& out)
{
    dumpInto(out, false);
}

rigpose::Rigid toRigid(const Offset& o)
{
    constexpr float d2r = 3.14159265f / 180.f;
    rigpose::Rigid  r;
    r.rot = glm::normalize(glm::angleAxis(o.angles.y * d2r, glm::vec3{0.f, 0.f, 1.f}) *
                           glm::angleAxis(o.angles.x * d2r, glm::vec3{0.f, 1.f, 0.f}) *
                           glm::angleAxis(o.angles.z * d2r, glm::vec3{1.f, 0.f, 0.f}));
    r.pos = o.pos;
    return r;
}

Offset fromRigid(const rigpose::Rigid& r)
{
    // R = Rz(yaw) Ry(pitch) Rx(roll): R20 = -sin(pitch), R10 / R00 the yaw, R21 / R22 the roll (glm: m[column][row]).
    constexpr float r2d = 180.f / 3.14159265f;
    const glm::mat3 m   = glm::mat3_cast(glm::normalize(r.rot));
    Offset          o;
    o.pos      = r.pos;
    o.angles.x = za::asin(za::clamp(-m[0][2], -1.f, 1.f)) * r2d;
    o.angles.y = za::atan2(m[0][1], m[0][0]) * r2d;
    o.angles.z = za::atan2(m[1][2], m[2][2]) * r2d;
    return o;
}

// ---------------------------------------------------------------------------------------------------------------------
// rigauto4 (vr_agrunt_grip_handframe): the grips carried into each kind's fist frame (agarms::restFist).

namespace
{

// The weapon's frame in each hand's fist frame (as a weapon held is to your controller: x its barrel, z up; its place in
// hand lengths from the fist's middle): the mean of his All Weapons rows over the kinds he tuned (the grunt, the
// enforcer, the knight, the death knight, AD's death guard; the crossbow knight's are the death guard's), each carried
// into its kind's fist (vr_agrunt_grip_handframe_report prints these rows and how far each kind's row is from them).
struct FistRow
{
    int   hand;
    float x, y, z, pitch, yaw, roll;
};
// clang-format off
constexpr FistRow fistGrips[] = {
    {aggrip::Main, 0.026f, 0.267f, -0.600f, -4.8f, 33.5f, -152.8f},
    {aggrip::Off, 0.073f, -0.456f, 0.389f, -13.7f, -0.5f, 73.2f},
    {aggrip::Second, 0.036f, 0.109f, -0.151f, -1.1f, -69.8f, -87.0f}, // (the fist's frame in the second grip's, his Second rows')
};
// clang-format on

[[nodiscard]] rigpose::Rigid rigidMul(const rigpose::Rigid& a, const rigpose::Rigid& b)
{
    return rigpose::Rigid{glm::normalize(a.rot * b.rot), a.pos + a.rot * b.pos};
}

[[nodiscard]] rigpose::Rigid rigidInv(const rigpose::Rigid& a)
{
    const glm::quat r = glm::inverse(a.rot);
    return rigpose::Rigid{r, -(r * a.pos)};
}

[[nodiscard]] rigpose::Rigid fistGrip(int hand, float handLen)
{
    for (const FistRow& f : fistGrips)
    {
        if (f.hand == hand)
        {
            return aggrip::toRigid(aggrip::Offset{glm::vec3{f.x, f.y, f.z} * handLen, glm::vec3{f.pitch, f.yaw, f.roll}});
        }
    }
    return rigpose::Rigid{};
}

// A weapon's first Grip hotspot's turn (the helping hand's there, in the weapon's frame; none: unturned).
[[nodiscard]] glm::quat hotspotTurn(int slot)
{
    for (int i = 0; slot >= 0 && i < weapons::maxHotspots; i++)
    {
        const weapons::Hotspot h = weapons::hotspot(slot, i);
        if (h.type == weapons::HotspotType::Grip)
        {
            return aggrip::toRigid(aggrip::Offset{glm::vec3{0.f}, h.angles}).rot;
        }
    }
    return glm::quat{1.f, 0.f, 0.f, 0.f};
}

// Whether he has a row for the entry: archived, or shipped as its own (not fitted from another kind's).
[[nodiscard]] bool hasRow(int kind, int slot, int hand)
{
    aggripParse();
    for (int i = 0; i < aggripState.numOver; i++)
    {
        const Override& o = aggripState.over[i];
        if (o.kind == kind && o.slot == slot && o.hand == hand)
        {
            return true;
        }
    }
    if (slot == aggrip::allWeapons)
    {
        for (const GlobalRow& r : globalDefaults)
        {
            if (r.kind == kind && r.hand == hand)
            {
                return true;
            }
        }
        return false;
    }
    const char* id = slot >= 0 ? slotId(slot) : nullptr;
    for (const Row& r : defaults)
    {
        if (id && r.kind == kind && r.hand == hand && ZA_STRCMP(r.weapon, id) == 0)
        {
            return true;
        }
    }
    return false;
}

} // namespace

bool autoUsed(int kind, int slot, int hand)
{
    const int mode = static_cast<int>(vr_agrunt_grip_handframe.value);
    if (mode <= 0 || kind < 0 || kind >= numKinds)
    {
        return false;
    }
    return mode >= 2 || (!hasRow(kind, allWeapons, hand) && (slot < 0 || !hasRow(kind, slot, hand)));
}

rigpose::Rigid autoGrip(int hand, int slot, const rigpose::Rigid& gripInFist, float handLen)
{
    if (hand == Second)
    {
        // The off hand's grip frame in the second grip's (its point added by the caller): its fist turned as the
        // hotspot's helping hand is, held as its own weapon would be (the Off row's).
        return rigidMul(rigpose::Rigid{hotspotTurn(slot), glm::vec3{0.f}}, rigidMul(fistGrip(Second, handLen), gripInFist));
    }
    return rigidMul(rigidInv(gripInFist), fistGrip(hand, handLen));
}

bool autoOffset(int kind, int slot, int hand, Offset& out)
{
    rigpose::Rigid gif;
    float          len = 1.f;
    if (!agarms::restFist(kind, hand == Main ? 0 : 1, gif, len))
    {
        return false;
    }
    rigpose::Rigid a = autoGrip(hand, slot, gif, len);
    if (slot != allWeapons)
    {
        a = rigidMul(rigidInv(toRigid(global(kind, hand))), a); // (a weapon's own entry: on top of the kind's)
    }
    out = fromRigid(a);
    return true;
}

namespace
{

[[nodiscard]] bool sameKey(const agpose::Key& a, const agpose::Key& b)
{
    for (int i = 0; i < agpose::NumParts; i++)
    {
        if (a.v[i] != b.v[i])
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] bool sameOffset(const Offset& a, const Offset& b)
{
    return glm::length(a.pos - b.pos) < 0.001f && glm::length(a.angles - b.angles) < 0.01f;
}

constexpr int adKinds[2] = {agpose::adKnight, agpose::adCrossbow};
static_assert(aggrip::numKinds == agpose::numKinds, "every pose kind its own grips (unsharead)");

// The pose keys, IK stretch and grips of kind `a` tweaked (as the Rig Studio's Poses and Grips tabs set them): kind
// `b`'s must stay as they were.
void adUnshareTweak(testkit::Tally& t, int a, int b)
{
    const int ca = agpose::code(a, agpose::Gun, agpose::Aim, 0), cb = agpose::code(b, agpose::Gun, agpose::Aim, 0);
    const agpose::Key ka = agpose::value(ca), kb = agpose::value(cb);
    agpose::Key       k = ka;
    k.v[agpose::RPos].x += 3.f;
    agpose::set(ca, k);
    t.check(za::abs(agpose::value(ca).v[agpose::RPos].x - ka.v[agpose::RPos].x - 3.f) < 0.02f,
            "adunshare",
            va("%s's Aim key (rifle) took the tweak", agpose::kindTitle(a)));
    t.check(sameKey(agpose::value(cb), kb),
            "adunshare",
            va("%s's Aim key (rifle) unchanged by %s's tweak", agpose::kindTitle(b), agpose::kindTitle(a)));
    const float sb = agpose::stretch(b, agpose::Gun);
    agpose::setStretch(a, agpose::Gun, agpose::stretch(a, agpose::Gun) + 0.1f);
    t.check(agpose::stretch(b, agpose::Gun) == sb,
            "adunshare",
            va("%s's IK stretch unchanged by %s's", agpose::kindTitle(b), agpose::kindTitle(a)));
    const Offset gb = global(b, Main);
    Offset       g  = global(a, Main);
    g.pos.x += 3.f;
    set(a, allWeapons, Main, g);
    t.check(sameOffset(global(a, Main), g), "adunshare", va("%s's main grip took the tweak", agpose::kindTitle(a)));
    t.check(sameOffset(global(b, Main), gb),
            "adunshare",
            va("%s's main grip unchanged by %s's", agpose::kindTitle(b), agpose::kindTitle(a)));
}

// vr_adunshare_test (unsharead, 2026-12-03; no map needed): AD's death guard and crossbow knight are two pose kinds
// with nothing shared: distinct kinds and names, neither following the other's shipped keys nor the knight's (each
// value its own row: unsharead2); the shipped keys there (the crossbow knight's keys, IK stretch and grips that differ
// from the death guard's printed: equal at unsharead's copy, his own tuning since, bugsweep); a
// tweak of either's key, stretch or grip leaves the other's as it is (both ways); an old vr_agrunt_grips text (no
// adsplit mark) has its death guard entries copied to the crossbow knight once. Puts the three cvars back; ends on
// "adunshare: N passed, M failed".
QVR_DEBUG_CMD void adUnshareTest_f()
{
    testkit::Tally t;
    const int      dg = agpose::adKnight, xb = agpose::adCrossbow;
    t.check(dg != xb && ZA_STRCMP(agpose::kindTitle(dg), agpose::kindTitle(xb)) != 0, "adunshare", "two kinds, two names");
    t.check(!ZA_STRCMP(agpose::kindTitle(dg), "AD Death Guard") && !ZA_STRCMP(agpose::kindTitle(xb), "AD Crossbow Knight"),
            "adunshare",
            va("the names: %s, %s", agpose::kindTitle(dg), agpose::kindTitle(xb)));
    t.check(agpose::shippedKind(xb) != dg && agpose::shippedKind(dg) != xb,
            "adunshare",
            va("neither follows the other's keys (%d follows %d, %d follows %d)",
               dg,
               agpose::shippedKind(dg),
               xb,
               agpose::shippedKind(xb)));
    // (unsharead2: neither follows the knight (kind 2); every key and stretch of each its own row, so a change of the
    // knight's rows moves neither; the knight still follows the grunt's)
    constexpr int knight = 2;
    t.check(agpose::shippedKind(dg) == dg && agpose::shippedKind(xb) == xb,
            "adunshare",
            va("each AD knight its own shipped kind (%d follows %d, %d follows %d)",
               dg,
               agpose::shippedKind(dg),
               xb,
               agpose::shippedKind(xb)));
    const int bdg = agpose::shippedBorrowed(dg), bxb = agpose::shippedBorrowed(xb), bkn = agpose::shippedBorrowed(knight);
    Con_Printf("adunshare: shipped values from no row of their own: death guard %d, crossbow knight %d, knight %d\n",
               bdg,
               bxb,
               bkn);
    t.check(bdg == 0 && bxb == 0 && bkn > 0,
            "adunshare",
            va("an AD knight's shipped value from another's rows (death guard %d, crossbow knight %d; knight %d)", bdg, bxb, bkn));
    // (both start out equal: every code's shipped key)
    int codes = 0, keyed = 0, differ = 0;
    for (int klass = 0; klass < agpose::NumClasses; klass++)
    {
        for (int pose = 0; pose < 22 && agpose::isClass(klass); pose++)
        {
            for (int phase = 0; phase < agpose::maxStrikeKeys; phase++)
            {
                const agpose::Key a = agpose::shippedValue(agpose::code(dg, klass, pose, phase));
                const agpose::Key b = agpose::shippedValue(agpose::code(xb, klass, pose, phase));
                codes++;
                keyed += sameKey(a, agpose::Key{}) ? 0 : 1;
                if (!sameKey(a, b) && differ++ < 5)
                {
                    Con_Printf("adunshare: code %d: the crossbow knight's shipped key differs from the death guard's\n",
                               agpose::code(xb, klass, pose, phase));
                }
            }
        }
    }
    // (bugsweep: "both start out equal" held for unsharead's copied rows only; he has tuned the crossbow knight on its
    // own since (his promoted rows), so the differences are his, printed, not failed)
    t.check(keyed > 0, "adunshare", va("the death guard's shipped keys: %d of %d codes keyed", keyed, codes));
    int sdiff = 0, gdiff = 0;
    for (int klass = 0; klass < agpose::NumClasses; klass++)
    {
        sdiff += agpose::isClass(klass) && agpose::shippedStretch(dg, klass) != agpose::shippedStretch(xb, klass) ? 1 : 0;
    }
    for (int hand = 0; hand < NumHands; hand++)
    {
        gdiff += sameOffset(shipped(dg, allWeapons, hand), shipped(xb, allWeapons, hand)) ? 0 : 1;
        for (int slot = 0; slot < weapons::numSlots; slot++)
        {
            gdiff += sameOffset(shipped(dg, slot, hand), shipped(xb, slot, hand)) ? 0 : 1;
        }
    }
    Con_Printf(
        "adunshare: %d codes, %d keyed; the crossbow knight's own (his tuning): %d keys, %d classes' IK stretch, %d "
        "grips differ from the death guard's\n",
        codes,
        keyed,
        differ,
        sdiff,
        gdiff);
    // (a tweak of one leaves the other: both ways)
    const za::String poses{vr_agrunt_poses.string}, grips{vr_agrunt_grips.string}, stretch{vr_agrunt_ik_stretch.string};
    for (int i = 0; i < 2; i++)
    {
        adUnshareTweak(t, adKinds[i], adKinds[1 - i]);
        Cvar_Set("vr_agrunt_poses", poses.cStr());
        Cvar_Set("vr_agrunt_ik_stretch", stretch.cStr());
        Cvar_Set("vr_agrunt_grips", grips.cStr());
    }
    // (an old text: its death guard grip copied to the crossbow knight once, the text marked; a marked one never again)
    Cvar_Set("vr_agrunt_grips", "4 * 0 1 2 3 4 5 6;");
    t.check(sameOffset(global(xb, Main), Offset{glm::vec3{1.f, 2.f, 3.f}, glm::vec3{4.f, 5.f, 6.f}}),
            "adunshare",
            "an old death guard grip copied to the crossbow knight");
    t.check(ZA_STRSTR(vr_agrunt_grips.string, "adsplit;") == vr_agrunt_grips.string &&
                ZA_STRSTR(vr_agrunt_grips.string, "5 * 0 1 2 3 4 5 6;"),
            "adunshare",
            va("the old text written back marked: \"%s\"", vr_agrunt_grips.string));
    Cvar_Set("vr_agrunt_grips", "adsplit;4 * 0 1 2 3 4 5 6;");
    t.check(sameOffset(global(xb, Main), shipped(xb, allWeapons, Main)),
            "adunshare",
            "a marked text's death guard grip stays his own");
    Cvar_Set("vr_agrunt_grips", grips.cStr());
    t.check(!ZA_STRCMP(vr_agrunt_poses.string, poses.cStr()) && !ZA_STRCMP(vr_agrunt_grips.string, grips.cStr()) &&
                !ZA_STRCMP(vr_agrunt_ik_stretch.string, stretch.cStr()),
            "adunshare",
            "the cvars put back");
    t.verdict("adunshare");
}

// vr_agrunt_grip_handframe_report (rigauto4): his shipped All Weapons Main and Off rows against the grips carried into
// each kind's hand frames, for every kind drawn so far. Each row is carried into the kind's fist frame (restFist) and
// into the old hinge frame (restHand: the wrist to the middle, the elbow's hinge), places in hand lengths; per kind:
// how far (degrees / units) his row is from no row (the rest weapon's frame), from the mean of the other tuned kinds'
// rows carried back (hinge, fist: the transfer to a kind he has not tuned), from the grunt's row carried (hinge: the
// gripFits way; fist), and from the shipped carried grip (fistGrips, what vr_agrunt_grip_handframe draws); then the
// mean row to paste into fistGrips. Ends with "handframe report: done".
struct FrameSample
{
    bool           ok{false};
    rigpose::Rigid fist, hinge; // his row's weapon frame in the fist's, the hinge frame's (places in hand lengths)
    rigpose::Rigid inFist, inHinge;
    float          len{1.f};
};

constexpr int tunedKinds = 5; // (the crossbow knight's rows are the death guard's)

[[nodiscard]] float turnApartDeg(const glm::quat& a, const glm::quat& b)
{
    const float w = za::clamp(za::abs(glm::dot(glm::normalize(a), glm::normalize(b))), 0.f, 1.f);
    return 2.f * za::acos(w) * (180.f / 3.14159265f);
}

[[nodiscard]] rigpose::Rigid meanOf(const FrameSample* s, bool fist, int skip)
{
    glm::quat q{0.f, 0.f, 0.f, 0.f};
    glm::vec3 p{0.f};
    int       n = 0;
    glm::quat ref{1.f, 0.f, 0.f, 0.f};
    for (int k = 0; k < tunedKinds; k++)
    {
        if (!s[k].ok || k == skip)
        {
            continue;
        }
        const rigpose::Rigid& r = fist ? s[k].fist : s[k].hinge;
        ref                     = n == 0 ? r.rot : ref;
        const glm::quat a       = glm::dot(ref, r.rot) < 0.f ? -r.rot : r.rot;
        q                       = glm::quat{q.w + a.w, q.x + a.x, q.y + a.y, q.z + a.z};
        p += r.pos;
        n++;
    }
    return n == 0 ? rigpose::Rigid{} : rigpose::Rigid{glm::normalize(q), p / static_cast<float>(n)};
}

[[nodiscard]] rigpose::Rigid scaled(rigpose::Rigid r, float len)
{
    r.pos *= len;
    return r;
}

void handframeReport_f()
{
    for (int hand = aggrip::Main; hand <= aggrip::Second; hand++)
    {
        FrameSample s[aggrip::numKinds];
        for (int k = 0; k < aggrip::numKinds; k++)
        {
            glm::quat hn, g;
            if (!agarms::restFist(k, hand == aggrip::Main ? 0 : 1, s[k].inFist, s[k].len) ||
                !agarms::restHand(k, hand == aggrip::Main ? 0 : 1, hn, g))
            {
                continue;
            }
            const rigpose::Rigid row = aggrip::toRigid(aggrip::shipped(k, aggrip::allWeapons, hand));
            s[k].ok                  = true;
            s[k].inHinge             = rigpose::Rigid{glm::normalize(glm::inverse(hn) * g), glm::vec3{0.f}};
            // (Second: the fist's frame in the second grip's, row = that x the grip frame in the fist's)
            s[k].fist = scaled(hand == aggrip::Second ? rigidMul(row, rigidInv(s[k].inFist)) : rigidMul(s[k].inFist, row),
                               1.f / s[k].len);
            s[k].hinge = scaled(hand == aggrip::Second ? rigidMul(row, rigidInv(s[k].inHinge)) : rigidMul(s[k].inHinge, row),
                                1.f / s[k].len);
        }
        for (int k = 0; k < aggrip::numKinds; k++)
        {
            if (!s[k].ok)
            {
                Con_Printf("handframe %s %d: not drawn\n", handName(hand), k);
                continue;
            }
            const rigpose::Rigid row = aggrip::toRigid(aggrip::shipped(k, aggrip::allWeapons, hand));
            const float          L   = s[k].len;
            const auto           off = [&](const rigpose::Rigid& p, float& deg, float& u)
            {
                deg = turnApartDeg(row.rot, p.rot);
                u   = glm::distance(row.pos, p.pos);
            };
            const auto back = [&](const rigpose::Rigid& in, const rigpose::Rigid& c)
            { return hand == aggrip::Second ? rigidMul(scaled(c, L), in) : rigidMul(rigidInv(in), scaled(c, L)); };
            float d[6], u[6];
            off(rigpose::Rigid{}, d[0], u[0]);
            off(back(s[k].inHinge, meanOf(s, false, k)), d[1], u[1]);
            off(back(s[k].inFist, meanOf(s, true, k)), d[2], u[2]);
            off(back(s[k].inHinge, s[0].ok ? s[0].hinge : rigpose::Rigid{}), d[3], u[3]);
            off(back(s[k].inFist, s[0].ok ? s[0].fist : rigpose::Rigid{}), d[4], u[4]);
            off(aggrip::autoGrip(hand, -1, s[k].inFist, L), d[5], u[5]);
            const aggrip::Offset f = aggrip::fromRigid(s[k].fist);
            Con_Printf(
                "handframe %s %d: none %.0f/%.1f hingeMean %.0f/%.1f fistMean %.0f/%.1f hingeGrunt %.0f/%.1f "
                "fistGrunt %.0f/%.1f auto %.0f/%.1f | inFist %.2f %.2f %.2f %.1f %.1f %.1f len %.2f\n",
                handName(hand),
                k,
                d[0],
                u[0],
                d[1],
                u[1],
                d[2],
                u[2],
                d[3],
                u[3],
                d[4],
                u[4],
                d[5],
                u[5],
                f.pos.x,
                f.pos.y,
                f.pos.z,
                f.angles.x,
                f.angles.y,
                f.angles.z,
                L);
        }
        const aggrip::Offset m = aggrip::fromRigid(meanOf(s, true, -1));
        Con_Printf("handframe %s mean:     {aggrip::%s, %.3ff, %.3ff, %.3ff, %.1ff, %.1ff, %.1ff},\n",
                   handName(hand),
                   handName(hand),
                   m.pos.x,
                   m.pos.y,
                   m.pos.z,
                   m.angles.x,
                   m.angles.y,
                   m.angles.z);
    }
    Con_Printf("handframe report: done\n");
}

// vr_agrunt_grip_handframe_test (rigauto4): on every kind drawn so far, its hands' carried grips: the Seed from Hotspot
// offset (autoOffset) lays the carried grip back (an All Weapons entry on its own; a weapon's own on its kind's row);
// the setting off, nothing carried; at 1 his rows win (every kind ships All Weapons rows for its hands: none carried);
// at 2 every hand carried. Leaves vr_agrunt_grip_handframe and his rows as they were. Ends "handframe test: N passed,
// M failed" (none drawn: a failure).
void handframeTest_f()
{
    testkit::Tally t;
    const float    was   = vr_agrunt_grip_handframe.value;
    int            drawn = 0;
    int            shot  = -1; // (the shotgun's slot: a weapon with a Grip hotspot)
    for (int s = 0; s < weapons::numSlots && shot < 0; s++)
    {
        shot = ZA_STRCMP(slotId(s), "progs/v_shot.mdl") == 0 ? s : -1;
    }
    const auto near = [](const rigpose::Rigid& a, const rigpose::Rigid& b)
    { return glm::distance(a.pos, b.pos) < 0.01f && turnApartDeg(a.rot, b.rot) < 0.1f; };
    for (int k = 0; k < aggrip::numKinds; k++)
    {
        for (int hand = aggrip::Main; hand <= aggrip::Second; hand++)
        {
            rigpose::Rigid gif;
            float          len = 1.f;
            if (!agarms::restFist(k, hand == aggrip::Main ? 0 : 1, gif, len))
            {
                continue;
            }
            drawn++;
            const rigpose::Rigid want = aggrip::autoGrip(hand, -1, gif, len);
            aggrip::Offset       o;
            t.check(aggrip::autoOffset(k, aggrip::allWeapons, hand, o) && near(aggrip::toRigid(o), want),
                    "handframe test",
                    va("kind %d hand %d: the seeded All Weapons entry is not the carried grip", k, hand));
            if (shot >= 0)
            {
                const rigpose::Rigid wantShot = aggrip::autoGrip(hand, shot, gif, len);
                t.check(aggrip::autoOffset(k, shot, hand, o) &&
                            near(rigidMul(aggrip::toRigid(aggrip::global(k, hand)), aggrip::toRigid(o)), wantShot),
                        "handframe test",
                        va("kind %d hand %d: the seeded shotgun entry on the kind's row is not the carried grip", k, hand));
            }
            Cvar_SetValueQuick(&vr_agrunt_grip_handframe, 0.f);
            t.check(!aggrip::autoUsed(k, shot, hand), "handframe test", va("kind %d hand %d: carried at 0", k, hand));
            Cvar_SetValueQuick(&vr_agrunt_grip_handframe, 1.f);
            t.check(!aggrip::autoUsed(k, shot, hand),
                    "handframe test",
                    va("kind %d hand %d: carried at 1 over his row", k, hand));
            Cvar_SetValueQuick(&vr_agrunt_grip_handframe, 2.f);
            t.check(aggrip::autoUsed(k, shot, hand), "handframe test", va("kind %d hand %d: not carried at 2", k, hand));
            Cvar_SetValueQuick(&vr_agrunt_grip_handframe, was);
        }
    }
    t.check(drawn > 0, "handframe test", "no armed kind drawn yet");
    t.verdict("handframe test");
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_agrunt_grip_handframe_report", handframeReport_f);
    Cmd_AddCommand("vr_agrunt_grip_handframe_test", handframeTest_f);
    Cmd_AddCommand("vr_adunshare_test", adUnshareTest_f);
    Cmd_AddCommand("vr_agrunt_grip_dump", dump_f);
    Cmd_AddCommand("vr_agrunt_grip_reset", reset_f);
    Cmd_AddCommand("vr_agrunt_grip_fit", fit_f);
    agholds::registerCommands();
}

} // namespace qvr::aggrip

// ---------------------------------------------------------------------------------------------------------------------
// Armed humanoids' weapon holds (vr_agholds.inc).

namespace
{
struct HoldRow
{
    const char* key;
    int         code;
    const char* label;
    int         autoHands[agholds::numKinds];
    cvar_t*     setting[agholds::numKinds];
    int         autoClass;                   // a gun's pose category's Auto (agpose::Class; -1 a melee weapon)
    const char* poseLabel;                   // ... its Pose Category row's label
    cvar_t*     category[agholds::numKinds]; // ... each kind's setting (nullptr a melee weapon)
};

#define QVR_AGHOLD(key, code, label, grunt, enforcer)               \
    {#key,                                                          \
     code,                                                          \
     label,                                                         \
     {grunt, enforcer},                                             \
     {&vr_agrunt_hold_grunt_##key, &vr_agrunt_hold_enforcer_##key}, \
     -1,                                                            \
     "",                                                            \
     {nullptr, nullptr}},
#define QVR_AGGUN(key, code, label, grunt, enforcer, cat)           \
    {#key,                                                          \
     code,                                                          \
     label,                                                         \
     {grunt, enforcer},                                             \
     {&vr_agrunt_hold_grunt_##key, &vr_agrunt_hold_enforcer_##key}, \
     agpose::cat,                                                   \
     label ": Poses",                                               \
     {&vr_agrunt_posecat_grunt_##key, &vr_agrunt_posecat_enforcer_##key}},
const HoldRow holdRows[] = {
#include "vr_agholds.inc"
};
#undef QVR_AGGUN
#undef QVR_AGHOLD
// (the knight, the pose keys' kind 2, has no Weapon Holds of its own: its one-handed sword holds as the grunt's)
static_assert(agholds::numKinds <= agpose::numKinds, "the Weapon Holds' kinds are the pose keys' first");

// Category setting `s` (0 Auto, 1.. agpose::gunCategories) as a class; Auto: `autoClass`.
[[nodiscard]] int categoryClass(int s, int autoClass)
{
    return s >= 1 && s <= agpose::numGunCategories ? agpose::gunCategories[s - 1] : autoClass;
}
constexpr int numHoldRows = static_cast<int>(sizeof(holdRows) / sizeof(holdRows[0]));

[[nodiscard]] const char* handsName(int h)
{
    return h == 1 ? "one-handed" : h == 2 ? "two-handed" : "auto";
}

void holdsInfo_f()
{
    for (int r = 0; r < numHoldRows; r++)
    {
        const HoldRow& w = holdRows[r];
        Con_Printf("aghold %-14s code %3d", w.key, w.code);
        for (int k = 0; k < agholds::numKinds; k++)
        {
            int       set = 0;
            const int h   = agholds::hands(k, w.code, &set);
            Con_Printf("  %s %s (%s)", agpose::kindName(k), handsName(h), set ? "set" : "auto");
            if (w.autoClass >= 0)
            {
                const int klass = agholds::poseClass(k, w.code, &set);
                Con_Printf(" poses %s (%s)", agpose::classTitle(klass), set ? "set" : "auto");
            }
        }
        Con_Printf("\n");
    }
    Con_Printf("agholds: %d weapons, %d kinds\n", numHoldRows, agholds::numKinds);
}
} // namespace

namespace qvr::agholds
{

int count()
{
    return numHoldRows;
}

const char* label(int row)
{
    return row >= 0 && row < numHoldRows ? holdRows[row].label : "";
}

const char* key(int row)
{
    return row >= 0 && row < numHoldRows ? holdRows[row].key : "";
}

int code(int row)
{
    return row >= 0 && row < numHoldRows ? holdRows[row].code : -1;
}

cvar_t& setting(int kind, int row)
{
    return *holdRows[za::clamp(row, 0, numHoldRows - 1)].setting[za::clamp(kind, 0, numKinds - 1)];
}

int autoHands(int kind, int row)
{
    return holdRows[za::clamp(row, 0, numHoldRows - 1)].autoHands[za::clamp(kind, 0, numKinds - 1)];
}

int hands(int kind, int code, int* settingOut)
{
    if (settingOut)
    {
        *settingOut = 0;
    }
    if (kind < 0 || kind >= agpose::numKinds)
    {
        return 0;
    }
    kind = kind < numKinds ? kind : 0; // (a kind with no holds of its own, the knight, the death knight: the grunt's)
    for (const HoldRow& w : holdRows)
    {
        if (w.code == code)
        {
            const int s = static_cast<int>(w.setting[kind]->value);
            if (settingOut)
            {
                *settingOut = s == 1 || s == 2 ? s : 0;
            }
            return s == 1 || s == 2 ? s : w.autoHands[kind];
        }
    }
    return 0;
}

bool isGun(int row)
{
    return row >= 0 && row < numHoldRows && holdRows[row].autoClass >= 0;
}

const char* poseLabel(int row)
{
    return row >= 0 && row < numHoldRows ? holdRows[row].poseLabel : "";
}

cvar_t& categorySetting(int kind, int row)
{
    const HoldRow& w = holdRows[za::clamp(row, 0, numHoldRows - 1)];
    cvar_t*        c = w.category[za::clamp(kind, 0, numKinds - 1)];
    return c ? *c : *w.setting[za::clamp(kind, 0, numKinds - 1)]; // (a melee row has none: never asked)
}

int autoClass(int row)
{
    return row >= 0 && row < numHoldRows && holdRows[row].autoClass >= 0 ? holdRows[row].autoClass : agpose::Gun;
}

int poseClass(int kind, int code, int* settingOut)
{
    if (settingOut)
    {
        *settingOut = 0;
    }
    kind = kind >= numKinds && kind < agpose::numKinds ? 0 : kind; // (the knights: the grunt's, as hands())
    for (const HoldRow& w : holdRows)
    {
        if (w.code == code && w.autoClass >= 0 && kind >= 0 && kind < numKinds)
        {
            const int s     = static_cast<int>(w.category[kind]->value);
            const int klass = categoryClass(s, w.autoClass);
            if (settingOut)
            {
                *settingOut = s >= 1 && s <= agpose::numGunCategories ? s : 0;
            }
            return klass;
        }
    }
    return agpose::Gun;
}

void reset()
{
    for (const HoldRow& w : holdRows)
    {
        for (cvar_t* c : w.setting)
        {
            Cvar_SetQuick(c, "0");
        }
        for (cvar_t* c : w.category)
        {
            if (c)
            {
                Cvar_SetQuick(c, "0");
            }
        }
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_agholds_info", holdsInfo_f);
    Cmd_AddCommand("vr_agholds_reset", reset);
}

} // namespace qvr::agholds
