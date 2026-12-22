// Shared authored skeleton files. Drawing, swaps and resetting dependent models belong to their consumers.
#include "q_defs.h"
#include "gl_model.h"
#include "vr_rig2.hpp"
#include "vr_rigpaths.hpp"
#include "vr_files.hpp"
#include "vr_asset_cache.hpp"
#include "vr_api_content.h"
#include "common.h"
#include "console.h"
#include "strl_fn.h"
#include "Zancle/Base/Macros.hpp"
#include "vr_name_hash.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/ToString.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include <stdlib.h>

namespace qvr::rig2
{
namespace
{
struct Entry
{
    za::String         model;       // its name
    za::U64            hash{0};     // ... hashed (entryOf): asked for by name several times a humanoid a frame
    za::UniquePtr<Rig> rig;         // null: no file
    int                latched{-2}; // its generation (-1: no file) as a map was last spawned; -2: read since (latch)
};
struct Catalog
{
    za::Vector<Entry> entries;
    auto              members()
    {
        return mem::list(entries);
    }
};
mem::AssetCache<Catalog> catalog{"authored skeleton files"};

// The entry of `modelName`, else nullptr. The hashes compared first: the list holds every model ever asked for, most
// with no file, their names alike for their first letters.
[[nodiscard]] Entry* entryOf(const char* modelName)
{
    const za::U64 hash = qza::NameHash{}(modelName);
    for (Entry& e : catalog.entries)
    {
        if (e.hash == hash && !ZA_STRCMP(e.model.cStr(), modelName))
        {
            return &e;
        }
    }
    return nullptr;
}

// ---- Words of a line ----
struct Words
{
    char        buf[512]{};
    const char* w[64]{};
    int         n{0};
    void        split(const char* s, int len)
    {
        n           = 0;
        const int l = za::min(len, static_cast<int>(sizeof(buf)) - 1);
        ZA_MEMCPY(buf, s, static_cast<za::SizeT>(l));
        buf[l]     = 0;
        char* hash = ZA_STRCHR(buf, '#');
        if (hash)
        {
            *hash = 0;
        }
        char* p = buf;
        while (*p && n < 64)
        {
            while (*p == ' ' || *p == '\t' || *p == '\r')
            {
                *p++ = 0;
            }
            if (!*p)
            {
                break;
            }
            w[n++] = p;
            while (*p && *p != ' ' && *p != '\t' && *p != '\r')
            {
                p++;
            }
        }
    }
    [[nodiscard]] bool is(int i, const char* s) const
    {
        return i < n && !ZA_STRCMP(w[i], s);
    }
    [[nodiscard]] float f(int i) const
    {
        return i < n ? strtof(w[i], nullptr) : 0.f;
    }
    [[nodiscard]] glm::vec3 v3(int i) const
    {
        return glm::vec3{f(i), f(i + 1), f(i + 2)};
    }
    [[nodiscard]] glm::vec2 v2(int i) const
    {
        return glm::vec2{f(i), f(i + 1)};
    }
};


void num(za::String& out, float v)
{
    char t[32];
    q_snprintf(t, sizeof(t), " %.6g", za::abs(v) < 5e-7f ? 0.f : v);
    out += t;
}

void vec(za::String& out, const glm::vec3& v)
{
    num(out, v.x);
    num(out, v.y);
    num(out, v.z);
}

void filePath(const char* model, char* out, int size)
{
    char base[64], root[MAX_OSPATH];
    rigdata::baseName(model, base, sizeof(base));
    rigdata::rootDir(root, sizeof(root));
    q_snprintf(out, static_cast<za::SizeT>(size), "%s/rigs/%s.rig2.txt", root, base);
}

// A model's rig file's text (vr_rigdata_dir's, else the game folder's: the tests' folder has none); `path` where.
[[nodiscard]] bool readFileOf(const char* model, za::String& text, char* path, int size)
{
    filePath(model, path, size);
    if (files::readText(path, text))
    {
        return true;
    }
    char base[64], game[MAX_OSPATH];
    rigdata::baseName(model, base, sizeof(base));
    VR_QuakeVRGameDir(game, sizeof(game));
    q_snprintf(path, static_cast<za::SizeT>(size), "%s/rigs/%s.rig2.txt", game, base);
    return files::readText(path, text);
}

} // namespace

bool latchChanges()
{
    // (A rig first read since the last spawn is no change: what was made from it was made from it. Counted as one
    // until testdebt, the first map's rig read in play made the next map's spawn reset every armed humanoid's arms,
    // legs, body and ragdoll rigs: that map played apart from the ones after it.)
    bool changed = false;
    for (Entry& e : catalog.entries)
    {
        const int now = e.rig ? e.rig->generation : -1;
        changed       = changed || (e.latched != -2 && e.latched != now);
        e.latched     = now;
    }
    return changed;
}

// ---- The file ----

bool read(const char* text, Rig& out, za::String& error)
{
    Words words;
    out.numBones = 0;
    out.weights.clear();
    out.posesFrom.clear();
    const char* p      = text;
    int         line   = 0;
    bool        header = false;
    char        msg[160];
    while (*p)
    {
        const char* e   = ZA_STRCHR(p, '\n');
        const int   len = e ? static_cast<int>(e - p) : static_cast<int>(ZA_STRLEN(p));
        words.split(p, len);
        p += len + (e ? 1 : 0);
        line++;
        const Words& w = words;
        if (w.n == 0)
        {
            continue;
        }
        if (w.is(0, "qvrrig2"))
        {
            header = true;
        }
        else if (w.is(0, "model") && w.n >= 2)
        {
            out.model = w.w[1];
        }
        else if (w.is(0, "poses_from") && w.n >= 2)
        {
            out.posesFrom = w.w[1];
        }
        else if (w.is(0, "bone") && w.n >= 4)
        {
            if (out.numBones >= maxBones)
            {
                q_snprintf(msg, sizeof(msg), "line %d: more than %d bones", line, maxBones);
                error = msg;
                return false;
            }
            Bone& b = out.bones[out.numBones];
            b       = Bone{};
            q_strlcpy(b.name, w.w[1], sizeof(b.name));
            b.parent = w.is(2, "-") ? -1 : boneByName(out, w.w[2]);
            if (!w.is(2, "-") && b.parent < 0)
            {
                q_snprintf(msg, sizeof(msg), "line %d: bone %s: no parent %s before it", line, w.w[1], w.w[2]);
                error = msg;
                return false;
            }
            b.joint = w.is(3, "ball")    ? Joint::Ball
                      : w.is(3, "hinge") ? Joint::Hinge
                      : w.is(3, "fixed") ? Joint::Fixed
                                         : Joint::Root;
            for (int i = 4; i < w.n; i++)
            {
                if (w.is(i, "pivot"))
                {
                    b.pivot = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "end"))
                {
                    b.end = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "neutral"))
                {
                    b.neutral = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "fwd"))
                {
                    b.fwd = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "side"))
                {
                    b.side = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "axis"))
                {
                    b.axis = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "swingx"))
                {
                    b.swingX = w.v2(i + 1);
                    i += 2;
                }
                else if (w.is(i, "swingy"))
                {
                    b.swingY = w.v2(i + 1);
                    i += 2;
                }
                else if (w.is(i, "twist"))
                {
                    b.twist = w.v2(i + 1);
                    i += 2;
                }
                else if (w.is(i, "range"))
                {
                    b.range = w.v2(i + 1);
                    i += 2;
                }
            }
            out.numBones++;
        }
        else if (w.is(0, "w") && w.n >= 4)
        {
            const int v = atoi(w.w[1]);
            if (v < 0 || v > 65535)
            {
                continue;
            }
            if (static_cast<int>(out.weights.size()) <= v)
            {
                out.weights.resize(static_cast<za::SizeT>(v + 1));
            }
            Weights& ws = out.weights[static_cast<za::SizeT>(v)];
            ws          = Weights{};
            for (int i = 2; i + 1 < w.n && ws.n < maxWeights; i += 2)
            {
                const int bo = boneByName(out, w.w[i]);
                if (bo < 0)
                {
                    q_snprintf(msg, sizeof(msg), "line %d: vertex %d: no bone %s", line, v, w.w[i]);
                    error = msg;
                    return false;
                }
                ws.bone[ws.n] = bo;
                ws.w[ws.n]    = w.f(i + 1);
                ws.n++;
            }
        }
    }
    if (!header || out.numBones == 0)
    {
        error = header ? "no bones" : "not a qvrrig2 file";
        return false;
    }
    out.generation++;
    return true;
}

