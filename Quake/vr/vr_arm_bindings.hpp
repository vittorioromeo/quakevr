#pragma once
#include "vr_model_fwd.hpp"
#include "vr_ragdoll_fwd.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include <glm/fwd.hpp>
namespace qvr::rigpose
{
struct Rigid;
}
namespace qvr::agarms
{
inline constexpr int blockRows = 26; // the instance's arm rows after its bones' kicks (vr_animsmooth.cpp, RigArm)
// Model-space data shared by the server, pose solver and animation upload.
// Both spans are indexed by alias vertex and invalidated together on a model reload.
float packedNormal(const aliashdr_t* hdr, int v);
struct RestRows
{
    za::Span<const glm::vec4> rows;
    za::Span<const float>     clav;
};
RestRows restRows(const qmodel_t* model, const aliashdr_t* hdr, const ragdoll::Rig& rig);
// A ragdoll's weapon on its hand (a stagger, a fall): its hand's grip frame (rest, model units) and the rig bone its
// hand is on. False: none.
bool ragdollGrip(const qmodel_t* model, int side, rigpose::Rigid& grip, int& bone);

// The disarm volumes' (vr_disarmhull.cpp): arm `side`'s vertices (the model's) by part, as its skin weighs them on its
// chain (0 the upper arm, 1 the forearm, 2 the hand): part 0 its hand (from halfway through the wrist's blend on), 1
// its forearm (nearer the forearm's line than the upper arm's, up to the wholly hand's: the two overlap at the wrist),
// 2 its upper arm's top (the tests: in neither). False for unsupported models.
bool armPart(const qmodel_t* model, int side, int part, const za::Vector<int>*& verts);

// vr_agrunt_ragweapon_check: hand `side`'s vertices (wholly its hand's), the model's rest places (every vertex's) and
// the hand's grip frame at rest (model units), as the posed arms hold a weapon in it. False: none.
bool handSkin(const qmodel_t*               model,
              int                           side,
              const za::Vector<int>*&       verts,
              const za::Vector<glm::vec3>*& rest,
              rigpose::Rigid&               grip);
} // namespace qvr::agarms
