// vr_armourdata.cpp -- see vr_armourdata.hpp (the armour's hand tweaks, quakevr/data/armour.txt).

#include "vr_armourdata.hpp"
#include "vr_process.hpp"
#include "Zancle/Base/Macros.hpp"
#include "vr_agarmor.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "vr_files.hpp"
#include "vr_filestamp.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

#include <stdio.h>

namespace qvr::armourdata
{

namespace
{

struct Entry
{
    za::String name;
    Override   parts[NumParts][NumSides];
};

constexpr int undoMost = 64;
// (a triple key's three bits: offset, rotate, start_offset, end_offset, bulge)
[[nodiscard]] constexpr za::U64 tripleBits(int first)
{
    return fieldBit(first) | fieldBit(first + 1) | fieldBit(first + 2);
}

struct ArmourSettings
{
    za::Vector<Entry>             table;
    za::Vector<za::Vector<Entry>> undoSteps;
    int                           gen = 1;
    char                          pathText[MAX_OSPATH]{};
    za::I64                       fileTime = 0;    // (files::lastWriteTime's stamp of the file last read or written)
    double                        lastLook = -1e9; // (realtime)
    files::StampAsk               look;            // the file's time now, on its way
};
mem::Process<ArmourSettings> settings;

// The file's head: what each value does (written by save, the shipped file's whole text).
constexpr const char* fileHead =
    "// quakevr/data/armour.txt -- the armour's hand tweaks: per wearer kind and piece, laid over what the generator makes\n"
    "// (Quake/vr/vr_armourdata.hpp, vr_agarmor.cpp; docs/vr-port/ARMOUR_STUDIO.md). Nothing here: the generator's armour exactly.\n"
    "// Written by the Armour Studio (Debug > Tools > Armour Studio: Save) or by hand; read again when it changes on disk\n"
    "// (vr_armour_watch) or on vr_armour_reload.\n"
    "//\n"
    "// `kind <name> { <part> { key \"value\" ... } ... }`. Kinds: grunt, enforcer, knight, death_knight, player (every vrbody\n"
    "// build), or a model's path (\"progs/vrbody_bare.mdl\", over its kind's). Parts: cuirass, helmet, pauldron, bracer, thigh,\n"
    "// shin, each limb part's sleeve over its joint (pauldron_sleeve, bracer_sleeve, thigh_sleeve, shin_sleeve). A limb part\n"
    "// is both sides, mirrored (the left's values; the right's the mirror image); <part>_l or <part>_r one side's own, over it.\n"
    "//   offset   \"x y z\"   units along the model's forward, left and up (its rest pose)\n"
    "//   rotate   \"p y r\"   degrees about the model's left, up and forward axes, round the piece's middle\n"
    "//   scale    \"s\"       its size round its middle (1 as made)\n"
    "//   scale_x / scale_y / scale_z \"s\"  its size along the model's forward, left and up alone, times scale (1 as made)\n"
    "//   standoff \"u\"       units further off the skin (below 0 closer)\n"
    "//   start    \"u\"       units its first row of plates starts further along it (towards the waist, hand or foot)\n"
    "//   end      \"u\"       units its last row ends further along it\n"
    "//   rows     \"n\"       its rows of plates (0 the generator's; the cuirass counts its collar row)\n"
    "//   taper_start \"s\"  the plate rows' size round its line at its first row (1 as made), lerped row by row to ...\n"
    "//   taper_end   \"s\"  ... this at its last row (a thigh wider at the hip, narrower at the knee: 1.15 and 0.9)\n"
    "//   leather  \"0\"       a sleeve's leather not drawn at all (1 or unset: drawn)\n"
    "//   hero     \"0\"       its hero plates off, every plate its own (1 or unset: the breastplate, the pauldrons' top row,\n"
    "//                      the elbows' and knees' cops each one plate over several columns; vr_agarmor_hero 0: off everywhere)\n"
    "// (start, end, rows and the tapers: the cuirass and the limbs' plates; not the helmet or the sleeves; leather: the sleeves)\n"
    "// ad_death_guard, ad_crossbow_knight: AD's death guard and crossbow knight, each its own (an old shared ad_knight: both's).\n"
    "// A beast by its model's path (\"progs/dog.mdl\"; Quake/vr/vr_beastarmour.cpp): its pieces cuirass, helmet, pauldron,\n"
    "// bracer, thigh (_l / _r as above), plate8 and plate9 (slots 8 and 9: the rottweiler's croup and collar, the ogre's back\n"
    "// plate and faulds...): offset, rotate, scale, standoff (pushed out from its middle), taper_start / taper_end (along its\n"
    "// bone). Each piece's <part>_sleeve is its leather junction to the piece it joins: leather \"0\" off, taper_start /\n"
    "// taper_end its width at this piece's end and the other's, standoff its thickness, folds, fold_depth, and\n"
    "//   sag      \"u\"       the junction's middle dropped this far (below 0 raised)\n"
    "// Any sleeve (a humanoid's too), its ends: \"start\" the end on the sleeve's own piece, \"end\" the one on the piece it\n"
    "// joins (a humanoid's joint: each end its own piece's sleeve's start_ value, else the other sleeve's end_ value):\n"
    "//   start_offset / end_offset \"x y z\"  that end's ring moved (units along the model's forward, left and up; it rides its piece)\n"
    "//   start_radius / end_radius \"s\"      that end's ring's size round its middle (1 as made)\n"
    "//   start_edge / end_edge \"1\"          a beast's: that end on its piece's far edge (0 or unset: the edge facing the other)\n"
    "//   twist    \"deg\"     the joined piece's end ring turned round the line between the ends (the leather's columns spiral)\n"
    "//   bulge    \"x y z\"   the junction's middle pushed this far this way (the model's axes; nothing at its ends)\n"
    "//   segments \"n\"       its rings less one, 1-8 (0 or unset: as made, from its folds)\n"
    "//   fill     \"1\"       a beast's junction closed all round (its open columns laid round from their neighbours' reach)\n";

[[nodiscard]] Entry* find(const char* name)
{
    for (Entry& e : settings.table)
    {
        if (!ZA_STRCMP(e.name.cStr(), name))
        {
            return &e;
        }
    }
    return nullptr;
}

// A part's name in the file (and its side): "bracer", "bracer_l", "thigh_sleeve_r". False: no such part.
bool partOf(const char* name, int& part, int& side)
{
    const za::SizeT len = ZA_STRLEN(name);
    for (int p = 0; p < NumParts; p++)
    {
        const za::SizeT n = ZA_STRLEN(partNames[p]);
        if (!ZA_STRNCMP(name, partNames[p], n) &&
            (len == n || (limbPart(p) && len == n + 2 && name[n] == '_' && (name[n + 1] == 'l' || name[n + 1] == 'r'))))
        {
            part = p;
            side = len == n ? SideBoth : name[n + 1] == 'l' ? SideLeft : SideRight;
            return true;
        }
    }
    return false;
}

void bump()
{
    settings.gen++;
    agarmor::overridesChanged();
}

[[nodiscard]] bool anySet(const Entry& e)
{
    for (const auto& part : e.parts)
    {
        for (const Override& o : part)
        {
            if (o.has)
            {
                return true;
            }
        }
    }
    return false;
}

// The table as the file has it.
[[nodiscard]] za::String fileText()
{
    za::String out{fileHead};
    char       line[256];
    // (the kinds in their order, then the models)
    za::Vector<const Entry*> order;
    for (const char* k : kindNames)
    {
        const Entry* e = find(k);
        if (e && anySet(*e))
        {
            order.pushBack(e);
        }
    }
    for (const Entry& e : settings.table)
    {
        bool kind = false;
        for (const char* k : kindNames)
        {
            kind = kind || !ZA_STRCMP(k, e.name.cStr());
        }
        if (!kind && anySet(e))
        {
            order.pushBack(&e);
        }
    }
    for (const Entry* e : order)
    {
        q_snprintf(line, sizeof(line), "\nkind \"%s\"\n{\n", e->name.cStr());
        out += line;
        for (int part = 0; part < NumParts; part++)
        {
            for (int side = 0; side < NumSides; side++)
            {
                const Override& o = e->parts[part][side];
                if (!o.has)
                {
                    continue;
                }
                q_snprintf(line,
                           sizeof(line),
                           "    %s%s\n    {\n",
                           partNames[part],
                           side == SideLeft    ? "_l"
                           : side == SideRight ? "_r"
                                               : "");
                out += line;
                // (offset and rotate first, as ever; the sleeves' triples after the single values)
                for (int t = 0; t < 2; t++)
                {
                    const int g = tripleFields[t];
                    if (o.has & tripleBits(g))
                    {
                        q_snprintf(line,
                                   sizeof(line),
                                   "        %s \"%g %g %g\"\n",
                                   tripleNames[t],
                                   static_cast<double>(o.v[g]),
                                   static_cast<double>(o.v[g + 1]),
                                   static_cast<double>(o.v[g + 2]));
                        out += line;
                    }
                }
                for (int f = Scale; f < NumFields; f++)
                {
                    if ((o.has & fieldBit(f)) && tripleFirst(f) < 0)
                    {
                        q_snprintf(line, sizeof(line), "        %s \"%g\"\n", fieldNames[f], static_cast<double>(o.v[f]));
                        out += line;
                    }
                }
                for (int t = 2; t < 5; t++)
                {
                    const int g = tripleFields[t];
                    if (o.has & tripleBits(g))
                    {
                        q_snprintf(line,
                                   sizeof(line),
                                   "        %s \"%g %g %g\"\n",
                                   tripleNames[t],
                                   static_cast<double>(o.v[g]),
                                   static_cast<double>(o.v[g + 1]),
                                   static_cast<double>(o.v[g + 2]));
                        out += line;
                    }
                }
                out += "    }\n";
            }
        }
        out += "}\n";
    }
    return out;
}

// `text` read into `into`. Problems said, the rest read.
void armourdataParse(const char* text, za::Vector<Entry>& into)
{
    const char* data     = text;
    int         problems = 0;
    while ((data = COM_Parse(data)) != nullptr)
    {
        if (ZA_STRCMP(com_token, "kind") != 0)
        {
            Con_Printf("\x02%s: \"%s\": expected \"kind <name>\"\n", settings.pathText, com_token);
            problems++;
            break;
        }
        data = COM_Parse(data);
        if (!data)
        {
            break;
        }
        za::String name{com_token};
        if (!ZA_STRCHR(name.cStr(), '/'))
        {
            bool known = !ZA_STRCMP(name.cStr(), oldAdKnightName); // (migrateAdKnight)
            for (const char* k : kindNames)
            {
                known = known || !ZA_STRCMP(k, name.cStr());
            }
            if (!known)
            {
                Con_Printf(
                    "\x02%s: no kind \"%s\" (grunt, enforcer, knight, death_knight, player, ad_death_guard, "
                    "ad_crossbow_knight, or a model's path)\n",
                    settings.pathText,
                    name.cStr());
                problems++;
            }
        }
        Entry* e = nullptr;
        for (Entry& x : into)
        {
            e = !ZA_STRCMP(x.name.cStr(), name.cStr()) ? &x : e;
        }
        if (!e)
        {
            into.pushBack(Entry{});
            e       = &into.back();
            e->name = name;
        }
        data = COM_Parse(data);
        if (!data || ZA_STRCMP(com_token, "{") != 0)
        {
            Con_Printf("\x02%s: expected \"{\" after kind %s\n", settings.pathText, name.cStr());
            problems++;
            break;
        }
        while ((data = COM_Parse(data)) != nullptr && ZA_STRCMP(com_token, "}") != 0)
        {
            int        part = 0, side = 0;
            const bool known = partOf(com_token, part, side);
            if (!known)
            {
                Con_Printf("\x02%s: kind %s: no part \"%s\": ignored\n", settings.pathText, name.cStr(), com_token);
                problems++;
            }
            data = COM_Parse(data);
            if (!data || ZA_STRCMP(com_token, "{") != 0)
            {
                Con_Printf("\x02%s: expected \"{\" after a part's name\n", settings.pathText);
                problems++;
                return;
            }
            Override  scratch;
            Override& o = known ? e->parts[part][side] : scratch;
            while ((data = COM_Parse(data)) != nullptr && ZA_STRCMP(com_token, "}") != 0)
            {
                za::String key{com_token};
                data = COM_Parse(data);
                if (!data)
                {
                    break;
                }
                float     x[3]{0.f, 0.f, 0.f};
                const int got   = sscanf(com_token, "%f %f %f", &x[0], &x[1], &x[2]);
                int       first = -1;
                for (int t = 0; t < 5; t++)
                {
                    first = key == tripleNames[t] ? tripleFields[t] : first;
                }
                const bool triple = first >= 0;
                if (got != (triple ? 3 : 1))
                {
                    Con_Printf("\x02%s: %s: \"%s\" not %s: ignored\n",
                               settings.pathText,
                               key.cStr(),
                               com_token,
                               triple ? "three numbers" : "a number");
                    problems++;
                    continue;
                }
                if (triple)
                {
                    for (int i = 0; i < 3; i++)
                    {
                        o.v[first + i] = x[i];
                    }
                    o.has |= tripleBits(first);
                    continue;
                }
                int field = -1;
                for (int f = Scale; f < NumFields; f++)
                {
                    field = key == fieldNames[f] && tripleFirst(f) < 0 ? f : field;
                }
                if (field < 0)
                {
                    Con_Printf(
                        "\x02%s: no key \"%s\" (offset, rotate, scale, standoff, start, end, rows, taper_start, taper_end, "
                        "leather, folds, fold_depth, hero, sag, scale_x, scale_y, scale_z, start_offset, end_offset, start_radius, "
                        "end_radius, start_edge, end_edge, twist, bulge, segments, fill): ignored\n",
                        settings.pathText,
                        key.cStr());
                    problems++;
                    continue;
                }
                o.v[field] = x[0];
                o.has |= fieldBit(field);
            }
        }
    }
    if (problems > 0)
    {
        Con_Printf("\x02%s: %d problem%s\n", settings.pathText, problems, problems == 1 ? "" : "s");
    }
}

void reload_f()
{
    const bool found = load();
    Con_Printf("armour: %s %s, %d part%s set\n",
               settings.pathText,
               found ? "read" : "not there (the generator's armour)",
               countSet(),
               countSet() == 1 ? "" : "s");
}

void print_f()
{
    Con_Printf("%s", fileText().cStr());
    Con_Printf("armour: %s, %d part%s set, generation %d\n",
               settings.pathText,
               countSet(),
               countSet() == 1 ? "" : "s",
               settings.gen);
}

// AD's two knights (KindAdDeathGuard, KindAdCrossbow).
constexpr const char* adModels[2] = {"progs/vrdguard.mdl", "progs/vrdcrossbow.mdl"};

// unsharead2 (2026-12-03): an old file's shared "ad_knight" entry read as both AD knights' (each field where that
// kind's own entry sets none: a kind's own value wins), then dropped: the next save writes the two kinds, never
// ad_knight again (one way). Whether there was one.
bool migrateAdKnight(za::Vector<Entry>& into)
{
    int old = -1;
    for (int i = 0; i < static_cast<int>(into.size()); i++)
    {
        old = !ZA_STRCMP(into[i].name.cStr(), oldAdKnightName) ? i : old;
    }
    if (old < 0)
    {
        return false;
    }
    const Entry shared = into[old];
    into.erase(&into[old]);
    for (const int kind : {KindAdDeathGuard, KindAdCrossbow})
    {
        Entry* e = nullptr;
        for (Entry& x : into)
        {
            e = !ZA_STRCMP(x.name.cStr(), kindNames[kind]) ? &x : e;
        }
        if (!e)
        {
            into.pushBack(Entry{});
            e       = &into.back();
            e->name = kindNames[kind];
        }
        for (int part = 0; part < NumParts; part++)
        {
            for (int side = 0; side < NumSides; side++)
            {
                const Override& from = shared.parts[part][side];
                Override&       to   = e->parts[part][side];
                for (int f = 0; f < NumFields; f++)
                {
                    const za::U64 bit = fieldBit(f);
                    if ((from.has & bit) && !(to.has & bit))
                    {
                        to.v[f] = from.v[f];
                        to.has |= bit;
                    }
                }
            }
        }
    }
    return true;
}

// Part `part`, side `side` laid over `out` from `first`, then `second` (either may be null): the most specific wins
// value by value (each entry's side, then its both-sides value, mirrored on the right). Whether anything is set.
bool layerOver(Override& out, int part, int side, const Entry* first, const Entry* second)
{
    const Entry* layers[2] = {first, second};
    for (const Entry* e : layers)
    {
        for (int pass = 0; e && pass < (side == SideBoth ? 1 : 2); pass++)
        {
            const Override& o      = e->parts[part][pass == 0 ? side : SideBoth];
            const bool      mirror = pass == 1 && side == SideRight;
            for (int f = 0; f < NumFields; f++)
            {
                const za::U64 bit = fieldBit(f);
                if ((o.has & bit) && !(out.has & bit))
                {
                    out.v[f] = mirror && mirrored(f) ? -o.v[f] : o.v[f];
                    out.has |= bit;
                }
            }
        }
    }
    return out.has != 0;
}

// (FNV-1a over a piece's values)
[[nodiscard]] za::U32 hashOver(za::U32 h, int key, const Override& o)
{
    h = h == 0 ? 2166136261u : h;
    h = (h ^ static_cast<za::U32>(key)) * 16777619u;
    h = (h ^ static_cast<za::U32>(o.has)) * 16777619u;
    h = (h ^ static_cast<za::U32>(o.has >> 32u)) * 16777619u;
    for (const float x : o.v)
    {
        za::U32 u = 0;
        ZA_MEMCPY(&u, &x, 4);
        h = (h ^ u) * 16777619u;
    }
    return h;
}

} // namespace

int kindOf(const char* model)
{
    if (!model)
    {
        return -1;
    }
    if (!ZA_STRCMP(model, "progs/vrgrunt.mdl") || !ZA_STRCMP(model, "progs/soldier.mdl"))
    {
        return KindGrunt;
    }
    if (!ZA_STRCMP(model, "progs/vrenforcer.mdl") || !ZA_STRCMP(model, "progs/enforcer.mdl"))
    {
        return KindEnforcer;
    }
    if (!ZA_STRCMP(model, "progs/vrknight.mdl"))
    {
        return KindKnight;
    }
    if (!ZA_STRCMP(model, "progs/vrhknight.mdl"))
    {
        return KindDeathKnight;
    }
    if (!ZA_STRCMP(model, adModels[0]))
    {
        return KindAdDeathGuard;
    }
    if (!ZA_STRCMP(model, adModels[1]))
    {
        return KindAdCrossbow;
    }
    return !ZA_STRNCMP(model, "progs/vrbody", 12) ? KindPlayer : -1;
}

void beastPart(int slot, bool sleeve, int& part, int& side)
{
    side = slot >= agarmor::PauldronL && slot <= agarmor::ThighR
               ? ((slot - agarmor::PauldronL) % 2 == 0 ? SideLeft : SideRight)
               : SideBoth;
    if (slot >= agarmor::PauldronL && slot <= agarmor::ThighR)
    {
        part = PartPauldron + (slot - agarmor::PauldronL) / 2 + (sleeve ? PartPauldronSleeve - PartPauldron : 0);
        return;
    }
    part = slot == agarmor::Cuirass  ? (sleeve ? PartCuirassSleeve : PartCuirass)
           : slot == agarmor::Helmet ? (sleeve ? PartHelmetSleeve : PartHelmet)
           : slot == 8               ? (sleeve ? PartPlate8Sleeve : PartPlate8)
                                     : (sleeve ? PartPlate9Sleeve : PartPlate9);
}

bool resolveBeast(const char* model, int slot, bool sleeve, Override& out)
{
    out = Override{};
    for (int f = 0; f < NumFields; f++)
    {
        out.v[f] = fieldDefault(f);
    }
    if (settings.table.empty() || !model || slot < 0 || slot >= agarmor::NumPieces)
    {
        return false;
    }
    int part = 0, side = 0;
    beastPart(slot, sleeve, part, side);
    return layerOver(out, part, side, find(model), nullptr);
}

int beastSleeve(int part)
{
    return part == PartTail         ? PartTailSleeve
           : part == PartPlate8Back ? PartPlate8BackSleeve
           : part >= PartPauldron && part <= PartShin
               ? part + (PartPauldronSleeve - PartPauldron)
               : part;
}

bool resolveBeastPart(const char* model, int part, int side, bool sleeve, Override& out)
{
    out = Override{};
    for (int f = 0; f < NumFields; f++)
    {
        out.v[f] = fieldDefault(f);
    }
    if (settings.table.empty() || !model || part < 0 || part >= NumParts)
    {
        return false;
    }
    return layerOver(out, sleeve ? beastSleeve(part) : part, limbPart(part) ? side : SideBoth, find(model), nullptr);
}

za::U32 beastSignature(const char* model)
{
    za::U32 h = 0;
    for (int piece = 0; piece < agarmor::NumPieces; piece++)
    {
        for (const bool sleeve : {false, true})
        {
            Override o;
            if (resolveBeast(model, piece, sleeve, o))
            {
                h = hashOver(h, piece * 2 + (sleeve ? 1 : 0), o);
            }
        }
    }
    // (the parts with their own tweaks: the ogre's shins by side, the scrag's tail and his lower body's back half)
    for (const int part : {PartShin, PartTail, PartPlate8Back})
    {
        for (int side = SideLeft; side <= SideRight; side++)
        {
            for (const bool sleeve : {false, true})
            {
                Override o;
                if (resolveBeastPart(model, part, side, sleeve, o))
                {
                    h = hashOver(h, 64 + part * 8 + side * 2 + (sleeve ? 1 : 0), o);
                }
            }
        }
    }
    return h;
}

bool resolve(const char* model, int piece, bool sleeve, Override& out)
{
    out = Override{};
    for (int f = 0; f < NumFields; f++)
    {
        out.v[f] = fieldDefault(f);
    }
    if (settings.table.empty() || piece < 0 || piece >= agarmor::NumPieces || (sleeve && piece < agarmor::PauldronL))
    {
        return false;
    }
    const int part = piece == agarmor::Cuirass ? PartCuirass
                     : piece == agarmor::Helmet
                         ? PartHelmet
                         : PartPauldron + (piece - agarmor::PauldronL) / 2 +
                               (sleeve ? PartPauldronSleeve - PartPauldron : 0);
    const int side = piece < agarmor::PauldronL              ? SideBoth
                     : (piece - agarmor::PauldronL) % 2 == 0 ? SideLeft
                                                             : SideRight;
    const int kind = kindOf(model);
    return layerOver(out, part, side, model ? find(model) : nullptr, kind >= 0 ? find(kindNames[kind]) : nullptr);
}

za::U32 signature(const char* model)
{
    za::U32 h = 0;
    for (int piece = 0; piece < agarmor::NumPieces; piece++)
    {
        for (const bool sleeve : {false, true})
        {
            Override o;
            if (resolve(model, piece, sleeve, o))
            {
                h = hashOver(h, piece * 2 + (sleeve ? 1 : 0), o);
            }
        }
    }
    return h;
}

int generation()
{
    return settings.gen;
}

Override* entry(const char* name, int part, int side, bool make)
{
    if (part < 0 || part >= NumParts || side < 0 || side >= NumSides)
    {
        return nullptr;
    }
    Entry* e = find(name);
    if (!e && make)
    {
        settings.table.pushBack(Entry{});
        e       = &settings.table.back();
        e->name = za::String{name};
    }
    return e ? &e->parts[part][side] : nullptr;
}

void clear(const char* name, int part, int side)
{
    Entry* e = find(name);
    for (int p = 0; e && p < NumParts; p++)
    {
        for (int s = 0; s < NumSides; s++)
        {
            e->parts[p][s] = (part < 0 || part == p) && (side < 0 || side == s) ? Override{} : e->parts[p][s];
        }
    }
}

void changed()
{
    bump();
}

void pushUndo()
{
    if (static_cast<int>(settings.undoSteps.size()) >= undoMost)
    {
        settings.undoSteps.erase(&settings.undoSteps[0]);
    }
    settings.undoSteps.pushBack(settings.table);
}

bool popUndo()
{
    if (settings.undoSteps.empty())
    {
        return false;
    }
    settings.table = ZA_MOVE(settings.undoSteps.back());
    settings.undoSteps.popBack();
    bump();
    return true;
}

int undoCount()
{
    return static_cast<int>(settings.undoSteps.size());
}

const char* filePath()
{
    // (quakevr/ in the last base folder that has one, as the game's data files: the file the studio writes is the one read)
    const char* name = vr_armour_file.string && vr_armour_file.string[0] ? vr_armour_file.string : "data/armour.txt";
    return files::quakevrWritePath(name, settings.pathText, sizeof(settings.pathText));
}

bool load()
{
    const char*       path = filePath();
    za::String        text;
    const bool        found = files::readText(path, text);
    za::Vector<Entry> fresh;
    if (found)
    {
        armourdataParse(text.cStr(), fresh);
        if (migrateAdKnight(fresh))
        {
            Con_Printf(
                "%s: the shared ad_knight tweaks read as the death guard's and the crossbow knight's (each its own "
                "from now on; the next Save writes them so)\n",
                path);
        }
    }
    settings.table    = ZA_MOVE(fresh);
    settings.fileTime = files::lastWriteTime(path);
    bump();
    return found;
}

bool save()
{
    const char* path = filePath();
    char        dir[MAX_OSPATH];
    q_strlcpy(dir, path, sizeof(dir));
    char* slash = ZA_STRRCHR(dir, '/');
    if (slash)
    {
        *slash = 0;
        (void)files::createDirectories(dir);
    }
    const bool ok     = files::writeText(path, fileText().cStr());
    settings.fileTime = files::lastWriteTime(path); // (not read again by the watcher: it is what we have)
    return ok;
}

int countSet()
{
    int n = 0;
    for (const Entry& e : settings.table)
    {
        for (const auto& part : e.parts)
        {
            for (const Override& o : part)
            {
                n += o.has ? 1 : 0;
            }
        }
    }
    return n;
}

void init()
{
    Cmd_AddCommand("vr_armour_reload", reload_f);
    Cmd_AddCommand("vr_armour_print", print_f);
    (void)load();
}

void frame()
{
    if (!vr_armour_watch.value)
    {
        return;
    }
    za::I64    t        = 0;
    const bool answered = settings.look.take(t);
    if (realtime - settings.lastLook >= 1.0 || realtime < settings.lastLook)
    {
        settings.lastLook = realtime;
        settings.look.ask(filePath());
    }
    // (another time than the file we have: looked at again, as a save of ours may have come between)
    if (answered && t != settings.fileTime && files::lastWriteTime(filePath()) != settings.fileTime)
    {
        const bool found = load();
        Con_Printf("armour: %s %s, %d part%s set\n",
                   settings.pathText,
                   found ? "changed: read again" : "gone: the generator's armour",
                   countSet(),
                   countSet() == 1 ? "" : "s");
    }
}

} // namespace qvr::armourdata