void write(const Rig& rig, za::String& out)
{
    out.clear();
    out += "qvrrig2 1\nmodel ";
    out += rig.model;
    out += "\n# Made by Misc/quakevr/make_rig2.py (its header: the method), edited in the Rig Studio (Range of Motion); hand-editable.\n";
    out += "# Model units, x forward, y left, z up; degrees. bone <name> <parent|-> <root|ball|hinge|fixed> pivot <xyz> end <xyz>\n";
    out += "#   ball: neutral <xyz> fwd <xyz> side <xyz> swingx <min max> swingy <min max> twist <min max>\n";
    out += "#   hinge: axis <xyz> range <min max> (its bend from straight; the rest pose's own bend measured)\n";
    out += "# w <vertex> <bone> <weight> ... (up to 4, summing to 1)\n";
    if (!rig.posesFrom.empty())
    {
        out += "poses_from ";
        out += rig.posesFrom;
        out += "\n";
    }
    for (int b = 0; b < rig.numBones; b++)
    {
        const Bone& bone = rig.bones[b];
        out += "bone ";
        out += bone.name;
        out += " ";
        out += bone.parent >= 0 ? rig.bones[bone.parent].name : "-";
        out += bone.joint == Joint::Ball    ? " ball"
               : bone.joint == Joint::Hinge ? " hinge"
               : bone.joint == Joint::Fixed ? " fixed"
                                            : " root";
        out += " pivot";
        vec(out, bone.pivot);
        out += " end";
        vec(out, bone.end);
        if (bone.joint == Joint::Ball)
        {
            out += " neutral";
            vec(out, bone.neutral);
            out += " fwd";
            vec(out, bone.fwd);
            out += " side";
            vec(out, bone.side);
            out += " swingx";
            num(out, bone.swingX.x);
            num(out, bone.swingX.y);
            out += " swingy";
            num(out, bone.swingY.x);
            num(out, bone.swingY.y);
            out += " twist";
            num(out, bone.twist.x);
            num(out, bone.twist.y);
        }
        else if (bone.joint == Joint::Hinge)
        {
            out += " axis";
            vec(out, bone.axis);
            out += " range";
            num(out, bone.range.x);
            num(out, bone.range.y);
        }
        out += "\n";
    }
    for (za::SizeT v = 0; v < rig.weights.size(); v++)
    {
        const Weights& w = rig.weights[v];
        out += "w ";
        out += za::toString(static_cast<int>(v));
        for (int i = 0; i < w.n; i++)
        {
            out += " ";
            out += rig.bones[w.bone[i]].name;
            num(out, w.w[i]);
        }
        out += "\n";
    }
}

