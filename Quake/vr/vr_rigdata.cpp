// vr_rigdata.cpp -- the rigs' and animations' override data: see vr_rigdata.hpp.

#include "vr_rigdata.hpp"
#include "q_types.h"
#include "cvars/vr_cvars_misc_r.hpp"
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "modelgen.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strrchr.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "vr_api_content.h"
#include "vr_files.hpp"
#include "vr_mem.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rig2.hpp"
#include "vr_rigpose.hpp"
#include "vr_testkit.hpp"
#include "vr_geom.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/ToString.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>

#include <stdio.h>
#include <stdlib.h>

using namespace qvr;

namespace
{

using geom::deg;
using geom::pi;

// One model's entry (read when first asked for; `none`: it has no files).
struct Entry
{
    const qmodel_t*                   model{nullptr};
    bool                              none{false};
    za::UniquePtr<rigdata::ModelData> data;
};
struct Registry
{
    za::Vector<Entry> entries;
    auto              members()
    {
        return mem::list(entries);
    }
};
mem::Cache<Registry> registry{"rig data", mem::GameDirChange};
// Whether any entry has tracks or sequences (the game's layer: rigseq.cpp).
struct RegistryState
{
    bool animation{false};
};
RegistryState regState;

void recount()
{
    regState.animation = false;
    for (const Entry& e : registry.entries)
    {
        if (e.data && (!e.data->overrides.empty() || !e.data->seqs.empty() || !e.data->poses.empty()))
        {
            regState.animation = regState.animation || !e.data->overrides.empty() || !e.data->seqs.empty();
        }
    }
}

// ---- Text ----

// A number as written (%.6g; -0 as 0).
void num(za::String& out, float v)
{
    char b[32];
    q_snprintf(b, sizeof(b), " %.6g", v == 0.f ? 0.f : v);
    out += b;
}
void vec3(za::String& out, const glm::vec3& v)
{
    num(out, v.x);
    num(out, v.y);
    num(out, v.z);
}

// A name for the files: letters, digits, '_', '-', '.' (anything else '_'); "" -> "unnamed".
void cleanName(const char* in, char* out, int size)
{
    int n = 0;
    for (const char* p = in; *p && n < size - 1; p++)
    {
        const char c  = *p;
        const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' ||
                        c == '-' || c == '.';
        out[n++]      = ok ? c : '_';
    }
    out[n] = 0;
    if (n == 0)
    {
        q_strlcpy(out, "unnamed", static_cast<za::SizeT>(size));
    }
}

// A line's words (whitespace separated), up to 24.
struct Words
{
    char        buf[512]{};
    const char* w[24]{};
    int         n{0};
    void        split(const char* line, int len)
    {
        len = za::min(len, static_cast<int>(sizeof(buf)) - 1);
        ZA_MEMCPY(buf, line, static_cast<za::SizeT>(len));
        buf[len] = 0;
        n        = 0;
        char* p  = buf;
        while (*p && n < 24)
        {
            while (*p == ' ' || *p == '\t' || *p == '\r')
            {
                *p++ = 0;
            }
            if (!*p || *p == '#')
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
    [[nodiscard]] const char* s(int i) const
    {
        return i < n ? w[i] : "";
    }
};

[[nodiscard]] int boneByName(const ragdoll::Rig& rig, const char* name)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        if (!ZA_STRCMP(rig.bones[b].name, name))
        {
            return b;
        }
    }
    return -1;
}

[[nodiscard]] rigdata::Interp interpOf(const char* s)
{
    if (!ZA_STRCMP(s, "linear"))
    {
        return rigdata::Interp::Linear;
    }
    if (!ZA_STRCMP(s, "step"))
    {
        return rigdata::Interp::Step;
    }
    return rigdata::Interp::Smooth;
}

// The authored rig's files (ModelData::authored): each bone's keys in its own frame (rig2::keyAxes; the model's axes
// otherwise), written to 0.001 (a file read and written again the same: the frames' turn and back off by ~1e-5).
struct KeyAxes
{
    bool      on{false};
    glm::mat3 m[rigdata::maxBones]{};

    [[nodiscard]] glm::vec3 toFile(int b, const glm::vec3& v) const
    {
        if (!on || b < 0 || b >= rigdata::maxBones)
        {
            return v;
        }
        const glm::vec3 f = glm::transpose(m[b]) * v;
        return glm::vec3{snap(f.x), snap(f.y), snap(f.z)};
    }
    [[nodiscard]] glm::vec3 fromFile(int b, const glm::vec3& v) const
    {
        return on && b >= 0 && b < rigdata::maxBones ? m[b] * v : v;
    }
    [[nodiscard]] static float snap(float x)
    {
        return za::floor(x * 1000.f + 0.5f) / 1000.f;
    }
};

[[nodiscard]] KeyAxes keyAxesOf(const ragdoll::Rig& rig)
{
    KeyAxes          k;
    const rig2::Rig* a = rig.authored && rig.model ? rig2::rigFor(rig.model) : nullptr;
    if (!a || a->numBones != rig.numBones)
    {
        return k;
    }
    k.on = true;
    for (int b = 0; b < rig.numBones && b < rigdata::maxBones; b++)
    {
        k.m[b] = rig2::keyAxes(*a, b);
    }
    return k;
}

void writeTrack(za::String& out, const rigdata::Track& t, const ragdoll::Rig& rig, const char* indent, const KeyAxes& ax)
{
    out += indent;
    out += "track ";
    out += t.bone >= 0 && t.bone < rig.numBones ? rig.bones[t.bone].name : "?";
    out += "\n";
    for (const rigdata::Key& k : t.keys)
    {
        out += indent;
        out += "  key";
        num(out, k.frame);
        out += " ";
        out += rigdata::interpName(k.interp);
        vec3(out, ax.toFile(t.bone, k.value.rot));
        vec3(out, ax.toFile(t.bone, k.value.off));
        out += "\n";
    }
    out += indent;
    out += "end\n";
}

// Lines of `text` in turn: f(words) -> false stops.
template <typename F>
void forLines(const char* text, F&& f)
{
    const char* p = text;
    Words       w;
    while (*p)
    {
        const char* e   = ZA_STRCHR(p, '\n');
        const int   len = e ? static_cast<int>(e - p) : static_cast<int>(ZA_STRLEN(p));
        w.split(p, len);
        if (w.n > 0 && !f(w))
        {
            return;
        }
        p += len + (e ? 1 : 0);
    }
}

// A track's keys read until its `end` (the parser's state).
struct TrackReader
{
    rigdata::Track* track{nullptr};
    const KeyAxes*  ax{nullptr};
    bool            key(const Words& w)
    {
        if (!track || !w.is(0, "key") || w.n < 9)
        {
            return false;
        }
        rigdata::Key k;
        k.frame     = w.f(1);
        k.interp    = interpOf(w.s(2));
        k.value.rot = ax ? ax->fromFile(track->bone, w.v3(3)) : w.v3(3);
        k.value.off = ax ? ax->fromFile(track->bone, w.v3(6)) : w.v3(6);
        track->keys.pushBack(k);
        return true;
    }
};

void sortKeys(rigdata::Track& t)
{
    // (insertion: few keys, stable)
    for (za::SizeT i = 1; i < t.keys.size(); i++)
    {
        for (za::SizeT j = i; j > 0 && t.keys[j].frame < t.keys[j - 1].frame; j--)
        {
            const rigdata::Key tmp = t.keys[j];
            t.keys[j]              = t.keys[j - 1];
            t.keys[j - 1]          = tmp;
        }
    }
}

// ---- The rig's refit (the bones whose vertices changed: Horn's rigid fit, as vr_ragdoll.cpp's) ----

glm::quat largestEigenQuat(float n[4][4])
{
    float v[4][4] = {{1.f, 0.f, 0.f, 0.f}, {0.f, 1.f, 0.f, 0.f}, {0.f, 0.f, 1.f, 0.f}, {0.f, 0.f, 0.f, 1.f}};
    for (int sweep = 0; sweep < 24; sweep++)
    {
        float off = 0.f;
        for (int p = 0; p < 4; p++)
        {
            for (int q = p + 1; q < 4; q++)
            {
                off += n[p][q] * n[p][q];
            }
        }
        if (off < 1e-18f)
        {
            break;
        }
        for (int p = 0; p < 3; p++)
        {
            for (int q = p + 1; q < 4; q++)
            {
                if (za::abs(n[p][q]) < 1e-20f)
                {
                    continue;
                }
                const float theta = (n[q][q] - n[p][p]) / (2.f * n[p][q]);
                const float t     = (theta >= 0.f ? 1.f : -1.f) / (za::abs(theta) + za::sqrt(theta * theta + 1.f));
                const float c = 1.f / za::sqrt(t * t + 1.f), s = t * c;
                for (int k = 0; k < 4; k++)
                {
                    const float a = n[k][p], b = n[k][q];
                    n[k][p] = c * a - s * b;
                    n[k][q] = s * a + c * b;
                }
                for (int k = 0; k < 4; k++)
                {
                    const float a = n[p][k], b = n[q][k];
                    n[p][k] = c * a - s * b;
                    n[q][k] = s * a + c * b;
                }
                for (int k = 0; k < 4; k++)
                {
                    const float a = v[k][p], b = v[k][q];
                    v[k][p] = c * a - s * b;
                    v[k][q] = s * a + c * b;
                }
            }
        }
    }
    int best = 0;
    for (int i = 1; i < 4; i++)
    {
        if (n[i][i] > n[best][best])
        {
            best = i;
        }
    }
    const glm::quat q{v[0][best], v[1][best], v[2][best], v[3][best]};
    const float     len = glm::length(q);
    return len > 1e-12f ? q / len : glm::quat{1.f, 0.f, 0.f, 0.f};
}

struct Fit
{
    glm::vec3 sa{0.f}, sb{0.f};
    float     s[3][3]{};
    int       n{0};
    void      add(const glm::vec3& a, const glm::vec3& b)
    {
        sa += a;
        sb += b;
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                s[i][j] += a[i] * b[j];
            }
        }
        n++;
    }
    void solve(glm::quat& rot, glm::vec3& pos) const
    {
        if (n == 0)
        {
            rot = glm::quat{1.f, 0.f, 0.f, 0.f};
            pos = glm::vec3{0.f};
            return;
        }
        const float     inv = 1.f / static_cast<float>(n);
        const glm::vec3 ca = sa * inv, cb = sb * inv;
        float           m[3][3];
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                m[i][j] = s[i][j] - static_cast<float>(n) * ca[i] * cb[j];
            }
        }
        const float sxx = m[0][0], sxy = m[0][1], sxz = m[0][2], syx = m[1][0], syy = m[1][1], syz = m[1][2],
                    szx = m[2][0], szy = m[2][1], szz = m[2][2];
        float       N[4][4] = {{sxx + syy + szz, syz - szy, szx - sxz, sxy - syx},
                               {syz - szy, sxx - syy - szz, sxy + syx, szx + sxz},
                               {szx - sxz, sxy + syx, -sxx + syy - szz, syz + szy},
                               {sxy - syx, szx + sxz, syz + szy, -sxx - syy + szz}};
        rot                 = largestEigenQuat(N);
        pos                 = cb - rot * ca;
    }
};

