#pragma once
#include "q_types.h"
#include "vr_portals.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include "q_defs.h"
#include "gl_model.h"
#include "vr_geom.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Container/Array.hpp"
namespace qvr::portals::detail
{

inline constexpr float kReach = 24.f; // how far round a trigger's brush its teleporter's faces may be

inline constexpr float kStand = 24.f; // a standing player's origin over the floor

inline constexpr float kRange = 1536.f; // how far from the head a gate is looked through

inline constexpr float kOblique = 0.25f; // the oblique near plane's slope in the depth (see VR_PortalClip)

// A body this near a gate's plane (either side, over its opening) straddles it. The server carries a player at the start
// of a tick (VR_PortalClientCross, before the move), so the tick whose move takes his torso past the plane sends him
// still behind it, not yet carried, while the client's eye is already through (eyeThrough: drawn from the
// destination); and once carried, an eye still behind the exit's face is drawn from the source. VR_PortalAddPVS sends
// both rooms' entities while he straddles a gate: else the room he sees lost its doors, lifts and floors (start's
// pentagram floor, func_bossgate) for that one frame, seen through.
inline constexpr float kStraddle = 32.f;

// A side of a teleporter: its faces in one plane, seen from in front of it, and where they lead.
struct Side
{
    glm::vec3 normal{0.f}; // towards where it is seen from
    float     dist = 0.f;
    glm::vec3 mins{0.f}, maxs{0.f};
    float     area = 0.f;
    int       leaf = -1; // the leaf in front of it, in the PVS's bits (-1: none found: no PVS test)
    glm::vec3 from{0.f}; // its point carried onto `to`
    glm::vec3 to{0.f};
    glm::vec3 dest{0.f}; // the destination's point (where a player arrives)
    float     yaw = 0.f; // degrees a view's yaw turns going through
    glm::mat3 turn{1.f}; // the same turn
    bool      openForModels{};
    int       trigger      = 0; // its trigger_teleport's edict
    int       sourceTarget = 0; // Native authored retargeting invalidates the cached destination immediately.
    bool paired = false; // it comes out of another gate's face (pairExits): its exit (reverseSide) is a real aperture
    int  pair   = -1;    // and that gate's side (the stealth AI's way back: aiGateFace)
};

inline constexpr int kMaxDepth = 4; // the deepest view: the first gate and three more within it (vr_portals_recursion 3)
inline constexpr float kAperture = 0.f; // how far outside a gate's faces its aperture still counts as its opening

using geom::vec;
bool                    inPvs(const byte* vis, int leaf);
bool                    enabled();
void                    build();
bool                    current();
void                    forgetGates();
bool                    hostedMap(const qmodel_t* world);
void                    refreshModelGates();
bool                    openGate(const Side& side, bool playerOnly);
bool                    walkOn();
bool                    onGate(const Side&, const glm::vec3&, float);
Side                    reverseSide(const Side&);
glm::vec3               nearestPoint(const Side&, const glm::vec3&);
glm::vec3               carried(const Side&, const glm::vec3&);
const za::Vector<Side>& gateSides();
const za::Vector<Side>& gateExits();
} // namespace qvr::portals::detail
namespace qvr::portals
{
// A reach probe reports the server trace first and draws the same seat's hand only if it exists.
[[nodiscard]] bool reportReach(int seat);
} // namespace qvr::portals
