// vr_dazzledata.cpp -- the dazzle shield's tweaks as QC reads them (vr_dazzledata.hpp): the Rig Studio's Dazzle Shield
// keys (agpose::Dazzle) answering QC's dazzletweak. (Until 2026-11-30 a table of its own, quakevr/data/dazzle.txt,
// edited by the Dazzle Studio; converted to the keys and removed: archive/ROUND26.md "dazzlerig", "dazzlerig2".)

#include "vr_dazzledata.hpp"

#include "vr_agpose.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "common.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "modelgen.h"
#include "gl_model.h"
#include "vr_held.hpp"

#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::dazzledata
{

namespace
{

// The native pose's hints (PF_agpose sets them around QC's VR_AGP_Shield; PF_dazzletweak reads them).
struct Hints
{
    bool melee{false}; // the humanoid shielding now holds a melee weapon
    int  gun{-1};      // its pose class (-1 unknown: QuakeC's own pose)
};
Hints hints; // seat-shared: the server's pose (one humanoid posed at a time)

// The set's own class (the old sets: single, single_melee, dual, dual_melee).
[[nodiscard]] int setClass(int set, bool melee)
{
    return set == 1 ? (melee ? agpose::TwoMelee : agpose::TwoGuns) : (melee ? agpose::Melee : agpose::Gun);
}

[[nodiscard]] glm::vec3 keyField(int kind, int set, bool melee, int hint, int field)
{
    const Shield s = shieldOf(kind, set, melee, hint);
    return field == 0   ? s.hand
           : field == 1 ? s.handTurn
           : field == 2 ? s.elbow
           : field == 3 ? glm::vec3{s.twist, 0.f, 0.f}
           : field == 4 ? s.gunOff
           : field == 5 ? s.gunTurn
           : field == 6 ? s.handVec
           : field == 7 ? glm::vec3{s.stretch, 0.f, 0.f}
                        : glm::vec3{0.f};
}

} // namespace

void setGunClassHint(int poseClass)
{
    hints.gun = poseClass;
}

void setMeleeHint(bool melee)
{
    hints.melee = melee;
}

glm::quat turnQuat(const glm::vec3& pyr)
{
    if (pyr == glm::vec3{0.f})
    {
        return glm::quat{1.f, 0.f, 0.f, 0.f};
    }
    return glm::normalize(glm::quat_cast(held::axesFromAngles(&pyr[0], true)));
}

glm::vec3 turnVector(const glm::vec3& pyr)
{
    glm::quat q   = turnQuat(pyr);
    q             = q.w < 0.f ? -q : q;
    const float s = za::sqrt(za::max(0.f, 1.f - q.w * q.w));
    if (s < 1e-6f)
    {
        return glm::vec3{0.f};
    }
    const float deg = 2.f * za::acos(za::min(1.f, q.w)) * (180.f / 3.14159265f);
    return glm::vec3{q.x, q.y, q.z} / s * deg;
}

int shieldClass(int set, bool melee, int poseClass)
{
    const int  own  = setClass(set, melee);
    const int  c    = poseClass >= 0 && agpose::isClass(poseClass) ? agpose::dazzleClass(poseClass) : own;
    const bool held = own == agpose::Gun
                          ? (c == agpose::Gun || c == agpose::Pistol || c == agpose::Launcher || c == agpose::Fists)
                          : c == own;
    return held ? c : own;
}

int gunClass(int set, bool melee, int poseClass)
{
    return poseClass >= 0 ? (agpose::isClass(poseClass) ? agpose::dazzleClass(poseClass) : agpose::Gun)
                          : setClass(set, melee);
}

glm::vec3 pyrOf(const glm::vec3& rotVec)
{
    const float deg = glm::length(rotVec);
    if (deg < 1e-6f)
    {
        return glm::vec3{0.f};
    }
    const glm::quat q = glm::angleAxis(deg * (3.14159265f / 180.f), rotVec / deg);
    glm::vec3       out{0.f};
    held::anglesFromAxes(glm::mat3_cast(q), &out[0], true);
    return out;
}

Shield shieldOf(int kind, int set, bool melee, int poseClass)
{
    Shield            s;
    const int         k = za::clamp(kind, 0, kindCount - 1);
    const agpose::Key a = agpose::value(agpose::code(k, shieldClass(set, melee, poseClass), agpose::Dazzle, 0));
    const agpose::Key g = agpose::value(agpose::code(k, gunClass(set, melee, poseClass), agpose::Dazzle, 0));
    s.hand              = a.v[agpose::LPos];
    s.handVec           = a.v[agpose::LTurn];
    s.handTurn          = pyrOf(s.handVec);
    s.elbow             = a.v[agpose::ElbowL];
    s.twist             = a.v[agpose::DazzleExtra].x;
    s.stretch           = za::clamp(a.v[agpose::DazzleExtra].y, 0.f, agpose::dazzleStretchMost);
    s.gunOff            = g.v[agpose::RPos];
    s.gunTurn           = pyrOf(g.v[agpose::RTurn]);
    return s;
}

float stretchNow(int kind, int set, bool melee)
{
    return shieldOf(kind, set, melee, hints.gun).stretch;
}

void PF_dazzletweak()
{
    const int kind  = static_cast<int>(G_FLOAT(OFS_PARM0));
    const int set   = G_FLOAT(OFS_PARM1) != 0.f ? 1 : 0;
    const int field = static_cast<int>(G_FLOAT(OFS_PARM2));
    float*    out   = G_VECTOR(OFS_RETURN);
    glm::vec3 v{0.f};
    if (kind >= 0 && kind < kindCount)
    {
        v = keyField(kind, set, hints.melee, hints.gun, field);
    }
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
}

namespace
{
// A Quake MDL's header on the server (sv.models), nullptr when it is not one whose poses can be read.
[[nodiscard]] const aliashdr_t* serverAlias(int modelIndex)
{
    const qmodel_t* m = modelIndex > 0 && modelIndex < MAX_MODELS ? sv.models[modelIndex] : nullptr;
    if (!m || m->type != mod_alias)
    {
        return nullptr;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(m)));
    return hdr && hdr->poseverttype == aliashdr_t::PV_QUAKE1 && hdr->vertexes && hdr->numframes > 0 && hdr->numverts > 0
               ? hdr
               : nullptr;
}

// Frame `frame`'s first pose's vertices.
[[nodiscard]] const trivertx_t* poseVerts(const aliashdr_t* hdr, int frame)
{
    return reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes) +
           hdr->frames[frame].firstpose * hdr->numverts;
}
} // namespace