[[nodiscard]] glm::vec3 poseVert(const aliashdr_t* hdr, int pose, int v)
{
    const auto* base = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    const trivertx_t& t = base[static_cast<za::SizeT>(pose) * static_cast<za::SizeT>(hdr->numverts) + static_cast<za::SizeT>(v)];
    return glm::vec3{t.v[0], t.v[1], t.v[2]} * glm::vec3{hdr->scale[0], hdr->scale[1], hdr->scale[2]} +
           geom::vec(hdr->scale_origin);
}

// The bones `changed` (bits) of `rig` fitted again to their vertices (each pose), their points (hull) and the
// triangles' bones made again.
void refit(ragdoll::Rig& rig, const aliashdr_t* hdr, za::U32 changed)
{
    const int nv = rig.numVerts;
    for (int b = 0; b < rig.numBones; b++)
    {
        if (!(changed & (1u << b)))
        {
            continue;
        }
        rig.bones[b].points.clear();
        for (int v = 0; v < nv; v++)
        {
            if (rig.vertBone[static_cast<za::SizeT>(v)] != b)
            {
                continue;
            }
            const glm::vec3 p    = poseVert(hdr, 0, v);
            bool            seen = false;
            for (const glm::vec3& q : rig.bones[b].points)
            {
                seen = seen || q == p;
            }
            if (!seen)
            {
                rig.bones[b].points.pushBack(p);
            }
        }
        for (int p = 0; p < rig.numPoses; p++)
        {
            Fit       fit;
            glm::vec3 first{0.f};
            bool      same = true;
            for (int v = 0; v < nv; v++)
            {
                if (rig.vertBone[static_cast<za::SizeT>(v)] != b)
                {
                    continue;
                }
                const glm::vec3 q = poseVert(hdr, p, v);
                if (fit.n == 0)
                {
                    first = q;
                }
                same = same && q == first;
                fit.add(poseVert(hdr, 0, v), q);
            }
            if (fit.n < 3)
            {
                continue; // (too few to fit: its old motion kept)
            }
            const za::SizeT at = static_cast<za::SizeT>(p * rig.numBones + b);
            fit.solve(rig.poseRot[at], rig.posePos[at]);
            if (at < rig.poseHidden.size())
            {
                rig.poseHidden[at] = same ? 1 : 0;
            }
        }
    }
    if (!hdr->numindexes)
    {
        return;
    }
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    rig.triBones.clear();
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        za::U32 bits = 0;
        for (int k = 0; k < 3; k++)
        {
            const int v = za::clamp(static_cast<int>(desc[idx[i + k]].vertindex), 0, nv - 1);
            bits |= 1u << rig.vertBone[static_cast<za::SizeT>(v)];
        }
        bool seen = false;
        for (const za::U32 t : rig.triBones)
        {
            seen = seen || t == bits;
        }
        if (!seen)
        {
            rig.triBones.pushBack(bits);
        }
    }
}


// The other models read this map whose files are `base` too (shared poses, filesBase), authored: their entries.
template <typename F>
void forSharers(const qmodel_t* model, const za::String& base, F&& f)
{
    for (Entry& o : registry.entries)
    {
        if (o.model == model || !o.model)
        {
            continue;
        }
        const ragdoll::Rig* rig = ragdoll::rigFor(const_cast<qmodel_t*>(o.model));
        if (!rig || !rig->authored)
        {
            continue;
        }
        char b[64];
        if (o.data)
        {
            q_strlcpy(b, o.data->base.cStr(), sizeof(b));
        }
        else
        {
            rigdata::filesBase(o.model->name, b, sizeof(b));
        }
        if (!ZA_STRCMP(b, base.cStr()))
        {
            f(o, *rig);
        }
    }
}

// A sharer given the published data as its files would give it (written on one rig, read on the other: each key in its
// bone's own frame, so the same turns of the same joints).
void shareTo(Entry& o, const ragdoll::Rig& dst, const ragdoll::Rig& src, const rigdata::ModelData& m)
{
    za::UniquePtr<rigdata::ModelData> d = za::makeUnique<rigdata::ModelData>();
    d->model                            = o.model->name;
    d->base                             = m.base;
    d->sharedFrom                       = m.sharedFrom.empty() ? m.model : m.sharedFrom;
    d->authored                         = true;
    for (int b = 0; b < dst.numBones; b++)
    {
        d->boneName[b] = dst.bones[b].name;
    }
    za::String text, err;
    rigdata::writeRig(m, src, text);
    if (rigdata::readRig(text.cStr(), dst, *d, err))
    {
        d->haveRigFile = m.haveRigFile;
    }
    d->model = o.model->name;
    for (const rigdata::Sequence& s : m.seqs)
    {
        rigdata::Sequence s2;
        rigdata::writeSequence(m, s, src, text);
        if (rigdata::readSequence(text.cStr(), dst, s2, err))
        {
            d->seqs.pushBack(ZA_MOVE(s2));
        }
    }
    if (!ZA_STRCMP(d->sharedFrom.cStr(), d->model.cStr()))
    {
        d->sharedFrom.clear(); // (the master's own)
    }
    o.data = ZA_MOVE(d);
    o.none = false;
}


