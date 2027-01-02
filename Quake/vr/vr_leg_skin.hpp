#pragma once
#include "vr_model_fwd.hpp"
#include "vr_ragdoll_fwd.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
namespace qvr::legskin
{
struct LegRest
{
    int       thigh{-1}, shin{-1};
    glm::vec3 H{0.f}, K{0.f}, A{0.f}, T{0.f}; // rest (pose 0, model units): hip, knee, ankle, toe
    float     sole{0.f};                      // its foot's lowest (z)
    float     L1{0.f}, L2{0.f};               // thigh (H-K), shin (K-A)
    glm::vec3 hinge{0.f, -1.f, 0.f};          // its knee's way's normal (rest)
    glm::vec3 fwd{1.f, 0.f, 0.f};             // its foot's way (level)
};

struct Model
{
    const qmodel_t*       model{nullptr};
    bool                  ok{false};
    LegRest               side[2];
    int                   pelvis{-1};
    glm::vec3             P0{0.f};   // the pelvis's pivot (rest)
    float                 hipH{0.f}; // its hips over its soles (rest)
    int                   waist{-1}; // the spine, or the chest of a rig without one; -1 none
    za::Vector<glm::vec4> row;       // each vertex's rest row (w set by restRows)
    za::Vector<glm::vec3> rest;
    za::Vector<int>       verts; // its legs' vertices
};

const Model*          modelOf(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig);
const Model*          modelFor(const qmodel_t* model);
za::Span<const Model> models();
} // namespace qvr::legskin
namespace qvr::aglegs
{
bool                      hasSkin(const qmodel_t* model);
za::Span<const glm::vec4> restRows(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig);
} // namespace qvr::aglegs