int frameCount(int modelIndex)
{
    const aliashdr_t* hdr = serverAlias(modelIndex);
    return hdr ? hdr->numframes : 0;
}

float headHeightShare(int modelIndex, int frame, int standFrame, const glm::vec3& eye, float radius)
{
    const aliashdr_t* hdr = serverAlias(modelIndex);
    if (!hdr || frame < 0 || frame >= hdr->numframes || standFrame < 0 || standFrame >= hdr->numframes || radius <= 0.f)
    {
        return 1.f;
    }
    const trivertx_t* stand = poseVerts(hdr, standFrame);
    const trivertx_t* now   = poseVerts(hdr, frame);
    const float       sz = hdr->scale[2], oz = hdr->scale_origin[2];
    const auto        at = [&](const trivertx_t& v)
    {
        return glm::vec3{hdr->scale[0] * v.v[0] + hdr->scale_origin[0],
                         hdr->scale[1] * v.v[1] + hdr->scale_origin[1],
                         sz * v.v[2] + oz};
    };
    // Its head: the standing frame's vertices about its eyes; its feet: the standing frame's lowest vertex.
    float floor = 1e30f, standSum = 0.f, nowSum = 0.f;
    int   n = 0;
    for (int i = 0; i < hdr->numverts; i++)
    {
        const glm::vec3 p = at(stand[i]);
        floor             = za::min(floor, p.z);
        if (glm::distance(p, eye) <= radius)
        {
            standSum += p.z;
            nowSum += sz * now[i].v[2] + oz;
            n++;
        }
    }
    if (n == 0)
    {
        return 1.f;
    }
    const float standUp = standSum / static_cast<float>(n) - floor;
    return standUp < 1.f ? 1.f : (nowSum / static_cast<float>(n) - floor) / standUp;
}

} // namespace qvr::dazzledata