void loadEntry(Entry& e)
{
    e.none = true;
    e.data.reset();
    if (!e.model)
    {
        return;
    }
    ragdoll::Rig* rig = const_cast<ragdoll::Rig*>(ragdoll::rigFor(const_cast<qmodel_t*>(e.model)));
    if (!rig)
    {
        return;
    }
    char                              base[64], path[MAX_OSPATH], dir[MAX_OSPATH];
    za::UniquePtr<rigdata::ModelData> m = za::makeUnique<rigdata::ModelData>();
    if (rig->authored)
    {
        rigdata::filesBase(e.model->name, base, sizeof(base), &m->sharedFrom); // (poses_from: another's files)
        // (another model on the same files has them already, maybe with the studio's unsaved edits: theirs)
        for (Entry& o : registry.entries)
        {
            const bool          same = o.model && o.model != e.model && o.data && o.data->authored &&
                                       !ZA_STRCMP(o.data->base.cStr(), base);
            const ragdoll::Rig* src  = same ? ragdoll::rigFor(const_cast<qmodel_t*>(o.model)) : nullptr;
            if (src && src->authored)
            {
                shareTo(e, *rig, *src, *o.data);
                return;
            }
        }
    }
    else
    {
        rigdata::baseName(e.model->name, base, sizeof(base));
    }
    m->model = e.model->name;
    m->base  = base;
    for (int b = 0; b < rig->numBones; b++)
    {
        m->boneName[b] = rig->bones[b].name;
    }
    bool any    = false;
    m->authored = rig->authored; // (the authored rig's own files)
    rigdata::rigPath(base, path, sizeof(path), rig->authored);
    za::String text, err;
    if (files::readText(path, text))
    {
        if (rigdata::readRig(text.cStr(), *rig, *m, err))
        {
            m->model       = e.model->name; // (a shared file names the model it is: this one keeps its own)
            m->haveRigFile = true;
            any            = true;
        }
        else
        {
            Con_Printf("rigdata: %s: %s\n", path, err.cStr());
        }
    }
    rigdata::animDir(base, dir, sizeof(dir));
    if (files::isDirectory(dir))
    {
        za::Vector<za::String> names;
        const char*            suffix = rig->authored ? ".anim2.txt" : ".anim.txt";
        const za::SizeT        sn     = ZA_STRLEN(suffix);
        files::forEachEntry(dir,
                            [&](const char* name, bool isDir)
        {
            const za::SizeT n = ZA_STRLEN(name);
            if (!isDir && n > sn && !ZA_STRCMP(name + n - sn, suffix))
            {
                names.pushBack(za::String{name});
            }
        });
        // (in name order: the same on every system)
        for (za::SizeT i = 1; i < names.size(); i++)
        {
            for (za::SizeT j = i; j > 0 && ZA_STRCMP(names[j].cStr(), names[j - 1].cStr()) < 0; j--)
            {
                za::String t = names[j];
                names[j]     = names[j - 1];
                names[j - 1] = t;
            }
        }
        for (const za::String& n : names)
        {
            q_snprintf(path, sizeof(path), "%s/%s", dir, n.cStr());
            za::String        t2, e2;
            rigdata::Sequence s;
            if (files::readText(path, t2) && rigdata::readSequence(t2.cStr(), *rig, s, e2))
            {
                m->seqs.pushBack(ZA_MOVE(s));
                any = true;
            }
            else
            {
                Con_Printf("rigdata: %s: %s\n", path, e2.empty() ? "could not be read" : e2.cStr());
            }
        }
    }
    if (any)
    {
        e.none = false;
        e.data = ZA_MOVE(m);
        if (developer.value)
        {
            Con_Printf("rigdata: %s: rig file %s, %d sequences\n",
                       e.model->name,
                       e.data->haveRigFile ? "read" : "none",
                       static_cast<int>(e.data->seqs.size()));
        }
    }
}

[[nodiscard]] Entry* entryOf(const qmodel_t* model, bool load)
{
    for (Entry& e : registry.entries)
    {
        if (e.model == model)
        {
            return &e;
        }
    }
    if (!load)
    {
        return nullptr;
    }
    registry.entries.pushBack(Entry{});
    Entry& e = registry.entries.back();
    e.model  = model;
    loadEntry(e);
    recount();
    return &e;
}

} // namespace

