// vr_monstermods.cpp -- changes to monster models as they load.
//
// The knights drop their swords when they die (QC: a usable weapon, v_ksword.mdl / v_hksword.mdl,
// made by Misc/quakevr/make_swords.py): their death frames must not show the sword any more. The
// sword's vertices of every "death*" frame are collapsed to a point (its triangles vanish). The
// sword is found as make_swords.py finds it: in Quake VR's own models by their known vertices; in
// id's, the knight's by the blade's strips on the skin and the hell knight's as the longest separate
// piece of its mesh (a mod's models laid out the same way work too; others are left alone).
//
// The ogres drop their chainsaws likewise (QC VR_DropOgreChainsaw: v_chainsaw.mdl, made by
// Misc/quakevr/make_chainsaw.py): Quake VR's ogre's chainsaw is hidden in its death frames ("death*" and
// "bdeath*") by its known vertices; id's ogre (or another) is left alone; Dawn of the Machine's rocket ogre's too (MG3's
// model, its chainsaw in his right hand). So are the grunts' shotguns and the
// enforcers' laser rifles (QC vr_enemyguns.qc: v_gruntgun.mdl and v_enfrifle.mdl, made by
// Misc/quakevr/make_enemyguns.py): Quake VR's soldier's and enforcer's guns, by their known vertices.
//
// Dawn of the Machine's Super Axe loses the first-person arm its model holds it with (superAxePoses).
//
// AD's death guard and crossbow knight as armed knights: their models made from AD's without the weapon, their frames in
// the knight's order (VR_AdArmedModelFile, at the end).

#include "q_types.h"
#include "vr_modelmetadata.hpp"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "sys.h"
#include "common.h"
#include "console.h"
#include "modelgen.h"
#include "gl_model.h"
#include "vr_alloccount.h"
#include "vr_bytes.hpp"
#include "vr_mdlbuild.hpp"
#include "vr_rig2.hpp"

#include "Zancle/Algorithm/Iota.hpp"
#include "Zancle/Algorithm/MaxElement.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"


