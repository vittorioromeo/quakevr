// vr_agrigbase.cpp -- the armed humanoids' base pose derived from their rigs (rigauto3): vr_agrigbase.hpp.

#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "cvars/vr_cvars_misc_a.hpp"
#include "vr_agrigbase.hpp"
#include "vr_mdl_rest.hpp"
#include "vr_asset_cache.hpp"
#include "vr_rig2.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

#include <glm/geometric.hpp>

namespace qvr::agrigbase
{
namespace
{

// A rig's arms as the base pose measures them (model space).
struct RigArms
{
    glm::vec3 shR{0.f}, shL{0.f};
    float     armR{0.f}, armL{0.f};
    float     front{0.f}; // the chest's front ahead of the shoulders' middle (x; 0: no mesh)
};

// A model's chest front, measured once (its mesh does not change; its rig may: rig2's generation).
struct Front
{
    za::String model;
    int        generation{-1};
    float      front{0.f};
};

struct State
{
    bool       have[numKinds]{};
    Base       base[numKinds];
    int        madeAt[numKinds]{};                   // (its derive's generation, and its rig's and the grunt's: kept
    int        rigAt[numKinds]{}, refAt[numKinds]{}; // ... while none changes: VR_AM_Row fills on every change of kind)
    za::String madeOf[numKinds];
    int        generation{};
    za::Vector<Front> fronts;
    auto              members()
    {
        return mem::list(have, base, madeAt, rigAt, refAt, madeOf, generation, fronts);
    }
};
mem::AssetCache<State> rigbaseState{"arm base poses", mem::ModelReload};

// The bones whose vertices are the chest (the front measured on them: not an arm's, not the gun's).
constexpr const char* chestBones[] = {"chest", "clavicle_r", "clavicle_l", "spine", "neck"};

// The chest's front: the farthest forward of the vertices weighed most to the chest's bones, within the shoulders'
// width and from 8 units under the shoulders to 2 over (the pauldrons and the breastplate, not the belly). 0: no mesh.
[[nodiscard]] float frontOf(const char* model, const rig2::Rig& rig, const glm::vec3& shR, const glm::vec3& shL)
{
    for (const Front& f : rigbaseState.fronts)
    {
        if (!ZA_STRCMP(f.model.cStr(), model) && f.generation == rig.generation)
        {
            return f.front;
        }
    }
    za::Vector<glm::vec3> verts;
    float                 front = 0.f;
    if (mdl::loadRest(model, verts))
    {
        bool chest[rig2::maxBones]{};
        for (const char* n : chestBones)
        {
            const int b = rig2::boneByName(rig, n);
            if (b >= 0)
            {
                chest[b] = true;
            }
        }
        const float zs   = (shR.z + shL.z) * 0.5f;
        const float xs   = (shR.x + shL.x) * 0.5f;
        const float yLo  = (shR.y < shL.y ? shR.y : shL.y) - 2.f;
        const float yHi  = (shR.y < shL.y ? shL.y : shR.y) + 2.f;
        bool        any  = false;
        float       most = 0.f;
        const int   n    = static_cast<int>(verts.size() < rig.weights.size() ? verts.size() : rig.weights.size());
        for (int v = 0; v < n; v++)
        {
            const rig2::Weights& w   = rig.weights[static_cast<za::SizeT>(v)];
            int                  top = -1;
            float                tw  = 0.f;
            for (int i = 0; i < w.n; i++)
            {
                if (w.w[i] > tw)
                {
                    tw  = w.w[i];
                    top = w.bone[i];
                }
            }
            const glm::vec3& p = verts[static_cast<za::SizeT>(v)];
            if (top >= 0 && chest[top] && p.z > zs - 8.f && p.z < zs + 2.f && p.y > yLo && p.y < yHi)
            {
                most = any ? (p.x > most ? p.x : most) : p.x;
                any  = true;
            }
        }
        front = any ? most - xs : 0.f;
    }
    rigbaseState.fronts.pushBack(Front{za::String{model}, rig.generation, front});
    return front;
}

[[nodiscard]] bool armsOf(const char* model, RigArms& out)
{
    rig2::Rig        rig;
    const rig2::Rig* r = rig2::rigForName(model);
    if (!r)
    {
        if (!rig2::peek(model, rig))
        {
            return false;
        }
        r = &rig;
    }
    const int ur = rig2::boneByName(*r, "upperarm_r"), fr = rig2::boneByName(*r, "forearm_r"),
              hr = rig2::boneByName(*r, "hand_r");
    const int ul = rig2::boneByName(*r, "upperarm_l"), fl = rig2::boneByName(*r, "forearm_l"),
              hl = rig2::boneByName(*r, "hand_l");
    if (ur < 0 || fr < 0 || hr < 0 || ul < 0 || fl < 0 || hl < 0)
    {
        return false;
    }
    const rig2::Bone* B = r->bones;
    out.shR             = B[ur].pivot;
    out.shL             = B[ul].pivot;
    out.armR            = glm::length(B[fr].pivot - B[ur].pivot) + glm::length(B[hr].pivot - B[fr].pivot);
    out.armL            = glm::length(B[fl].pivot - B[ul].pivot) + glm::length(B[hl].pivot - B[fl].pivot);
    out.front           = frontOf(model, *r, out.shR, out.shL);
    return out.armR > 0.5f && out.armL > 0.5f;
}

void bump(cvar_t*)
{
    invalidate();
}

// vr_agpose_rigbase_info: each kind derived so far, its base against its row's (as typed: the console's rows).
void info_f()
{
    for (int k = 0; k < numKinds; k++)
    {
        if (!rigbaseState.have[k])
        {
            continue;
        }
        const Base& b = rigbaseState.base[k];
        Con_Printf(
            "rigbase kind %d: shR %.1f %.1f %.1f shL %.1f %.1f %.1f arm %.2f/%.2f gripR %.1f %.1f %.1f gripL %.1f %.1f "
            "%.1f fit %.2f %.2f %.2f + %.2f %.2f %.2f front %.1f (grunt %.1f) clear %.2f\n",
            k,
            static_cast<double>(b.arms.shR.x),
            static_cast<double>(b.arms.shR.y),
            static_cast<double>(b.arms.shR.z),
            static_cast<double>(b.arms.shL.x),
            static_cast<double>(b.arms.shL.y),
            static_cast<double>(b.arms.shL.z),
            static_cast<double>(b.arms.arm),
            static_cast<double>(b.armL),
            static_cast<double>(b.arms.gripR.x),
            static_cast<double>(b.arms.gripR.y),
            static_cast<double>(b.arms.gripR.z),
            static_cast<double>(b.arms.gripL.x),
            static_cast<double>(b.arms.gripL.y),
            static_cast<double>(b.arms.gripL.z),
            static_cast<double>(b.fitScale.x),
            static_cast<double>(b.fitScale.y),
            static_cast<double>(b.fitScale.z),
            static_cast<double>(b.fitShift.x),
            static_cast<double>(b.fitShift.y),
            static_cast<double>(b.fitShift.z),
            static_cast<double>(b.front),
            static_cast<double>(b.refFront),
            static_cast<double>(b.clear));
    }
}

} // namespace

void invalidate()
{
    ++rigbaseState.generation;
}

bool on()
{
    return vr_agpose_rigbase.value != 0.f;
}

int generation()
{
    return rigbaseState.generation + 1; // Zero means no row has been filled in the VM.
}

bool derive(int kind, const char* model, const char* refModel, const Arms& ref, Base& out)
{
    if (kind < 0 || kind >= numKinds || !model || !refModel)
    {
        return false;
    }
    const rig2::Rig* rk = rig2::rigForName(model);
    const rig2::Rig* rg = rig2::rigForName(refModel);
    const int        gk = rk ? rk->generation : -1, gg = rg ? rg->generation : -1;
    if (rigbaseState.have[kind] && rigbaseState.madeAt[kind] == rigbaseState.generation && rigbaseState.rigAt[kind] == gk &&
        rigbaseState.refAt[kind] == gg && !ZA_STRCMP(rigbaseState.madeOf[kind].cStr(), model))
    {
        out = rigbaseState.base[kind];
        return true;
    }
    RigArms k, g;
    if (!armsOf(model, k) || !armsOf(refModel, g))
    {
        return false;
    }
    out                 = Base{};
    out.rigR            = k.armR;
    out.rigL            = k.armL;
    out.refRigR         = g.armR;
    out.refRigL         = g.armL;
    out.front           = k.front;
    out.refFront        = g.front;
    out.clear           = k.front != 0.f && g.front != 0.f ? (k.front - g.front) * vr_agpose_rigbase_clear.value : 0.f;
    const float     qcU = ref.arm / g.armR; // (QC's arm units: the grunt's row's over its rig's)
    const glm::vec3 fwd{out.clear, 0.f, 0.f};
    out.arms.shR = k.shR;
    out.arms.shL = k.shL;
    out.arms.arm = k.armR * qcU;
    out.armL     = k.armL * qcU;
    // (each rest grip: the grunt's from its rig's shoulder, as a share of that arm's reach, on this one's)
    out.arms.gripR = k.shR + (ref.gripR - g.shR) * (k.armR / g.armR) + fwd;
    out.arms.gripL = k.shL + (ref.gripL - g.shL) * (k.armL / g.armL) + fwd;
    // (the fit: x and z by the arms' reach, y by the shoulders' width; the grunt's shoulders' middle onto this one's)
    const float s             = (k.armR + k.armL) / (g.armR + g.armL);
    const float gw            = g.shL.y - g.shR.y;
    const float sy            = gw > 0.5f ? (k.shL.y - k.shR.y) / gw : s;
    out.fitScale              = glm::vec3{s, sy, s};
    out.fitShift              = (k.shR + k.shL) * 0.5f - out.fitScale * ((g.shR + g.shL) * 0.5f) + fwd;
    rigbaseState.have[kind]   = true;
    rigbaseState.base[kind]   = out;
    rigbaseState.madeAt[kind] = rigbaseState.generation;
    rigbaseState.rigAt[kind]  = gk;
    rigbaseState.refAt[kind]  = gg;
    rigbaseState.madeOf[kind] = za::String{model};
    return true;
}

float armOf(int kind, int side, float qc)
{
    if (!on() || kind < 0 || kind >= numKinds || !rigbaseState.have[kind])
    {
        return qc;
    }
    const Base& b = rigbaseState.base[kind];
    return side == 0 ? b.arms.arm : b.armL;
}


void registerCommands()
{
    Cvar_SetCallback(&vr_agpose_rigbase, bump);
    Cvar_SetCallback(&vr_agpose_rigbase_clear, bump);
    Cmd_AddCommand("vr_agpose_rigbase_info", info_f);
}

} // namespace qvr::agrigbase