namespace qvr::rigdata
{

glm::quat toQuat(const glm::vec3& rotDeg)
{
    return rigpose::fromVector(rotDeg * deg);
}

glm::vec3 toRotDeg(const glm::quat& q)
{
    return rigpose::toVector(q) / deg;
}

rigpose::Rigid toRigid(const Local& l, const glm::vec3& c)
{
    rigpose::Rigid r;
    r.rot = toQuat(l.rot);
    r.pos = c + l.off - r.rot * c;
    return r;
}

Local fromRigid(const rigpose::Rigid& r, const glm::vec3& c)
{
    Local l;
    l.rot = toRotDeg(r.rot);
    l.off = rigpose::apply(r, c) - c;
    return l;
}

rigpose::Rigid compose(const rigpose::Rigid& a, const rigpose::Rigid& b)
{
    rigpose::Rigid r;
    r.rot = glm::normalize(a.rot * b.rot);
    r.pos = a.rot * b.pos + a.pos;
    return r;
}

rigpose::Rigid inverse(const rigpose::Rigid& a)
{
    rigpose::Rigid r;
    r.rot = glm::inverse(a.rot);
    r.pos = -(r.rot * a.pos);
    return r;
}

rigpose::Rigid lerp(const rigpose::Rigid& a, const rigpose::Rigid& b, float t)
{
    rigpose::Rigid r;
    r.rot = glm::normalize(glm::slerp(a.rot, b.rot, t));
    r.pos = glm::mix(a.pos, b.pos, t);
    return r;
}

const char* interpName(Interp i)
{
    switch (i)
    {
        case Interp::Linear:
            return "linear";
        case Interp::Step:
            return "step";
        default:
            return "smooth";
    }
}

float seconds(const Sequence& s)
{
    return static_cast<float>(za::max(s.length, 1)) / za::max(s.fps, 0.01f);
}

void baseName(const char* model, char* out, int size)
{
    const char* slash = ZA_STRRCHR(model, '/');
    const char* b     = slash ? slash + 1 : model;
    char        tmp[64];
    q_strlcpy(tmp, b, sizeof(tmp));
    char* dot = ZA_STRRCHR(tmp, '.');
    if (dot)
    {
        *dot = 0;
    }
    cleanName(tmp, out, size);
}

void rootDir(char* out, int size)
{
    // (Quake VR's folder, also under a mod: "-game quakevr -game <mod>", ROUND26 "nogamedir")
    char game[MAX_OSPATH];
    VR_QuakeVRGameDir(game, sizeof(game));
    if (vr_rigdata_dir.string[0])
    {
        char clean[64];
        cleanName(vr_rigdata_dir.string, clean, sizeof(clean));
        q_snprintf(out, static_cast<za::SizeT>(size), "%s/%s", game, clean);
    }
    else
    {
        q_snprintf(out, static_cast<za::SizeT>(size), "%s", game);
    }
}

void rigPath(const char* base, char* out, int size, bool authored)
{
    char root[MAX_OSPATH];
    rootDir(root, sizeof(root));
    q_snprintf(out, static_cast<za::SizeT>(size), "%s/rigs/%s.%s", root, base, authored ? "rig2anim.txt" : "rig.txt");
}

void animDir(const char* base, char* out, int size)
{
    char root[MAX_OSPATH];
    rootDir(root, sizeof(root));
    q_snprintf(out, static_cast<za::SizeT>(size), "%s/anims/%s", root, base);
}

void animPath(const char* base, const char* name, char* out, int size, bool authored)
{
    char dir[MAX_OSPATH], clean[64];
    animDir(base, dir, sizeof(dir));
    cleanName(name, clean, sizeof(clean));
    q_snprintf(out, static_cast<za::SizeT>(size), "%s/%s.%s", dir, clean, authored ? "anim2.txt" : "anim.txt");
}

void filesBase(const char* model, char* out, int size, za::String* sharedFrom)
{
    if (sharedFrom)
    {
        sharedFrom->clear();
    }
    if (!model)
    {
        out[0] = 0;
        return;
    }
    baseName(model, out, size);
    za::UniquePtr<rig2::Rig> own = za::makeUnique<rig2::Rig>();
    if (!rig2::peek(model, *own) || own->posesFrom.empty() || !q_strcasecmp(own->posesFrom.cStr(), model))
    {
        return;
    }
    za::UniquePtr<rig2::Rig> from = za::makeUnique<rig2::Rig>();
    if (!rig2::peek(own->posesFrom.cStr(), *from))
    {
        Con_Printf("rigdata: %s: poses_from %s: that model has no authored rig: its own poses\n",
                   model,
                   own->posesFrom.cStr());
        return;
    }
    if (!rig2::sameBones(*own, *from))
    {
        Con_Printf("rigdata: %s: poses_from %s: not the same bones (names, parents, joints): its own poses\n",
                   model,
                   own->posesFrom.cStr());
        return;
    }
    baseName(own->posesFrom.cStr(), out, size);
    if (sharedFrom)
    {
        *sharedFrom = own->posesFrom;
    }
}

void poseSharers(const char* model, za::Vector<za::String>& out)
{
    out.clear();
    if (!model)
    {
        return;
    }
    char mine[64], root[MAX_OSPATH], game[MAX_OSPATH], dirs[2][MAX_OSPATH];
    baseName(model, mine, sizeof(mine));
    rootDir(root, sizeof(root));
    VR_QuakeVRGameDir(game, sizeof(game));
    q_snprintf(dirs[0], sizeof(dirs[0]), "%s/rigs", root);
    q_snprintf(dirs[1], sizeof(dirs[1]), "%s/rigs", game);
    constexpr const char* suffix = ".rig2.txt";
    const za::SizeT       sn     = ZA_STRLEN(suffix);
    for (int d = 0; d < (ZA_STRCMP(dirs[0], dirs[1]) ? 2 : 1); d++)
    {
        if (!files::isDirectory(dirs[d]))
        {
            continue;
        }
        files::forEachEntry(dirs[d],
                            [&](const char* name, bool isDir)
        {
            const za::SizeT n = ZA_STRLEN(name);
            if (isDir || n <= sn || ZA_STRCMP(name + n - sn, suffix) != 0)
            {
                return;
            }
            char path[MAX_OSPATH], word[MAX_QPATH], other[MAX_QPATH], b[64];
            q_snprintf(path, sizeof(path), "%s/%s", dirs[d], name);
            za::String text;
            if (!files::readText(path, text))
            {
                return;
            }
            // (its `model` and `poses_from` lines, each a word after the key)
            const auto wordAfter = [&](const char* key, char* w)
            {
                const char* at = ZA_STRSTR(text.cStr(), key);
                w[0]           = 0;
                if (at && sscanf(at + ZA_STRLEN(key), "%63s", w) != 1)
                {
                    w[0] = 0;
                }
            };
            wordAfter("\nposes_from ", word);
            wordAfter("\nmodel ", other);
            if (!word[0] || !other[0])
            {
                return;
            }
            baseName(word, b, sizeof(b));
            if (ZA_STRCMP(b, mine) != 0)
            {
                return;
            }
            filesBase(other, b, sizeof(b)); // (the same bones: shared indeed)
            if (ZA_STRCMP(b, mine) != 0)
            {
                return;
            }
            for (const za::String& s : out)
            {
                if (!ZA_STRCMP(s.cStr(), other))
                {
                    return;
                }
            }
            out.pushBack(za::String{other});
        });
    }
}

void writeRig(const ModelData& m, const ragdoll::Rig& rig, za::String& out)
{
    out.clear();
    const KeyAxes ax = rig.authored ? keyAxesOf(rig) : KeyAxes{};
    if (rig.authored)
    {
        out += "# Quake VR animation of the authored rig (the Rig Studio: docs/vr-port/RIGSTUDIO.md, \"Animating the authored\n";
        out += "# rig\"): its poses and override tracks; each key's turn (degrees) and offset in its bone's own frame: a ball\n";
        out += "# joint's x Swing X, y Swing Y, z Twist; a hinge's x its bend; the root's the model's axes\n";
        out += "qvrrig2anim 1\nmodel ";
    }
    else
    {
        out += "# Quake VR rig overrides (the Rig Studio: docs/vr-port/RIGSTUDIO.md), laid on the rig computed from the model\n";
        out += "qvrrig 1\nmodel ";
    }
    out += m.sharedFrom.empty() ? m.model : m.sharedFrom; // (shared poses: the file is that model's)
    out += "\n";
    for (int b = 0; b < rig.numBones && !rig.authored; b++) // (the authored rig's rest and weights: its rig2.txt)
    {
        const BoneEdit& e = m.bones[b];
        if (!e.on)
        {
            continue;
        }
        out += "bone ";
        out += rig.bones[b].name;
        out += " pivot";
        vec3(out, e.pivot);
        out += " end";
        vec3(out, e.end);
        out += " cone";
        num(out, e.cone);
        out += " twist";
        num(out, e.twist);
        out += " lower";
        num(out, e.lower);
        out += " upper";
        num(out, e.upper);
        out += " hinge";
        vec3(out, e.hinge);
        out += "\n";
    }
    for (const VertWeights& w : m.weights)
    {
        if (rig.authored)
        {
            break;
        }
        out += "weight ";
        out += za::toString(w.v);
        for (int i = 0; i < w.n; i++)
        {
            out += " ";
            out += w.bone[i] >= 0 && w.bone[i] < rig.numBones ? rig.bones[w.bone[i]].name : "?";
            num(out, w.w[i]);
        }
        out += "\n";
    }
    for (const NamedPose& p : m.poses)
    {
        char name[64];
        cleanName(p.name.cStr(), name, sizeof(name));
        out += "pose ";
        out += name;
        out += "\n";
        for (int b = 0; b < rig.numBones; b++)
        {
            if (!(p.pose.mask & (1u << b)))
            {
                continue;
            }
            out += "  key ";
            out += rig.bones[b].name;
            vec3(out, ax.toFile(b, p.pose.bone[b].rot));
            vec3(out, ax.toFile(b, p.pose.bone[b].off));
            out += "\n";
        }
        out += "end\n";
    }
    for (const AnimOverride& o : m.overrides)
    {
        if (o.tracks.empty())
        {
            continue;
        }
        out += "override ";
        out += o.anim;
        out += "\n";
        for (const Track& t : o.tracks)
        {
            if (!t.keys.empty())
            {
                writeTrack(out, t, rig, "  ", ax);
            }
        }
        out += "end\n";
    }
}

void writeSequence(const ModelData& m, const Sequence& s, const ragdoll::Rig& rig, za::String& out)
{
    char name[64];
    cleanName(s.name.cStr(), name, sizeof(name));
    out.clear();
    const KeyAxes ax = rig.authored ? keyAxesOf(rig) : KeyAxes{};
    if (rig.authored)
    {
        out += "# Quake VR animation of the authored rig (the Rig Studio: docs/vr-port/RIGSTUDIO.md): its bones' keys from the\n";
        out += "# rest pose, each key's turn (degrees) and offset in its bone's own frame (a ball joint's x Swing X, y Swing Y,\n";
        out += "# z Twist; a hinge's x its bend; the root's the model's axes)\n";
        out += "qvranim2 1\nmodel ";
    }
    else
    {
        out += "# Quake VR animation (the Rig Studio: docs/vr-port/RIGSTUDIO.md): its bones' keys from the rest pose\n";
        out += "qvranim 1\nmodel ";
    }
    out += m.sharedFrom.empty() ? m.model : m.sharedFrom;
    out += "\nname ";
    out += name;
    out += "\nfps";
    num(out, s.fps);
    out += "\nlength ";
    out += za::toString(s.length);
    out += "\nloop ";
    out += s.loop ? "1" : "0";
    out += "\nblend";
    num(out, s.blendIn);
    num(out, s.blendOut);
    out += "\narms ";
    out += s.arms ? "1" : "0";
    out += "\nhold ";
    out += s.hold ? "1" : "0";
    out += "\n";
    if (!s.base.empty())
    {
        out += "base ";
        out += s.base;
        out += "\n";
    }
    for (const Event& e : s.events)
    {
        char ev[64];
        cleanName(e.name.cStr(), ev, sizeof(ev));
        out += "event ";
        out += za::toString(e.frame);
        out += " ";
        out += ev;
        out += "\n";
    }
    for (const Track& t : s.tracks)
    {
        if (!t.keys.empty())
        {
            writeTrack(out, t, rig, "", ax);
        }
    }
}

bool readRig(const char* text, const ragdoll::Rig& rig, ModelData& m, za::String& error)
{
    bool          header = false, ok = true;
    NamedPose*    pose = nullptr;
    AnimOverride* over = nullptr;
    TrackReader   tr;
    const KeyAxes ax = rig.authored ? keyAxesOf(rig) : KeyAxes{};
    tr.ax            = &ax;
    int lineNo       = 0;
    forLines(text,
             [&](const Words& w)
    {
        lineNo++;
        if (!header)
        {
            if (!w.is(0, rig.authored ? "qvrrig2anim" : "qvrrig"))
            {
                error = rig.authored ? "not the authored rig's animation file (no qvrrig2anim line first)"
                                     : "not a rig file (no qvrrig line first)";
                ok    = false;
                return false;
            }
            header = true;
            return true;
        }
        if (tr.track)
        {
            if (w.is(0, "end"))
            {
                sortKeys(*tr.track);
                tr.track = nullptr;
            }
            else if (!tr.key(w))
            {
                Con_Printf("rigdata: rig file: a track's line not read: %s\n", w.s(0));
            }
            return true;
        }
        if (pose)
        {
            if (w.is(0, "end"))
            {
                pose = nullptr;
            }
            else if (w.is(0, "key") && w.n >= 8)
            {
                const int b = boneByName(rig, w.s(1));
                if (b >= 0)
                {
                    pose->pose.bone[b].rot = ax.fromFile(b, w.v3(2));
                    pose->pose.bone[b].off = ax.fromFile(b, w.v3(5));
                    pose->pose.mask |= 1u << b;
                }
            }
            return true;
        }
        if (over)
        {
            if (w.is(0, "end"))
            {
                over = nullptr;
            }
            else if (w.is(0, "track") && w.n >= 2)
            {
                const int b = boneByName(rig, w.s(1));
                over->tracks.pushBack(Track{});
                over->tracks.back().bone = b >= 0 ? b : 0;
                tr.track                 = &over->tracks.back();
                if (b < 0)
                {
                    Con_Printf("rigdata: rig file: no bone %s (its track read on the first bone)\n", w.s(1));
                }
            }
            return true;
        }
        if (w.is(0, "model"))
        {
            m.model = w.s(1);
        }
        else if (w.is(0, "bone") && w.n >= 2 && !rig.authored)
        {
            const int b = boneByName(rig, w.s(1));
            if (b < 0)
            {
                Con_Printf("rigdata: rig file line %d: no bone %s in the rig\n", lineNo, w.s(1));
                return true;
            }
            BoneEdit& e = m.bones[b];
            e.on        = true;
            e.pivot     = rig.bones[b].pivot;
            e.end       = rig.bones[b].end;
            e.cone      = rig.bones[b].cone / deg;
            e.twist     = rig.bones[b].twist / deg;
            e.lower     = rig.bones[b].lower / deg;
            e.upper     = rig.bones[b].upper / deg;
            e.hinge     = rig.bones[b].hinge;
            for (int i = 2; i < w.n; i++)
            {
                if (w.is(i, "pivot"))
                {
                    e.pivot = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "end"))
                {
                    e.end = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "hinge"))
                {
                    e.hinge = w.v3(i + 1);
                    i += 3;
                }
                else if (w.is(i, "cone"))
                {
                    e.cone = w.f(++i);
                }
                else if (w.is(i, "twist"))
                {
                    e.twist = w.f(++i);
                }
                else if (w.is(i, "lower"))
                {
                    e.lower = w.f(++i);
                }
                else if (w.is(i, "upper"))
                {
                    e.upper = w.f(++i);
                }
            }
        }
        else if (w.is(0, "weight") && w.n >= 4 && !rig.authored)
        {
            VertWeights vw;
            vw.v = static_cast<int>(strtol(w.s(1), nullptr, 10));
            for (int i = 2; i + 1 < w.n && vw.n < maxWeights; i += 2)
            {
                const int b = boneByName(rig, w.s(i));
                if (b >= 0)
                {
                    vw.bone[vw.n] = b;
                    vw.w[vw.n]    = w.f(i + 1);
                    vw.n++;
                }
            }
            if (vw.v >= 0 && vw.v < rig.numVerts && vw.n > 0)
            {
                // (in vertex order; a vertex twice: the later)
                za::SizeT at = 0;
                while (at < m.weights.size() && m.weights[at].v < vw.v)
                {
                    at++;
                }
                if (at < m.weights.size() && m.weights[at].v == vw.v)
                {
                    m.weights[at] = vw;
                }
                else
                {
                    m.weights.insert(m.weights.begin() + static_cast<za::PtrDiffT>(at), vw);
                }
            }
        }
        else if (w.is(0, "pose") && w.n >= 2)
        {
            m.poses.pushBack(NamedPose{});
            pose       = &m.poses.back();
            pose->name = w.s(1);
        }
        else if (w.is(0, "override") && w.n >= 2)
        {
            AnimOverride* found = nullptr;
            for (AnimOverride& o : m.overrides)
            {
                found = !ZA_STRCMP(o.anim.cStr(), w.s(1)) ? &o : found;
            }
            if (!found)
            {
                m.overrides.pushBack(AnimOverride{});
                found       = &m.overrides.back();
                found->anim = w.s(1);
            }
            over = found;
        }
        else
        {
            Con_Printf("rigdata: rig file line %d: %s not known\n", lineNo, w.s(0));
        }
        return true;
    });
    if (!header && ok)
    {
        error = "empty";
        return false;
    }
    return ok;
}