namespace
{

[[nodiscard]] int uvS(const stvert_t* st, const dtriangle_t& t, int v, int skinWidth)
{
    const int s = st[v].s;
    return st[v].onseam && !t.facesfront ? s + skinWidth / 2 : s;
}

// The knight's sword: triangles on the blade's strips (the left of each half of the skin).
za::Vector<int> knightSword(const aliashdr_t* hdr, const stvert_t* st, const dtriangle_t* tris)
{
    za::Vector<int> out;
    const int       half = hdr->skinwidth / 2;
    for (int i = 0; i < hdr->numtris; i++)
    {
        bool all = true;
        for (int k = 0; k < 3 && all; k++)
        {
            const int v = tris[i].vertindex[k];
            const int s = uvS(st, tris[i], v, hdr->skinwidth);
            all         = (s < 22 || (s >= half - 2 && s < half + 22)) && st[v].t < 120;
        }
        if (all)
        {
            out.pushBack(i);
        }
    }
    return out;
}

// The hell knight's sword: the longest separate piece of the mesh, apart from the body.
za::Vector<int> separatePieceSword(const aliashdr_t* hdr, const dtriangle_t* tris, const trivertx_t* pose)
{
    za::Vector<int> parent(hdr->numverts);
    za::iota(parent.begin(), parent.end(), 0);
    const auto find = [&](int a)
    {
        while (parent[a] != a)
        {
            parent[a] = parent[parent[a]];
            a         = parent[a];
        }
        return a;
    };
    for (int i = 0; i < hdr->numtris; i++)
    {
        parent[find(tris[i].vertindex[0])] = find(tris[i].vertindex[1]);
        parent[find(tris[i].vertindex[1])] = find(tris[i].vertindex[2]);
    }

    za::Vector<int> count(hdr->numverts, 0);
    for (int v = 0; v < hdr->numverts; v++)
    {
        count[find(v)]++;
    }
    const int body = static_cast<int>(za::maxElement(count.begin(), count.end()) - count.begin());

    // Each piece's length: its bounding box's diagonal.
    za::Vector<float> lo(hdr->numverts * 3, 1e9f), hi(hdr->numverts * 3, -1e9f);
    for (int v = 0; v < hdr->numverts; v++)
    {
        const int r = find(v);
        for (int k = 0; k < 3; k++)
        {
            lo[r * 3 + k] = za::min(lo[r * 3 + k], static_cast<float>(pose[v].v[k]) * hdr->scale[k]);
            hi[r * 3 + k] = za::max(hi[r * 3 + k], static_cast<float>(pose[v].v[k]) * hdr->scale[k]);
        }
    }
    int   best       = -1;
    float bestLength = 0.f;
    for (int r = 0; r < hdr->numverts; r++)
    {
        if (r == body || count[r] < 4 || find(r) != r)
        {
            continue;
        }
        const float dx = hi[r * 3] - lo[r * 3], dy = hi[r * 3 + 1] - lo[r * 3 + 1], dz = hi[r * 3 + 2] - lo[r * 3 + 2];
        const float length = za::sqrt(dx * dx + dy * dy + dz * dz);
        if (length > bestLength)
        {
            best       = r;
            bestLength = length;
        }
    }

    za::Vector<int> out;
    for (int i = 0; i < hdr->numtris && best >= 0; i++)
    {
        if (find(tris[i].vertindex[0]) == best)
        {
            out.pushBack(i);
        }
    }
    return out;
}

// Quake VR's own knight models (quakevr/progs, higher detail than id's): their swords' vertices,
// found by hand (Misc/quakevr/make_swords.py uses the same lists; the hell knight's here also has the blade's guard, a
// piece his hand holds: hidden too, so his corpse and ragdoll hold nothing). The knight's frames are numbered,
// not named: its death frames are id's (the last 21, death1 .. deathb11). And Quake VR's ogre's chainsaw
// (Misc/quakevr/make_chainsaw.py: vertices 416..496, a separate piece), its soldier's shotgun and its enforcer's laser
// rifle (Misc/quakevr/make_enemyguns.py: separate pieces). The soldier's frames are not named either: its death frames
// are id's 8..28 (death1 .. deathc11).
struct VertRange
{
    int first, count; // vertices first .. first + count - 1
};

inline constexpr int knownSwordRanges = 5; // the most ranges a row has (the knight's)

struct KnownSword
{
    qvr::modelmeta::Id model;
    int                numverts, numtris;
    VertRange          verts[knownSwordRanges]; // its vertices (a range with count 0: none)
    int                firstDeath, lastDeath;   // frame indices, or -1: by name
    const char*        dropped;                 // the log's name for what it drops
};

const KnownSword knownSwords[] = {
    // The knight's blade (334.., 363.., 524, 535..540, and in 557..648 with the handle and the guard: seven small separate
    // pieces, their own vertices, found on the blade's axis behind and across it in the idle pose, moving with it, left in
    // his hand and lying about his corpse before).
    {qvr::modelmeta::Id::Knight, 655, 697, {{334, 3}, {363, 3}, {524, 1}, {535, 6}, {557, 92}}, 76, 96, "sword"},
    // (The hell knight's blade, and its guard: a piece of its own his hand holds, the dropped sword has its own hilt.)
    // clang-format off
    {qvr::modelmeta::Id::Hknight, 538, 996, {{42, 17}, {332, 34}, {525, 8}}, -1, -1, "sword"}, // (996: 4 zero-area triangles gone)
    {qvr::modelmeta::Id::Ogre, 497, 952, {{416, 81}}, -1, -1, "chainsaw"}, // (952: 338 zero-area triangles gone, archive/ROUND24.md "Model topology fixes")
    {qvr::modelmeta::Id::Soldier, 555, 810, {{463, 86}}, 8, 28, "shotgun"},
    {qvr::modelmeta::Id::Enforcer, 479, 924, {{22, 2}, {100, 1}, {400, 31}, {455, 24}}, -1, -1, "laser rifle"}, // (924: 60 zero-area triangles gone)
    // clang-format on
    // Dawn of the Machine's rocket ogre (owned/mg3/progs/ogre_rocket.mdl, read in place): the chainsaw in his right hand
    // (a box and a long bar behind him, a piece of its own: 0..47, 649..652, 940..981), hidden in his deaths (frames
    // unnamed, id's ogre's order: death1-14 and bdeath1-10, 112..135); he drops one (QC ogre_die), his ragdoll holds none.
    {qvr::modelmeta::Id::Mg3OgreRocket, 982, 1367, {{0, 48}, {649, 4}, {940, 42}}, 112, 135, "chainsaw"},
    // AD support: Arcane Dimensions' armed monsters (their guns and gear, hidden in their deaths; vr_ad_monsters.qc
    // VR_AD_Dying drops them), to the Grem entry below.
    {qvr::modelmeta::Id::AdSoldier, 555, 810, {{463, 86}}, 8, 28, "burst rifle"},
    {qvr::modelmeta::Id::AdEnforcer, 222, 424, {{0, 17}, {45, 16}}, 41, 65, "gun and muzzle effect"},
    {qvr::modelmeta::Id::AdCenturion, 284, 544, {{0, 17}, {45, 16}, {222, 62}}, 18, 42, "gun, muzzle effect and hover board"},
    {qvr::modelmeta::Id::AdPyro, 277, 530, {{0, 33}, {194, 32}}, 41, 65, "gun, muzzle effect and hose"},
    {qvr::modelmeta::Id::AdFumigator, 277, 530, {{0, 33}, {194, 32}}, 41, 65, "gun, muzzle effect and hose"},
    // AD's crossbow knight: the crossbow, a rigid piece (vertices 772..1119: bow, string, bolt), hidden in his deaths
    // (frames 225..255, the rig's: ragdoll_rigs); VR_ADGun_Drop drops it.
    {qvr::modelmeta::Id::AdDcrossbow, 1120, 874, {{772, 348}}, 225, 255, "crossbow"},
    // AD's melee monsters (their weapons, rigid pieces in the hand, found moving with it in every frame alive; hidden in
    // their deaths, the rigs' frames: vr_ad_rigs.inc; QC VR_ADMelee_Drop drops them, vr_admelee.cpp makes them): the death
    // fury's two swords (1240..1307 and 1308..1375), the death knight's, the death guard's sword (deaths A-D), the
    // hunter ogres' hammer and mace. (The zombie knight's falls are its knockdown's too: its rig keeps the blade a loose
    // piece instead, held alive and gone from its dead ragdoll: vr_ad_rigs.inc QVR_AD_RIG_KEPT.)
    {qvr::modelmeta::Id::AdDfury, 1376, 1070, {{1240, 136}}, 224, 254, "two swords"},
    {qvr::modelmeta::Id::AdDknight, 911, 802, {{870, 41}}, 212, 243, "sword"},
    // The Dark Prince (the death knight's mesh and frames), the justice knight (its flat sword 0..91; deaths B 103..111,
    // A 112..121) and the judicator (its sword 680..779, the same deaths): their swords drop (swords4).
    {qvr::modelmeta::Id::AdDprince, 911, 802, {{870, 41}}, 212, 243, "sword"},
    {qvr::modelmeta::Id::AdJustice, 1008, 1148, {{0, 92}}, 103, 121, "sword"},
    {qvr::modelmeta::Id::AdJudge, 1016, 1156, {{680, 100}}, 103, 121, "sword"},
    {qvr::modelmeta::Id::AdDguard, 585, 564, {{544, 41}}, 195, 255, "sword"},
    {qvr::modelmeta::Id::AdHogreham, 1306, 1012, {{210, 273}}, 137, 160, "hammer"},
    {qvr::modelmeta::Id::AdHogremac, 1224, 1002, {{216, 191}}, 132, 155, "mace"},
    // AD's death sergeant's flail (its handle, chain and spiked head: 870..1264, the model's last pieces, AD's gib's mesh
    // w_blueflail.mdl), hidden in its deaths (223..254, the rig's: vr_ad_rigs.inc, whose seeds no longer give it a bone
    // of its own); QC VR_ADMelee_Drop drops it, vr_admelee.cpp makes it.
    {qvr::modelmeta::Id::AdDsergeant, 1265, 1042, {{870, 395}}, 223, 254, "flail"},
    // AD's chainsaw ogres (QC VR_AD_DropChainsaw: Quake VR's chainsaw, as Quake VR's ogre's): the nail, flak and marksman
    // ogre (progs/mon_ogre.mdl, id's mesh: the chainsaw its own piece, 20..51; deaths 112..135) and the hunter ogre
    // (progs/mon_hogre.mdl: 210..332; deaths S, A and B 154..187). Their grenade launchers stay.
    {qvr::modelmeta::Id::AdOgre, 169, 326, {{20, 32}}, 112, 135, "chainsaw"},
    {qvr::modelmeta::Id::AdHogre, 1017, 820, {{210, 123}}, 154, 187, "chainsaw"},
    // AD's other sword users (QC VR_ADMelee_Drop: Quake VR's knight's and hell knight's swords): AD's knight, its hell
    // knight (id's mesh), the death lord and Quoth's death guard (Quoth's hell knight meshes); the sword a piece of its
    // own, hidden in the frames named death*.
    {qvr::modelmeta::Id::AdKnight, 268, 376, {{247, 21}}, 66, 86, "sword"},
    {qvr::modelmeta::Id::AdHknight, 250, 452, {{74, 25}}, 42, 62, "sword"},
    {qvr::modelmeta::Id::AdDlord, 245, 446, {{69, 25}}, 42, 62, "sword"},
    {qvr::modelmeta::Id::AdDguardq, 176, 344, {{0, 25}}, 42, 62, "sword"},
    // AD's deflector: its muzzle effect (0..16, as the enforcer's) and its three field rings (222..266, tucked in its
    // chest but in its field frames), hidden in its deaths (51..75, the rig's: vr_ad_rigs.inc), so its ragdoll holds
    // none (specks: Rig::hideLoose). It keeps its gun.
    {qvr::modelmeta::Id::AdDeflector, 267, 514, {{0, 17}, {222, 45}}, 51, 75, "muzzle effect and field rings"},
    // Hipnotic's gremlin: the gun he steals (its own piece, tucked inside his body but in his g* frames), hidden in his
    // deaths (death1-12, flip1-8: he drops it, gremlin_die), so his ragdoll holds none (archive/ROUND21.md, "Ragdolls 5").
    {qvr::modelmeta::Id::Grem, 123, 245, {{85, 38}}, 104, 123, "stolen gun"},
};

// A model's row by its kind alone (any vertex count), or none.
[[nodiscard]] const KnownSword* knownSwordRow(qvr::modelmeta::Id id)
{
    for (const KnownSword& k : knownSwords)
    {
        if (k.model == id)
        {
            return &k;
        }
    }
    return nullptr;
}

// What a monster's model drops (the log's name for it): its row's; a knight's model not Quake VR's own: a sword.
[[nodiscard]] const char* droppedName(const char* model)
{
    const KnownSword* k = knownSwordRow(qvr::modelmeta::identifyPath(model));
    return k ? k->dropped : "sword";
}

// Dawn of the Machine's Super Axe (owned/mg3/progs/v_hammer.mdl and its glowing twin, read from the owned MG3 pack in
// place: vr_gamedir.cpp VR_OwnedFile; QC vr_mg3_weapons.qc): a first-person model with the arm that holds it. Quake
// VR's hand holds it instead. The arm (every piece of the mesh but the axe, the largest; pieces joined where their
// vertices coincide: the seams' copies) is collapsed onto one point of the handle; every pose is the first (the swing's
// other frames move the axe across the view: the hand moves it here); and the axe is turned and moved to lie as Quake
// VR's axe lies (its handle's end and line on the axe's, its blade the same way; Misc/quakevr/fit_superaxe.py measures
// it), so the axe's weapon settings, moved by the new scale_origin, hold it (slot 24: vr_weapons.inc). Only the release
// measured (795 vertices, 1242 triangles); another is left as it is (held as drawn in the view, its arm too).
void superAxePoses(const char* name, aliashdr_t* hdr, const dtriangle_t* tris, trivertx_t** poses)
{
    constexpr int knownVerts = 795, knownTris = 1242;
    if (hdr->numverts != knownVerts || hdr->numtris != knownTris || hdr->numposes < 1)
    {
        Con_DPrintf("VR: %s: not the Super Axe measured (%d vertices, %d triangles): left as it is\n",
                    name,
                    hdr->numverts,
                    hdr->numtris);
        return;
    }
    // fit_superaxe.py: the model's point p lies at R p + t (R a rotation, rows below).
    constexpr float rot[3][3] = {{0.82941f, 0.44756f, -0.33432f},
                                 {-0.46879f, 0.8831f, 0.01921f},
                                 {0.30383f, 0.14079f, 0.94226f}};
    constexpr float move[3]   = {-18.621f, 20.0023f, 30.9663f};

    const int         n     = hdr->numverts;
    const trivertx_t* first = poses[0];
    za::Vector<int>   parent(n);
    za::iota(parent.begin(), parent.end(), 0);
    const auto find = [&](int a)
    {
        while (parent[a] != a)
        {
            parent[a] = parent[parent[a]];
            a         = parent[a];
        }
        return a;
    };
    for (int i = 0; i < hdr->numtris; i++)
    {
        parent[find(tris[i].vertindex[0])] = find(tris[i].vertindex[1]);
        parent[find(tris[i].vertindex[1])] = find(tris[i].vertindex[2]);
    }
    for (int a = 0; a < n; a++)
    {
        for (int b = a + 1; b < n; b++)
        {
            if (first[a].v[0] == first[b].v[0] && first[a].v[1] == first[b].v[1] && first[a].v[2] == first[b].v[2])
            {
                parent[find(a)] = find(b);
            }
        }
    }
    za::Vector<int> count(n, 0);
    for (int v = 0; v < n; v++)
    {
        count[find(v)]++;
    }
    const int axe = static_cast<int>(za::maxElement(count.begin(), count.end()) - count.begin());

    // Each vertex where it lies now (model units), the arm's on the axe's vertex nearest the arm's middle.
    za::Vector<glm::vec3> at(n);
    glm::vec3             armMiddle{0.f};
    int                   armCount = 0;
    for (int v = 0; v < n; v++)
    {
        const glm::vec3 p{first[v].v[0] * hdr->scale[0] + hdr->scale_origin[0],
                          first[v].v[1] * hdr->scale[1] + hdr->scale_origin[1],
                          first[v].v[2] * hdr->scale[2] + hdr->scale_origin[2]};
        for (int k = 0; k < 3; k++)
        {
            at[v][k] = rot[k][0] * p.x + rot[k][1] * p.y + rot[k][2] * p.z + move[k];
        }
        if (find(v) != axe)
        {
            armMiddle += at[v];
            armCount++;
        }
    }
    if (armCount > 0)
    {
        armMiddle /= static_cast<float>(armCount);
        int   onto = -1;
        float best = 1e9f;
        for (int v = 0; v < n; v++)
        {
            const float d = glm::length(at[v] - armMiddle);
            if (find(v) == axe && d < best)
            {
                best = d;
                onto = v;
            }
        }
        for (int v = 0; v < n && onto >= 0; v++)
        {
            if (find(v) != axe)
            {
                at[v] = at[onto];
            }
        }
    }

    glm::vec3 lo{1e9f}, hi{-1e9f};
    float     radius = 0.f;
    for (const glm::vec3& p : at)
    {
        lo     = glm::min(lo, p);
        hi     = glm::max(hi, p);
        radius = za::max(radius, glm::length(p));
    }
    const glm::vec3 scale = glm::max((hi - lo) / 255.f, glm::vec3{1e-4f});

    // The normals turned with it (the nearest of Quake's 162).
    za::Vector<trivertx_t> pose(n);
    for (int v = 0; v < n; v++)
    {
        const float* o = r_avertexnormals[za::min<int>(first[v].lightnormalindex, NUMVERTEXNORMALS - 1)];
        glm::vec3    turned;
        for (int k = 0; k < 3; k++)
        {
            turned[k] = rot[k][0] * o[0] + rot[k][1] * o[1] + rot[k][2] * o[2];
        }
        int   normal = 0;
        float dot    = -2.f;
        for (int i = 0; i < NUMVERTEXNORMALS; i++)
        {
            const float d = turned.x * r_avertexnormals[i][0] + turned.y * r_avertexnormals[i][1] +
                            turned.z * r_avertexnormals[i][2];
            if (d > dot)
            {
                dot    = d;
                normal = i;
            }
        }
        for (int k = 0; k < 3; k++)
        {
            pose[v].v[k] = static_cast<byte>(za::min(255.f, za::max(0.f, (at[v][k] - lo[k]) / scale[k] + 0.5f)));
        }
        pose[v].lightnormalindex = static_cast<byte>(normal);
    }
    for (int p = 0; p < hdr->numposes; p++)
    {
        ZA_MEMCPY(poses[p], pose.data(), sizeof(trivertx_t) * static_cast<za::SizeT>(n));
    }
    trivertx_t boxLo{}, boxHi{};
    for (int k = 0; k < 3; k++)
    {
        boxLo.v[k] = 0;
        boxHi.v[k] = 255;
    }
    for (int f = 0; f < hdr->numframes; f++)
    {
        hdr->frames[f].bboxmin = boxLo;
        hdr->frames[f].bboxmax = boxHi;
    }
    for (int k = 0; k < 3; k++)
    {
        hdr->scale[k]        = scale[k];
        hdr->scale_origin[k] = lo[k];
    }
    hdr->boundingradius = radius;
    Con_DPrintf("VR: %s: the arm (%d vertices) taken away, laid as the axe (scale_origin %.3f %.3f %.3f)\n",
                name,
                armCount,
                lo.x,
                lo.y,
                lo.z);
}

} // namespace