// ---- The game's (Quake/game/game_rt.h) ----

float VR_QC_AgRigBaseOn()
{
    return qvr::agrigbase::on() ? 1.f : 0.f;
}

float VR_QC_AgRigBaseGen()
{
    return static_cast<float>(qvr::agrigbase::generation());
}

bool VR_QC_AgRigBase(float kind, const char* model, const char* refModel, float* io)
{
    qvr::agrigbase::Arms ref;
    ref.shR   = glm::vec3{io[0], io[1], io[2]};
    ref.shL   = glm::vec3{io[3], io[4], io[5]};
    ref.arm   = io[6];
    ref.gripR = glm::vec3{io[7], io[8], io[9]};
    ref.gripL = glm::vec3{io[10], io[11], io[12]};
    qvr::agrigbase::Base b;
    if (!qvr::agrigbase::derive(static_cast<int>(kind), model, refModel, ref, b))
    {
        return false;
    }
    const glm::vec3 v[]  = {b.arms.shR, b.arms.shL, b.arms.gripR, b.arms.gripL, b.fitScale, b.fitShift};
    const int       at[] = {0, 3, 7, 10, 13, 16};
    for (int i = 0; i < 6; i++)
    {
        for (int c = 0; c < 3; c++)
        {
            io[at[i] + c] = v[i][c];
        }
    }
    io[6] = b.arms.arm;
    return true;
}