bool readSequence(const char* text, const ragdoll::Rig& rig, Sequence& s, za::String& error)
{
    bool          header = false, ok = true;
    TrackReader   tr;
    const KeyAxes ax = rig.authored ? keyAxesOf(rig) : KeyAxes{};
    tr.ax            = &ax;
    forLines(text,
             [&](const Words& w)
    {
        if (!header)
        {
            if (!w.is(0, rig.authored ? "qvranim2" : "qvranim"))
            {
                error = rig.authored ? "not the authored rig's animation (no qvranim2 line first)"
                                     : "not an animation file (no qvranim line first)";
                ok    = false;
                return false;
            }
            header = true;
            return true;
        }
        if (tr.track)
        {
            if (w.is(0, "end"))
            {
                sortKeys(*tr.track);
                tr.track = nullptr;
            }
            else if (!tr.key(w))
            {
                Con_Printf("rigdata: animation %s: a track's line not read: %s\n", s.name.cStr(), w.s(0));
            }
            return true;
        }
        if (w.is(0, "name"))
        {
            s.name = w.s(1);
        }
        else if (w.is(0, "fps"))
        {
            s.fps = za::clamp(w.f(1), 0.1f, 240.f);
        }
        else if (w.is(0, "length"))
        {
            s.length = za::clamp(static_cast<int>(strtol(w.s(1), nullptr, 10)), 1, 100000);
        }
        else if (w.is(0, "loop"))
        {
            s.loop = w.f(1) != 0.f;
        }
        else if (w.is(0, "blend"))
        {
            s.blendIn  = za::max(w.f(1), 0.f);
            s.blendOut = za::max(w.f(2), 0.f);
        }
        else if (w.is(0, "arms"))
        {
            s.arms = w.f(1) != 0.f;
        }
        else if (w.is(0, "hold"))
        {
            s.hold = w.f(1) != 0.f;
        }
        else if (w.is(0, "base"))
        {
            s.base = w.s(1);
        }
        else if (w.is(0, "model"))
        {
        }
        else if (w.is(0, "event") && w.n >= 3)
        {
            Event e;
            e.frame      = static_cast<int>(strtol(w.s(1), nullptr, 10));
            e.name       = w.s(2);
            za::SizeT at = 0;
            while (at < s.events.size() && s.events[at].frame <= e.frame)
            {
                at++;
            }
            s.events.insert(s.events.begin() + static_cast<za::PtrDiffT>(at), e);
        }
        else if (w.is(0, "track") && w.n >= 2)
        {
            const int b = boneByName(rig, w.s(1));
            if (b < 0)
            {
                Con_Printf("rigdata: animation %s: no bone %s (its track skipped)\n", s.name.cStr(), w.s(1));
                s.tracks.pushBack(Track{});
                tr.track       = &s.tracks.back(); // (read, then dropped below)
                tr.track->bone = -1;
                return true;
            }
            s.tracks.pushBack(Track{});
            tr.track       = &s.tracks.back();
            tr.track->bone = b;
        }
        return true;
    });
    za::vectorEraseIf(s.tracks, [](const Track& t) { return t.bone < 0; });
    if (!header && ok)
    {
        error = "empty";
        return false;
    }
    if (ok && s.name.empty())
    {
        error = "no name";
        return false;
    }
    return ok;
}

const ModelData* of(const qmodel_t* model)
{
    if (!model || model->type != mod_alias || !ragdoll::eligible(model))
    {
        return nullptr;
    }
    Entry* e = entryOf(model, true);
    return e && !e->none ? e->data.get() : nullptr;
}

void publish(const qmodel_t* model, const ModelData& m)
{
    Entry* e = entryOf(model, true);
    if (!e)
    {
        return;
    }
    if (!e->data)
    {
        e->data = za::makeUnique<ModelData>();
    }
    *e->data = m;
    e->none  = false;
    // (shared poses: the other models on the same files take the edit at once, unsaved too)
    const ragdoll::Rig* src = m.authored ? ragdoll::rigFor(const_cast<qmodel_t*>(model)) : nullptr;
    if (src && src->authored)
    {
        forSharers(model, m.base, [&](Entry& o, const ragdoll::Rig& dst) { shareTo(o, dst, *src, m); });
    }
    recount();
}

void reload(const qmodel_t* model)
{
    Entry* e = entryOf(model, false);
    if (e)
    {
        // (shared poses: the others on its files emptied first, so it reads the files, then read again from it)
        const ragdoll::Rig* rig = ragdoll::rigFor(const_cast<qmodel_t*>(model));
        char                base[64];
        filesBase(model->name, base, sizeof(base));
        const bool shared = rig && rig->authored;
        if (shared)
        {
            forSharers(model,
                       za::String{base},
                       [](Entry& o, const ragdoll::Rig&)
            {
                o.data.reset();
                o.none = true;
            });
        }
        loadEntry(*e);
        if (shared && e->data)
        {
            forSharers(model, e->data->base, [](Entry& o, const ragdoll::Rig&) { loadEntry(o); });
        }
        recount();
    }
}

bool anyAnimation()
{
    return regState.animation;
}

void newMap()
{
    registry.entries.clear();
    regState.animation = false;
}

