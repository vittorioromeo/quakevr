// vr_physbugs_tools_test.cpp -- vr_physbugs_tools_test [<case>] (Misc/quakevr/physbugs_tools_test.sh, any map): the cut
// limbs' models and the Ragdoll Tool's list, checked by what a player meets. One verdict line ("physbugstools: N
// passed, M failed"). The cases:
//   skins: a cut limb's skin is uploaded with its triangles' edge texels filled (vr_skin_edge_fill), as its monster's;
//   caps: a limb cut at both ends (a forearm first, then its upper arm) has a cap over each cut, of that cut's corners;
//   ragtool: each behaviour of the Ragdoll Tool runs commands and actions that exist.

#ifndef QVR_NO_TESTS

    #include "q_types.h"
    #include <glm/geometric.hpp>
    #include <glm/vec3.hpp>
    #include "q_limits.h"
    #include "common.h"
    #include "cmd.h"
    #include "console.h"
    #include "zone.h"
    #include "gl_model.h"
    #include "gl_texmgr.h"
    #include "modelgen.h"
    #include "strl_fn.h"
    #include "vr_alloccount.h"
    #include "vr_api_proto.h"
    #include "vr_api_render.h"
    #include "vr_bytes.hpp"
    #include "vr_derived_models.hpp"
    #include "vr_limbmodel.hpp"
    #include "vr_ragdoll.hpp"
    #include "vr_ragtest.hpp"
    #include "vr_ragtool.hpp"
    #include "vr_ragtool_script.hpp"
    #include "vr_testkit.hpp"
    #include "Zancle/Base/IntTypes.hpp"
    #include "Zancle/Base/SizeT.hpp"
    #include "Zancle/Base/Strcmp.hpp"
    #include "Zancle/Base/Strlen.hpp"
    #include "Zancle/Base/Strncmp.hpp"
    #include "Zancle/Container/Vector.hpp"
    #include "Zancle/Math/MinMax.hpp"

    #include <stdlib.h>