bool save(Rig& rig, za::String& pathOut)
{
    char path[MAX_OSPATH], dir[MAX_OSPATH], root[MAX_OSPATH];
    filePath(rig.model.cStr(), path, sizeof(path));
    rigdata::rootDir(root, sizeof(root));
    q_snprintf(dir, sizeof(dir), "%s/rigs", root);
    files::createDirectories(dir);
    za::String text;
    write(rig, text);
    pathOut = path;
    if (!files::writeText(path, text.toStringView()))
    {
        return false;
    }
    rig.path = path;
    return true;
}

Rig* rigFor(const qmodel_t* model)
{
    return model ? rigForName(model->name) : nullptr;
}

bool sameBones(const Rig& a, const Rig& b)
{
    if (a.numBones != b.numBones)
    {
        return false;
    }
    for (int i = 0; i < a.numBones; i++)
    {
        const Bone& x = a.bones[i];
        const Bone& y = b.bones[i];
        if (ZA_STRCMP(x.name, y.name) != 0 || x.parent != y.parent || x.joint != y.joint)
        {
            return false;
        }
    }
    return true;
}

bool peek(const char* modelName, Rig& out)
{
    if (!modelName || !modelName[0])
    {
        return false;
    }
    if (const Entry* e = entryOf(modelName))
    {
        if (e->rig)
        {
            out = *e->rig;
        }
        return e->rig != nullptr;
    }
    char       path[MAX_OSPATH];
    za::String text, err;
    if (!readFileOf(modelName, text, path, sizeof(path)) || !read(text.cStr(), out, err))
    {
        return false;
    }
    out.path  = path;
    out.model = modelName;
    return true;
}

Rig* rigForName(const char* modelName)
{
    if (!modelName || !modelName[0])
    {
        return nullptr;
    }
    if (Entry* known = entryOf(modelName))
    {
        return known->rig.get();
    }
    Entry e;
    e.model = modelName;
    e.hash  = qza::NameHash{}(modelName);
    char       path[MAX_OSPATH];
    za::String text, err;
    if (!readFileOf(modelName, text, path, sizeof(path)))
    {
        catalog.entries.pushBack(ZA_MOVE(e));
        return nullptr;
    }
    za::UniquePtr<Rig> r = za::makeUnique<Rig>();
    if (!read(text.cStr(), *r, err))
    {
        Con_Printf("rig2: %s: %s\n", path, err.cStr());
        catalog.entries.pushBack(ZA_MOVE(e));
        return nullptr;
    }
    r->path  = path;
    r->model = modelName;
    e.rig    = ZA_MOVE(r);
    Rig* out = e.rig.get();
    catalog.entries.pushBack(ZA_MOVE(e));
    return out;
}

void reload()
{
    // (the rigs are owned here: pointers handed out are stale after this; the studio asks again each frame)
    for (Entry& e : catalog.entries)
    {
        if (!e.rig)
        {
            continue;
        }
        char path[MAX_OSPATH];
        q_strlcpy(path, e.rig->path.cStr(), sizeof(path));
        za::String text, err;
        if (files::readText(path, text))
        {
            Rig fresh;
            fresh.generation = e.rig->generation;
            if (read(text.cStr(), fresh, err))
            {
                fresh.path  = e.rig->path;
                fresh.model = e.model;
                *e.rig      = ZA_MOVE(fresh);
            }
            else
            {
                Con_Printf("rig2: %s: %s\n", path, err.cStr());
            }
        }
    }
    za::Vector<Entry> kept;
    for (Entry& e : catalog.entries)
    {
        if (e.rig)
        {
            kept.pushBack(ZA_MOVE(e));
        }
    }
    catalog.entries = ZA_MOVE(kept); // (the models without one are looked for again)
}

} // namespace qvr::rig2