bool applyToRig(qmodel_t* model, const aliashdr_t* hdr, ragdoll::Rig& rig)
{
    if (!model || !hdr)
    {
        return false;
    }
    char base[64], path[MAX_OSPATH];
    baseName(model->name, base, sizeof(base));
    rigPath(base, path, sizeof(path));
    za::String text, err;
    if (!files::exists(path) || !files::readText(path, text))
    {
        return false; // (no file: the computed rig as it is)
    }
    const double t0 = Sys_DoubleTime();
    ModelData    m;
    if (!readRig(text.cStr(), rig, m, err))
    {
        Con_Printf("rigdata: %s: %s (not applied)\n", path, err.cStr());
        return false;
    }
    int bones = 0;
    for (int b = 0; b < rig.numBones; b++)
    {
        const BoneEdit& e = m.bones[b];
        if (!e.on)
        {
            continue;
        }
        ragdoll::Bone& bone = rig.bones[b];
        bone.pivot          = e.pivot;
        bone.end            = e.end;
        bone.cone           = e.cone * deg;
        bone.twist          = e.twist * deg;
        bone.lower          = e.lower * deg;
        bone.upper          = e.upper * deg;
        bone.hinge          = glm::length(e.hinge) > 1e-4f ? glm::normalize(e.hinge) : bone.hinge;
        bones++;
    }
    za::U32 changed = 0;
    int     verts   = 0;
    for (const VertWeights& w : m.weights)
    {
        if (w.v < 0 || w.v >= rig.numVerts || w.n <= 0)
        {
            continue;
        }
        int best = 0;
        for (int i = 1; i < w.n; i++)
        {
            best = w.w[i] > w.w[best] ? i : best;
        }
        const za::U8 nb = static_cast<za::U8>(w.bone[best]);
        za::U8&      vb = rig.vertBone[static_cast<za::SizeT>(w.v)];
        if (vb != nb)
        {
            changed |= (1u << vb) | (1u << nb);
            vb = nb;
            verts++;
        }
    }
    if (changed)
    {
        refit(rig, hdr, changed);
    }
    Con_Printf("rigdata: %s: %d bone overrides, %d vertices on other bones (%.2f ms)\n",
               model->name,
               bones,
               verts,
               (Sys_DoubleTime() - t0) * 1000.0);
    return true;
}

bool sample(const Track& t, float frame, float loopLength, Local& out)
{
    const int n = static_cast<int>(t.keys.size());
    if (n == 0)
    {
        return false;
    }
    const auto& k = t.keys;
    if (n == 1)
    {
        out = k[0].value;
        return true;
    }
    if (loopLength > 0.f)
    {
        frame = frame - za::floor(frame / loopLength) * loopLength;
    }
    // The segment [i, i + 1] holding `frame` (a loop: from the last key round to the first, `loopLength` on).
    int i = -1;
    for (int j = 0; j < n; j++)
    {
        if (k[static_cast<za::SizeT>(j)].frame <= frame)
        {
            i = j;
        }
    }
    float f0, f1;
    int   a, b;
    if (i < 0)
    {
        if (loopLength <= 0.f)
        {
            out = k[0].value;
            return true;
        }
        a  = n - 1;
        b  = 0;
        f0 = k[static_cast<za::SizeT>(a)].frame - loopLength;
        f1 = k[0].frame;
    }
    else if (i == n - 1)
    {
        if (loopLength <= 0.f)
        {
            out = k[static_cast<za::SizeT>(n - 1)].value;
            return true;
        }
        a  = n - 1;
        b  = 0;
        f0 = k[static_cast<za::SizeT>(a)].frame;
        f1 = k[0].frame + loopLength;
    }
    else
    {
        a  = i;
        b  = i + 1;
        f0 = k[static_cast<za::SizeT>(a)].frame;
        f1 = k[static_cast<za::SizeT>(b)].frame;
    }
    const Key&  ka   = k[static_cast<za::SizeT>(a)];
    const Key&  kb   = k[static_cast<za::SizeT>(b)];
    const float span = za::max(f1 - f0, 1e-4f);
    const float u    = za::clamp((frame - f0) / span, 0.f, 1.f);
    if (ka.interp == Interp::Step)
    {
        out = ka.value;
        return true;
    }
    if (ka.interp == Interp::Linear || n < 2)
    {
        out.rot = toRotDeg(glm::slerp(toQuat(ka.value.rot), toQuat(kb.value.rot), u));
        out.off = glm::mix(ka.value.off, kb.value.off, u);
        return true;
    }
    // Smooth: Catmull-Rom through the keys before and after (held at the ends of an open track).
    const auto at = [&](int j) -> const Key&
    {
        if (loopLength > 0.f)
        {
            return k[static_cast<za::SizeT>(((j % n) + n) % n)];
        }
        return k[static_cast<za::SizeT>(za::clamp(j, 0, n - 1))];
    };
    const int             ia = a, ib = (b == 0 && a == n - 1) ? n : a + 1;
    const Key&            kp       = at(ia - 1);
    const Key&            kn       = at(ib + 1);
    const float           spans[3] = {span, span, span};
    const rigpose::Spline s        = rigpose::spline(u, spans, 0.f);
    const glm::quat q[4] = {toQuat(kp.value.rot), toQuat(ka.value.rot), toQuat(kb.value.rot), toQuat(kn.value.rot)};
    out.rot              = toRotDeg(rigpose::rotation(q, s));
    out.off = s.w[0] * kp.value.off + s.w[1] * ka.value.off + s.w[2] * kb.value.off + s.w[3] * kn.value.off;
    return true;
}

namespace
{
// The armed humanoids' models (Misc/quakevr/make_vrgrunt.py) keep id's frames in id's order without their names (only
// the shoves are named): their groups by id's names (QC vr_armedmon.qc's rows agree: run 73, shoot 81, load 29, ...).
struct NamedRun
{
    const char* name;
    int         count;
};
constexpr NamedRun soldierRuns[] =
    {{"stand", 8},
     {"death", 10},
     {"deathc", 11},
     {"load", 11},
     {"pain", 6},
     {"painb", 14},
     {"painc", 13},
     {"run", 8},
     {"shoot", 9},
     {"prowl", 24}};
constexpr NamedRun enforcerRuns[] =
    {{"stand", 7},
     {"walk", 16},
     {"run", 8},
     {"attack", 10},
     {"death", 14},
     {"fdeath", 11},
     {"paina", 4},
     {"painb", 5},
     {"painc", 8},
     {"paind", 19}};

int unnamedGroups(const NamedRun* runs, int numRuns, int first, AnimGroup* out, int max)
{
    int n = 0, f = first;
    for (int i = 0; i < numRuns && n < max; i++)
    {
        q_strlcpy(out[n].name, runs[i].name, sizeof(out[n].name));
        out[n].first = f;
        out[n].count = runs[i].count;
        f += runs[i].count;
        n++;
    }
    return n;
}
} // namespace

int animGroups(const aliashdr_t* hdr, AnimGroup* out, int max)
{
    int n = 0;
    for (int f = 0; f < hdr->numframes; f++)
    {
        char name[16];
        q_strlcpy(name, hdr->frames[f].name, sizeof(name));
        int len = static_cast<int>(ZA_STRLEN(name));
        while (len > 0 && name[len - 1] >= '0' && name[len - 1] <= '9')
        {
            name[--len] = 0;
        }
        if (len == 0)
        {
            q_strlcpy(name, "frames", sizeof(name));
        }
        if (n > 0 && !ZA_STRCMP(out[n - 1].name, name))
        {
            out[n - 1].count++;
            continue;
        }
        if (n >= max)
        {
            break;
        }
        AnimGroup& g = out[n++];
        q_strlcpy(g.name, name, sizeof(g.name));
        g.first = f;
        g.count = 1;
    }
    if (n >= 1 && !ZA_STRCMP(out[0].name, "frames") && out[0].first == 0)
    {
        // (unnamed frames: id's names where the count is one of the armed humanoids')
        const NamedRun* runs    = out[0].count == 114 ? soldierRuns : out[0].count == 102 ? enforcerRuns : nullptr;
        const int       numRuns = out[0].count == 114 ? 10 : 10;
        if (runs)
        {
            AnimGroup rest[64];
            int       nr = 0;
            for (int i = 1; i < n && nr < 64; i++)
            {
                rest[nr++] = out[i];
            }
            n = unnamedGroups(runs, numRuns, 0, out, max);
            for (int i = 0; i < nr && n < max; i++)
            {
                out[n++] = rest[i];
            }
        }
    }
    return n;
}

bool groupOfFrame(const aliashdr_t* hdr, int frame, AnimGroup& out, int& index)
{
    AnimGroup groups[256];
    const int n = animGroups(hdr, groups, 256);
    for (int i = 0; i < n; i++)
    {
        if (frame >= groups[i].first && frame < groups[i].first + groups[i].count)
        {
            out   = groups[i];
            index = frame - groups[i].first;
            return true;
        }
    }
    return false;
}

