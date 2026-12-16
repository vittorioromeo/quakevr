// vr_agbody.hpp -- armed humanoids' body proxies (archive/ROUND22.md, "Armed humanoids in motion: the glitch finder and a
// robust solve"): the torso, the pelvis and the head of an armed rig as ellipsoidal capsules (each fitted once a model
// to its bone's vertices in the rig's rest pose), posed each frame on the bones as drawn. The arms' solve (vr_agarms.cpp)
// keeps its hands and elbows out of them; the glitch finder (vr_agglitch.cpp) measures how far they go in.

#pragma once

#include "q_defs.h"
#include "gl_model.h"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::agbody
{

inline constexpr int maxProxies = 3; // the torso, the pelvis, the head

enum Part : int
{
    Torso  = 0,
    Pelvis = 1,
    Head   = 2,
};

// A proxy: a segment (rest space, model units) swept by an ellipsoid of radii `radii` (its rest axes: x ahead, y left,
// z up), on bone `bone`.
struct Proxy
{
    int       bone{-1};
    glm::vec3 a{0.f}, b{0.f};
    glm::vec3 radii{1.f}; // (on each axis's positive side)
    glm::vec3 back{1.f};  // (... on its negative side)
};

struct Proxies
{
    const qmodel_t* model{nullptr};
    bool            ok{false};
    float sides{1.f}; // the torso's sides fitted from this share of its bone's length from its pivot (its lower chest)
    float wide{0.f};  // ... and at most this (units; 0: as fitted)
    int   n{0};
    Proxy p[maxProxies];
};

// The model's proxies (its rig's chest, the chest's parent, its head), fitted once. Null: none. `sides` (0..1): the
// torso's left, right and back radii fitted only from its chest's vertices within this share of the bone's length from
// its pivot (the waist; 1: all), so a shoulder pad or a backpack high on the chest does not swell it round the
// shoulders (the enforcer's: ArmedRig::torsoSides).
// `wide` (units; 0: as fitted): the torso fitted from the rig's own chest alone (no power-pack rule), its left and
// right radii at most this (ArmedRig::torsoWide: AD's crossbow knight, whose fit reached its right shoulder).
[[nodiscard]] const Proxies* of(const qmodel_t* model, const ragdoll::Rig& rig, int chest, float sides = 1.f, float wide = 0.f);
// The model's proxies as its arms' solve last fitted them (null: none yet): what a tool draws, so it shows the
// shape the solve uses (a fit asked with other shares would show another, and fit the model anew each time).
[[nodiscard]] const Proxies* fitted(const qmodel_t* model);
void resetModels(); // the models' proxies and the uppers forgotten (a rig file reloaded: rig2::resetGame)

// The proxies now: each one's segment and turn (model space) on `posed` (rest -> now, a bone each; `kick` on top, or null).
struct Posed
{
    int       n{0};
    glm::vec3 a[maxProxies], b[maxProxies];
    glm::quat rot[maxProxies];
    glm::vec3 radii[maxProxies], back[maxProxies];
    // (cpuhot: depth's per-call work done once a pose: the turn's inverse; the segment's middle and how far from it a
    // point inside can be, the margin aside: half the segment plus the widest radius)
    glm::quat inv[maxProxies];
    glm::vec3 mid[maxProxies];
    float     reach[maxProxies]{};
};
[[nodiscard]] Posed pose(const Proxies& px, const rigpose::Rigid* posed, const rigpose::Rigid* kick);

// How far `p` is inside the proxies (units, the most of them: > 0 inside, its distance out to the surface along its
// line from the axis; <= 0 outside), `margin` added to every radius. `push` (if given): the move that takes it out
// (zero when outside); `part` the deepest's.
float depth(const Posed& q, const glm::vec3& p, float margin, glm::vec3* push = nullptr, int* part = nullptr);

// depth for callers that use only how far inside (the arms' solve, hot: cpuhot): depth's value and push when `p` is
// inside a proxy (> 0); 0 and no push when outside every one (its distance outside not worked out: the proxies it is
// surely outside skipped by their bounding spheres).
float depthIn(const Posed& q, const glm::vec3& p, float margin, glm::vec3* push = nullptr);

// ... with the segment from `p0` to `p1` sampled (its `steps` + 1 points): the deepest.
float segmentDepth(const Posed& q, const glm::vec3& p0, const glm::vec3& p1, int steps, float margin);

// vr_agarms_info: the proxies fitted so far.
void print();

// The procedural upper body (vr_agrunt_upper; archive/ROUND22.md, "Armed humanoids in motion"): the chest held on the
// pelvis as the rest pose has it (the frames' own chest and shoulder motion in their shots, reloads, pains and runs,
// which the posed arms don't follow, taken out; the legs and hips still the frames'), breathing, eased in and out
// (`keepFrames`: the frames' chest, a pickup's crouch). Once a frame for entity `ent` on `posed` (its bones as the
// frames draw them): the turn to lay on every bone on the chest (on the left: rest -> now becomes corr * posed). False:
// none (off, no pelvis). `hipsTwist`: a turn laid on the whole body (model space, on the left) that the chest doesn't
// share at all: the strafe turn (vr_agrunt_strafe_turn), the spine turning back from the hips so the chest stays aimed.
bool upper(int                   ent,
           const ragdoll::Rig&   rig,
           int                   chest,
           const rigpose::Rigid* posed,
           bool                  keepFrames,
           rigpose::Rigid&       corr,
           const glm::quat&      hipsTwist = glm::quat{1.f, 0.f, 0.f, 0.f});
// ... the one laid this frame (the drawing's bone turns read it), with the chest's share of a two-handed hold on it
// (upperShareSet). False: none.
bool upperNow(int ent, rigpose::Rigid& corr);
// The natural arm solve (rigauto1): the chest's share of a two-handed hold (yaw, pitch degrees) wanted now, eased into
// entity `ent`'s and returned (0: its upper body not laid this frame); and its turn as laid on the chest's bones this
// frame (model space, on the left of upper's corr), for upperNow.
[[nodiscard]] glm::vec2 upperShare(int ent, const glm::vec2& want);
void                    upperShareSet(int ent, const rigpose::Rigid& turn);

// The Pose Studio's Live tape (vr_poselive.hpp): `ent`'s state here (its eases, its last frame's) as bytes, its length
// returned (0: none); and put back (a length of 0: dropped).
inline constexpr int stateBytes = 256;
int                  saveState(int ent, unsigned char* out);
void                 loadState(int ent, const unsigned char* in, int len);

} // namespace qvr::agbody
