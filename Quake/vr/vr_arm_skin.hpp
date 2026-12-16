#pragma once
#include "vr_agarms.hpp"
#include "vr_geom_closest.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
namespace qvr::armskin
{
struct Side
{
    glm::vec3 S{0.f}, E{0.f}, W{0.f}, end{0.f}; // rest joints (pose 0, model units): shoulder, elbow, wrist, the hand's end
    float           Lu{0.f}, Lf{0.f};           // upper arm (S-E), forearm (E-W)
    glm::vec3       hinge{0.f, 1.f, 0.f};       // the elbow's rest hinge (cross of the upper arm and the forearm)
    rigpose::Rigid  grip;                       // the hand's grip frame at rest: its middle, the rest gun's turn
    int             handBone{-1};               // the rig bone most of its hand's vertices are on (a ragdoll's hand)
    za::Vector<int> verts;                      // its vertices (any weight)
    za::Vector<int> hand;                       // ... wholly its hand's
    za::Vector<int> edges;                      // its triangles' edges (vertex pairs): the stretch measured
    glm::vec3       K{0.f};                     // its clavicle's pivot (rest; vr_agarms_clavicle)
    float           armR{0.f}; // its upper arm's skin's radius about its bone (units; the solve keeps it off the body)
    za::Vector<int> upper;     // its upper arm's skin below the joint (the torso's measure, vr_agglitch)
    za::Vector<int> upperIn;   // ... its inner side: the few nearest the chest's line (vr_agarms_arm_clear)
    za::Vector<int> shEdges;   // ... the edges about its shoulder (vertex pairs: its stretch measured)
    za::Vector<int> part[3];   // armPart's: its hand, its forearm, its upper arm's top
};

struct Skin
{
    const qmodel_t*       model{nullptr};
    int                   kind{-1}; // (its Spec's: restHand)
    bool                  ok{false};
    Side                  side[2];
    za::Vector<glm::vec4> row;  // each vertex's rest row (vr_agarms.hpp restRow, w set by it)
    za::Vector<glm::vec3> rest; // rest places
    // vr_agarms_dump: why each vertex is where it is: its nearest bone, its place along the nearest arm's upper arm
    // (its shares of it; -9 none), how far out from that shoulder (units, + away from the body), its motion off the
    // arm's over its motion off the chest's (under 0.7: the arm's).
    za::Vector<glm::vec4> why;
    za::Vector<float> clav; // each vertex's share on its side's clavicle (vr_agarms_clavicle: restRow's w's fraction)
    int               foreBone[2]{-1, -1};
    int               chest{-1};
    glm::vec3         c0{0.f}, c1{0.f}; // the chest bone's line at rest
    float             torso{0.f};       // the torso's radius about it
    int               anchor{-1};       // the chest vertex nearest between the shoulders (QC's anchor: vr_agarms_info)
    float             torsoSides{1.f};  // Spec's: its torso proxy's sides from the lower chest (agbody::of)
    float             torsoWide{0.f};   // ... and at most this wide
    float             twistShare{0.5f}; // Spec's: the forearm's share of the hand's twist
    float             wristMore{0.f};   // Spec's: its wrist's extra bend
    glm::vec3         gunRear{0.f}, gunMuzzle{0.f}; // Spec's: the rest weapon's ends (restFist)
    glm::quat         gunRot{1.f, 0.f, 0.f, 0.f};   // ... and its turn (a hand's grip turn other than it: carried)
};

[[nodiscard]] inline glm::vec3 norm(const glm::vec3& v, const glm::vec3& fallback)
{
    const float l = glm::length(v);
    return l > 1e-5f ? v / l : fallback;
}
[[nodiscard]] inline rigpose::Rigid compose(const rigpose::Rigid& a, const rigpose::Rigid& b)
{
    rigpose::Rigid r;
    r.rot = glm::normalize(a.rot * b.rot);
    r.pos = a.rot * b.pos + a.pos;
    return r;
}
[[nodiscard]] inline rigpose::Rigid inverse(const rigpose::Rigid& a)
{
    rigpose::Rigid r;
    r.rot = glm::inverse(a.rot);
    r.pos = -(r.rot * a.pos);
    return r;
}
[[nodiscard]] inline float bodyShare(const glm::vec4& row)
{
    return row.y - 2.f * za::floor(row.y * 0.5f);
}
using geom::segmentDistance;
const Skin* skinOf(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig, const agarms::Spec& spec);
za::Span<const za::UniquePtr<Skin>> skins();
} // namespace qvr::armskin