int frameOfName(const aliashdr_t* hdr, const char* name)
{
    for (int f = 0; f < hdr->numframes; f++)
    {
        if (!q_strcasecmp(hdr->frames[f].name, name))
        {
            return f;
        }
    }
    // By its group's name and its number in it (stand1: the stand group's first; the unnamed frames' id names too).
    char prefix[16];
    q_strlcpy(prefix, name, sizeof(prefix));
    int len = static_cast<int>(ZA_STRLEN(prefix));
    while (len > 0 && prefix[len - 1] >= '0' && prefix[len - 1] <= '9')
    {
        prefix[--len] = 0;
    }
    const int number = name[len] ? static_cast<int>(strtol(name + len, nullptr, 10)) : 1;
    AnimGroup groups[128];
    const int n = animGroups(hdr, groups, 128);
    for (int i = 0; i < n; i++)
    {
        if (!q_strcasecmp(groups[i].name, prefix) && number >= 1 && number <= groups[i].count)
        {
            return groups[i].first + number - 1;
        }
    }
    return -1;
}

void frameName(const aliashdr_t* hdr, int frame, char* out, int size)
{
    AnimGroup g;
    int       i = 0;
    if (groupOfFrame(hdr, frame, g, i))
    {
        q_snprintf(out, static_cast<za::SizeT>(size), "%s%d", g.name, i + 1);
        return;
    }
    q_snprintf(out, static_cast<za::SizeT>(size), "%s", frame >= 0 && frame < hdr->numframes ? hdr->frames[frame].name : "?");
}

int poseOfFrame(const aliashdr_t* hdr, int frame)
{
    if (frame < 0 || frame >= hdr->numframes)
    {
        return 0;
    }
    return hdr->frames[frame].firstpose;
}

int frameOfPose(const aliashdr_t* hdr, int pose)
{
    for (int f = 0; f < hdr->numframes; f++)
    {
        if (hdr->frames[f].firstpose == pose && hdr->frames[f].numposes == 1)
        {
            return f;
        }
    }
    return -1;
}

void forward(const ragdoll::Rig& rig, const glm::vec3* pivots, const Local* locals, rigpose::Rigid* F)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        const rigpose::Rigid L = toRigid(locals[b], pivots[b]);
        const int            p = rig.bones[b].parent;
        F[b]                   = (p >= 0 && p < b) ? compose(F[p], L) : L;
    }
}

bool holdLocal(const ragdoll::Rig& rig, int b, rigpose::Rigid& L, const glm::vec3& pivot)
{
    const rig2::Rig* a = rig.authored && rig.model ? rig2::rigFor(rig.model) : nullptr;
    if (!a || a->numBones != rig.numBones || b < 0 || b >= rig.numBones)
    {
        return false;
    }
    glm::quat q = L.rot;
    if (!rig2::clampLocal(*a, b, q))
    {
        return false;
    }
    // (its turn held; where its pivot goes kept: a frame's small gap at the joint)
    const glm::vec3 at = rigpose::apply(L, pivot);
    L.rot              = q;
    L.pos              = at - q * pivot;
    return true;
}

bool holdKey(const ragdoll::Rig& rig, int b, const rigpose::Rigid& base, Local& key, const glm::vec3& pivot)
{
    const rig2::Rig* a = rig.authored && rig.model ? rig2::rigFor(rig.model) : nullptr;
    if (!a || a->numBones != rig.numBones || b < 0 || b >= rig.numBones)
    {
        return false;
    }
    const rig2::Joint j = a->bones[b].joint;
    if (j != rig2::Joint::Ball && j != rig2::Joint::Hinge)
    {
        return false; // (the root: free; a fixed bone: as keyed)
    }
    bool changed = glm::length(key.off) > 1e-3f;
    key.off      = glm::vec3{0.f}; // (a joint turns about its pivot: no offset of its own)
    glm::quat q  = glm::normalize(base.rot * toQuat(key.rot));
    if (rig2::clampLocal(*a, b, q))
    {
        key.rot = toRotDeg(glm::normalize(glm::inverse(base.rot) * q));
        changed = true;
    }
    (void)pivot;
    return changed;
}

void localsOf(const ragdoll::Rig& rig, const glm::vec3* pivots, const rigpose::Rigid* P, Local* out)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        const int            p = rig.bones[b].parent;
        const rigpose::Rigid L = (p >= 0 && p < b) ? compose(inverse(P[p]), P[b]) : P[b];
        out[b]                 = fromRigid(L, pivots[b]);
    }
}

void restOf(const ragdoll::Rig& rig, const ModelData* m, glm::vec3* pivots, glm::vec3* ends)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        const bool on = m && m->bones[b].on;
        pivots[b]     = on ? m->bones[b].pivot : rig.bones[b].pivot;
        if (ends)
        {
            ends[b] = on ? m->bones[b].end : rig.bones[b].end;
        }
    }
}

namespace
{
void info_f()
{
    // vr_rigdata_info [model]: the registry's models, or one model's rig as applied (its bones' rest joints).
    const char*         want  = Cmd_Argc() > 1 ? Cmd_Argv(1) : "progs/vrgrunt.mdl";
    qmodel_t*           model = Mod_ForName(want, false);
    const ragdoll::Rig* rig   = model ? ragdoll::rigFor(model) : nullptr;
    if (!rig)
    {
        Con_Printf("rigdata: no rig for %s\n", want);
        return;
    }
    const ModelData* m = of(model);
    Con_Printf("rigdata: %s: %d bones, %d vertices; files: %s (rig file %s, %d weights, %d poses, %d overrides, %d sequences)\n",
               model->name,
               rig->numBones,
               rig->numVerts,
               m ? "yes" : "none",
               m && m->haveRigFile ? "yes" : "no",
               m ? static_cast<int>(m->weights.size()) : 0,
               m ? static_cast<int>(m->poses.size()) : 0,
               m ? static_cast<int>(m->overrides.size()) : 0,
               m ? static_cast<int>(m->seqs.size()) : 0);
    for (int b = 0; b < rig->numBones; b++)
    {
        int count = 0;
        for (int v = 0; v < rig->numVerts; v++)
        {
            count += rig->vertBone[static_cast<za::SizeT>(v)] == b ? 1 : 0;
        }
        Con_Printf("rigdata:   bone %d %s parent %d pivot %.3f %.3f %.3f end %.3f %.3f %.3f, %d vertices\n",
                   b,
                   rig->bones[b].name,
                   rig->bones[b].parent,
                   rig->bones[b].pivot.x,
                   rig->bones[b].pivot.y,
                   rig->bones[b].pivot.z,
                   rig->bones[b].end.x,
                   rig->bones[b].end.y,
                   rig->bones[b].end.z,
                   count);
    }
    if (const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model)))
    {
        AnimGroup  groups[128];
        const int  n = animGroups(hdr, groups, 128);
        za::String line;
        for (int i = 0; i < n; i++)
        {
            line += va(" %s(%d)", groups[i].name, groups[i].count);
        }
        Con_Printf("rigdata:   %d frames, animations:%s\n", hdr->numframes, line.cStr());
    }
    for (za::SizeT i = 0; m && i < m->seqs.size(); i++)
    {
        const Sequence& s = m->seqs[i];
        Con_Printf("rigdata:   sequence %s: %d frames at %g fps (%.2f s)%s, %d events, %d tracks\n",
                   s.name.cStr(),
                   s.length,
                   s.fps,
                   seconds(s),
                   s.loop ? ", looped" : "",
                   static_cast<int>(s.events.size()),
                   static_cast<int>(s.tracks.size()));
    }
}

void reload_f()
{
    newMap();
    Con_Printf("rigdata: the files are read again as each model is next drawn\n");
}

// ---- vr_rigdata_share_test [keep]: shared poses (RIGSTUDIO.md, "Shared poses") ----
// AD's crossbow knight on the death guard's files (needs AD: both models are made from its). Its own folder
// (vr_rigdata_dir rigstudio_test_share, put back after). Which files each uses and who shares them; the bones' guard;
// an edit on the crossbow knight on the death guard at once; saved, read again by both; an edit on the death guard on
// the crossbow knight. Ends on `rigdata share: N passed, M failed`. `keep`: then a pose on both, left published for a
// look (every animation of theirs: the head turned, the chest bent; vr_rigdata_reload clears it).
constexpr const char* shareTestName = "rigdata share";