namespace qvr::physbugs
{
namespace
{
constexpr const char* testName = "physbugstools";
constexpr const char* bodies[] = {
    "progs/soldier.mdl",
    "progs/knight.mdl",
    "progs/ogre.mdl",
    "progs/enforcer.mdl",
};

// A limb's .mdl as the game loads it: its first skin, its triangles and where its corners are on the monster (units).
struct LimbFile
{
    struct Tri
    {
        int v[3];
    };
    int                   skinWidth{0}, skinHeight{0};
    za::Vector<byte>      skin;
    za::Vector<int>       row; // each vertex's texel row
    za::Vector<Tri>       tris;
    za::Vector<glm::vec3> at;
    za::Vector<int>       source; // each vertex's on the monster (-1: a cap's middle)
};

[[nodiscard]] bool readLimb(const char* name, const ragdoll::Rig& rig, LimbFile& out)
{
    unsigned int pathId = 0;
    byte*        file   = VR_LoadModelFile(name, &pathId);
    if (!file)
    {
        return false;
    }
    const int       skins = bytes::le32(file, 48), verts = bytes::le32(file, 60), tris = bytes::le32(file, 64);
    const glm::vec3 scale{bytes::lef32(file, 8), bytes::lef32(file, 12), bytes::lef32(file, 16)};
    const glm::vec3 origin{bytes::lef32(file, 20), bytes::lef32(file, 24), bytes::lef32(file, 28)};
    out.skinWidth          = bytes::le32(file, 52);
    out.skinHeight         = bytes::le32(file, 56);
    const za::SizeT texels = static_cast<za::SizeT>(out.skinWidth) * static_cast<za::SizeT>(out.skinHeight);
    za::SizeT       at     = 84;
    for (int s = 0; s < skins; s++)
    {
        const int group = bytes::le32(file, at), n = group ? bytes::le32(file, at + 4) : 1;
        at += group ? 8 + static_cast<za::SizeT>(n) * 4 : 4;
        if (s == 0)
        {
            out.skin.emplaceBackRange(file + at, texels);
        }
        at += static_cast<za::SizeT>(n) * texels;
    }
    for (int v = 0; v < verts; v++, at += 12)
    {
        out.row.pushBack(bytes::le32(file, at + 8));
    }
    for (int t = 0; t < tris; t++, at += 16)
    {
        out.tris.pushBack({{bytes::le32(file, at + 4), bytes::le32(file, at + 8), bytes::le32(file, at + 12)}});
    }
    at += 4 + 24; // (its one pose, the same in every frame)
    limbmodel::Piece piece;
    const bool       known = derivedModels::limbPiece(name, piece);
    const glm::vec3  mid   = ragdoll::limbMiddle(rig, piece.bones);
    for (int v = 0; v < verts; v++, at += 4)
    {
        out.at.pushBack(glm::vec3{file[at], file[at + 1], file[at + 2]} * scale + origin + mid);
    }
    VR_HeapFree(file);
    out.source = piece.source;
    return known;
}

[[nodiscard]] const ragdoll::Rig* bodyRig(const char* body)
{
    qmodel_t* m = Mod_ForName(body, false);
    return m && m->type == mod_alias ? ragdoll::rigFor(m) : nullptr;
}

// The texels of `model`'s first skin that its upload changes: each to the colour of a texel beside it, else -1.
[[nodiscard]] int texelsFilled(const char* name, const LimbFile& limb)
{
    qmodel_t* m = Mod_ForName(name, false);
    if (!m || m->type != mod_alias)
    {
        return -1;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(m));
    if (!hdr || !hdr->gltextures[0][0] || hdr->skinwidth != limb.skinWidth || hdr->skinheight != limb.skinHeight)
    {
        return -1;
    }
    const int        mark = Hunk_LowMark();
    za::Vector<byte> skin(limb.skin);
    const byte*      up = VR_SkinEdgeFill(hdr->gltextures[0][0]->name, skin.data(), limb.skinWidth, limb.skinHeight, 1);
    int              filled = 0;
    for (int y = 0; y < limb.skinHeight; y++)
    {
        for (int x = 0; x < limb.skinWidth; x++)
        {
            const byte now = up[y * limb.skinWidth + x];
            if (now == limb.skin[static_cast<za::SizeT>(y * limb.skinWidth + x)])
            {
                continue;
            }
            bool beside = false;
            for (int Y = za::max(y - 1, 0); Y <= za::min(y + 1, limb.skinHeight - 1); Y++)
            {
                for (int X = za::max(x - 1, 0); X <= za::min(x + 1, limb.skinWidth - 1); X++)
                {
                    beside = beside || limb.skin[static_cast<za::SizeT>(Y * limb.skinWidth + X)] == now;
                }
            }
            filled = beside && filled >= 0 ? filled + 1 : -1;
        }
    }
    Hunk_FreeToLowMark(mark);
    return filled;
}

void skinsCase(testkit::Tally& tally)
{
    for (const char* body : bodies)
    {
        const ragdoll::Rig* rig = bodyRig(body);
        if (!rig)
        {
            tally.report(false, testName, va("skins: %s has no rig", body));
            continue;
        }
        int limbs = 0, bare = 0, texels = 0;
        for (int b = 0; b < rig->numBones; b++)
        {
            const char* name = limbmodel::available(body, b) ? limbmodel::keptName(body, b, 0) : "";
            LimbFile    limb;
            if (!name[0] || !readLimb(name, *rig, limb))
            {
                continue;
            }
            const int filled = texelsFilled(name, limb);
            limbs++;
            bare += filled <= 0;
            texels += za::max(filled, 0);
        }
        tally.report(limbs > 0 && bare == 0,
                     testName,
                     va("skins: %s: %d of %d cut limbs drawn with the skin's bare edge texels (%d filled)",
                        body,
                        bare,
                        limbs,
                        texels));
    }
}

// The middles of a limb's caps: the corner every triangle of a cap has. (A cap's triangles are on the flesh under the
// monster's own skin, `skinHeight` rows of it.)
[[nodiscard]] za::Vector<int> capMiddles(const LimbFile& limb, int skinHeight)
{
    za::Vector<int> middles;
    for (const LimbFile::Tri& t : limb.tris)
    {
        bool cap = true, have = false;
        for (const int v : t.v)
        {
            cap = cap && limb.row[static_cast<za::SizeT>(v)] >= skinHeight;
        }
        for (const int m : middles)
        {
            have = have || m == t.v[2];
        }
        if (cap && !have)
        {
            middles.pushBack(t.v[2]);
        }
    }
    return middles;
}

// One of a cut limb's open ends: the limb's corners (the monster's vertices) of the triangles that the cut went through.
struct Ring
{
    za::Vector<int> corners;
    glm::vec3       sum{0.f};
};

[[nodiscard]] bool has(const za::Vector<int>& list, int v)
{
    for (const int l : list)
    {
        if (l == v)
        {
            return true;
        }
    }
    return false;
}

// The cap that joins exactly `ring`'s corners (its middle's vertex), else -1; `off`: how far that is from their middle.
[[nodiscard]] int capOf(const LimbFile& limb, const za::Vector<int>& middles, const Ring& ring, float& off)
{
    off = 1e3f;
    for (const int m : middles)
    {
        za::Vector<int> joined;
        bool            own = true;
        for (const LimbFile::Tri& t : limb.tris)
        {
            for (int c = 0; c < 2 && t.v[2] == m; c++)
            {
                const int from = limb.source[static_cast<za::SizeT>(t.v[c])];
                own            = own && has(ring.corners, from);
                if (!has(joined, from))
                {
                    joined.pushBack(from);
                }
            }
        }
        if (own && joined.size() == ring.corners.size())
        {
            off = glm::distance(limb.at[static_cast<za::SizeT>(m)], ring.sum / static_cast<float>(ring.corners.size()));
            return m;
        }
    }
    return -1;
}

// The limb of `body` at joint `b` whose own end went first, at joint `end`.
void capsOf(testkit::Tally& tally, const char* body, const LimbFile& monster, const ragdoll::Rig& rig, int b, int end, int skinHeight)
{
    const za::U32 gone = ragdoll::limbBones(rig, end), left = ragdoll::limbBones(rig, b) & ~gone;
    if (!limbmodel::available(body, b) || !limbmodel::available(body, end) || !limbmodel::available(body, b, left))
    {
        return;
    }
    const char* name = limbmodel::keptName(body, b, left);
    LimbFile    limb;
    if (!readLimb(name, rig, limb))
    {
        tally.report(false, testName, va("caps: %s can't be made", name));
        return;
    }
    // Its two ends, off the monster's own triangles: near the body, and where the part that went first was.
    Ring nearEnd, farEnd;
    for (const LimbFile::Tri& t : monster.tris)
    {
        int on = 0, out = -1;
        for (const int v : t.v)
        {
            const bool own = (left & (1u << rig.vertBone[static_cast<za::SizeT>(v)])) && has(limb.source, v);
            on += own;
            out = own ? out : v;
        }
        if (on != 2)
        {
            continue;
        }
        Ring& ring = gone & (1u << rig.vertBone[static_cast<za::SizeT>(out)]) ? farEnd : nearEnd;
        for (const int v : t.v)
        {
            if (v != out && !has(ring.corners, v))
            {
                ring.corners.pushBack(v);
                ring.sum += monster.at[static_cast<za::SizeT>(v)];
            }
        }
    }
    if (nearEnd.corners.empty() || farEnd.corners.empty()) // (nothing of the body crosses that joint: one end only)
    {
        return;
    }
    const za::Vector<int> middles = capMiddles(limb, skinHeight);
    float                 nearOff = 0.f, farOff = 0.f;
    const int       nearMid = capOf(limb, middles, nearEnd, nearOff), farMid = capOf(limb, middles, farEnd, farOff);
    constexpr float packed = 0.25f; // (a vertex is a byte an axis)
    tally.report(middles.size() == 2 && nearMid >= 0 && farMid >= 0 && nearOff < packed && farOff < packed,
                 testName,
                 va("caps: %s (%s, no %s): %d caps for 2 cuts%s%s",
                    name,
                    rig.bones[b].name,
                    rig.bones[end].name,
                    static_cast<int>(middles.size()),
                    nearMid < 0 || nearOff >= packed ? "; near cut not closed" : "",
                    farMid < 0 || farOff >= packed ? "; far cut not closed" : ""));
    // The blood's jet comes from the near end: the one vertex that is on no bone of the monster's is that cap's middle.
    int jets = 0, jet = -1;
    for (za::SizeT v = 0; v < limb.source.size(); v++)
    {
        if (limb.source[v] < 0)
        {
            jets++;
            jet = static_cast<int>(v);
        }
    }
    const float jetOff = jet >= 0 ? glm::distance(limb.at[static_cast<za::SizeT>(jet)],
                                                  nearEnd.sum / static_cast<float>(nearEnd.corners.size()))
                                  : 1e3f;
    tally.report(jets == 1 && jetOff < packed,
                 testName,
                 va("caps: %s: blood %.1f units from its near cut's middle", name, jetOff));
    // A jointed one bends: its far cap goes with the bone it closes.
    const ragdoll::Rig* own = ragdoll::limbRigFor(Mod_ForName(name, false));
    if (own && farMid >= 0)
    {
        const int bone = own->bones[own->vertBone[static_cast<za::SizeT>(farMid)]].source;
        tally.report(bone == rig.bones[end].parent,
                     testName,
                     va("caps: %s: far cap on %s, the cut's on %s",
                        name,
                        rig.bones[bone].name,
                        rig.bones[rig.bones[end].parent].name));
    }
}

void capsCase(testkit::Tally& tally)
{
    for (const char* body : bodies)
    {
        const ragdoll::Rig* rig = bodyRig(body);
        if (!rig)
        {
            tally.report(false, testName, va("caps: %s has no rig", body));
            continue;
        }
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig->model)));
        LimbFile    monster;
        (void)readLimb(body, *rig, monster); // (false: no limb)
        for (int b = 0; b < rig->numBones; b++)
        {
            for (int end = b + 1; end < rig->numBones; end++)
            {
                if (ragdoll::limbBones(*rig, b) & (1u << end))
                {
                    capsOf(tally, body, monster, *rig, b, end, hdr->skinheight);
                }
            }
        }
    }
}