static void aliasPosesLoaded(const char* name, void* aliashdr, const stvert_t* stverts, const dtriangle_t* tris, trivertx_t** poses);

// Mod_LoadAliasModel, after the frames are read (poses writable, before the bounds and the vertex
// buffer are made).
extern "C" void VR_AliasPosesLoaded(const char*        name,
                                    void*              aliashdr,
                                    const stvert_t*    stverts,
                                    const dtriangle_t* tris,
                                    trivertx_t**       poses)
{
    const double t0 = Sys_DoubleTime(); // load timing (vr_startup_times)
    aliasPosesLoaded(name, aliashdr, stverts, tris, poses);
    VR_TimeAdd("  their VR poses hook", Sys_DoubleTime() - t0);
}

static void aliasPosesLoaded(const char* name, void* aliashdr, const stvert_t* stverts, const dtriangle_t* tris, trivertx_t** poses)
{
    aliashdr_t* hdr = static_cast<aliashdr_t*>(aliashdr);
    const auto  id  = qvr::modelmeta::identifyPath(name);
    if (id == qvr::modelmeta::Id::Mg3SuperAxe || id == qvr::modelmeta::Id::Mg3SuperAxeGlow)
    {
        superAxePoses(name, hdr, tris, poses);
        return;
    }
    const bool knight     = id == qvr::modelmeta::Id::Knight;
    const bool hellKnight = id == qvr::modelmeta::Id::Hknight;
    // The rest of the table's kinds (the ogre, the soldier, the enforcer: Quake VR's own models; the gremlin: Hipnotic's;
    // the rocket ogre: MG3's; Arcane Dimensions' armed monsters: AD's): only the models with their row's counts.
    const bool knownOnly = !knight && !hellKnight && knownSwordRow(id);
    if (!knight && !hellKnight && !knownOnly)
    {
        return;
    }

    const KnownSword* known = nullptr;
    for (const KnownSword& k : knownSwords)
    {
        if (id == k.model && hdr->numverts == k.numverts && hdr->numtris == k.numtris)
        {
            known = &k;
        }
    }

    za::Vector<int> sword;
    if (known)
    {
        za::Vector<char> in(hdr->numverts, 0);
        for (const VertRange& r : known->verts)
        {
            for (int v = r.first; v < r.first + r.count; v++)
            {
                in[v] = 1;
            }
        }
        for (int i = 0; i < hdr->numtris; i++)
        {
            if (in[tris[i].vertindex[0]] && in[tris[i].vertindex[1]] && in[tris[i].vertindex[2]])
            {
                sword.pushBack(i);
            }
        }
    }
    else if (!knownOnly)
    {
        sword = knight ? knightSword(hdr, stverts, tris) : separatePieceSword(hdr, tris, poses[0]);
    }
    if (sword.empty())
    {
        return;
    }

    // The sword's own vertices (not the hand's, which the knight's hilt shares).
    za::Vector<char> inSword(hdr->numverts, 0), inRest(hdr->numverts, 0);
    za::Vector<char> isSwordTri(hdr->numtris, 0);
    for (int i : sword)
    {
        isSwordTri[i] = 1;
    }
    for (int i = 0; i < hdr->numtris; i++)
    {
        for (int k = 0; k < 3; k++)
        {
            (isSwordTri[i] ? inSword : inRest)[tris[i].vertindex[k]] = 1;
        }
    }
    za::Vector<int> own, shared;
    for (int v = 0; v < hdr->numverts; v++)
    {
        if (inSword[v])
        {
            (inRest[v] ? shared : own).pushBack(v);
        }
    }

    // Onto the hilt (the hand) if it shares it, else the sword's middle.
    const za::Vector<int>& anchor = shared.empty() ? own : shared;
    int                    frames = 0;
    for (int f = 0; f < hdr->numframes; f++)
    {
        const maliasframedesc_t& fd = hdr->frames[f];
        const bool death = known && known->firstDeath >= 0
                               ? f >= known->firstDeath && f <= known->lastDeath
                               : ZA_STRNCMP(fd.name, "death", 5) == 0 || ZA_STRNCMP(fd.name, "bdeath", 6) == 0 ||
                                     ZA_STRNCMP(fd.name, "fdeath", 6) == 0;
        if (!death)
        {
            continue;
        }
        frames++;
        for (int p = fd.firstpose; p < fd.firstpose + fd.numposes; p++)
        {
            trivertx_t* pose = poses[p];
            int         sum[3]{};
            for (int v : anchor)
            {
                for (int k = 0; k < 3; k++)
                {
                    sum[k] += pose[v].v[k];
                }
            }
            for (int v : own)
            {
                for (int k = 0; k < 3; k++)
                {
                    pose[v].v[k] = static_cast<byte>(sum[k] / static_cast<int>(anchor.size()));
                }
            }
        }
    }
    Con_DPrintf("VR: %s: the %s (%d vertices) hidden in %d death frames\n",
                name,
                droppedName(name),
                static_cast<int>(own.size()),
                frames);
}