// `m` made ready for `model`'s data as loadEntry makes it, then `text` read into it (a rig2anim file's).
bool shareTestData(ModelData& m, const qmodel_t* model, const ragdoll::Rig& rig, const char* text)
{
    m = ModelData{};
    char b[64];
    filesBase(model->name, b, sizeof(b), &m.sharedFrom);
    m.base     = b;
    m.authored = true;
    for (int i = 0; i < rig.numBones; i++)
    {
        m.boneName[i] = rig.bones[i].name;
    }
    za::String err;
    const bool ok = readRig(text, rig, m, err);
    m.model       = model->name;
    if (!ok)
    {
        Con_Printf("%s: %s\n", shareTestName, err.cStr());
    }
    return ok;
}

[[nodiscard]] bool hasPose(const ModelData* m, const char* name)
{
    for (za::SizeT i = 0; m && i < m->poses.size(); i++)
    {
        if (!ZA_STRCMP(m->poses[i].name.cStr(), name))
        {
            return true;
        }
    }
    return false;
}

// A model's Rig Studio data as its files' text, its `model` line taken out (two models' compared).
[[nodiscard]] za::String shareTestText(const ModelData* m, const ragdoll::Rig& rig)
{
    za::String text, out;
    if (m)
    {
        writeRig(*m, rig, text);
    }
    for (const char* p = text.cStr(); *p;)
    {
        const char* e   = ZA_STRCHR(p, '\n');
        const char* end = e ? e + 1 : p + ZA_STRLEN(p);
        if (ZA_STRNCMP(p, "model ", 6) != 0)
        {
            out += za::StringView{p, static_cast<za::SizeT>(end - p)};
        }
        p = end;
    }
    return out;
}

// vr_rigdata_share_test [keep] (unsharead, 2026-12-03; before it, AD's two knights shared their files through
// poses_from): AD's death guard and crossbow knight each have their own Rig Studio files (poses, override tracks,
// sequences), equal at the start (the crossbow knight's copied from the death guard's); an edit, a save and a read
// of one leave the other as it is, both ways; poses_from's guard (only the same bones share) still holds. Its files
// in its own folder (vr_rigdata_dir); ends on "rigdata share: N passed, M failed".
void shareTest_f()
{
    testkit::Tally t;
    const auto     check = [&](bool ok, const char* what)
    {
        Con_Printf("%s: %s: %s\n", shareTestName, ok ? "ok" : "FAIL", what);
        t.check(ok);
    };
    const bool          keep  = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "keep");
    qmodel_t*           guard = Mod_ForName("progs/vrdguard.mdl", false);
    qmodel_t*           xbow  = Mod_ForName("progs/vrdcrossbow.mdl", false);
    const ragdoll::Rig* rg    = guard ? ragdoll::rigFor(guard) : nullptr;
    const ragdoll::Rig* rx    = xbow ? ragdoll::rigFor(xbow) : nullptr;
    const bool          both  = rg && rx && rg->authored && rx->authored;
    check(both, "both models on their authored rigs (AD's data mounted)");
    if (!both)
    {
        t.verdict(shareTestName);
        return;
    }
    // Both start out equal (the shipped files: the crossbow knight's a copy of the death guard's)
    const za::String g0 = shareTestText(of(guard), *rg), x0 = shareTestText(of(xbow), *rx);
    check(of(guard) && of(xbow) && g0 == x0, "the shipped files: the crossbow knight's the same as the death guard's");

    char was[MAX_OSPATH];
    q_strlcpy(was, vr_rigdata_dir.string, sizeof(was));
    Cvar_Set("vr_rigdata_dir", "rigstudio_test_share");
    newMap();

    // Which files: each its own, shared with none
    char       b[64];
    za::String from;
    filesBase(xbow->name, b, sizeof(b), &from);
    check(!ZA_STRCMP(b, "vrdcrossbow") && from.empty(), "the crossbow knight's files are his own");
    filesBase(guard->name, b, sizeof(b), &from);
    check(!ZA_STRCMP(b, "vrdguard") && from.empty(), "the death guard's files are its own");
    za::Vector<za::String> sharers;
    poseSharers(guard->name, sharers);
    check(sharers.empty(), "the death guard's files shared with no one");

    // poses_from's guard (another pair could still share): only the same bones
    za::UniquePtr<rig2::Rig> a = za::makeUnique<rig2::Rig>(), c = za::makeUnique<rig2::Rig>();
    const bool               peeked = rig2::peek(guard->name, *a) && rig2::peek(xbow->name, *c);
    check(peeked && rig2::sameBones(*a, *c) && c->posesFrom.empty(), "the same 20 bones; no poses_from");
    if (peeked)
    {
        const int fl = rig2::boneByName(*c, "forearm_l");
        if (fl >= 0)
        {
            c->bones[fl].joint = rig2::Joint::Ball;
        }
        check(fl >= 0 && !rig2::sameBones(*a, *c), "a joint changed: not the same bones (each keeps its own files)");
    }

    // An edit on the crossbow knight: his alone
    const char* poseA =
        "qvrrig2anim 1\nmodel progs/vrdcrossbow.mdl\npose sharetest\n  key chest 12 0 5 0 0 0\n"
        "  key forearm_r 40 0 0 0 0 0\nend\noverride stand\n  track head\n    key 2 smooth 0 0 25 0 0 0\n"
        "  end\nend\n";
    ModelData  mx;
    za::String tx;
    const bool readA = shareTestData(mx, xbow, *rx, poseA);
    publish(xbow, mx);
    writeRig(mx, *rx, tx);
    const ModelData* g = of(guard);
    const ModelData* x = of(xbow);
    check(readA && hasPose(x, "sharetest") && !hasPose(g, "sharetest") && (!g || g->overrides.empty()),
          "the crossbow knight's edit: on him, not on the death guard");

    // Saved (as the studio's Save: his own file), read again
    char path[MAX_OSPATH], pathG[MAX_OSPATH], dir[MAX_OSPATH], root[MAX_OSPATH];
    rootDir(root, sizeof(root));
    q_snprintf(dir, sizeof(dir), "%s/rigs", root);
    files::createDirectories(dir);
    rigPath(mx.base.cStr(), path, sizeof(path), true);
    rigPath("vrdguard", pathG, sizeof(pathG), true);
    const bool wrote = files::writeText(path, tx.toStringView());
    check(wrote && ZA_STRSTR(path, "vrdcrossbow.rig2anim.txt") && ZA_STRSTR(tx.cStr(), "model progs/vrdcrossbow.mdl"),
          "saved to the crossbow knight's own file, named his");
    newMap();
    g = of(guard);
    x = of(xbow);
    check(hasPose(x, "sharetest") && !hasPose(g, "sharetest"), "read again: his, not the death guard's");

    // An edit on the death guard: its alone
    const char* poseB = "qvrrig2anim 1\nmodel progs/vrdguard.mdl\npose sharetest2\n  key chest 20 0 -5 0 0 0\nend\n";
    ModelData   mg;
    const bool  readB = shareTestData(mg, guard, *rg, poseB);
    publish(guard, mg);
    g = of(guard);
    x = of(xbow);
    za::String tx2;
    if (x)
    {
        writeRig(*x, *rx, tx2);
    }
    // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): hasPose is false for a null model
    check(readB && hasPose(g, "sharetest2") && !hasPose(x, "sharetest2") && tx2 == tx && x->sharedFrom.empty(),
          "the death guard's edit: on it, the crossbow knight's as he was");

    // Put back: the test's files emptied (its folder is the test's own), the folder, the registry
    (void)files::writeText(path, za::String{"qvrrig2anim 1\nmodel progs/vrdcrossbow.mdl\n"}.toStringView());
    (void)files::writeText(pathG, za::String{"qvrrig2anim 1\nmodel progs/vrdguard.mdl\n"}.toStringView());
    Cvar_Set("vr_rigdata_dir", was);
    newMap();
    if (keep)
    {
        // (a look: on every animation of the death guard's, the head turned and the chest bent; the crossbow knight
        // as he is)
        za::String  text{"qvrrig2anim 1\nmodel progs/vrdguard.mdl\n"};
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(guard));
        AnimGroup   groups[128];
        const int   n = hdr ? animGroups(hdr, groups, 128) : 0;
        for (int i = 0; i < n; i++)
        {
            text +=
                va("override %s\n  track head\n    key 0 smooth 0 0 40 0 0 0\n  end\n"
                   "  track chest\n    key 0 smooth 20 0 0 0 0 0\n  end\nend\n",
                   groups[i].name);
        }
        ModelData mk;
        if (shareTestData(mk, guard, *rg, text.cStr()))
        {
            publish(guard, mk);
        }
        Con_Printf(
            "%s: kept: %d animations of the death guard's posed (head turned, chest bent), the crossbow knight's "
            "not\n",
            shareTestName,
            n);
    }
    t.verdict(shareTestName);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_rigdata_info", info_f);
    Cmd_AddCommand("vr_rigdata_reload", reload_f);
    Cmd_AddCommand("vr_rigdata_share_test", shareTest_f);
}

} // namespace qvr::rigdata