void ragtoolCase(testkit::Tally& tally)
{
    constexpr const char* act = "vr_ragdoll_act ";
    for (int i = 0; i < ragtool::behaviourCount(); i++)
    {
        const ragtool::script::Behaviour& b = ragtool::script::behaviours[i];
        for (int k = 0; k < ragtool::script::mostSteps && b.steps[k].op != ragtool::script::Op::End; k++)
        {
            if (b.steps[k].op != ragtool::script::Op::Cmd)
            {
                continue;
            }
            const char* text = b.steps[k].text;
            char        first[64];
            COM_Parse(text);
            q_strlcpy(first, com_token, sizeof(first));
            bool there = Cmd_Exists(first);
            if (there && !ZA_STRNCMP(text, act, ZA_STRLEN(act)))
            {
                COM_Parse(text + ZA_STRLEN(act));
                char command[96];
                q_snprintf(command, sizeof(command), "%s%s", act, com_token);
                there = false;
                for (int r = 0; r < ragtest::rowCount(); r++)
                {
                    there = there || !ZA_STRCMP(ragtest::row(r).command, command);
                }
            }
            tally.report(there,
                         testName,
                         va("ragtool: \"%s\" runs \"%s\"%s", b.label, text, there ? "" : ": there is no such thing"));
        }
    }
}
} // namespace

void toolsTest_f()
{
    const char*    only = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    testkit::Tally tally;
    const auto     asked = [&](const char* name) { return !only[0] || !ZA_STRCMP(only, name); };
    if (asked("skins"))
    {
        skinsCase(tally);
    }
    if (asked("caps"))
    {
        capsCase(tally);
    }
    if (asked("ragtool"))
    {
        ragtoolCase(tally);
    }
    tally.verdict(testName);
}
} // namespace qvr::physbugs

#endif