// ---- AD's death guard and crossbow knight as armed knights (QC vr_armedmon.qc rows 4 and 5; ARMED_MONSTERS.md) ----
//
// progs/vrdguard.mdl and progs/vrdcrossbow.mdl are made as they load from AD's own progs/mon_dguard.mdl and
// progs/mon_dcrossbow.mdl (nothing of AD's is written anywhere): their meshes, skins and vertex numbering AD's, the
// weapon's triangles dropped (its vertices kept: QC reads its line in every frame), and their frames laid out as the
// knight's (QC orig_mon_knight.qc's $frame macros: stand 0-8, runb 9-16, runattack 17-27, pain 28-30, painb 31-41,
// attackb 42-52 with its first twice (43 is never played), walk 53-66, kneel 67-71, standing 72-75, death 76-85, deathb
// 86-96: Misc/quakevr/monster_frames_check.py), each taken from AD's
// nearest action and blended between AD's frames where the counts differ. So the knight's own code (its health, sounds,
// AI, pains, deaths) plays them, and the armed knight's frame numbers serve their rows. The living frames are turned
// about the vertical so their bodies are square to the way they face (AD's crossbow knight stands 40 degrees
// side-on: the armed poses are made facing ahead); the deaths are AD's as they are.
// (xbowneutral, 2026-12-03, his words: "make it neutral like the other armed humanoids": the crossbow knight is squared
// by his waist, not his shoulders: they hold the crossbow, so his body stood 17 degrees turned under square shoulders,
// his feet with it. His stand (frames 0-8: the rig's rest) is made neutral as well: his head turned forward (AD's looks
// 22.5 degrees along the crossbow: his other living frames' look ahead already) and his arms kept as his shoulders had
// them (each arm turned back about its clavicle's pivot), by his rig's weights. archive/ROUND26.md, "xbowneutral".)
namespace
{
struct ArmedSeg
{
    int  dst, n;    // its frames in the knight's order: first, how many
    int  src, srcN; // AD's frames it is made from: first, how many
    bool cyclic;    // a loop (its last blends back into its first)
    bool square;    // turned square to the way it faces
};
struct ArmedAdModel
{
    qvr::modelmeta::Id id;
    const char*        src;
    int                numVerts, numTris;
    int                weaponFirst, weaponCount; // (vr_monstermods.cpp knownSwords' range)
    int                squareR, squareL;         // a vertex on each side (the square turn: their line across)
    // The stand's (segs[0]: the rig's rest) arms kept as squared by these (a vertex on each shoulder; -1: as the body),
    // its head turned about the vertical by headYaw and its legs by legYaw (left, right; degrees, + to its left): all
    // by the rig's weights (rigName's).
    int         shoulderR, shoulderL;
    float       headYaw, legYaw[2];
    const char* rigName;
    ArmedSeg    segs[12];
};
constexpr int armedFrames = 97;
// (AD's frames: Quake/game/ad/ad_mon_dguard.cpp, ad_mon_dcrossbow.cpp $frame lists. Neither has a kneel: the take bends
// over as its forward death starts, as the armed death knight's does; standing is its pain's getting up.)
constexpr ArmedAdModel armedAdModels[] = {
    {qvr::modelmeta::Id::VrDguard,
     "progs/mon_dguard.mdl",
     585,
     564,
     544,
     41,
     215,
     58,
     -1,
     -1,
     0.f,
     {0.f, 0.f},
     nullptr,
     {{0, 9, 0, 12, true, true},         // stand1-12
      {9, 8, 109, 6, true, true},        // run1-6
      {17, 11, 183, 12, false, true},    // char_a1-12
      {28, 3, 167, 5, false, true},      // painA1-5
      {31, 11, 172, 11, false, true},    // painD1-11
      {42, 1, 115, 1, false, true},      // slice1
      {43, 10, 115, 15, false, true},    // slice1-15
      {53, 14, 95, 14, true, true},      // walk1-14
      {67, 5, 227, 5, false, true},      // deathC1-5 (forward, a stoop)
      {72, 4, 179, 4, false, true},      // painD8-11 (getting up)
      {76, 10, 195, 12, false, false},   // deathA1-12
      {86, 11, 207, 20, false, false}}}, // deathB1-20
    {qvr::modelmeta::Id::VrDcrossbow,
     "progs/mon_dcrossbow.mdl",
     1120,
     874,
     772,
     348,
     209, // (his waist: 319 front left, 209 back right)
     319,
     215, // (his shoulders: before xbowneutral, his square turn)
     35,
     -22.5f,
     {3.2f, 7.1f}, // (his feet as the death guard's: they stood 3.2 and 7.1 degrees turned right)
     "progs/vrdcrossbow.mdl",
     {{0, 9, 0, 10, true, true},         // stand1-10
      {9, 8, 128, 6, true, true},        // run1-6
      {17, 11, 146, 15, false, true},    // smash1-15
      {28, 3, 209, 5, false, true},      // painA1-5
      {31, 11, 214, 11, false, true},    // painD1-11
      {42, 1, 134, 1, false, true},      // slice1
      {43, 10, 134, 12, false, true},    // slice1-12
      {53, 14, 114, 14, true, true},     // walk1-14
      {67, 5, 226, 5, false, true},      // death2-6 (a stoop)
      {72, 4, 221, 4, false, true},      // painD8-11 (getting up)
      {76, 10, 225, 11, false, false},   // death1-11
      {86, 11, 236, 20, false, false}}}, // deathb1-20
};

[[nodiscard]] int readInt(const byte* p)
{
    return qvr::bytes::le32(p, 0);
}
[[nodiscard]] float readFloat(const byte* p)
{
    return qvr::bytes::lef32(p, 0);
}
void putInt(za::Vector<byte>& out, int v)
{
    v             = LittleLong(v);
    const byte* b = reinterpret_cast<const byte*>(&v);
    for (int i = 0; i < 4; i++)
    {
        out.pushBack(b[i]);
    }
}
void putFloat(za::Vector<byte>& out, float v)
{
    v             = LittleFloat(v);
    const byte* b = reinterpret_cast<const byte*>(&v);
    for (int i = 0; i < 4; i++)
    {
        out.pushBack(b[i]);
    }
}

struct FramePos
{
    za::Vector<float> p; // x y z per vertex
    za::Vector<int>   n; // normal index per vertex
};

// The turn about the vertical that lays the line from vertex r to vertex l along +y (radians).
[[nodiscard]] float lineTurn(const FramePos& f, int l, int r)
{
    const za::SizeT L = static_cast<za::SizeT>(l) * 3, R = static_cast<za::SizeT>(r) * 3;
    return za::atan2(f.p[L] - f.p[R], f.p[L + 1] - f.p[R + 1]);
}

// The stand's neutral turns (ArmedAdModel headYaw, legYaw, shoulderL/R): each vertex's weight on each part (the head,
// the neck, an arm: a clavicle and the bones below it, the weapon's too; a leg: a thigh and below), and their pivots,
// from the made model's rig (its rest: this stand's first frame as made). A bone is its nearest part's.
enum StandPart
{
    PartHead,
    PartNeck,
    PartArmL,
    PartArmR,
    PartLegL,
    PartLegR,
    partCount
};
constexpr const char* standPartRoots[partCount] = {"head", "neck", "clavicle_l", "clavicle_r", "thigh_l", "thigh_r"};
// The head's turn spread down the neck (xbowneutral): the head's own weight turns its vertices the whole way, the
// neck's this share of it (about the neck's pivot): the twist through the collar as a rig's head and neck turn it.
constexpr float neckShare = 0.5f;
struct StandNeutral
{
    bool              ok{false};
    glm::vec3         pivot[partCount]{};
    za::Vector<float> w[partCount];
};

[[nodiscard]] StandNeutral standNeutralOf(const ArmedAdModel& m, int nv)
{
    StandNeutral   out;
    qvr::rig2::Rig rig;
    if (!m.rigName || !qvr::rig2::peek(m.rigName, rig) || static_cast<int>(rig.weights.size()) != nv)
    {
        if (m.rigName)
        {
            Con_DPrintf("AD armed model: %s: no rig (its stand as AD's)\n", m.rigName);
        }
        return out;
    }
    int roots[partCount];
    for (int part = 0; part < partCount; part++)
    {
        roots[part] = qvr::rig2::boneByName(rig, standPartRoots[part]);
        if (roots[part] < 0)
        {
            return out;
        }
        out.pivot[part] = rig.bones[roots[part]].pivot;
        out.w[part].resize(static_cast<za::SizeT>(nv), 0.f);
    }
    int partOf[qvr::rig2::maxBones];
    for (int b = 0; b < rig.numBones; b++)
    {
        partOf[b] = -1;
        for (int k = b; k >= 0 && partOf[b] < 0; k = rig.bones[k].parent)
        {
            for (int part = 0; part < partCount; part++)
            {
                partOf[b] = k == roots[part] ? part : partOf[b];
            }
        }
    }
    for (int v = 0; v < nv; v++)
    {
        const qvr::rig2::Weights& wv = rig.weights[static_cast<za::SizeT>(v)];
        for (int i = 0; i < wv.n; i++)
        {
            const int part = wv.bone[i] >= 0 && wv.bone[i] < rig.numBones ? partOf[wv.bone[i]] : -1;
            if (part >= 0)
            {
                out.w[part][static_cast<za::SizeT>(v)] += wv.w[i];
            }
        }
    }
    out.ok = true;
    return out;
}

// A stand frame (squared) made neutral: each part turned by its angle (radians) about the vertical through its pivot,
// each vertex by its weights (blended as the rig skins).
void standNeutral(FramePos& f, int nv, const StandNeutral& sn, const float (&angle)[partCount])
{
    float c[partCount], s[partCount];
    for (int part = 0; part < partCount; part++)
    {
        c[part] = za::cos(angle[part]);
        s[part] = za::sin(angle[part]);
    }
    for (int v = 0; v < nv; v++)
    {
        float* p  = &f.p[static_cast<za::SizeT>(v) * 3];
        float  dx = 0.f, dy = 0.f, most = 0.f;
        int    mostPart = -1;
        for (int part = 0; part < partCount; part++)
        {
            const float w = sn.w[part][static_cast<za::SizeT>(v)];
            if (w <= 0.f)
            {
                continue;
            }
            const float x = p[0] - sn.pivot[part].x, y = p[1] - sn.pivot[part].y;
            dx += w * (c[part] * x - s[part] * y - x);
            dy += w * (s[part] * x + c[part] * y - y);
            if (w > most)
            {
                most     = w;
                mostPart = part;
            }
        }
        p[0] += dx;
        p[1] += dy;
        const int ni = f.n[static_cast<za::SizeT>(v)];
        if (most >= 0.5f && ni < NUMVERTEXNORMALS)
        {
            const float* q  = r_avertexnormals[ni];
            const float  cc = c[mostPart], ss = s[mostPart];
            f.n[static_cast<za::SizeT>(v)] = qvr::mdlbuild::nearestNormal(
                glm::vec3{cc * q[0] - ss * q[1], ss * q[0] + cc * q[1], q[2]});
        }
    }
}

// The made file (null: AD's model not found, or not the release measured).
[[nodiscard]] byte* buildArmedAd(const ArmedAdModel& m, const char* name, unsigned int* path_id)
{
    byte* src = COM_LoadMallocFile(m.src, path_id);
    if (!src)
    {
        Con_DPrintf("AD armed model: %s: %s not found\n", name, m.src);
        return nullptr;
    }
    const za::SizeT size = static_cast<za::SizeT>(com_filesize);
    const auto      fail = [&](const char* why) -> byte*
    {
        Con_DPrintf("AD armed model: %s: %s: %s\n", name, m.src, why);
        VR_HeapFree(src);
        return nullptr;
    };
    if (size < 84 || readInt(src + 4) != ALIAS_VERSION)
    {
        return fail("not an alias model");
    }
    float scale[3], origin[3];
    for (int k = 0; k < 3; k++)
    {
        scale[k]  = readFloat(src + 8 + 4 * k);
        origin[k] = readFloat(src + 20 + 4 * k);
    }
    const int numSkins = readInt(src + 48), skinW = readInt(src + 52), skinH = readInt(src + 56);
    const int nv = readInt(src + 60), nt = readInt(src + 64), nf = readInt(src + 68);
    if (nv != m.numVerts || nt != m.numTris || nf < 256)
    {
        return fail("another release (its counts differ)");
    }
    za::SizeT off = 84;
    for (int s = 0; s < numSkins && off + 4 <= size; s++)
    {
        const int group = readInt(src + off);
        off += 4;
        if (group)
        {
            const int n = readInt(src + off);
            off += 4 + 4 * static_cast<za::SizeT>(n) + static_cast<za::SizeT>(n) * skinW * skinH;
        }
        else
        {
            off += static_cast<za::SizeT>(skinW) * skinH;
        }
    }
    const za::SizeT skinsEnd = off;
    const za::SizeT stEnd    = skinsEnd + 12 * static_cast<za::SizeT>(nv);
    const za::SizeT trisEnd  = stEnd + 16 * static_cast<za::SizeT>(nt);
    if (trisEnd > size)
    {
        return fail("truncated");
    }
    // AD's frames, decoded.
    za::Vector<FramePos> frames(static_cast<za::SizeT>(nf));
    off = trisEnd;
    for (int f = 0; f < nf; f++)
    {
        if (off + 28 + 4 * static_cast<za::SizeT>(nv) > size || readInt(src + off) != 0)
        {
            return fail("a frame group");
        }
        const byte* v  = src + off + 28;
        FramePos&   fp = frames[static_cast<za::SizeT>(f)];
        fp.p.resize(static_cast<za::SizeT>(nv) * 3);
        fp.n.resize(static_cast<za::SizeT>(nv));
        for (int i = 0; i < nv; i++)
        {
            for (int k = 0; k < 3; k++)
            {
                fp.p[static_cast<za::SizeT>(i) * 3 + k] = v[4 * i + k] * scale[k] + origin[k];
            }
            fp.n[static_cast<za::SizeT>(i)] = v[4 * i + 3];
        }
        off += 28 + 4 * static_cast<za::SizeT>(nv);
    }
    // The knight's frames: blended, turned square.
    za::Vector<FramePos> made(static_cast<za::SizeT>(armedFrames));
    const StandNeutral   neutral = standNeutralOf(m, nv);
    for (const ArmedSeg& s : m.segs)
    {
        for (int i = 0; i < s.n; i++)
        {
            const float     at = s.cyclic ? static_cast<float>(i) * static_cast<float>(s.srcN) / static_cast<float>(s.n)
                                          : (s.n > 1 ? static_cast<float>(i) * static_cast<float>(s.srcN - 1) /
                                                           static_cast<float>(s.n - 1)
                                                     : 0.f);
            const int       a  = za::min(static_cast<int>(at), s.srcN - 1);
            const int       b  = s.cyclic ? (a + 1) % s.srcN : za::min(a + 1, s.srcN - 1);
            const float     t  = at - static_cast<float>(a);
            const FramePos& A  = frames[static_cast<za::SizeT>(s.src + a)];
            const FramePos& B  = frames[static_cast<za::SizeT>(s.src + b)];
            FramePos&       out = made[static_cast<za::SizeT>(s.dst + i)];
            out.p.resize(A.p.size());
            out.n = t < 0.5f ? A.n : B.n;
            for (za::SizeT k = 0; k < A.p.size(); k++)
            {
                out.p[k] = A.p[k] + (B.p[k] - A.p[k]) * t;
            }
            if (!s.square)
            {
                continue;
            }
            const float turn  = lineTurn(out, m.squareL, m.squareR); // (that line along +y: square to +x)
            const float armTo = &s == &m.segs[0] && m.shoulderL >= 0 ? lineTurn(out, m.shoulderL, m.shoulderR) : turn;
            const float c = za::cos(turn), sn = za::sin(turn);
            for (int v = 0; v < nv; v++)
            {
                float*      p = &out.p[static_cast<za::SizeT>(v) * 3];
                const float x = p[0], y = p[1];
                p[0]         = c * x - sn * y;
                p[1]         = sn * x + c * y;
                const int ni = out.n[static_cast<za::SizeT>(v)];
                if (ni < NUMVERTEXNORMALS)
                {
                    const float* q                   = r_avertexnormals[ni];
                    out.n[static_cast<za::SizeT>(v)] = qvr::mdlbuild::nearestNormal(
                        glm::vec3{c * q[0] - sn * q[1], sn * q[0] + c * q[1], q[2]});
                }
            }
            if (&s == &m.segs[0] && neutral.ok)
            {
                constexpr float deg              = 3.14159265f / 180.f;
                const float     angle[partCount] = {m.headYaw * deg,
                                                    m.headYaw * deg * neckShare,
                                                    armTo - turn,
                                                    armTo - turn,
                                                    m.legYaw[0] * deg,
                                                    m.legYaw[1] * deg};
                standNeutral(out, nv, neutral, angle);
            }
        }
    }
    // Packed again (the turns move vertices out of AD's box).
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    for (const FramePos& fp : made)
    {
        for (int v = 0; v < nv; v++)
        {
            for (int k = 0; k < 3; k++)
            {
                lo[k] = za::min(lo[k], fp.p[static_cast<za::SizeT>(v) * 3 + k]);
                hi[k] = za::max(hi[k], fp.p[static_cast<za::SizeT>(v) * 3 + k]);
            }
        }
    }
    float newScale[3];
    for (int k = 0; k < 3; k++)
    {
        newScale[k] = za::max((hi[k] - lo[k]) / 255.f, 1e-4f);
    }
    // The weapon's triangles dropped (any corner on it, as make_vrgrunt.py's).
    za::Vector<za::SizeT> kept;
    for (int i = 0; i < nt; i++)
    {
        const byte* t      = src + stEnd + 16 * static_cast<za::SizeT>(i);
        bool        weapon = false;
        for (int k = 0; k < 3; k++)
        {
            const int v = readInt(t + 4 + 4 * k);
            weapon      = weapon || (v >= m.weaponFirst && v < m.weaponFirst + m.weaponCount);
        }
        if (!weapon)
        {
            kept.pushBack(static_cast<za::SizeT>(i));
        }
    }
    za::Vector<byte> out;
    out.reserve(trisEnd + static_cast<za::SizeT>(armedFrames) * (28 + 4 * static_cast<za::SizeT>(nv)));
    for (za::SizeT i = 0; i < 8; i++)
    {
        out.pushBack(src[i]);
    }
    for (int k = 0; k < 3; k++)
    {
        putFloat(out, newScale[k]);
    }
    for (int k = 0; k < 3; k++)
    {
        putFloat(out, lo[k]);
    }
    for (za::SizeT i = 32; i < 64; i++)
    {
        out.pushBack(src[i]);
    } // (radius, eye, skins, skin size, vertex count)
    putInt(out, static_cast<int>(kept.size()));
    putInt(out, armedFrames);
    for (za::SizeT i = 72; i < stEnd; i++)
    {
        out.pushBack(src[i]);
    } // (sync, flags, size; skins; texels)
    for (za::SizeT i : kept)
    {
        for (za::SizeT b = 0; b < 16; b++)
        {
            out.pushBack(src[stEnd + 16 * i + b]);
        }
    }
    for (int f = 0; f < armedFrames; f++)
    {
        const FramePos&  fp = made[static_cast<za::SizeT>(f)];
        za::Vector<byte> verts(static_cast<za::SizeT>(nv) * 4);
        byte             bmin[3] = {255, 255, 255}, bmax[3] = {0, 0, 0};
        for (int v = 0; v < nv; v++)
        {
            for (int k = 0; k < 3; k++)
            {
                const float q = (fp.p[static_cast<za::SizeT>(v) * 3 + k] - lo[k]) / newScale[k] + 0.5f;
                const byte  c = static_cast<byte>(za::max(0, za::min(255, static_cast<int>(q))));
                verts[static_cast<za::SizeT>(v) * 4 + k] = c;
                bmin[k]                                  = za::min(bmin[k], c);
                bmax[k]                                  = za::max(bmax[k], c);
            }
            verts[static_cast<za::SizeT>(v) * 4 + 3] = static_cast<byte>(fp.n[static_cast<za::SizeT>(v)]);
        }
        putInt(out, 0);
        for (int k = 0; k < 3; k++)
        {
            out.pushBack(bmin[k]);
        }
        out.pushBack(0);
        for (int k = 0; k < 3; k++)
        {
            out.pushBack(bmax[k]);
        }
        out.pushBack(0);
        char frameName[16]{};
        q_snprintf(frameName, sizeof(frameName), "frame%d", f + 1);
        for (char ch : frameName)
        {
            out.pushBack(static_cast<byte>(ch));
        }
        for (byte b : verts)
        {
            out.pushBack(b);
        }
    }
    VR_HeapFree(src);
    byte* file = static_cast<byte*>(VR_HeapMalloc(out.size() + 1));
    ZA_MEMCPY(file, out.data(), out.size());
    file[out.size()] = 0;
    com_filesize     = static_cast<int>(out.size());
    Con_DPrintf("AD armed model: %s made from %s: %d of %d triangles, %d frames\n",
                name,
                m.src,
                static_cast<int>(kept.size()),
                nt,
                armedFrames);
    return file;
}
} // namespace

// Mod_LoadModel (vr_walltorch.cpp VR_DerivedModelFile): the armed death guard's or crossbow knight's model, or NULL.
extern "C" byte* VR_AdArmedModelFile(const char* name, unsigned int* path_id)
{
    const auto id = qvr::modelmeta::identifyPath(name);
    for (const ArmedAdModel& m : armedAdModels)
    {
        if (m.id == id)
        {
            return buildArmedAd(m, name, path_id);
        }
    }
    return nullptr;
}
