// vr_agpose.cpp -- armed humanoids' pose keys (vr_agpose.hpp).

#include "vr_agpose.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "vr_progs.hpp"

#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"


#include <stdio.h>
#include <stdlib.h>

extern "C" cvar_t sv_perf_off; // world.c (questopt5: the speed-ups off by bit, for A/B)

using namespace qvr;

namespace
{

// The shipped keys (vr_agrunt_pose_dump prints rows to paste here): the key's code (agpose::code: kind * 100000 +
// class * 1000 + pose * 10 + phase), then its parts as agpose::Part orders them; a code with no row: QC's pose as it
// is, but a gun category's (Pistol .. Widowmaker) with no row of its own: the rifle's (Gun's) row of its kind, pose and
// phase (shippedOf: each category starts as his rifle keys until it is tuned and shipped). An archived key
// (vr_agrunt_poses) replaces its code's row (agpose::get). Vittorio's, set in the Pose Studio (his vr_agrunt_poses of
// 2026-10-24 14:24, then of 2026-10-25 17:50: 71 keys, approved 2026-10-25; then of 2026-10-27: 20 keys changed or new,
// 75 in all; then of 2026-10-27 evening: his rifle Aim and the Pistol, Launcher, Sprayer and Laser Cannon keys, 6
// changed or new, 80 in all; then of 2026-10-30: 120 changed or new; then of 2026-10-31: the knight's and the death
// knight's own keys, rows of their kinds over the grunt's they follow (shippedFrom); then of 2026-11-02 18:53: his
// edits in the Pose Studio, with his grips and IK stretch), written by Misc/quakevr/pose_defaults.py --cfg <his
// ironwail.cfg> --write. configVersion 202, and again 210 and 212, drop the archived keys equal to these
// (dropShippedEqual: his text then empty). The Pickup (2026-10-31, agent/sharedpickup): each kind's shared key (class
// 7: the grunt's and the enforcer's his rifle Pickup, the class every gun shared before). Since 2026-10-31 (his ask:
// one Pickup pose) no class ships an override of its own (pose_defaults.py drops them unless --keep-pickup-overrides);
// the mechanism stays (agpose::hasPickupOverride: a class's own Pickup row, the Make Override button; a class's Pickup
// phase 2 row, all zero, would say "no override" for a kind that follows another's (shippedFrom) where that kind has
// one).
struct ShippedRow
{
    int   code;
    float v[agpose::NumParts * 3];
};
constexpr ShippedRow shipped[] = {
    // grunt, fists, Dazzle Shield
    {50, {1.f, 4.95f, 0.f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
          0.f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, fists, Dazzle Shield
    {50, {1.f, 4.95f, 0.f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
          0.f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, fists, Dazzle Shield
    {50, {1.f, 4.95f, 0.f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
          0.f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, fists, Dazzle Shield
    {50, {1.f, 4.95f, 0.f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
          0.f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, fists, Dazzle Shield
    {50, {1.f, 4.95f, 0.f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
          0.f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, fists, Guard
    {10, {0.06f, 0.79f, 6.27f,  0.f,    0.f, 0.f, -0.74f, -1.64f, 4.82f, 0.f, 0.f,
          0.f,   0.33f, -0.08f, -0.94f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // grunt, fists, Run
    {20, {8.f, 6.13f, 12.68f, 0.f, 0.f, 0.f, 9.f, -8.6f, 11.08f, 0.f, 0.f,
          0.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f}},
    // grunt, the pickup's legs (any weapon)
    {31, {0.f,    0.f,    6.23f,  0.f,  0.f, 0.f, -3.81f, 0.f, 0.f, 4.08f, 0.02f,
          -4.81f, -0.57f, -0.41f, 0.8f, 0.f, 0.f, 0.f,    0.f, 0.f, 0.f}},
    // grunt, fists, Dazzle Shield
    {50, {1.f, 4.95f, 0.f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
          0.f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, fists, Jab, wind-up
    {100, {0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   2.55f, 4.9f,  -1.64f, 0.f, 0.f,
           0.f, 0.f, 0.f, 0.f, 0.95f, 0.73f, 0.12f, 20.1f, 0.f,    0.f}},
    // grunt, fists, Jab, blow
    {101, {0.f, 0.f, 0.f, 0.f, 0.f,    0.f, 7.27f,  -2.08f, -0.02f, 0.f, 0.f,
           0.f, 0.f, 0.f, 0.f, -0.02f, 1.f, -0.05f, -17.3f, 0.f,    0.f}},
    // grunt, fists, Jab, follow-through
    {102, {0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   9.87f,  -0.66f, -1.51f, 0.f, 0.f,
           0.f, 0.f, 0.f, 0.f, 0.06f, 0.93f, -0.37f, -17.8f, 0.f,    0.f}},
    // grunt, fists, Cross, wind-up
    {110, {5.26f, -5.09f, -0.62f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
           0.f,   1.09f,  -0.52f, -0.24f, 0.f, 0.f, 0.f, -8.5f, 0.f, 0.f}},
    // grunt, fists, Cross, blow
    {111, {3.63f, 3.42f, -1.58f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
           0.f,   0.19f, -0.8f,  -0.57f, 0.f, 0.f, 0.f, 20.7f, 0.f, 0.f}},
    // grunt, fists, Cross, follow-through
    {112,
     {6.9f, 0.86f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 7.4f, 0.f, 0.f}},
    // grunt, fists, Hook, wind-up
    {120, {3.03f, -2.35f, -10.24f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
           0.f,   -0.64f, 0.36f,   -0.76f, 0.f, 0.f, 0.f, -6.1f, 0.f, 0.f}},
    // grunt, fists, Hook, blow
    {121, {3.43f, 8.52f, -4.52f, 0.f,    0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f,
           0.f,   0.13f, -0.4f,  -0.91f, 0.f, 0.f, 0.f, 11.f, 0.f, 0.f}},
    // grunt, fists, Hook, follow-through
    {122, {-4.31f, 8.55f, -2.2f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
           0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 12.1f, 0.f, 0.f}},
    // grunt, fists, Uppercut, wind-up
    {130, {-5.57f, -4.37f, -4.38f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
           0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, fists, Uppercut, blow
    {131, {-1.76f, 4.84f, 5.62f, 0.f,    0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f,
           0.f,    0.08f, 0.32f, -0.84f, 0.f, 0.f, 0.f, 9.4f, 0.f, 0.f}},
    // grunt, fists, Uppercut, follow-through
    {132,
     {-11.47f, 4.1f, 9.25f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 6.2f, 0.f, 0.f}},
    // grunt, fists, Shove, wind-up
    {200,
     {-3.f, 0.f, -1.f, 0.f, 0.f, 0.f, -3.f, 0.f, -1.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -4.f, 0.f}},
    // grunt, fists, Shove, push
    {201, {12.67f, 1.54f, 1.02f, 0.f, 0.f, 0.f, 13.57f, -2.f, 0.73f, 0.f, 0.f,
           0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f,    0.f,  10.f,  0.f}},
    // grunt, fists, Shove, recover
    {202, {4.f, 1.f, 2.f, 0.f, 0.f, 0.f, 4.f, -1.f, 2.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 4.f, 0.f}},
    // grunt, a rifle, Dazzle Shield
    {1050, {2.38f, 3.08f, -0.15f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
            0.f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a rifle, Bayonet Thrust, draw back
    {1210, {-11.05f, -3.11f, -6.82f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
            0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // grunt, a rifle, Bayonet Thrust, extension
    {1211, {17.34f, -1.94f, -3.02f, -0.9f, -8.2f, -12.1f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,    0.f,    0.f,   0.f,   0.f,    0.f, 15.f, 15.f, 4.f}},
    // grunt, a rifle, Bayonet Thrust, follow-through
    {1212, {16.59f, 0.04f, -1.52f, 0.2f, 3.f, -7.9f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,   0.f,    0.f,  0.f, 0.f,   0.f, 13.f, 13.f, 3.f}},
    // grunt, a rifle, Dazzle Shield
    {1050, {2.38f, 3.08f, -0.15f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
            0.f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a rifle, Bayonet Thrust, draw back
    {1210, {-11.05f, -3.11f, -6.82f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
            0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // grunt, a rifle, Bayonet Thrust, extension
    {1211, {17.34f, -1.94f, -3.02f, -0.9f, -8.2f, -12.1f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,    0.f,    0.f,   0.f,   0.f,    0.f, 15.f, 15.f, 4.f}},
    // grunt, a rifle, Bayonet Thrust, follow-through
    {1212, {16.59f, 0.04f, -1.52f, 0.2f, 3.f, -7.9f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,   0.f,    0.f,  0.f, 0.f,   0.f, 13.f, 13.f, 3.f}},
    // grunt, a rifle, Dazzle Shield
    {1050, {2.38f, 3.08f, -0.15f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
            0.f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a rifle, Bayonet Thrust, draw back
    {1210, {-11.05f, -3.11f, -6.82f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
            0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // grunt, a rifle, Bayonet Thrust, extension
    {1211, {17.34f, -1.94f, -3.02f, -0.9f, -8.2f, -12.1f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,    0.f,    0.f,   0.f,   0.f,    0.f, 15.f, 15.f, 4.f}},
    // grunt, a rifle, Bayonet Thrust, follow-through
    {1212, {16.59f, 0.04f, -1.52f, 0.2f, 3.f, -7.9f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,   0.f,    0.f,  0.f, 0.f,   0.f, 13.f, 13.f, 3.f}},
    // grunt, a rifle, Dazzle Shield
    {1050, {2.38f, 3.08f, -0.15f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
            0.f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a rifle, Bayonet Thrust, draw back
    {1210, {-11.05f, -3.11f, -6.82f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
            0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // grunt, a rifle, Bayonet Thrust, extension
    {1211, {17.34f, -1.94f, -3.02f, -0.9f, -8.2f, -12.1f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,    0.f,    0.f,   0.f,   0.f,    0.f, 15.f, 15.f, 4.f}},
    // grunt, a rifle, Bayonet Thrust, follow-through
    {1212, {16.59f, 0.04f, -1.52f, 0.2f, 3.f, -7.9f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,   0.f,    0.f,  0.f, 0.f,   0.f, 13.f, 13.f, 3.f}},
    // grunt, a rifle, Dazzle Shield
    {1050, {2.38f, 3.08f, -0.15f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
            0.f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a rifle, Bayonet Thrust, draw back
    {1210, {-11.05f, -3.11f, -6.82f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
            0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // grunt, a rifle, Bayonet Thrust, extension
    {1211, {17.34f, -1.94f, -3.02f, -0.9f, -8.2f, -12.1f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,    0.f,    0.f,   0.f,   0.f,    0.f, 15.f, 15.f, 4.f}},
    // grunt, a rifle, Bayonet Thrust, follow-through
    {1212, {16.59f, 0.04f, -1.52f, 0.2f, 3.f, -7.9f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,   0.f,    0.f,  0.f, 0.f,   0.f, 13.f, 13.f, 3.f}},
    // grunt, a rifle, Idle / Carry
    {1000, {2.7f, 0.f,    0.f,    0.f,    0.f,   6.6f,  0.f,    0.f, 0.f, 0.f, 0.f,
            0.f,  -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // grunt, a rifle, Aim
    {1010, {1.82f, 6.76f, 6.78f,  -3.1f,  1.7f,  -2.f,  0.f,    0.f, 0.f, 0.f, 0.f,
            0.f,   0.15f, -0.47f, -0.88f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f}},
    // grunt, a rifle, Run
    {1020,
     {1.73f, 0.94f, 2.19f, 0.f, 0.f, 8.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a rifle, Dazzle Shield
    {1050, {2.38f, 3.08f, -0.15f, 27.8f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
            0.f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a rifle, Shove, wind-up
    {1200, {-5.f, 0.f, -3.f, 0.f, 0.f,   80.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,  0.f, -5.f, 0.f, 2.99f, -3.f, 0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a rifle, Shove, push
    {1201, {10.f, 0.04f, 1.06f, 0.f, 0.f, 85.f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,  0.f,   12.f,  0.f, 0.f, 0.f,  0.23f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a rifle, Shove, recover
    {1202, {3.f, 0.f, -2.f, 0.f, 0.f, 70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f, 0.f, 5.f,  0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a rifle, Bayonet Thrust, draw back
    {1210, {-11.05f, -3.11f, -6.82f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
            0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // grunt, a rifle, Bayonet Thrust, extension
    {1211, {17.34f, -1.94f, -3.02f, -0.9f, -8.2f, -12.1f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,    0.f,    0.f,   0.f,   0.f,    0.f, 15.f, 15.f, 4.f}},
    // grunt, a rifle, Bayonet Thrust, follow-through
    {1212, {16.59f, 0.04f, -1.52f, 0.2f, 3.f, -7.9f, 0.f, 0.f,  0.f,  0.f, 0.f,
            0.f,    0.f,   0.f,    0.f,  0.f, 0.f,   0.f, 13.f, 13.f, 3.f}},
    // grunt, a one-handed melee weapon, Idle / Carry
    {2000, {0.f, 0.f, 0.f, 0.f, 0.f,    0.f,   4.16f,  -2.61f, -0.17f, 0.f, 0.f,
            0.f, 0.f, 0.f, 0.f, -0.96f, 0.12f, -0.27f, 0.f,    0.f,    0.f}},
    // grunt, a one-handed melee weapon, Ready
    {2010, {4.26f, 2.69f, 10.73f, 24.9f, 0.f,    0.f,   3.45f,  -2.35f, -1.45f, 0.f, 0.f,
            0.f,   0.f,   0.f,    0.f,   -0.73f, 0.28f, -0.62f, 0.f,    0.f,    0.f}},
    // grunt, a one-handed melee weapon, Run
    {2020, {3.65f, 0.f,    0.f,   0.f,    0.f, 0.f, -2.7f, 2.47f, 0.77f, 0.f, 0.f,
            0.f,   -0.89f, 0.19f, -0.41f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // grunt, a one-handed melee weapon, Dazzle Shield
    {2050, {4.5065f, 2.8535f, 0.f, 27.7712f, 0.f, 0.f, -1.5358f, -3.7279f, 0.901f, 2.8295f, 0.f,
            0.f,     0.f,     0.f, 0.f,      0.f, 0.f, 0.5373f,  0.f,      0.f,    0.f}},
    // grunt, a one-handed melee weapon, Overhead, wind-up
    {2140, {3.43f, -2.98f, 5.21f,  38.4f,  6.9f, -21.7f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.24f,  -0.46f, -0.86f, 0.f,  0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a one-handed melee weapon, Overhead, blow
    {2141, {3.65f, -4.41f, -3.08f, 13.f,  -13.7f, -1.7f, 2.78f,  0.f, 3.25f, 0.f, 0.f,
            0.f,   -0.17f, -0.94f, 0.29f, 0.09f,  0.14f, -0.02f, 0.f, 0.f,   0.f}},
    // grunt, a one-handed melee weapon, Overhead, follow-through
    {2142, {0.15f, -2.58f, -14.54f, 25.6f,  -11.4f, -27.2f, 5.74f,  0.f, 5.54f, 0.f, 0.f,
            0.f,   -0.26f, -0.86f,  -0.43f, 0.63f,  0.44f,  -0.06f, 0.f, 0.f,   0.f}},
    // grunt, a one-handed melee weapon, Diagonal, wind-up
    {2150, {7.11f, -13.04f, 0.19f,  4.8f,   2.1f, 24.8f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   -0.08f,  -0.32f, -0.34f, 0.f,  0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a one-handed melee weapon, Diagonal, blow
    {2151, {1.88f, 1.76f,  -2.75f, -5.f,   -3.8f, 6.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   -0.09f, -0.98f, -0.17f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a one-handed melee weapon, Diagonal, follow-through
    {2152, {0.39f, 3.68f, -12.26f, -0.4f, -4.2f, -4.1f, 0.3f, -1.68f, -0.29f, 0.f, 0.f,
            0.f,   0.81f, -0.5f,   0.31f, 0.f,   0.f,   0.f,  0.f,    0.f,    0.f}},
    // grunt, a one-handed melee weapon, Horizontal, wind-up
    {2160, {9.94f, -12.14f, -4.43f, 53.9f,  89.8f, 13.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.74f,   0.33f,  -1.15f, 0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a one-handed melee weapon, Horizontal, blow
    {2161, {0.91f, -0.25f, -8.23f, -7.8f, 8.6f, -3.1f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.f,    0.f,    0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a one-handed melee weapon, Horizontal, follow-through
    {2162, {0.55f, 0.11f, -13.8f, -54.4f, 98.6f, 1.8f, -0.42f, 5.91f, -0.14f, 0.f, 0.f,
            0.f,   0.55f, -0.83f, 0.09f,  0.f,   0.f,  0.f,    0.f,   0.f,    0.f}},
    // grunt, a one-handed melee weapon, Horizontal, in-between
    {2163, {9.39f, -9.74f, -5.58f, 14.9f, 8.6f, -5.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.64f, 0.29f,  -1.f, 0.f, 0.f,
            0.f,   0.f,    0.f,    0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   1.272f, 1.f,  0.f}},
    // grunt, a one-handed melee weapon, Horizontal, in-between
    {2164, {9.9f, -11.94f, -4.53f, 41.6f, 48.5f, 25.6f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.73f, 0.33f,  -1.14f, 0.f, 0.f,
            0.f,  0.f,     0.f,    0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   1.138f, 1.f,    0.f}},
    // grunt, a one-handed melee weapon, Horizontal, in-between
    {2165,
     {0.67f, -0.08f, -12.f, -24.f, 17.f, 4.9f, -0.28f, 3.99f, -0.09f, 0.f, 0.f, 0.f, 0.37f, -0.56f, 0.06f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,   0.f,  0.f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f,   1.683f, 1.f,   0.f}},
    // grunt, a one-handed melee weapon, Horizontal, in-between
    {2166,
     {0.56f, 0.07f, -13.7f, -42.2f, 55.6f, 2.6f, -0.41f, 5.79f, -0.14f, 0.f, 0.f, 0.f, 0.54f, -0.81f, 0.09f, 0.f, 0.f,
      0.f,   0.f,   0.f,    0.f,    0.f,   0.f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f,   1.853f, 1.f,   0.f}},
    // grunt, a one-handed melee weapon, Backhand, wind-up
    {2170, {2.05f, 4.67f, -3.55f, 8.1f,   9.7f, -17.2f, -9.79f, 3.67f, -4.63f, 0.f, 0.f,
            0.f,   0.36f, -0.18f, -0.35f, 0.f,  0.f,    0.f,    15.4f, 0.f,    0.f}},
    // grunt, a one-handed melee weapon, Backhand, blow
    {2171, {2.58f, -7.75f, -13.54f, 7.4f,  34.8f, 3.5f, 1.35f, 3.85f, -2.93f, 0.f, 0.f,
            0.f,   0.21f,  -0.97f,  0.16f, 0.f,   0.f,  0.f,   0.f,   0.f,    0.f}},
    // grunt, a one-handed melee weapon, Backhand, follow-through
    {2172, {-2.46f, -10.94f, -24.85f, 18.5f,  17.9f, 27.3f, 0.f, -4.47f, 3.19f, 0.f, 0.f,
            0.f,    -0.62f,  -0.77f,  -0.16f, 0.f,   0.f,   0.f, 0.f,    0.f,   0.f}},
    // grunt, a one-handed melee weapon, Shove, wind-up
    {2200, {-1.f, 0.f, 0.f, 0.f, 0.f,   0.f,    -0.11f, -2.77f, 12.34f, 0.f, 0.f,
            0.f,  0.f, 0.f, 0.f, 0.53f, -0.06f, -0.34f, 8.f,    -3.f,   0.f}},
    // grunt, a one-handed melee weapon, Shove, push
    {2201, {-4.f, 0.f, -1.f, 0.f, 0.f, 0.f, 15.5f, -0.38f, 15.54f, 0.f, 0.f,
            0.f,  0.f, 0.f,  0.f, 0.f, 0.f, 0.f,   -28.7f, 10.f,   0.f}},
    // grunt, a one-handed melee weapon, Shove, recover
    {2202, {-2.f, 0.f, 0.f, 0.f, 0.f, 0.f, 4.6f, -0.47f, 11.31f, 0.f, 0.f,
            0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f,  -4.f,   4.f,    0.f}},
    // grunt, a two-handed melee weapon, Port Arms
    {3000,
     {8.07f, 6.34f, 10.58f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a two-handed melee weapon, Ready
    {3010, {3.29f, 12.83f, 13.04f, -20.4f, 0.f, 2.7f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.f,    0.f,    0.f,    0.f, 0.f,  0.f, 0.f, 0.f, 0.f}},
    // grunt, a two-handed melee weapon, Run
    {3020,
     {-2.71f, 2.55f, 2.56f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a two-handed melee weapon, Overhead, wind-up
    {3140, {7.37f, -7.73f, -1.54f, 21.2f, 14.1f, -34.f, -6.18f, -4.03f, 32.08f, 0.f, 0.f,
            0.f,   0.f,    0.f,    0.f,   0.f,   0.f,   0.f,    0.f,    0.f,    0.f}},
    // grunt, a two-handed melee weapon, Overhead, blow
    {3141, {3.46f, -9.05f, -27.86f, 27.9f,  50.5f, -2.4f, 12.21f, -11.02f, 0.88f, 0.f, 0.f,
            0.f,   0.11f,  -0.91f,  -0.39f, 0.12f, 0.8f,  -0.59f, 0.f,     0.f,   0.f}},
    // grunt, a two-handed melee weapon, Overhead, follow-through
    {3142, {-4.92f, -13.89f, -25.53f, 53.8f,  8.2f, -59.7f, 5.29f, -13.15f, -6.69f, 0.f,  0.f,
            0.f,    -0.66f,  -0.58f,  -0.48f, 0.f,  0.f,    0.f,   -0.6f,   -24.8f, -5.9f}},
    // grunt, a two-handed melee weapon, Diagonal, wind-up
    {3150, {7.84f, -26.98f, -10.35f, 45.f, 0.f, 0.f, -5.56f, -24.23f, 18.53f, 0.f, 0.f,
            0.f,   0.f,     0.f,     0.f,  0.f, 0.f, 0.f,    0.f,     0.f,    0.f}},
    // grunt, a two-handed melee weapon, Diagonal, blow
    {3151, {-2.42f, -0.43f, -23.35f, 52.6f, 28.9f, 26.f, 4.15f, -3.62f, 0.32f, 0.f, 0.f,
            0.f,    0.f,    0.f,     0.f,   0.f,   0.f,  0.f,   15.8f,  0.f,   0.f}},
    // grunt, a two-handed melee weapon, Diagonal, follow-through
    {3152, {-8.54f, -7.89f, -13.77f, 46.3f, 36.1f, -26.1f, 2.18f, -0.79f, 0.54f, 0.f, 0.f,
            0.f,    0.f,    0.f,     0.f,   0.f,   0.f,    0.f,   5.6f,   0.f,   0.f}},
    // grunt, a two-handed melee weapon, Horizontal, wind-up
    {3160, {11.81f, -18.77f, -12.17f, 139.8f, 21.8f, -36.3f, -3.71f, -25.41f, 8.58f, 0.f, 0.f,
            0.f,    0.63f,   1.29f,   -0.95f, 0.f,   0.f,    0.f,    0.f,     0.f,   0.f}},
    // grunt, a two-handed melee weapon, Horizontal, blow
    {3161, {5.37f, -7.71f, -14.92f, 30.6f,  17.2f, -4.4f, 11.92f, -7.74f, 8.25f, 0.f, 0.f,
            0.f,   0.38f,  -0.86f,  -0.34f, 0.f,   0.f,   0.f,    0.f,    0.f,   0.f}},
    // grunt, a two-handed melee weapon, Horizontal, follow-through
    {3162, {2.3f, -5.75f, -17.32f, 0.f, 118.8f, 0.f, 8.66f, 2.83f, 7.44f, 0.f, 0.f,
            0.f,  0.f,    0.f,     0.f, 0.f,    0.f, 0.f,   5.8f,  0.f,   0.f}},
    // grunt, a two-handed melee weapon, Backhand, wind-up
    {3170, {0.38f, -5.09f, -11.32f, 51.8f, 27.1f, -13.5f, 6.07f, 2.88f, 5.76f, 0.f, 0.f,
            0.f,   0.f,    0.f,     0.f,   0.f,   0.f,    0.f,   13.3f, 0.f,   0.f}},
    // grunt, a two-handed melee weapon, Backhand, blow
    {3171, {3.44f, -12.75f, -17.75f, 64.8f, 24.1f, -7.1f, 12.63f, -9.48f, 8.3f, 0.f, 0.f,
            0.f,   0.f,     0.f,     0.f,   0.f,   0.f,   0.f,    0.f,    0.f,  0.f}},
    // grunt, a two-handed melee weapon, Backhand, follow-through
    {3172, {3.84f, -17.87f, -27.01f, 66.2f,  34.3f, 72.9f, -0.63f, -18.85f, 12.12f, 0.f, 0.f,
            0.f,   0.08f,   -0.98f,  -0.19f, 0.f,   0.f,   0.f,    0.f,     0.f,    0.f}},
    // grunt, a two-handed melee weapon, Shove, wind-up
    {3200, {-1.44f, -1.98f, -7.4f,  -65.8f, 36.f,   44.f,  0.f,    0.f, 0.f,  0.f, 0.f,
            0.f,    0.59f,  -0.78f, -0.22f, -0.83f, 0.53f, -0.18f, 0.f, -5.f, 0.f}},
    // grunt, a two-handed melee weapon, Shove, push
    {3201, {10.27f, 0.02f, -3.01f, -85.f, 0.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f,
            0.f,    0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 12.f, 0.f}},
    // grunt, a two-handed melee weapon, Shove, recover
    {3202,
     {2.f, 0.f, -3.f, -70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 5.f, 0.f}},
    // grunt, a chainsaw, Idle / Carry
    {4000, {9.56f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Aim
    {17010, {5.88f, 6.6f,  6.39f,  -1.8f,  1.8f,   -1.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.43f, 0.94f, -0.06f, 0.f, 0.f, 0.f, -0.35f,
             -2.5f, 1.9f,  23.2f,  -3.2f,  41.7f,  1.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Dazzle Shield
    {17050, {0.87f, 0.48f, -0.1f, 10.1f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a shoulder launcher, Aim
    {18010, {3.48f, 4.79f, 10.34f, -29.3f, 1.6f,  -1.f,  0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Dazzle Shield
    {18050, {0.81f, -2.53f, -0.94f, 14.5f, -1.9f, -5.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,   0.f,   0.f,  0.48f,  0.f,    0.f,  0.f}},
    // grunt, the laser cannon, Aim
    {20010, {-4.42f, 3.5f,  -4.46f, -1.4f,  -0.9f,  -1.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,    0.01f, -0.98f, -0.25f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
             1.45f,  0.f,   87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Ready
    {22010, {1.77f, -3.41f, -0.31f, 0.7f, 2.8f, 7.6f, 1.08f, -2.28f, -1.41f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Run
    {22020, {3.f, 0.44f, 4.04f, -0.8f, -8.2f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Overhead, wind-up
    {22140, {-4.78f, 2.37f, 3.11f, -14.5f, 3.f, 0.9f, 0.14f, -1.69f, 0.2f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f, 0.f,  0.f,   0.f,    0.f,  0.f}},
    // grunt, a pole weapon, Overhead, blow
    {22141, {11.68f, 5.43f, 3.67f, -28.3f, -6.2f, -17.f, 0.f, 0.39f, -1.35f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 1.536f, 1.f, 0.f}},
    // grunt, a pole weapon, Overhead, follow-through
    {22142, {6.51f, 3.27f, 2.77f, -28.8f, -14.7f, -8.8f, 2.6f, -1.59f, -1.73f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,    0.f,    0.f,   0.f,  0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Shove, wind-up
    {22200, {3.31f, 7.95f, 7.07f, 62.7f, 18.4f, 80.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, push
    {22201, {16.99f, 3.14f, 8.34f, 24.2f, 24.9f, 77.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, recover
    {22202, {5.71f, 4.42f, 7.22f, 41.7f, 31.6f, 74.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Idle
    {100000, {6.47f, 3.7f,   1.68f, 0.f,    0.f, 0.f, 3.59f, -7.08f, 0.05f, 0.f, 0.f,
              0.f,   -0.76f, -0.4f, -0.68f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Guard
    {100010, {7.76f, 3.09f,  5.26f, 0.f,    0.f, 0.f, 5.81f, -3.61f, 3.82f, 0.f, 0.f,
              0.f,   -0.14f, 0.2f,  -0.12f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Run
    {100020, {5.19f, 4.68f,  16.03f, 0.f,    0.f, 0.f, 7.63f, -1.27f, 18.25f, 0.f, 0.f,
              0.f,   -0.53f, -0.58f, -0.62f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, fists, Dazzle Shield
    {100050,
     {1.7f,  3.06f, -3.29f, 5.f, 3.4f, 67.5f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f, 0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Run
    {101020, {-0.16f, 5.82f, 2.53f, -19.f, 3.7f, 22.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,   0.f,   -1.f, -1.45f, -0.55f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Idle / Carry
    {102000, {8.25f, 5.65f,  3.09f,  -2.3f,  -51.2f, -5.7f, 7.74f, -6.68f, -3.42f, 0.f, 0.f,
              0.f,   -0.35f, -0.69f, -0.63f, 0.11f,  0.14f, 0.04f, 0.f,    0.f,    0.f}},
    // enforcer, a one-handed melee weapon, Ready
    {102010, {8.93f, 2.6f,   9.97f, -6.1f,  14.9f, 19.2f, 2.57f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.79f, 0.01f, -0.61f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Dazzle Shield
    {102050, {4.61f, 2.26f, -3.35f, 28.2f, 13.6f,  13.5f,  6.02f, -7.32f, -0.36f, 15.1f, -51.7f,
              5.1f,  0.f,   0.f,    0.f,   -0.39f, -0.48f, 0.19f, 0.f,    0.f,    0.f,   0.f,
              0.5f,  0.f,   0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f}},
    // enforcer, two melee weapons, Idle / Carry
    {105000, {5.23f, 2.34f, 0.58f, -10.6f, -13.4f, 0.6f,  6.13f,  -0.6f, -0.03f, 4.3f, -9.1f,
              -3.4f, -0.3f, 0.35f, -0.12f, -0.63f, 0.67f, -0.38f, 0.f,   0.f,    0.f}},
    // enforcer, two melee weapons, Ready
    {105010, {4.96f,  0.75f, 5.26f, 6.4f,   26.3f, 34.5f, 3.76f, 0.71f, 3.16f, -8.8f, 18.1f,
              -34.6f, -0.5f, 0.48f, -0.45f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Dazzle Shield
    {105050, {0.f,   0.f, 0.f, 0.f, 0.f, 0.f,  5.24f, -9.05f, 1.44f, 118.5f, 25.6f, -64.5f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.08f, 0.f, 0.f, 0.f, 0.f, 0.5f, 0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two guns, Idle / Carry
    {106000, {6.78f,  6.13f,  -3.82f, 0.3f,   21.6f,  16.4f, 7.3f,  -5.19f, -2.37f, -15.5f, 18.5f,
              -22.3f, -0.75f, 0.09f,  -0.41f, -0.74f, 0.67f, -0.4f, 0.f,    0.f,    0.f}},
    // enforcer, two guns, Aim
    {106010, {8.58f, 3.33f,  3.89f, -0.1f, 1.2f,  -0.9f, 7.79f,  -0.46f, 3.46f, 0.f, 1.1f,
              -0.5f, -0.24f, 0.41f, -0.8f, 0.01f, 0.84f, -0.55f, 0.f,    0.f,   0.f}},
    // enforcer, two guns, Run
    {106020, {0.41f,  2.91f,  -1.31f, -14.2f, 3.6f,  28.3f, 1.34f, -2.7f, -1.71f, 0.f, 0.f,
              -27.5f, -1.12f, -0.44f, -0.42f, 0.18f, 0.52f, 0.01f, 0.f,   0.f,    0.f}},
    // enforcer, two guns, Dazzle Shield
    {106050, {0.f,    0.f, 0.f, 0.f, 0.f,    0.f,   5.43f, -7.77f, 3.05f, 103.4f, 27.2f,
              -55.9f, 0.f, 0.f, 0.f, -0.06f, 0.04f, 0.25f, 0.f,    0.f,   0.f}},
    // enforcer, a pistol, Idle / Carry
    {117000, {5.49f,  3.17f, -4.49f, 0.f,    0.f,    0.f,   2.06f,  -1.69f, -4.34f, 0.f, 0.f,
              -37.4f, -0.8f, -0.55f, -0.19f, -0.64f, 0.75f, -0.14f, 0.f,    0.f,    0.f}},
    // enforcer, a pistol, Aim
    {117010, {9.37f, 5.59f, 6.45f, 3.f,    2.1f,   -1.7f, -2.2f,  0.7f, -2.92f, 0.f, 6.6f,
              0.f,   0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,  0.f,    0.f}},
    // enforcer, a pistol, Run
    {117020, {-0.25f, 4.12f, -1.55f, -0.3f, 13.f,  2.6f,  0.f, -1.53f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,    0.f,   2.21f, 3.78f, 0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Idle / Carry
    {118000, {5.08f, 4.17f,  -0.69f, -15.1f, -17.2f, 30.2f, 2.f,    -6.36f, -5.19f, 0.f, 0.f,
              0.f,   -1.02f, -0.36f, -1.05f, 0.15f,  0.89f, -0.42f, 0.f,    0.f,    0.f, 10.74f,
              1.67f, 0.28f,  -44.3f, 0.f,    0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Aim
    {118010, {10.34f, 9.18f, 14.3f, 2.9f,   4.4f,  -2.8f, 26.86f, -18.57f, 12.05f, 0.f, 0.f,
              0.f,    0.45f, -0.7f, -0.55f, 0.68f, 0.67f, -0.3f,  0.f,     0.f,    0.f, 7.38f,
              0.f,    4.9f,  0.f,   0.f,    0.f,   1.f,   0.f,    0.f,     0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Run
    {118020, {0.66f, 0.f, 0.f, 0.f, 0.f, 0.f, 2.36f, -0.49f, -1.83f, 0.f, 0.f, 0.f, -0.03f, 0.f, -0.03f, -0.2f, 0.11f,
              0.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f, 1.f, 0.f, 0.f,    0.f, 0.f,    0.f}},
    // enforcer, a shoulder launcher, Dazzle Shield
    {118050,
     {-2.8f, 2.66f, -5.58f, 5.2f, 2.9f, 56.6f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f,  0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, wind-up
    {118200, {-10.4f, 0.06f,  -3.52f, 0.f,    0.f,    80.f,   -21.35f, 12.33f, 2.38f, 0.f, 0.f,
              10.8f,  -0.41f, 0.11f,  -0.35f, -0.19f, -0.13f, -0.38f,  0.f,    -5.f,  0.f, -13.06f,
              -9.04f, -3.59f, 0.f,    0.f,    0.f,    2.f,    0.f,     0.f,    0.f,   0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, push
    {118201,
     {10.f, 0.f, -1.1f, 0.f, 0.f,     85.f,    -3.27f, 8.67f, 0.82f,  0.f, 0.f, 0.f, 0.f, 0.58f, -0.89f, 0.f, 0.f,
      0.f,  0.f, 12.f,  0.f, -21.42f, -13.82f, -4.76f, 0.f,   125.2f, 0.f, 2.f, 0.f, 0.f, 0.f,   0.f,    0.f}},
    // enforcer, a shoulder launcher, Shove, recover
    {118202, {-3.64f,  6.44f, -3.84f, -2.1f, 1.5f,  70.f,   -12.19f, 10.15f, -0.44f, -1.3f, 0.f,
              0.f,     0.f,   0.f,    0.f,   0.03f, -0.05f, -0.04f,  0.f,    5.f,    0.f,   0.f,
              -11.55f, 0.f,   0.f,    0.f,   0.f,   2.f,    0.f,     0.f,    0.f,    0.f,   0.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, draw back
    {118210, {-9.01f, -0.08f, -11.99f, 0.f,    -8.f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, extension
    {118211, {22.36f, 0.54f, -20.84f, 1.1f, -14.2f, -20.5f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f,  0.f,    0.f,    0.f, 15.3f, 18.3f, 4.9f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, follow-through
    {118212, {28.33f, 0.64f, -14.93f, 0.f, -7.3f, 0.f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,   0.f, 0.f, 13.9f, 23.8f, 5.7f}},
    // enforcer, a sprayer, Aim
    {119010, {14.39f, 6.06f, 6.85f, 3.1f,   2.3f,   -1.8f, 3.56f,  -2.37f, -2.49f, 0.f, 19.9f,
              0.f,    0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,    0.f,    0.f}},
    // enforcer, a sprayer, Run
    {119020,
     {6.76f, 2.65f, -0.45f, 0.f, 0.f,    0.f,    0.f,  0.f,    0.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, 0.1f,
      0.44f, 0.f,   0.f,    0.f, 25.87f, -1.55f, -4.f, -20.4f, 65.f, -30.8f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Aim
    {120010,
     {-1.61f, 6.61f, -4.18f, 3.5f, -0.4f,  -2.5f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.45f, -0.7f, -0.55f, -0.83f, 0.1f,
      -0.55f, 0.f,   0.f,    0.f,  -7.29f, -5.96f, -1.16f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // enforcer, a pole weapon, Idle / Carry
    {122000,
     {1.21f, 0.f, 0.f, 0.f, 0.f, 3.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pole weapon, Ready
    {122010, {-0.61f, -0.31f, -2.62f, 0.f, 0.f, 0.f, 3.42f, -4.88f, -2.58f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, wind-up
    {122140, {6.86f, -6.29f, 1.51f, -25.5f, 14.3f, 26.9f, 0.09f, -2.59f, -1.85f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f,    0.f,   0.f,   0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, blow
    {122141, {22.39f, 1.28f, 6.16f, -16.6f, -25.f, 4.3f, 0.f, 0.f, 0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,   0.f,  0.f, 0.f, 20.7f, 0.f}},
    // enforcer, a pole weapon, Overhead, follow-through
    {122142, {22.42f, 0.49f, 9.54f,  -7.8f, -19.9f, -0.5f, 0.f, 0.f,  0.f,   0.f, 0.f,
              0.f,    0.f,   -0.02f, 0.f,   0.f,    0.f,   0.f, 1.4f, 14.2f, 3.5f}},
    // knight, fists, Dazzle Shield
    {200050,
     {5.2f,  5.5f, -1.3f, 11.2f, -28.2f, 83.5f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,  0.f,   0.f,   0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Idle / Carry
    {201000, {10.12f, 2.43f,  7.36f, -23.8f, -9.f,   49.4f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.99f, 0.56f, -1.07f, -0.41f, 0.54f, -0.74f, 0.f, 0.f, 0.f, -0.86f,
              -1.82f, -1.06f, 0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Aim
    {201010,
     {11.85f, 7.46f, 12.16f, 15.9f, 3.6f,   -2.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, -0.48f, 0.78f, -0.39f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   -3.87f, -2.03f, -1.3f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a rifle, Run
    {201020, {-0.58f, 1.89f, 3.45f, 5.3f, -10.1f, -17.2f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,  -0.9f,  0.f,    -0.58f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Dazzle Shield
    {201050,
     {-6.54f, 0.56f, -6.89f, 28.4f, 13.9f, -17.7f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,   0.f,   0.16f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, wind-up
    {201200, {-4.39f, -4.82f, -4.37f, -16.9f,  -26.2f, 83.8f, 11.91f, -6.18f, 13.91f, 0.f, 4.7f,
              0.f,    0.78f,  -1.62f, -0.04f,  0.f,    0.f,   0.f,    0.f,    -5.f,   0.f, 1.09f,
              -0.38f, 0.6f,   -12.4f, -159.2f, -9.4f,  0.f,   0.f,    0.f,    0.01f,  1.f, 0.f}},
    // knight, a rifle, Shove, push
    {201201, {4.04f, -2.91f, -4.56f, -40.f, -88.9f, 64.8f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    12.f,   0.f,   1.26f,  1.27f, 0.03f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, recover
    {201202, {-6.23f, -1.77f, -5.6f, -20.1f, -15.f, 67.3f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,    0.f,    5.f,   0.f,    1.28f, 0.f,   -4.01f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 2.99f, 1.f, 0.f}},
    // knight, a rifle, Bayonet Thrust, draw back
    {201210, {-8.44f, -5.64f, -8.36f, 4.9f,   10.5f, 20.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f, -0.14f, 0.f,   0.f,   0.f, -14.f, -7.f, -3.f}},
    // knight, a rifle, Bayonet Thrust, extension
    {201211, {6.59f, -5.77f, -2.64f, 5.3f, -26.3f, -18.3f, 0.f,    0.f,   0.f,   0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  -0.09f, -0.21f, -0.62f, 16.2f, 26.7f, 7.4f}},
    // knight, a rifle, Bayonet Thrust, follow-through
    {201212, {8.6f, -6.25f, -1.61f, -0.6f, -35.2f, -20.6f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,  0.f,    0.f,    0.f,   0.f,    0.f,    0.f, 15.3f, 35.f, 8.8f}},
    // knight, a one-handed melee weapon, Dazzle Shield
    {202050,
     {6.49f, -0.57f, -0.92f, -3.8f, 0.5f, 14.4f, -0.96f, -6.03f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,    0.f,    0.f,   0.f,  0.15f, 0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Backhand, blow
    {202171, {1.73f, -9.4f, -7.62f, 8.4f,   30.5f, 25.4f, 1.35f, 4.08f, -2.93f, 0.f, 0.f,
              0.f,   0.26f, -1.03f, -0.25f, 0.f,   0.f,   0.f,   0.f,   0.f,    0.f}},
    // knight, a one-handed melee weapon, Backhand, follow-through
    {202172, {4.79f, -10.16f, -22.66f, 12.1f,  32.6f, 78.9f, 0.f, -4.74f, 3.19f, 0.f, 0.f,
              0.f,   -0.66f,  -0.42f,  -0.72f, 0.f,   0.f,   0.f, 0.f,    0.f,   0.f}},
    // knight, two melee weapons, Idle / Carry
    {205000, {3.27f, 2.85f, -3.19f, -27.8f, -25.1f, 4.1f, 2.09f, 3.21f, -0.84f, 28.1f, -25.1f,
              9.3f,  0.f,   0.f,    0.f,    0.f,    0.f,  0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Ready
    {205010, {8.56f, -0.91f, 7.61f,  25.4f,  6.5f, 13.6f, 6.47f, 4.9f, 8.38f, -29.4f, -5.f,
              -3.5f, -0.28f, -0.55f, -0.79f, 0.f,  0.f,   0.f,   0.f,  0.f,   0.f}},
    // knight, two melee weapons, Run
    {205020, {10.56f, 1.06f, 9.92f, -6.8f, -47.4f, -2.2f, 8.47f, -3.23f, 10.69f, 18.8f, -46.6f,
              7.1f,   0.f,   0.f,   0.f,   -0.55f, 0.78f, -0.3f, 0.f,    0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, wind-up
    {205190, {5.75f, 9.73f, 11.66f, -41.6f, 68.f, -82.5f, 1.91f, -8.2f, 11.83f, 31.7f, 59.5f,
              52.4f, 1.19f, 0.33f,  -0.18f, 0.f,  0.f,    0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, blow
    {205191, {-5.74f, -0.72f, -16.44f, -112.7f, -34.6f, -27.9f, -1.6f, -2.56f, -17.11f, 100.2f, -27.8f,
              23.5f,  0.17f,  -0.77f,  0.61f,   0.f,    0.f,    0.f,   0.f,    0.f,     0.f}},
    // knight, two melee weapons, Dual Strike, follow-through
    {205192, {-3.66f, -10.88f, -22.1f, -15.1f, 41.3f,  -68.2f, -4.63f, 10.67f, -22.49f, 27.7f, 49.7f,
              53.2f,  -0.26f,  -0.92f, -0.31f, -0.54f, 0.32f,  -0.78f, 0.f,    0.f,     0.f}},
    // knight, two guns, Idle / Carry
    {206000, {4.19f,  8.74f,  -4.22f, 5.4f,  3.9f,   13.8f, 5.16f, -4.43f, -4.41f, -7.1f, 20.5f,
              -13.6f, -0.78f, -0.55f, -0.3f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // knight, two guns, Run
    {206020, {0.11f, 0.11f,  4.83f, 0.3f,   0.f, 0.f, -4.28f, -2.07f, 2.12f, 0.f, 0.f,
              0.f,   -0.05f, 0.49f, -0.31f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // knight, two guns, Dazzle Shield
    {206050, {-1.27f, 1.68f, 0.55f, 0.f, 0.f,  26.1f,  1.66f,  -5.89f, 3.75f, 75.3f, 42.8f,
              -89.9f, 0.f,   0.f,   0.f, 0.3f, -0.11f, -0.26f, 0.f,    0.f,   0.f}},
    // knight, a pistol, Run
    {217020,
     {-0.04f, 0.53f, 1.37f, -5.1f, -5.3f, -1.8f,  -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
      0.32f,  0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Dazzle Shield
    {217050, {-5.73f, -4.85f, -2.15f, -24.9f, 41.2f, 34.2f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f,
              0.f,    0.01f,  0.61f,  0.01f,  -0.3f, -0.03f, 0.53f,  0.f,   0.f,    0.f, 0.f,
              0.16f,  0.f,    0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f}},
    // knight, a pistol, Shove, wind-up
    {217200,
     {-0.63f, -0.04f, -1.5f, 0.f, 15.5f, 0.f, 10.82f, -6.3f, 14.46f, -70.f, 27.1f, -96.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,    8.f,    -3.f,  0.f, 0.f,   0.f, 0.f,    0.f,   0.f,    0.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Bayonet Thrust, draw back
    {217210, {-11.12f, -2.55f, -10.03f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // knight, a shoulder launcher, Idle / Carry
    {218000,
     {10.8f,  3.82f, 9.14f, -36.f, 22.f,  58.8f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.52f, -0.8f, -0.53f, 0.02f, 0.59f,
      -0.87f, 0.f,   0.f,   0.f,   0.57f, -2.15f, -2.07f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Aim
    {218010,
     {5.83f,  5.94f, 12.1f, -2.8f, 3.1f,   -1.9f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,   -0.14f, -1.21f, -3.77f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Run
    {218020,
     {1.09f, -1.77f, 0.35f, -3.4f, -39.8f, -17.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.7f, 1.24f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,   0.f,    0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Dazzle Shield
    {218050,
     {-5.71f, 2.01f, -5.42f, -8.f, -26.5f, 3.9f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,  0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Idle / Carry
    {219000,
     {11.03f, 8.96f, 9.77f, -33.f, 19.8f,  59.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, -0.34f, 0.8f,
      -0.82f, 0.f,   0.f,   0.f,   -0.72f, -4.1f, -2.33f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // knight, the laser cannon, Shove, wind-up
    {220200,
     {0.4f, -3.24f, 3.28f, -35.7f, -42.8f, 74.2f,  0.9f,   0.87f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,    -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, the laser cannon, Shove, push
    {220201,
     {12.89f, -3.53f, 10.53f, -56.5f, -61.5f, 70.9f, 0.f,    0.f, 0.f,  0.f, 0.f, 0.f, 0.12f, 0.49f, -0.62f, 0.f, 0.f,
      0.f,    0.f,    12.f,   0.f,    -0.16f, 0.33f, -0.52f, 0.f, 0.5f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, the Widowmaker, Idle / Carry
    {221000, {11.1f, 0.04f,  6.24f,  -40.4f, 15.2f,  56.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, -0.29f,
              -0.4f, -0.46f, 0.5f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Run
    {221020, {-1.45f, -2.84f, 0.42f, -1.3f, -7.6f, -5.f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f,   1.54f, 0.f,  0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Shove, wind-up
    {221200, {-5.f, 0.f, -3.f, 0.f, 0.f,   80.f,  0.f,    0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 1.05f, -2.7f, -1.21f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pole weapon, Ready
    {222010, {1.77f, -3.61f, -0.31f, 0.7f, 2.8f, 7.6f, 1.31f, -2.12f, -1.63f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // knight, a pole weapon, Overhead, wind-up
    {222140, {-5.16f, -1.04f, 4.18f, 21.3f, 14.2f, 40.4f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    0.06f,  1.94f, -0.2f, 0.f,   0.f,   0.f, -30.3f, 0.f, 0.f}},
    // knight, a pole weapon, Overhead, blow
    {222141, {10.05f, 5.81f, 5.57f, -33.6f, 9.3f, -38.3f, -7.86f, -0.81f, 2.54f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,  0.f,    0.f,    26.6f,  0.f,   0.f}},
    // death knight, fists, Dazzle Shield
    {300050,
     {10.1f, 8.31f, -3.95f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.18f, -0.1f, 0.07f, 1.06f, 0.f,
      0.55f, 0.f,   0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // death knight, a rifle, Dazzle Shield
    {301050,
     {-1.58f, 7.47f, -8.04f, 26.f, -52.9f, -78.1f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,    0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Bayonet Thrust, draw back
    {301210, {-5.69f, -5.89f, -10.78f, 2.7f,   -4.8f, 5.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,   0.f,  0.f, -14.f, -7.f, -3.f}},
    // death knight, a rifle, Bayonet Thrust, extension
    {301211, {14.92f, -13.f, -13.79f, 2.f, -20.2f, -8.5f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,    0.f,   0.f, 15.f, 15.f, 4.f}},
    // death knight, a rifle, Bayonet Thrust, follow-through
    {301212, {15.45f, -14.52f, -9.83f, -2.4f, -19.6f, -13.6f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,     0.f,    0.f,   0.f,    0.f,    0.f, 13.f, 13.f, 3.f}},
    // death knight, a one-handed melee weapon, Dazzle Shield
    {302050, {20.13f, 10.73f, -29.04f, 14.3f, -6.8f, 65.1f, 4.69f, -7.f, 2.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.55f,  0.f,    0.f,     0.f,   0.f,   0.5f,  0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, two guns, Dazzle Shield
    {306050,
     {0.3f,  2.02f, -2.36f, 0.f, 0.f, 0.f,  5.82f, -10.37f, 2.96f, 94.1f, 33.9f, -61.f, 0.f, 0.f, 0.f, -0.03f, -0.02f,
      0.93f, 0.f,   0.f,    0.f, 0.f, 0.5f, 0.f,   0.f,     0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // death knight, a pistol, Dazzle Shield
    {317050,
     {10.03f, -0.08f, -7.98f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,    0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Dazzle Shield
    {318050,
     {-8.52f, 5.82f, -33.17f, 8.2f, -14.1f, -37.3f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,     0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Idle / Carry
    {319000, {18.79f, -0.9f,  1.36f,  -16.4f, 26.7f, 68.1f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Run
    {319020, {2.42f, 5.85f, 5.87f, 13.7f, 12.6f, 19.4f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   2.4f,  0.08f, -0.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Idle / Carry
    {401000,
     {14.18f, 3.56f, 10.26f, -53.3f, 18.f, 86.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.18f, -0.66f, -0.62f, -0.41f, 0.54f,
      -0.74f, 0.f,   0.f,    0.f,    0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a rifle, Aim
    {401010, {14.55f, 6.55f,  12.75f, -7.f,   3.3f,   -1.6f, 1.98f,  -1.3f, 1.23f, 0.f, 0.f,
              0.f,    -0.08f, -0.44f, -0.67f, -0.59f, 0.66f, -0.63f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,    0.f,    0.f,    0.f,    1.f,   0.f,    0.f,   0.f,   0.f, 0.f}},
    // AD Knight, a rifle, Run
    {401020, {1.66f, 1.99f, -0.45f, 3.7f, -8.9f, 2.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f,  -0.9f, 0.f,  -0.58f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Dazzle Shield
    {401050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -2.95f, 2.18f, 4.58f, 0.f, 0.f, 0.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Shove, wind-up
    {401200,
     {-3.26f, -1.2f, -3.67f, -17.4f, -21.7f, 72.7f, 0.f, 0.f,  0.f,  0.f, 0.f, 0.f, 0.89f, -1.67f, 0.2f, 0.f, 0.f,
      0.f,    0.f,   -5.f,   0.f,    0.f,    0.f,   0.f, 0.5f, 1.2f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,  0.f}},
    // AD Knight, a one-handed melee weapon, Idle / Carry
    {402000, {8.48f, 4.07f, 2.06f, -46.6f, -68.7f, 6.2f,  4.16f,  -2.48f, -0.17f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,    -0.96f, 0.12f, -0.27f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Ready
    {402010, {8.68f, 2.81f, 10.8f, 16.2f, 0.f,    0.f,   3.45f,  -2.23f, -1.45f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   -0.73f, 0.28f, -0.62f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Run
    {402020, {3.48f, 1.66f,  7.25f,  31.8f,  0.f, 0.f, -2.7f, 2.35f, 0.77f, 0.f, 0.f,
              0.f,   -0.62f, -0.43f, -0.31f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // AD Knight, a one-handed melee weapon, Dazzle Shield
    {402050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.32f, -3.f, 1.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, two guns, Idle / Carry
    {406000, {4.26f,  5.71f,  -4.07f, 5.4f,   3.9f,   13.8f, 4.47f, -4.99f, -3.47f, -7.1f, 20.5f,
              -13.6f, -0.45f, -0.75f, -0.22f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, two guns, Aim
    {406010, {2.05f, 5.42f, 5.62f,  0.7f,   1.6f,   -1.5f, 4.5f,   -3.06f, 6.63f, 14.6f, 1.5f,
              0.2f,  0.08f, -0.29f, -0.58f, -0.07f, 0.43f, -0.87f, 0.f,    0.f,   0.f}},
    // AD Knight, two guns, Dazzle Shield
    {406050, {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -3.46f, -1.82f, 0.72f, 30.4f, 0.f,
              0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // AD Knight, every weapon (the shared Pickup), Pickup
    {407030, {3.51f, 2.86f, 3.47f,  -54.5f, 48.8f, 68.5f, 7.83f,  -7.42f, -5.44f, 0.f,  0.f,
              -0.3f, 0.83f, -0.26f, 0.49f,  -0.8f, 0.35f, -0.48f, 25.5f,  23.7f,  24.3f}},
    // AD Knight, every weapon (the shared Pickup), Cast
    {407040,
     {9.43f, 2.63f, -1.22f, -41.f, 20.7f, 25.6f, 16.2f, -13.1f, 12.79f, -163.7f, 74.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,   0.f,   0.f,    0.f,   0.f,   0.f,   0.f,   0.f,    0.f,    0.f,     2.f,   0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Idle / Carry
    {417000, {2.97f, 6.89f,  -3.06f, 0.f,    14.6f,  0.f,   2.47f,  -1.99f, -2.84f, 0.f, 0.f,
              0.f,   -0.25f, -0.92f, -0.31f, -0.24f, 0.95f, -0.19f, 0.f,    0.f,    0.f, 0.f,
              0.f,   0.f,    0.f,    5.3f,   0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // AD Knight, a pistol, Aim
    {417010,
     {3.21f,  7.56f, 7.81f, -2.1f, 5.3f,  -1.8f,  0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.21f, -0.55f, -0.77f, 0.4f, 0.71f,
      -0.58f, 0.f,   0.f,   0.f,   0.54f, -1.26f, 1.18f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a pistol, Run
    {417020, {5.75f, 4.09f, 5.73f, 29.1f, 0.f,   0.f,    -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
              0.32f, 0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Dazzle Shield
    {417050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -1.89f, -2.71f, 2.31f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Idle / Carry
    {418000,
     {13.82f, 5.39f, 7.91f, -41.1f, 35.4f, 86.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, 0.67f, 0.74f,
      -0.05f, 0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a shoulder launcher, Aim
    {418010,
     {12.81f, 3.95f, 16.34f, -2.9f, 7.9f, 0.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Run
    {418020,
     {5.39f, -3.47f, 2.21f, -12.3f, -77.f, -27.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.61f, 0.73f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Dazzle Shield
    {418050, {-6.9f, 2.84f, -6.22f, 0.f, -24.1f, -33.6f, -1.65f, -3.79f, 3.11f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f, 0.f,    0.f,    0.f,    0.f,    0.f,   0.f}},
    // AD Knight, a shoulder launcher, Shove, wind-up
    {418200, {-5.32f, 0.08f, -2.f, -0.1f, -0.8f, 76.7f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -5.f, 0.f,   2.99f, -3.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Bayonet Thrust, draw back
    {418210, {-20.06f, -2.26f, -23.2f, -4.3f,  0.8f, -11.1f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f,    0.f, -14.f, -7.f, -3.f}},
    // AD Knight, a sprayer, Aim
    {419010,
     {7.97f,  0.46f, 2.89f, 0.3f, 0.1f,  2.7f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.01f, -0.98f, -0.25f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,  0.71f, -1.56f, -2.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a sprayer, Run
    {419020, {2.7f, 1.38f, -1.42f, 0.f, 0.f, 18.f, 0.f, 0.f,    0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f,   0.f,    0.f, 0.f, 0.f,  0.f, -10.8f, 22.f, 2.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Idle / Carry
    {420000, {15.41f, -5.35f, 4.52f,  -29.6f, 26.3f, 63.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f, 0.5f,
              3.71f,  0.39f,  87.f,   -73.f,  -12.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Aim
    {420010, {3.17f, 1.61f,  0.03f,  -1.6f,  -1.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.41f, -0.81f, -0.36f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
              1.45f, 0.f,    87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Shove, wind-up
    {420200,
     {0.8f, 3.28f, 3.09f, -39.9f, -41.1f, 70.1f,  0.9f,   0.78f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,   -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, the Widowmaker, Idle / Carry
    {421000, {11.23f, -2.42f, 2.71f,  -44.8f, 14.f,   72.7f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, 3.06f,
              0.99f,  0.74f,  0.4f,   -0.3f,  -68.7f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Aim
    {421010, {4.9f,   1.71f, 2.61f, -3.f, 0.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, -0.47f, -0.88f, -0.5f, 0.85f,
              -0.16f, 0.f,   0.f,   0.f,  1.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, the Widowmaker, Run
    {421020, {-1.45f, -2.54f, 0.42f, 5.f, -16.f, -6.8f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f, 1.54f, 0.f,   0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Shove, wind-up
    {421200, {-5.f, 0.f, -3.f, 0.f, 0.f, 80.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pole weapon, Idle / Carry
    {422000,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.36f, -0.45f, 0.07f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Aim
    {17010, {5.88f, 6.6f,  6.39f,  -1.8f,  1.8f,   -1.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.43f, 0.94f, -0.06f, 0.f, 0.f, 0.f, -0.35f,
             -2.5f, 1.9f,  23.2f,  -3.2f,  41.7f,  1.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Dazzle Shield
    {17050, {0.87f, 0.48f, -0.1f, 10.1f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a shoulder launcher, Aim
    {18010, {3.48f, 4.79f, 10.34f, -29.3f, 1.6f,  -1.f,  0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Dazzle Shield
    {18050, {0.81f, -2.53f, -0.94f, 14.5f, -1.9f, -5.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,   0.f,   0.f,  0.48f,  0.f,    0.f,  0.f}},
    // grunt, the laser cannon, Aim
    {20010, {-4.42f, 3.5f,  -4.46f, -1.4f,  -0.9f,  -1.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,    0.01f, -0.98f, -0.25f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
             1.45f,  0.f,   87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Ready
    {22010, {1.77f, -3.41f, -0.31f, 0.7f, 2.8f, 7.6f, 1.08f, -2.28f, -1.41f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Run
    {22020, {3.f, 0.44f, 4.04f, -0.8f, -8.2f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Overhead, wind-up
    {22140, {-4.78f, 2.37f, 3.11f, -14.5f, 3.f, 0.9f, 0.14f, -1.69f, 0.2f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f, 0.f,  0.f,   0.f,    0.f,  0.f}},
    // grunt, a pole weapon, Overhead, blow
    {22141, {11.68f, 5.43f, 3.67f, -28.3f, -6.2f, -17.f, 0.f, 0.39f, -1.35f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 1.536f, 1.f, 0.f}},
    // grunt, a pole weapon, Overhead, follow-through
    {22142, {6.51f, 3.27f, 2.77f, -28.8f, -14.7f, -8.8f, 2.6f, -1.59f, -1.73f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,    0.f,    0.f,   0.f,  0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Shove, wind-up
    {22200, {3.31f, 7.95f, 7.07f, 62.7f, 18.4f, 80.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, push
    {22201, {16.99f, 3.14f, 8.34f, 24.2f, 24.9f, 77.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, recover
    {22202, {5.71f, 4.42f, 7.22f, 41.7f, 31.6f, 74.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Idle
    {100000, {6.47f, 3.7f,   1.68f, 0.f,    0.f, 0.f, 3.59f, -7.08f, 0.05f, 0.f, 0.f,
              0.f,   -0.76f, -0.4f, -0.68f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Guard
    {100010, {7.76f, 3.09f,  5.26f, 0.f,    0.f, 0.f, 5.81f, -3.61f, 3.82f, 0.f, 0.f,
              0.f,   -0.14f, 0.2f,  -0.12f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Run
    {100020, {5.19f, 4.68f,  16.03f, 0.f,    0.f, 0.f, 7.63f, -1.27f, 18.25f, 0.f, 0.f,
              0.f,   -0.53f, -0.58f, -0.62f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, fists, Dazzle Shield
    {100050,
     {1.7f,  3.06f, -3.29f, 5.f, 3.4f, 67.5f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f, 0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Run
    {101020, {-0.16f, 5.82f, 2.53f, -19.f, 3.7f, 22.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,   0.f,   -1.f, -1.45f, -0.55f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Idle / Carry
    {102000, {8.25f, 5.65f,  3.09f,  -2.3f,  -51.2f, -5.7f, 7.74f, -6.68f, -3.42f, 0.f, 0.f,
              0.f,   -0.35f, -0.69f, -0.63f, 0.11f,  0.14f, 0.04f, 0.f,    0.f,    0.f}},
    // enforcer, a one-handed melee weapon, Ready
    {102010, {8.93f, 2.6f,   9.97f, -6.1f,  14.9f, 19.2f, 2.57f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.79f, 0.01f, -0.61f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Dazzle Shield
    {102050, {4.61f, 2.26f, -3.35f, 28.2f, 13.6f,  13.5f,  6.02f, -7.32f, -0.36f, 15.1f, -51.7f,
              5.1f,  0.f,   0.f,    0.f,   -0.39f, -0.48f, 0.19f, 0.f,    0.f,    0.f,   0.f,
              0.5f,  0.f,   0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f}},
    // enforcer, two melee weapons, Idle / Carry
    {105000, {5.23f, 2.34f, 0.58f, -10.6f, -13.4f, 0.6f,  6.13f,  -0.6f, -0.03f, 4.3f, -9.1f,
              -3.4f, -0.3f, 0.35f, -0.12f, -0.63f, 0.67f, -0.38f, 0.f,   0.f,    0.f}},
    // enforcer, two melee weapons, Ready
    {105010, {4.96f,  0.75f, 5.26f, 6.4f,   26.3f, 34.5f, 3.76f, 0.71f, 3.16f, -8.8f, 18.1f,
              -34.6f, -0.5f, 0.48f, -0.45f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Dazzle Shield
    {105050, {0.f,   0.f, 0.f, 0.f, 0.f, 0.f,  5.24f, -9.05f, 1.44f, 118.5f, 25.6f, -64.5f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.08f, 0.f, 0.f, 0.f, 0.f, 0.5f, 0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two guns, Idle / Carry
    {106000, {6.78f,  6.13f,  -3.82f, 0.3f,   21.6f,  16.4f, 7.3f,  -5.19f, -2.37f, -15.5f, 18.5f,
              -22.3f, -0.75f, 0.09f,  -0.41f, -0.74f, 0.67f, -0.4f, 0.f,    0.f,    0.f}},
    // enforcer, two guns, Aim
    {106010, {8.58f, 3.33f,  3.89f, -0.1f, 1.2f,  -0.9f, 7.79f,  -0.46f, 3.46f, 0.f, 1.1f,
              -0.5f, -0.24f, 0.41f, -0.8f, 0.01f, 0.84f, -0.55f, 0.f,    0.f,   0.f}},
    // enforcer, two guns, Run
    {106020, {0.41f,  2.91f,  -1.31f, -14.2f, 3.6f,  28.3f, 1.34f, -2.7f, -1.71f, 0.f, 0.f,
              -27.5f, -1.12f, -0.44f, -0.42f, 0.18f, 0.52f, 0.01f, 0.f,   0.f,    0.f}},
    // enforcer, two guns, Dazzle Shield
    {106050, {0.f,    0.f, 0.f, 0.f, 0.f,    0.f,   5.43f, -7.77f, 3.05f, 103.4f, 27.2f,
              -55.9f, 0.f, 0.f, 0.f, -0.06f, 0.04f, 0.25f, 0.f,    0.f,   0.f}},
    // enforcer, a pistol, Idle / Carry
    {117000, {5.49f,  3.17f, -4.49f, 0.f,    0.f,    0.f,   2.06f,  -1.69f, -4.34f, 0.f, 0.f,
              -37.4f, -0.8f, -0.55f, -0.19f, -0.64f, 0.75f, -0.14f, 0.f,    0.f,    0.f}},
    // enforcer, a pistol, Aim
    {117010, {9.37f, 5.59f, 6.45f, 3.f,    2.1f,   -1.7f, -2.2f,  0.7f, -2.92f, 0.f, 6.6f,
              0.f,   0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,  0.f,    0.f}},
    // enforcer, a pistol, Run
    {117020, {-0.25f, 4.12f, -1.55f, -0.3f, 13.f,  2.6f,  0.f, -1.53f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,    0.f,   2.21f, 3.78f, 0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Idle / Carry
    {118000, {5.08f, 4.17f,  -0.69f, -15.1f, -17.2f, 30.2f, 2.f,    -6.36f, -5.19f, 0.f, 0.f,
              0.f,   -1.02f, -0.36f, -1.05f, 0.15f,  0.89f, -0.42f, 0.f,    0.f,    0.f, 10.74f,
              1.67f, 0.28f,  -44.3f, 0.f,    0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Aim
    {118010, {10.34f, 9.18f, 14.3f, 2.9f,   4.4f,  -2.8f, 26.86f, -18.57f, 12.05f, 0.f, 0.f,
              0.f,    0.45f, -0.7f, -0.55f, 0.68f, 0.67f, -0.3f,  0.f,     0.f,    0.f, 7.38f,
              0.f,    4.9f,  0.f,   0.f,    0.f,   1.f,   0.f,    0.f,     0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Run
    {118020, {0.66f, 0.f, 0.f, 0.f, 0.f, 0.f, 2.36f, -0.49f, -1.83f, 0.f, 0.f, 0.f, -0.03f, 0.f, -0.03f, -0.2f, 0.11f,
              0.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f, 1.f, 0.f, 0.f,    0.f, 0.f,    0.f}},
    // enforcer, a shoulder launcher, Dazzle Shield
    {118050,
     {-2.8f, 2.66f, -5.58f, 5.2f, 2.9f, 56.6f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f,  0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, wind-up
    {118200, {-10.4f, 0.06f,  -3.52f, 0.f,    0.f,    80.f,   -21.35f, 12.33f, 2.38f, 0.f, 0.f,
              10.8f,  -0.41f, 0.11f,  -0.35f, -0.19f, -0.13f, -0.38f,  0.f,    -5.f,  0.f, -13.06f,
              -9.04f, -3.59f, 0.f,    0.f,    0.f,    2.f,    0.f,     0.f,    0.f,   0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, push
    {118201,
     {10.f, 0.f, -1.1f, 0.f, 0.f,     85.f,    -3.27f, 8.67f, 0.82f,  0.f, 0.f, 0.f, 0.f, 0.58f, -0.89f, 0.f, 0.f,
      0.f,  0.f, 12.f,  0.f, -21.42f, -13.82f, -4.76f, 0.f,   125.2f, 0.f, 2.f, 0.f, 0.f, 0.f,   0.f,    0.f}},
    // enforcer, a shoulder launcher, Shove, recover
    {118202, {-3.64f,  6.44f, -3.84f, -2.1f, 1.5f,  70.f,   -12.19f, 10.15f, -0.44f, -1.3f, 0.f,
              0.f,     0.f,   0.f,    0.f,   0.03f, -0.05f, -0.04f,  0.f,    5.f,    0.f,   0.f,
              -11.55f, 0.f,   0.f,    0.f,   0.f,   2.f,    0.f,     0.f,    0.f,    0.f,   0.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, draw back
    {118210, {-9.01f, -0.08f, -11.99f, 0.f,    -8.f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, extension
    {118211, {22.36f, 0.54f, -20.84f, 1.1f, -14.2f, -20.5f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f,  0.f,    0.f,    0.f, 15.3f, 18.3f, 4.9f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, follow-through
    {118212, {28.33f, 0.64f, -14.93f, 0.f, -7.3f, 0.f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,   0.f, 0.f, 13.9f, 23.8f, 5.7f}},
    // enforcer, a sprayer, Aim
    {119010, {14.39f, 6.06f, 6.85f, 3.1f,   2.3f,   -1.8f, 3.56f,  -2.37f, -2.49f, 0.f, 19.9f,
              0.f,    0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,    0.f,    0.f}},
    // enforcer, a sprayer, Run
    {119020,
     {6.76f, 2.65f, -0.45f, 0.f, 0.f,    0.f,    0.f,  0.f,    0.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, 0.1f,
      0.44f, 0.f,   0.f,    0.f, 25.87f, -1.55f, -4.f, -20.4f, 65.f, -30.8f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Aim
    {120010,
     {-1.61f, 6.61f, -4.18f, 3.5f, -0.4f,  -2.5f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.45f, -0.7f, -0.55f, -0.83f, 0.1f,
      -0.55f, 0.f,   0.f,    0.f,  -7.29f, -5.96f, -1.16f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // enforcer, a pole weapon, Idle / Carry
    {122000,
     {1.21f, 0.f, 0.f, 0.f, 0.f, 3.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pole weapon, Ready
    {122010, {-0.61f, -0.31f, -2.62f, 0.f, 0.f, 0.f, 3.42f, -4.88f, -2.58f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, wind-up
    {122140, {6.86f, -6.29f, 1.51f, -25.5f, 14.3f, 26.9f, 0.09f, -2.59f, -1.85f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f,    0.f,   0.f,   0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, blow
    {122141, {22.39f, 1.28f, 6.16f, -16.6f, -25.f, 4.3f, 0.f, 0.f, 0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,   0.f,  0.f, 0.f, 20.7f, 0.f}},
    // enforcer, a pole weapon, Overhead, follow-through
    {122142, {22.42f, 0.49f, 9.54f,  -7.8f, -19.9f, -0.5f, 0.f, 0.f,  0.f,   0.f, 0.f,
              0.f,    0.f,   -0.02f, 0.f,   0.f,    0.f,   0.f, 1.4f, 14.2f, 3.5f}},
    // knight, fists, Dazzle Shield
    {200050,
     {5.2f,  5.5f, -1.3f, 11.2f, -28.2f, 83.5f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,  0.f,   0.f,   0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Idle / Carry
    {201000, {10.12f, 2.43f,  7.36f, -23.8f, -9.f,   49.4f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.99f, 0.56f, -1.07f, -0.41f, 0.54f, -0.74f, 0.f, 0.f, 0.f, -0.86f,
              -1.82f, -1.06f, 0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Aim
    {201010,
     {11.85f, 7.46f, 12.16f, 15.9f, 3.6f,   -2.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, -0.48f, 0.78f, -0.39f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   -3.87f, -2.03f, -1.3f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a rifle, Run
    {201020, {-0.58f, 1.89f, 3.45f, 5.3f, -10.1f, -17.2f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,  -0.9f,  0.f,    -0.58f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Dazzle Shield
    {201050,
     {-6.54f, 0.56f, -6.89f, 28.4f, 13.9f, -17.7f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,   0.f,   0.16f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, wind-up
    {201200, {-4.39f, -4.82f, -4.37f, -16.9f,  -26.2f, 83.8f, 11.91f, -6.18f, 13.91f, 0.f, 4.7f,
              0.f,    0.78f,  -1.62f, -0.04f,  0.f,    0.f,   0.f,    0.f,    -5.f,   0.f, 1.09f,
              -0.38f, 0.6f,   -12.4f, -159.2f, -9.4f,  0.f,   0.f,    0.f,    0.01f,  1.f, 0.f}},
    // knight, a rifle, Shove, push
    {201201, {4.04f, -2.91f, -4.56f, -40.f, -88.9f, 64.8f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    12.f,   0.f,   1.26f,  1.27f, 0.03f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, recover
    {201202, {-6.23f, -1.77f, -5.6f, -20.1f, -15.f, 67.3f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,    0.f,    5.f,   0.f,    1.28f, 0.f,   -4.01f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 2.99f, 1.f, 0.f}},
    // knight, a rifle, Bayonet Thrust, draw back
    {201210, {-8.44f, -5.64f, -8.36f, 4.9f,   10.5f, 20.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f, -0.14f, 0.f,   0.f,   0.f, -14.f, -7.f, -3.f}},
    // knight, a rifle, Bayonet Thrust, extension
    {201211, {6.59f, -5.77f, -2.64f, 5.3f, -26.3f, -18.3f, 0.f,    0.f,   0.f,   0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  -0.09f, -0.21f, -0.62f, 16.2f, 26.7f, 7.4f}},
    // knight, a rifle, Bayonet Thrust, follow-through
    {201212, {8.6f, -6.25f, -1.61f, -0.6f, -35.2f, -20.6f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,  0.f,    0.f,    0.f,   0.f,    0.f,    0.f, 15.3f, 35.f, 8.8f}},
    // knight, a one-handed melee weapon, Dazzle Shield
    {202050,
     {6.49f, -0.57f, -0.92f, -3.8f, 0.5f, 14.4f, -0.96f, -6.03f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,    0.f,    0.f,   0.f,  0.15f, 0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Backhand, blow
    {202171, {1.73f, -9.4f, -7.62f, 8.4f,   30.5f, 25.4f, 1.35f, 4.08f, -2.93f, 0.f, 0.f,
              0.f,   0.26f, -1.03f, -0.25f, 0.f,   0.f,   0.f,   0.f,   0.f,    0.f}},
    // knight, a one-handed melee weapon, Backhand, follow-through
    {202172, {4.79f, -10.16f, -22.66f, 12.1f,  32.6f, 78.9f, 0.f, -4.74f, 3.19f, 0.f, 0.f,
              0.f,   -0.66f,  -0.42f,  -0.72f, 0.f,   0.f,   0.f, 0.f,    0.f,   0.f}},
    // knight, two melee weapons, Idle / Carry
    {205000, {3.27f, 2.85f, -3.19f, -27.8f, -25.1f, 4.1f, 2.09f, 3.21f, -0.84f, 28.1f, -25.1f,
              9.3f,  0.f,   0.f,    0.f,    0.f,    0.f,  0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Ready
    {205010, {8.56f, -0.91f, 7.61f,  25.4f,  6.5f, 13.6f, 6.47f, 4.9f, 8.38f, -29.4f, -5.f,
              -3.5f, -0.28f, -0.55f, -0.79f, 0.f,  0.f,   0.f,   0.f,  0.f,   0.f}},
    // knight, two melee weapons, Run
    {205020, {10.56f, 1.06f, 9.92f, -6.8f, -47.4f, -2.2f, 8.47f, -3.23f, 10.69f, 18.8f, -46.6f,
              7.1f,   0.f,   0.f,   0.f,   -0.55f, 0.78f, -0.3f, 0.f,    0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, wind-up
    {205190, {5.75f, 9.73f, 11.66f, -41.6f, 68.f, -82.5f, 1.91f, -8.2f, 11.83f, 31.7f, 59.5f,
              52.4f, 1.19f, 0.33f,  -0.18f, 0.f,  0.f,    0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, blow
    {205191, {-5.74f, -0.72f, -16.44f, -112.7f, -34.6f, -27.9f, -1.6f, -2.56f, -17.11f, 100.2f, -27.8f,
              23.5f,  0.17f,  -0.77f,  0.61f,   0.f,    0.f,    0.f,   0.f,    0.f,     0.f}},
    // knight, two melee weapons, Dual Strike, follow-through
    {205192, {-3.66f, -10.88f, -22.1f, -15.1f, 41.3f,  -68.2f, -4.63f, 10.67f, -22.49f, 27.7f, 49.7f,
              53.2f,  -0.26f,  -0.92f, -0.31f, -0.54f, 0.32f,  -0.78f, 0.f,    0.f,     0.f}},
    // knight, two guns, Idle / Carry
    {206000, {4.19f,  8.74f,  -4.22f, 5.4f,  3.9f,   13.8f, 5.16f, -4.43f, -4.41f, -7.1f, 20.5f,
              -13.6f, -0.78f, -0.55f, -0.3f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // knight, two guns, Run
    {206020, {0.11f, 0.11f,  4.83f, 0.3f,   0.f, 0.f, -4.28f, -2.07f, 2.12f, 0.f, 0.f,
              0.f,   -0.05f, 0.49f, -0.31f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // knight, two guns, Dazzle Shield
    {206050, {-1.27f, 1.68f, 0.55f, 0.f, 0.f,  26.1f,  1.66f,  -5.89f, 3.75f, 75.3f, 42.8f,
              -89.9f, 0.f,   0.f,   0.f, 0.3f, -0.11f, -0.26f, 0.f,    0.f,   0.f}},
    // knight, a pistol, Run
    {217020,
     {-0.04f, 0.53f, 1.37f, -5.1f, -5.3f, -1.8f,  -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
      0.32f,  0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Dazzle Shield
    {217050, {-5.73f, -4.85f, -2.15f, -24.9f, 41.2f, 34.2f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f,
              0.f,    0.01f,  0.61f,  0.01f,  -0.3f, -0.03f, 0.53f,  0.f,   0.f,    0.f, 0.f,
              0.16f,  0.f,    0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f}},
    // knight, a pistol, Shove, wind-up
    {217200,
     {-0.63f, -0.04f, -1.5f, 0.f, 15.5f, 0.f, 10.82f, -6.3f, 14.46f, -70.f, 27.1f, -96.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,    8.f,    -3.f,  0.f, 0.f,   0.f, 0.f,    0.f,   0.f,    0.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Bayonet Thrust, draw back
    {217210, {-11.12f, -2.55f, -10.03f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // knight, a shoulder launcher, Idle / Carry
    {218000,
     {10.8f,  3.82f, 9.14f, -36.f, 22.f,  58.8f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.52f, -0.8f, -0.53f, 0.02f, 0.59f,
      -0.87f, 0.f,   0.f,   0.f,   0.57f, -2.15f, -2.07f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Aim
    {218010,
     {5.83f,  5.94f, 12.1f, -2.8f, 3.1f,   -1.9f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,   -0.14f, -1.21f, -3.77f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Run
    {218020,
     {1.09f, -1.77f, 0.35f, -3.4f, -39.8f, -17.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.7f, 1.24f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,   0.f,    0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Dazzle Shield
    {218050,
     {-5.71f, 2.01f, -5.42f, -8.f, -26.5f, 3.9f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,  0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Idle / Carry
    {219000,
     {11.03f, 8.96f, 9.77f, -33.f, 19.8f,  59.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, -0.34f, 0.8f,
      -0.82f, 0.f,   0.f,   0.f,   -0.72f, -4.1f, -2.33f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // knight, the laser cannon, Shove, wind-up
    {220200,
     {0.4f, -3.24f, 3.28f, -35.7f, -42.8f, 74.2f,  0.9f,   0.87f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,    -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, the laser cannon, Shove, push
    {220201,
     {12.89f, -3.53f, 10.53f, -56.5f, -61.5f, 70.9f, 0.f,    0.f, 0.f,  0.f, 0.f, 0.f, 0.12f, 0.49f, -0.62f, 0.f, 0.f,
      0.f,    0.f,    12.f,   0.f,    -0.16f, 0.33f, -0.52f, 0.f, 0.5f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, the Widowmaker, Idle / Carry
    {221000, {11.1f, 0.04f,  6.24f,  -40.4f, 15.2f,  56.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, -0.29f,
              -0.4f, -0.46f, 0.5f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Run
    {221020, {-1.45f, -2.84f, 0.42f, -1.3f, -7.6f, -5.f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f,   1.54f, 0.f,  0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Shove, wind-up
    {221200, {-5.f, 0.f, -3.f, 0.f, 0.f,   80.f,  0.f,    0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 1.05f, -2.7f, -1.21f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pole weapon, Ready
    {222010, {1.77f, -3.61f, -0.31f, 0.7f, 2.8f, 7.6f, 1.31f, -2.12f, -1.63f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // knight, a pole weapon, Overhead, wind-up
    {222140, {-5.16f, -1.04f, 4.18f, 21.3f, 14.2f, 40.4f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    0.06f,  1.94f, -0.2f, 0.f,   0.f,   0.f, -30.3f, 0.f, 0.f}},
    // knight, a pole weapon, Overhead, blow
    {222141, {10.05f, 5.81f, 5.57f, -33.6f, 9.3f, -38.3f, -7.86f, -0.81f, 2.54f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,  0.f,    0.f,    26.6f,  0.f,   0.f}},
    // death knight, fists, Dazzle Shield
    {300050,
     {10.1f, 8.31f, -3.95f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.18f, -0.1f, 0.07f, 1.06f, 0.f,
      0.55f, 0.f,   0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // death knight, a rifle, Dazzle Shield
    {301050,
     {-1.58f, 7.47f, -8.04f, 26.f, -52.9f, -78.1f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,    0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Bayonet Thrust, draw back
    {301210, {-5.69f, -5.89f, -10.78f, 2.7f,   -4.8f, 5.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,   0.f,  0.f, -14.f, -7.f, -3.f}},
    // death knight, a rifle, Bayonet Thrust, extension
    {301211, {14.92f, -13.f, -13.79f, 2.f, -20.2f, -8.5f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,    0.f,   0.f, 15.f, 15.f, 4.f}},
    // death knight, a rifle, Bayonet Thrust, follow-through
    {301212, {15.45f, -14.52f, -9.83f, -2.4f, -19.6f, -13.6f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,     0.f,    0.f,   0.f,    0.f,    0.f, 13.f, 13.f, 3.f}},
    // death knight, a one-handed melee weapon, Dazzle Shield
    {302050, {20.13f, 10.73f, -29.04f, 14.3f, -6.8f, 65.1f, 4.69f, -7.f, 2.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.55f,  0.f,    0.f,     0.f,   0.f,   0.5f,  0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, two guns, Dazzle Shield
    {306050,
     {0.3f,  2.02f, -2.36f, 0.f, 0.f, 0.f,  5.82f, -10.37f, 2.96f, 94.1f, 33.9f, -61.f, 0.f, 0.f, 0.f, -0.03f, -0.02f,
      0.93f, 0.f,   0.f,    0.f, 0.f, 0.5f, 0.f,   0.f,     0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // death knight, a pistol, Dazzle Shield
    {317050,
     {10.03f, -0.08f, -7.98f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,    0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Dazzle Shield
    {318050,
     {-8.52f, 5.82f, -33.17f, 8.2f, -14.1f, -37.3f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,     0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Idle / Carry
    {319000, {18.79f, -0.9f,  1.36f,  -16.4f, 26.7f, 68.1f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Run
    {319020, {2.42f, 5.85f, 5.87f, 13.7f, 12.6f, 19.4f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   2.4f,  0.08f, -0.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Idle / Carry
    {401000,
     {14.18f, 3.56f, 10.26f, -53.3f, 18.f, 86.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.18f, -0.66f, -0.62f, -0.41f, 0.54f,
      -0.74f, 0.f,   0.f,    0.f,    0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a rifle, Aim
    {401010, {14.55f, 6.55f,  12.75f, -7.f,   3.3f,   -1.6f, 1.98f,  -1.3f, 1.23f, 0.f, 0.f,
              0.f,    -0.08f, -0.44f, -0.67f, -0.59f, 0.66f, -0.63f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,    0.f,    0.f,    0.f,    1.f,   0.f,    0.f,   0.f,   0.f, 0.f}},
    // AD Knight, a rifle, Run
    {401020, {1.66f, 1.99f, -0.45f, 3.7f, -8.9f, 2.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f,  -0.9f, 0.f,  -0.58f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Dazzle Shield
    {401050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -2.95f, 2.18f, 4.58f, 0.f, 0.f, 0.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Shove, wind-up
    {401200,
     {-3.26f, -1.2f, -3.67f, -17.4f, -21.7f, 72.7f, 0.f, 0.f,  0.f,  0.f, 0.f, 0.f, 0.89f, -1.67f, 0.2f, 0.f, 0.f,
      0.f,    0.f,   -5.f,   0.f,    0.f,    0.f,   0.f, 0.5f, 1.2f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,  0.f}},
    // AD Knight, a one-handed melee weapon, Idle / Carry
    {402000, {8.48f, 4.07f, 2.06f, -46.6f, -68.7f, 6.2f,  4.16f,  -2.48f, -0.17f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,    -0.96f, 0.12f, -0.27f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Ready
    {402010, {8.68f, 2.81f, 10.8f, 16.2f, 0.f,    0.f,   3.45f,  -2.23f, -1.45f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   -0.73f, 0.28f, -0.62f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Run
    {402020, {3.48f, 1.66f,  7.25f,  31.8f,  0.f, 0.f, -2.7f, 2.35f, 0.77f, 0.f, 0.f,
              0.f,   -0.62f, -0.43f, -0.31f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // AD Knight, a one-handed melee weapon, Dazzle Shield
    {402050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.32f, -3.f, 1.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, two guns, Idle / Carry
    {406000, {4.26f,  5.71f,  -4.07f, 5.4f,   3.9f,   13.8f, 4.47f, -4.99f, -3.47f, -7.1f, 20.5f,
              -13.6f, -0.45f, -0.75f, -0.22f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, two guns, Aim
    {406010, {2.05f, 5.42f, 5.62f,  0.7f,   1.6f,   -1.5f, 4.5f,   -3.06f, 6.63f, 14.6f, 1.5f,
              0.2f,  0.08f, -0.29f, -0.58f, -0.07f, 0.43f, -0.87f, 0.f,    0.f,   0.f}},
    // AD Knight, two guns, Dazzle Shield
    {406050, {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -3.46f, -1.82f, 0.72f, 30.4f, 0.f,
              0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // AD Knight, every weapon (the shared Pickup), Pickup
    {407030, {3.51f, 2.86f, 3.47f,  -54.5f, 48.8f, 68.5f, 7.83f,  -7.42f, -5.44f, 0.f,  0.f,
              -0.3f, 0.83f, -0.26f, 0.49f,  -0.8f, 0.35f, -0.48f, 25.5f,  23.7f,  24.3f}},
    // AD Knight, every weapon (the shared Pickup), Cast
    {407040,
     {9.43f, 2.63f, -1.22f, -41.f, 20.7f, 25.6f, 16.2f, -13.1f, 12.79f, -163.7f, 74.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,   0.f,   0.f,    0.f,   0.f,   0.f,   0.f,   0.f,    0.f,    0.f,     2.f,   0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Idle / Carry
    {417000, {2.97f, 6.89f,  -3.06f, 0.f,    14.6f,  0.f,   2.47f,  -1.99f, -2.84f, 0.f, 0.f,
              0.f,   -0.25f, -0.92f, -0.31f, -0.24f, 0.95f, -0.19f, 0.f,    0.f,    0.f, 0.f,
              0.f,   0.f,    0.f,    5.3f,   0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // AD Knight, a pistol, Aim
    {417010,
     {3.21f,  7.56f, 7.81f, -2.1f, 5.3f,  -1.8f,  0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.21f, -0.55f, -0.77f, 0.4f, 0.71f,
      -0.58f, 0.f,   0.f,   0.f,   0.54f, -1.26f, 1.18f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a pistol, Run
    {417020, {5.75f, 4.09f, 5.73f, 29.1f, 0.f,   0.f,    -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
              0.32f, 0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Dazzle Shield
    {417050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -1.89f, -2.71f, 2.31f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Idle / Carry
    {418000,
     {13.82f, 5.39f, 7.91f, -41.1f, 35.4f, 86.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, 0.67f, 0.74f,
      -0.05f, 0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a shoulder launcher, Aim
    {418010,
     {12.81f, 3.95f, 16.34f, -2.9f, 7.9f, 0.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Run
    {418020,
     {5.39f, -3.47f, 2.21f, -12.3f, -77.f, -27.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.61f, 0.73f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Dazzle Shield
    {418050, {-6.9f, 2.84f, -6.22f, 0.f, -24.1f, -33.6f, -1.65f, -3.79f, 3.11f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f, 0.f,    0.f,    0.f,    0.f,    0.f,   0.f}},
    // AD Knight, a shoulder launcher, Shove, wind-up
    {418200, {-5.32f, 0.08f, -2.f, -0.1f, -0.8f, 76.7f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -5.f, 0.f,   2.99f, -3.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Bayonet Thrust, draw back
    {418210, {-20.06f, -2.26f, -23.2f, -4.3f,  0.8f, -11.1f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f,    0.f, -14.f, -7.f, -3.f}},
    // AD Knight, a sprayer, Aim
    {419010,
     {7.97f,  0.46f, 2.89f, 0.3f, 0.1f,  2.7f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.01f, -0.98f, -0.25f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,  0.71f, -1.56f, -2.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a sprayer, Run
    {419020, {2.7f, 1.38f, -1.42f, 0.f, 0.f, 18.f, 0.f, 0.f,    0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f,   0.f,    0.f, 0.f, 0.f,  0.f, -10.8f, 22.f, 2.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Idle / Carry
    {420000, {15.41f, -5.35f, 4.52f,  -29.6f, 26.3f, 63.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f, 0.5f,
              3.71f,  0.39f,  87.f,   -73.f,  -12.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Aim
    {420010, {3.17f, 1.61f,  0.03f,  -1.6f,  -1.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.41f, -0.81f, -0.36f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
              1.45f, 0.f,    87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Shove, wind-up
    {420200,
     {0.8f, 3.28f, 3.09f, -39.9f, -41.1f, 70.1f,  0.9f,   0.78f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,   -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, the Widowmaker, Idle / Carry
    {421000, {11.23f, -2.42f, 2.71f,  -44.8f, 14.f,   72.7f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, 3.06f,
              0.99f,  0.74f,  0.4f,   -0.3f,  -68.7f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Aim
    {421010, {4.9f,   1.71f, 2.61f, -3.f, 0.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, -0.47f, -0.88f, -0.5f, 0.85f,
              -0.16f, 0.f,   0.f,   0.f,  1.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, the Widowmaker, Run
    {421020, {-1.45f, -2.54f, 0.42f, 5.f, -16.f, -6.8f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f, 1.54f, 0.f,   0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Shove, wind-up
    {421200, {-5.f, 0.f, -3.f, 0.f, 0.f, 80.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pole weapon, Idle / Carry
    {422000,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.36f, -0.45f, 0.07f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Aim
    {17010, {5.88f, 6.6f,  6.39f,  -1.8f,  1.8f,   -1.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.43f, 0.94f, -0.06f, 0.f, 0.f, 0.f, -0.35f,
             -2.5f, 1.9f,  23.2f,  -3.2f,  41.7f,  1.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Dazzle Shield
    {17050, {0.87f, 0.48f, -0.1f, 10.1f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a shoulder launcher, Aim
    {18010, {3.48f, 4.79f, 10.34f, -29.3f, 1.6f,  -1.f,  0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Dazzle Shield
    {18050, {0.81f, -2.53f, -0.94f, 14.5f, -1.9f, -5.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,   0.f,   0.f,  0.48f,  0.f,    0.f,  0.f}},
    // grunt, the laser cannon, Aim
    {20010, {-4.42f, 3.5f,  -4.46f, -1.4f,  -0.9f,  -1.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,    0.01f, -0.98f, -0.25f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
             1.45f,  0.f,   87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Ready
    {22010, {1.77f, -3.41f, -0.31f, 0.7f, 2.8f, 7.6f, 1.08f, -2.28f, -1.41f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Run
    {22020, {3.f, 0.44f, 4.04f, -0.8f, -8.2f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Overhead, wind-up
    {22140, {-4.78f, 2.37f, 3.11f, -14.5f, 3.f, 0.9f, 0.14f, -1.69f, 0.2f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f, 0.f,  0.f,   0.f,    0.f,  0.f}},
    // grunt, a pole weapon, Overhead, blow
    {22141, {11.68f, 5.43f, 3.67f, -28.3f, -6.2f, -17.f, 0.f, 0.39f, -1.35f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 1.536f, 1.f, 0.f}},
    // grunt, a pole weapon, Overhead, follow-through
    {22142, {6.51f, 3.27f, 2.77f, -28.8f, -14.7f, -8.8f, 2.6f, -1.59f, -1.73f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,    0.f,    0.f,   0.f,  0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Shove, wind-up
    {22200, {3.31f, 7.95f, 7.07f, 62.7f, 18.4f, 80.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, push
    {22201, {16.99f, 3.14f, 8.34f, 24.2f, 24.9f, 77.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, recover
    {22202, {5.71f, 4.42f, 7.22f, 41.7f, 31.6f, 74.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Idle
    {100000, {6.47f, 3.7f,   1.68f, 0.f,    0.f, 0.f, 3.59f, -7.08f, 0.05f, 0.f, 0.f,
              0.f,   -0.76f, -0.4f, -0.68f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Guard
    {100010, {7.76f, 3.09f,  5.26f, 0.f,    0.f, 0.f, 5.81f, -3.61f, 3.82f, 0.f, 0.f,
              0.f,   -0.14f, 0.2f,  -0.12f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Run
    {100020, {5.19f, 4.68f,  16.03f, 0.f,    0.f, 0.f, 7.63f, -1.27f, 18.25f, 0.f, 0.f,
              0.f,   -0.53f, -0.58f, -0.62f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, fists, Dazzle Shield
    {100050,
     {1.7f,  3.06f, -3.29f, 5.f, 3.4f, 67.5f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f, 0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Run
    {101020, {-0.16f, 5.82f, 2.53f, -19.f, 3.7f, 22.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,   0.f,   -1.f, -1.45f, -0.55f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Idle / Carry
    {102000, {8.25f, 5.65f,  3.09f,  -2.3f,  -51.2f, -5.7f, 7.74f, -6.68f, -3.42f, 0.f, 0.f,
              0.f,   -0.35f, -0.69f, -0.63f, 0.11f,  0.14f, 0.04f, 0.f,    0.f,    0.f}},
    // enforcer, a one-handed melee weapon, Ready
    {102010, {8.93f, 2.6f,   9.97f, -6.1f,  14.9f, 19.2f, 2.57f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.79f, 0.01f, -0.61f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Dazzle Shield
    {102050, {4.61f, 2.26f, -3.35f, 28.2f, 13.6f,  13.5f,  6.02f, -7.32f, -0.36f, 15.1f, -51.7f,
              5.1f,  0.f,   0.f,    0.f,   -0.39f, -0.48f, 0.19f, 0.f,    0.f,    0.f,   0.f,
              0.5f,  0.f,   0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f}},
    // enforcer, two melee weapons, Idle / Carry
    {105000, {5.23f, 2.34f, 0.58f, -10.6f, -13.4f, 0.6f,  6.13f,  -0.6f, -0.03f, 4.3f, -9.1f,
              -3.4f, -0.3f, 0.35f, -0.12f, -0.63f, 0.67f, -0.38f, 0.f,   0.f,    0.f}},
    // enforcer, two melee weapons, Ready
    {105010, {4.96f,  0.75f, 5.26f, 6.4f,   26.3f, 34.5f, 3.76f, 0.71f, 3.16f, -8.8f, 18.1f,
              -34.6f, -0.5f, 0.48f, -0.45f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Dazzle Shield
    {105050, {0.f,   0.f, 0.f, 0.f, 0.f, 0.f,  5.24f, -9.05f, 1.44f, 118.5f, 25.6f, -64.5f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.08f, 0.f, 0.f, 0.f, 0.f, 0.5f, 0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two guns, Idle / Carry
    {106000, {6.78f,  6.13f,  -3.82f, 0.3f,   21.6f,  16.4f, 7.3f,  -5.19f, -2.37f, -15.5f, 18.5f,
              -22.3f, -0.75f, 0.09f,  -0.41f, -0.74f, 0.67f, -0.4f, 0.f,    0.f,    0.f}},
    // enforcer, two guns, Aim
    {106010, {8.58f, 3.33f,  3.89f, -0.1f, 1.2f,  -0.9f, 7.79f,  -0.46f, 3.46f, 0.f, 1.1f,
              -0.5f, -0.24f, 0.41f, -0.8f, 0.01f, 0.84f, -0.55f, 0.f,    0.f,   0.f}},
    // enforcer, two guns, Run
    {106020, {0.41f,  2.91f,  -1.31f, -14.2f, 3.6f,  28.3f, 1.34f, -2.7f, -1.71f, 0.f, 0.f,
              -27.5f, -1.12f, -0.44f, -0.42f, 0.18f, 0.52f, 0.01f, 0.f,   0.f,    0.f}},
    // enforcer, two guns, Dazzle Shield
    {106050, {0.f,    0.f, 0.f, 0.f, 0.f,    0.f,   5.43f, -7.77f, 3.05f, 103.4f, 27.2f,
              -55.9f, 0.f, 0.f, 0.f, -0.06f, 0.04f, 0.25f, 0.f,    0.f,   0.f}},
    // enforcer, a pistol, Idle / Carry
    {117000, {5.49f,  3.17f, -4.49f, 0.f,    0.f,    0.f,   2.06f,  -1.69f, -4.34f, 0.f, 0.f,
              -37.4f, -0.8f, -0.55f, -0.19f, -0.64f, 0.75f, -0.14f, 0.f,    0.f,    0.f}},
    // enforcer, a pistol, Aim
    {117010, {9.37f, 5.59f, 6.45f, 3.f,    2.1f,   -1.7f, -2.2f,  0.7f, -2.92f, 0.f, 6.6f,
              0.f,   0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,  0.f,    0.f}},
    // enforcer, a pistol, Run
    {117020, {-0.25f, 4.12f, -1.55f, -0.3f, 13.f,  2.6f,  0.f, -1.53f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,    0.f,   2.21f, 3.78f, 0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Idle / Carry
    {118000, {5.08f, 4.17f,  -0.69f, -15.1f, -17.2f, 30.2f, 2.f,    -6.36f, -5.19f, 0.f, 0.f,
              0.f,   -1.02f, -0.36f, -1.05f, 0.15f,  0.89f, -0.42f, 0.f,    0.f,    0.f, 10.74f,
              1.67f, 0.28f,  -44.3f, 0.f,    0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Aim
    {118010, {10.34f, 9.18f, 14.3f, 2.9f,   4.4f,  -2.8f, 26.86f, -18.57f, 12.05f, 0.f, 0.f,
              0.f,    0.45f, -0.7f, -0.55f, 0.68f, 0.67f, -0.3f,  0.f,     0.f,    0.f, 7.38f,
              0.f,    4.9f,  0.f,   0.f,    0.f,   1.f,   0.f,    0.f,     0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Run
    {118020, {0.66f, 0.f, 0.f, 0.f, 0.f, 0.f, 2.36f, -0.49f, -1.83f, 0.f, 0.f, 0.f, -0.03f, 0.f, -0.03f, -0.2f, 0.11f,
              0.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f, 1.f, 0.f, 0.f,    0.f, 0.f,    0.f}},
    // enforcer, a shoulder launcher, Dazzle Shield
    {118050,
     {-2.8f, 2.66f, -5.58f, 5.2f, 2.9f, 56.6f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f,  0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, wind-up
    {118200, {-10.4f, 0.06f,  -3.52f, 0.f,    0.f,    80.f,   -21.35f, 12.33f, 2.38f, 0.f, 0.f,
              10.8f,  -0.41f, 0.11f,  -0.35f, -0.19f, -0.13f, -0.38f,  0.f,    -5.f,  0.f, -13.06f,
              -9.04f, -3.59f, 0.f,    0.f,    0.f,    2.f,    0.f,     0.f,    0.f,   0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, push
    {118201,
     {10.f, 0.f, -1.1f, 0.f, 0.f,     85.f,    -3.27f, 8.67f, 0.82f,  0.f, 0.f, 0.f, 0.f, 0.58f, -0.89f, 0.f, 0.f,
      0.f,  0.f, 12.f,  0.f, -21.42f, -13.82f, -4.76f, 0.f,   125.2f, 0.f, 2.f, 0.f, 0.f, 0.f,   0.f,    0.f}},
    // enforcer, a shoulder launcher, Shove, recover
    {118202, {-3.64f,  6.44f, -3.84f, -2.1f, 1.5f,  70.f,   -12.19f, 10.15f, -0.44f, -1.3f, 0.f,
              0.f,     0.f,   0.f,    0.f,   0.03f, -0.05f, -0.04f,  0.f,    5.f,    0.f,   0.f,
              -11.55f, 0.f,   0.f,    0.f,   0.f,   2.f,    0.f,     0.f,    0.f,    0.f,   0.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, draw back
    {118210, {-9.01f, -0.08f, -11.99f, 0.f,    -8.f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, extension
    {118211, {22.36f, 0.54f, -20.84f, 1.1f, -14.2f, -20.5f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f,  0.f,    0.f,    0.f, 15.3f, 18.3f, 4.9f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, follow-through
    {118212, {28.33f, 0.64f, -14.93f, 0.f, -7.3f, 0.f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,   0.f, 0.f, 13.9f, 23.8f, 5.7f}},
    // enforcer, a sprayer, Aim
    {119010, {14.39f, 6.06f, 6.85f, 3.1f,   2.3f,   -1.8f, 3.56f,  -2.37f, -2.49f, 0.f, 19.9f,
              0.f,    0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,    0.f,    0.f}},
    // enforcer, a sprayer, Run
    {119020,
     {6.76f, 2.65f, -0.45f, 0.f, 0.f,    0.f,    0.f,  0.f,    0.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, 0.1f,
      0.44f, 0.f,   0.f,    0.f, 25.87f, -1.55f, -4.f, -20.4f, 65.f, -30.8f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Aim
    {120010,
     {-1.61f, 6.61f, -4.18f, 3.5f, -0.4f,  -2.5f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.45f, -0.7f, -0.55f, -0.83f, 0.1f,
      -0.55f, 0.f,   0.f,    0.f,  -7.29f, -5.96f, -1.16f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // enforcer, a pole weapon, Idle / Carry
    {122000,
     {1.21f, 0.f, 0.f, 0.f, 0.f, 3.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pole weapon, Ready
    {122010, {-0.61f, -0.31f, -2.62f, 0.f, 0.f, 0.f, 3.42f, -4.88f, -2.58f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, wind-up
    {122140, {6.86f, -6.29f, 1.51f, -25.5f, 14.3f, 26.9f, 0.09f, -2.59f, -1.85f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f,    0.f,   0.f,   0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, blow
    {122141, {22.39f, 1.28f, 6.16f, -16.6f, -25.f, 4.3f, 0.f, 0.f, 0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,   0.f,  0.f, 0.f, 20.7f, 0.f}},
    // enforcer, a pole weapon, Overhead, follow-through
    {122142, {22.42f, 0.49f, 9.54f,  -7.8f, -19.9f, -0.5f, 0.f, 0.f,  0.f,   0.f, 0.f,
              0.f,    0.f,   -0.02f, 0.f,   0.f,    0.f,   0.f, 1.4f, 14.2f, 3.5f}},
    // knight, fists, Dazzle Shield
    {200050,
     {5.2f,  5.5f, -1.3f, 11.2f, -28.2f, 83.5f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,  0.f,   0.f,   0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Idle / Carry
    {201000, {10.12f, 2.43f,  7.36f, -23.8f, -9.f,   49.4f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.99f, 0.56f, -1.07f, -0.41f, 0.54f, -0.74f, 0.f, 0.f, 0.f, -0.86f,
              -1.82f, -1.06f, 0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Aim
    {201010,
     {11.85f, 7.46f, 12.16f, 15.9f, 3.6f,   -2.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, -0.48f, 0.78f, -0.39f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   -3.87f, -2.03f, -1.3f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a rifle, Run
    {201020, {-0.58f, 1.89f, 3.45f, 5.3f, -10.1f, -17.2f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,  -0.9f,  0.f,    -0.58f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Dazzle Shield
    {201050,
     {-6.54f, 0.56f, -6.89f, 28.4f, 13.9f, -17.7f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,   0.f,   0.16f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, wind-up
    {201200, {-4.39f, -4.82f, -4.37f, -16.9f,  -26.2f, 83.8f, 11.91f, -6.18f, 13.91f, 0.f, 4.7f,
              0.f,    0.78f,  -1.62f, -0.04f,  0.f,    0.f,   0.f,    0.f,    -5.f,   0.f, 1.09f,
              -0.38f, 0.6f,   -12.4f, -159.2f, -9.4f,  0.f,   0.f,    0.f,    0.01f,  1.f, 0.f}},
    // knight, a rifle, Shove, push
    {201201, {4.04f, -2.91f, -4.56f, -40.f, -88.9f, 64.8f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    12.f,   0.f,   1.26f,  1.27f, 0.03f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, recover
    {201202, {-6.23f, -1.77f, -5.6f, -20.1f, -15.f, 67.3f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,    0.f,    5.f,   0.f,    1.28f, 0.f,   -4.01f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 2.99f, 1.f, 0.f}},
    // knight, a rifle, Bayonet Thrust, draw back
    {201210, {-8.44f, -5.64f, -8.36f, 4.9f,   10.5f, 20.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f, -0.14f, 0.f,   0.f,   0.f, -14.f, -7.f, -3.f}},
    // knight, a rifle, Bayonet Thrust, extension
    {201211, {6.59f, -5.77f, -2.64f, 5.3f, -26.3f, -18.3f, 0.f,    0.f,   0.f,   0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  -0.09f, -0.21f, -0.62f, 16.2f, 26.7f, 7.4f}},
    // knight, a rifle, Bayonet Thrust, follow-through
    {201212, {8.6f, -6.25f, -1.61f, -0.6f, -35.2f, -20.6f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,  0.f,    0.f,    0.f,   0.f,    0.f,    0.f, 15.3f, 35.f, 8.8f}},
    // knight, a one-handed melee weapon, Dazzle Shield
    {202050,
     {6.49f, -0.57f, -0.92f, -3.8f, 0.5f, 14.4f, -0.96f, -6.03f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,    0.f,    0.f,   0.f,  0.15f, 0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Backhand, blow
    {202171, {1.73f, -9.4f, -7.62f, 8.4f,   30.5f, 25.4f, 1.35f, 4.08f, -2.93f, 0.f, 0.f,
              0.f,   0.26f, -1.03f, -0.25f, 0.f,   0.f,   0.f,   0.f,   0.f,    0.f}},
    // knight, a one-handed melee weapon, Backhand, follow-through
    {202172, {4.79f, -10.16f, -22.66f, 12.1f,  32.6f, 78.9f, 0.f, -4.74f, 3.19f, 0.f, 0.f,
              0.f,   -0.66f,  -0.42f,  -0.72f, 0.f,   0.f,   0.f, 0.f,    0.f,   0.f}},
    // knight, two melee weapons, Idle / Carry
    {205000, {3.27f, 2.85f, -3.19f, -27.8f, -25.1f, 4.1f, 2.09f, 3.21f, -0.84f, 28.1f, -25.1f,
              9.3f,  0.f,   0.f,    0.f,    0.f,    0.f,  0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Ready
    {205010, {8.56f, -0.91f, 7.61f,  25.4f,  6.5f, 13.6f, 6.47f, 4.9f, 8.38f, -29.4f, -5.f,
              -3.5f, -0.28f, -0.55f, -0.79f, 0.f,  0.f,   0.f,   0.f,  0.f,   0.f}},
    // knight, two melee weapons, Run
    {205020, {10.56f, 1.06f, 9.92f, -6.8f, -47.4f, -2.2f, 8.47f, -3.23f, 10.69f, 18.8f, -46.6f,
              7.1f,   0.f,   0.f,   0.f,   -0.55f, 0.78f, -0.3f, 0.f,    0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, wind-up
    {205190, {5.75f, 9.73f, 11.66f, -41.6f, 68.f, -82.5f, 1.91f, -8.2f, 11.83f, 31.7f, 59.5f,
              52.4f, 1.19f, 0.33f,  -0.18f, 0.f,  0.f,    0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, blow
    {205191, {-5.74f, -0.72f, -16.44f, -112.7f, -34.6f, -27.9f, -1.6f, -2.56f, -17.11f, 100.2f, -27.8f,
              23.5f,  0.17f,  -0.77f,  0.61f,   0.f,    0.f,    0.f,   0.f,    0.f,     0.f}},
    // knight, two melee weapons, Dual Strike, follow-through
    {205192, {-3.66f, -10.88f, -22.1f, -15.1f, 41.3f,  -68.2f, -4.63f, 10.67f, -22.49f, 27.7f, 49.7f,
              53.2f,  -0.26f,  -0.92f, -0.31f, -0.54f, 0.32f,  -0.78f, 0.f,    0.f,     0.f}},
    // knight, two guns, Idle / Carry
    {206000, {4.19f,  8.74f,  -4.22f, 5.4f,  3.9f,   13.8f, 5.16f, -4.43f, -4.41f, -7.1f, 20.5f,
              -13.6f, -0.78f, -0.55f, -0.3f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // knight, two guns, Run
    {206020, {0.11f, 0.11f,  4.83f, 0.3f,   0.f, 0.f, -4.28f, -2.07f, 2.12f, 0.f, 0.f,
              0.f,   -0.05f, 0.49f, -0.31f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // knight, two guns, Dazzle Shield
    {206050, {-1.27f, 1.68f, 0.55f, 0.f, 0.f,  26.1f,  1.66f,  -5.89f, 3.75f, 75.3f, 42.8f,
              -89.9f, 0.f,   0.f,   0.f, 0.3f, -0.11f, -0.26f, 0.f,    0.f,   0.f}},
    // knight, a pistol, Run
    {217020,
     {-0.04f, 0.53f, 1.37f, -5.1f, -5.3f, -1.8f,  -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
      0.32f,  0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Dazzle Shield
    {217050, {-5.73f, -4.85f, -2.15f, -24.9f, 41.2f, 34.2f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f,
              0.f,    0.01f,  0.61f,  0.01f,  -0.3f, -0.03f, 0.53f,  0.f,   0.f,    0.f, 0.f,
              0.16f,  0.f,    0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f}},
    // knight, a pistol, Shove, wind-up
    {217200,
     {-0.63f, -0.04f, -1.5f, 0.f, 15.5f, 0.f, 10.82f, -6.3f, 14.46f, -70.f, 27.1f, -96.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,    8.f,    -3.f,  0.f, 0.f,   0.f, 0.f,    0.f,   0.f,    0.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Bayonet Thrust, draw back
    {217210, {-11.12f, -2.55f, -10.03f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // knight, a shoulder launcher, Idle / Carry
    {218000,
     {10.8f,  3.82f, 9.14f, -36.f, 22.f,  58.8f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.52f, -0.8f, -0.53f, 0.02f, 0.59f,
      -0.87f, 0.f,   0.f,   0.f,   0.57f, -2.15f, -2.07f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Aim
    {218010,
     {5.83f,  5.94f, 12.1f, -2.8f, 3.1f,   -1.9f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,   -0.14f, -1.21f, -3.77f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Run
    {218020,
     {1.09f, -1.77f, 0.35f, -3.4f, -39.8f, -17.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.7f, 1.24f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,   0.f,    0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Dazzle Shield
    {218050,
     {-5.71f, 2.01f, -5.42f, -8.f, -26.5f, 3.9f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,  0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Idle / Carry
    {219000,
     {11.03f, 8.96f, 9.77f, -33.f, 19.8f,  59.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, -0.34f, 0.8f,
      -0.82f, 0.f,   0.f,   0.f,   -0.72f, -4.1f, -2.33f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // knight, the laser cannon, Shove, wind-up
    {220200,
     {0.4f, -3.24f, 3.28f, -35.7f, -42.8f, 74.2f,  0.9f,   0.87f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,    -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, the laser cannon, Shove, push
    {220201,
     {12.89f, -3.53f, 10.53f, -56.5f, -61.5f, 70.9f, 0.f,    0.f, 0.f,  0.f, 0.f, 0.f, 0.12f, 0.49f, -0.62f, 0.f, 0.f,
      0.f,    0.f,    12.f,   0.f,    -0.16f, 0.33f, -0.52f, 0.f, 0.5f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, the Widowmaker, Idle / Carry
    {221000, {11.1f, 0.04f,  6.24f,  -40.4f, 15.2f,  56.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, -0.29f,
              -0.4f, -0.46f, 0.5f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Run
    {221020, {-1.45f, -2.84f, 0.42f, -1.3f, -7.6f, -5.f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f,   1.54f, 0.f,  0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Shove, wind-up
    {221200, {-5.f, 0.f, -3.f, 0.f, 0.f,   80.f,  0.f,    0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 1.05f, -2.7f, -1.21f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pole weapon, Ready
    {222010, {1.77f, -3.61f, -0.31f, 0.7f, 2.8f, 7.6f, 1.31f, -2.12f, -1.63f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // knight, a pole weapon, Overhead, wind-up
    {222140, {-5.16f, -1.04f, 4.18f, 21.3f, 14.2f, 40.4f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    0.06f,  1.94f, -0.2f, 0.f,   0.f,   0.f, -30.3f, 0.f, 0.f}},
    // knight, a pole weapon, Overhead, blow
    {222141, {10.05f, 5.81f, 5.57f, -33.6f, 9.3f, -38.3f, -7.86f, -0.81f, 2.54f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,  0.f,    0.f,    26.6f,  0.f,   0.f}},
    // death knight, fists, Dazzle Shield
    {300050,
     {10.1f, 8.31f, -3.95f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.18f, -0.1f, 0.07f, 1.06f, 0.f,
      0.55f, 0.f,   0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // death knight, a rifle, Dazzle Shield
    {301050,
     {-1.58f, 7.47f, -8.04f, 26.f, -52.9f, -78.1f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,    0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Bayonet Thrust, draw back
    {301210, {-5.69f, -5.89f, -10.78f, 2.7f,   -4.8f, 5.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,   0.f,  0.f, -14.f, -7.f, -3.f}},
    // death knight, a rifle, Bayonet Thrust, extension
    {301211, {14.92f, -13.f, -13.79f, 2.f, -20.2f, -8.5f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,    0.f,   0.f, 15.f, 15.f, 4.f}},
    // death knight, a rifle, Bayonet Thrust, follow-through
    {301212, {15.45f, -14.52f, -9.83f, -2.4f, -19.6f, -13.6f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,     0.f,    0.f,   0.f,    0.f,    0.f, 13.f, 13.f, 3.f}},
    // death knight, a one-handed melee weapon, Dazzle Shield
    {302050, {20.13f, 10.73f, -29.04f, 14.3f, -6.8f, 65.1f, 4.69f, -7.f, 2.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.55f,  0.f,    0.f,     0.f,   0.f,   0.5f,  0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, two guns, Dazzle Shield
    {306050,
     {0.3f,  2.02f, -2.36f, 0.f, 0.f, 0.f,  5.82f, -10.37f, 2.96f, 94.1f, 33.9f, -61.f, 0.f, 0.f, 0.f, -0.03f, -0.02f,
      0.93f, 0.f,   0.f,    0.f, 0.f, 0.5f, 0.f,   0.f,     0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // death knight, a pistol, Dazzle Shield
    {317050,
     {10.03f, -0.08f, -7.98f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,    0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Dazzle Shield
    {318050,
     {-8.52f, 5.82f, -33.17f, 8.2f, -14.1f, -37.3f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,     0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Idle / Carry
    {319000, {18.79f, -0.9f,  1.36f,  -16.4f, 26.7f, 68.1f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Run
    {319020, {2.42f, 5.85f, 5.87f, 13.7f, 12.6f, 19.4f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   2.4f,  0.08f, -0.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Idle / Carry
    {401000,
     {14.18f, 3.56f, 10.26f, -53.3f, 18.f, 86.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.18f, -0.66f, -0.62f, -0.41f, 0.54f,
      -0.74f, 0.f,   0.f,    0.f,    0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a rifle, Aim
    {401010, {14.55f, 6.55f,  12.75f, -7.f,   3.3f,   -1.6f, 1.98f,  -1.3f, 1.23f, 0.f, 0.f,
              0.f,    -0.08f, -0.44f, -0.67f, -0.59f, 0.66f, -0.63f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,    0.f,    0.f,    0.f,    1.f,   0.f,    0.f,   0.f,   0.f, 0.f}},
    // AD Knight, a rifle, Run
    {401020, {1.66f, 1.99f, -0.45f, 3.7f, -8.9f, 2.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f,  -0.9f, 0.f,  -0.58f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Dazzle Shield
    {401050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -2.95f, 2.18f, 4.58f, 0.f, 0.f, 0.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Shove, wind-up
    {401200,
     {-3.26f, -1.2f, -3.67f, -17.4f, -21.7f, 72.7f, 0.f, 0.f,  0.f,  0.f, 0.f, 0.f, 0.89f, -1.67f, 0.2f, 0.f, 0.f,
      0.f,    0.f,   -5.f,   0.f,    0.f,    0.f,   0.f, 0.5f, 1.2f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,  0.f}},
    // AD Knight, a one-handed melee weapon, Idle / Carry
    {402000, {8.48f, 4.07f, 2.06f, -46.6f, -68.7f, 6.2f,  4.16f,  -2.48f, -0.17f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,    -0.96f, 0.12f, -0.27f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Ready
    {402010, {8.68f, 2.81f, 10.8f, 16.2f, 0.f,    0.f,   3.45f,  -2.23f, -1.45f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   -0.73f, 0.28f, -0.62f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Run
    {402020, {3.48f, 1.66f,  7.25f,  31.8f,  0.f, 0.f, -2.7f, 2.35f, 0.77f, 0.f, 0.f,
              0.f,   -0.62f, -0.43f, -0.31f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // AD Knight, a one-handed melee weapon, Dazzle Shield
    {402050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.32f, -3.f, 1.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, two guns, Idle / Carry
    {406000, {4.26f,  5.71f,  -4.07f, 5.4f,   3.9f,   13.8f, 4.47f, -4.99f, -3.47f, -7.1f, 20.5f,
              -13.6f, -0.45f, -0.75f, -0.22f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, two guns, Aim
    {406010, {2.05f, 5.42f, 5.62f,  0.7f,   1.6f,   -1.5f, 4.5f,   -3.06f, 6.63f, 14.6f, 1.5f,
              0.2f,  0.08f, -0.29f, -0.58f, -0.07f, 0.43f, -0.87f, 0.f,    0.f,   0.f}},
    // AD Knight, two guns, Dazzle Shield
    {406050, {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -3.46f, -1.82f, 0.72f, 30.4f, 0.f,
              0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // AD Knight, every weapon (the shared Pickup), Pickup
    {407030, {3.51f, 2.86f, 3.47f,  -54.5f, 48.8f, 68.5f, 7.83f,  -7.42f, -5.44f, 0.f,  0.f,
              -0.3f, 0.83f, -0.26f, 0.49f,  -0.8f, 0.35f, -0.48f, 25.5f,  23.7f,  24.3f}},
    // AD Knight, every weapon (the shared Pickup), Cast
    {407040,
     {9.43f, 2.63f, -1.22f, -41.f, 20.7f, 25.6f, 16.2f, -13.1f, 12.79f, -163.7f, 74.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,   0.f,   0.f,    0.f,   0.f,   0.f,   0.f,   0.f,    0.f,    0.f,     2.f,   0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Idle / Carry
    {417000, {2.97f, 6.89f,  -3.06f, 0.f,    14.6f,  0.f,   2.47f,  -1.99f, -2.84f, 0.f, 0.f,
              0.f,   -0.25f, -0.92f, -0.31f, -0.24f, 0.95f, -0.19f, 0.f,    0.f,    0.f, 0.f,
              0.f,   0.f,    0.f,    5.3f,   0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // AD Knight, a pistol, Aim
    {417010,
     {3.21f,  7.56f, 7.81f, -2.1f, 5.3f,  -1.8f,  0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.21f, -0.55f, -0.77f, 0.4f, 0.71f,
      -0.58f, 0.f,   0.f,   0.f,   0.54f, -1.26f, 1.18f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a pistol, Run
    {417020, {5.75f, 4.09f, 5.73f, 29.1f, 0.f,   0.f,    -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
              0.32f, 0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Dazzle Shield
    {417050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -1.89f, -2.71f, 2.31f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Idle / Carry
    {418000,
     {13.82f, 5.39f, 7.91f, -41.1f, 35.4f, 86.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, 0.67f, 0.74f,
      -0.05f, 0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a shoulder launcher, Aim
    {418010,
     {12.81f, 3.95f, 16.34f, -2.9f, 7.9f, 0.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Run
    {418020,
     {5.39f, -3.47f, 2.21f, -12.3f, -77.f, -27.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.61f, 0.73f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Dazzle Shield
    {418050, {-6.9f, 2.84f, -6.22f, 0.f, -24.1f, -33.6f, -1.65f, -3.79f, 3.11f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f, 0.f,    0.f,    0.f,    0.f,    0.f,   0.f}},
    // AD Knight, a shoulder launcher, Shove, wind-up
    {418200, {-5.32f, 0.08f, -2.f, -0.1f, -0.8f, 76.7f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -5.f, 0.f,   2.99f, -3.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Bayonet Thrust, draw back
    {418210, {-20.06f, -2.26f, -23.2f, -4.3f,  0.8f, -11.1f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f,    0.f, -14.f, -7.f, -3.f}},
    // AD Knight, a sprayer, Aim
    {419010,
     {7.97f,  0.46f, 2.89f, 0.3f, 0.1f,  2.7f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.01f, -0.98f, -0.25f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,  0.71f, -1.56f, -2.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a sprayer, Run
    {419020, {2.7f, 1.38f, -1.42f, 0.f, 0.f, 18.f, 0.f, 0.f,    0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f,   0.f,    0.f, 0.f, 0.f,  0.f, -10.8f, 22.f, 2.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Idle / Carry
    {420000, {15.41f, -5.35f, 4.52f,  -29.6f, 26.3f, 63.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f, 0.5f,
              3.71f,  0.39f,  87.f,   -73.f,  -12.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Aim
    {420010, {3.17f, 1.61f,  0.03f,  -1.6f,  -1.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.41f, -0.81f, -0.36f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
              1.45f, 0.f,    87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Shove, wind-up
    {420200,
     {0.8f, 3.28f, 3.09f, -39.9f, -41.1f, 70.1f,  0.9f,   0.78f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,   -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, the Widowmaker, Idle / Carry
    {421000, {11.23f, -2.42f, 2.71f,  -44.8f, 14.f,   72.7f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, 3.06f,
              0.99f,  0.74f,  0.4f,   -0.3f,  -68.7f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Aim
    {421010, {4.9f,   1.71f, 2.61f, -3.f, 0.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, -0.47f, -0.88f, -0.5f, 0.85f,
              -0.16f, 0.f,   0.f,   0.f,  1.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, the Widowmaker, Run
    {421020, {-1.45f, -2.54f, 0.42f, 5.f, -16.f, -6.8f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f, 1.54f, 0.f,   0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Shove, wind-up
    {421200, {-5.f, 0.f, -3.f, 0.f, 0.f, 80.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pole weapon, Idle / Carry
    {422000,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.36f, -0.45f, 0.07f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Aim
    {17010, {5.88f, 6.6f,  6.39f,  -1.8f,  1.8f,   -1.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.43f, 0.94f, -0.06f, 0.f, 0.f, 0.f, -0.35f,
             -2.5f, 1.9f,  23.2f,  -3.2f,  41.7f,  1.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Dazzle Shield
    {17050, {0.87f, 0.48f, -0.1f, 10.1f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a shoulder launcher, Aim
    {18010, {3.48f, 4.79f, 10.34f, -29.3f, 1.6f,  -1.f,  0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Dazzle Shield
    {18050, {0.81f, -2.53f, -0.94f, 14.5f, -1.9f, -5.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,   0.f,   0.f,  0.48f,  0.f,    0.f,  0.f}},
    // grunt, the laser cannon, Aim
    {20010, {-4.42f, 3.5f,  -4.46f, -1.4f,  -0.9f,  -1.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,    0.01f, -0.98f, -0.25f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
             1.45f,  0.f,   87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Ready
    {22010, {1.77f, -3.41f, -0.31f, 0.7f, 2.8f, 7.6f, 1.08f, -2.28f, -1.41f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Run
    {22020, {3.f, 0.44f, 4.04f, -0.8f, -8.2f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Overhead, wind-up
    {22140, {-4.78f, 2.37f, 3.11f, -14.5f, 3.f, 0.9f, 0.14f, -1.69f, 0.2f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f, 0.f,  0.f,   0.f,    0.f,  0.f}},
    // grunt, a pole weapon, Overhead, blow
    {22141, {11.68f, 5.43f, 3.67f, -28.3f, -6.2f, -17.f, 0.f, 0.39f, -1.35f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 1.536f, 1.f, 0.f}},
    // grunt, a pole weapon, Overhead, follow-through
    {22142, {6.51f, 3.27f, 2.77f, -28.8f, -14.7f, -8.8f, 2.6f, -1.59f, -1.73f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,    0.f,    0.f,   0.f,  0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Shove, wind-up
    {22200, {3.31f, 7.95f, 7.07f, 62.7f, 18.4f, 80.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, push
    {22201, {16.99f, 3.14f, 8.34f, 24.2f, 24.9f, 77.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, recover
    {22202, {5.71f, 4.42f, 7.22f, 41.7f, 31.6f, 74.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Idle
    {100000, {6.47f, 3.7f,   1.68f, 0.f,    0.f, 0.f, 3.59f, -7.08f, 0.05f, 0.f, 0.f,
              0.f,   -0.76f, -0.4f, -0.68f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Guard
    {100010, {7.76f, 3.09f,  5.26f, 0.f,    0.f, 0.f, 5.81f, -3.61f, 3.82f, 0.f, 0.f,
              0.f,   -0.14f, 0.2f,  -0.12f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Run
    {100020, {5.19f, 4.68f,  16.03f, 0.f,    0.f, 0.f, 7.63f, -1.27f, 18.25f, 0.f, 0.f,
              0.f,   -0.53f, -0.58f, -0.62f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, fists, Dazzle Shield
    {100050,
     {1.7f,  3.06f, -3.29f, 5.f, 3.4f, 67.5f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f, 0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Run
    {101020, {-0.16f, 5.82f, 2.53f, -19.f, 3.7f, 22.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,   0.f,   -1.f, -1.45f, -0.55f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Idle / Carry
    {102000, {8.25f, 5.65f,  3.09f,  -2.3f,  -51.2f, -5.7f, 7.74f, -6.68f, -3.42f, 0.f, 0.f,
              0.f,   -0.35f, -0.69f, -0.63f, 0.11f,  0.14f, 0.04f, 0.f,    0.f,    0.f}},
    // enforcer, a one-handed melee weapon, Ready
    {102010, {8.93f, 2.6f,   9.97f, -6.1f,  14.9f, 19.2f, 2.57f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.79f, 0.01f, -0.61f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Dazzle Shield
    {102050, {4.61f, 2.26f, -3.35f, 28.2f, 13.6f,  13.5f,  6.02f, -7.32f, -0.36f, 15.1f, -51.7f,
              5.1f,  0.f,   0.f,    0.f,   -0.39f, -0.48f, 0.19f, 0.f,    0.f,    0.f,   0.f,
              0.5f,  0.f,   0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f}},
    // enforcer, two melee weapons, Idle / Carry
    {105000, {5.23f, 2.34f, 0.58f, -10.6f, -13.4f, 0.6f,  6.13f,  -0.6f, -0.03f, 4.3f, -9.1f,
              -3.4f, -0.3f, 0.35f, -0.12f, -0.63f, 0.67f, -0.38f, 0.f,   0.f,    0.f}},
    // enforcer, two melee weapons, Ready
    {105010, {4.96f,  0.75f, 5.26f, 6.4f,   26.3f, 34.5f, 3.76f, 0.71f, 3.16f, -8.8f, 18.1f,
              -34.6f, -0.5f, 0.48f, -0.45f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Dazzle Shield
    {105050, {0.f,   0.f, 0.f, 0.f, 0.f, 0.f,  5.24f, -9.05f, 1.44f, 118.5f, 25.6f, -64.5f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.08f, 0.f, 0.f, 0.f, 0.f, 0.5f, 0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two guns, Idle / Carry
    {106000, {6.78f,  6.13f,  -3.82f, 0.3f,   21.6f,  16.4f, 7.3f,  -5.19f, -2.37f, -15.5f, 18.5f,
              -22.3f, -0.75f, 0.09f,  -0.41f, -0.74f, 0.67f, -0.4f, 0.f,    0.f,    0.f}},
    // enforcer, two guns, Aim
    {106010, {8.58f, 3.33f,  3.89f, -0.1f, 1.2f,  -0.9f, 7.79f,  -0.46f, 3.46f, 0.f, 1.1f,
              -0.5f, -0.24f, 0.41f, -0.8f, 0.01f, 0.84f, -0.55f, 0.f,    0.f,   0.f}},
    // enforcer, two guns, Run
    {106020, {0.41f,  2.91f,  -1.31f, -14.2f, 3.6f,  28.3f, 1.34f, -2.7f, -1.71f, 0.f, 0.f,
              -27.5f, -1.12f, -0.44f, -0.42f, 0.18f, 0.52f, 0.01f, 0.f,   0.f,    0.f}},
    // enforcer, two guns, Dazzle Shield
    {106050, {0.f,    0.f, 0.f, 0.f, 0.f,    0.f,   5.43f, -7.77f, 3.05f, 103.4f, 27.2f,
              -55.9f, 0.f, 0.f, 0.f, -0.06f, 0.04f, 0.25f, 0.f,    0.f,   0.f}},
    // enforcer, a pistol, Idle / Carry
    {117000, {5.49f,  3.17f, -4.49f, 0.f,    0.f,    0.f,   2.06f,  -1.69f, -4.34f, 0.f, 0.f,
              -37.4f, -0.8f, -0.55f, -0.19f, -0.64f, 0.75f, -0.14f, 0.f,    0.f,    0.f}},
    // enforcer, a pistol, Aim
    {117010, {9.37f, 5.59f, 6.45f, 3.f,    2.1f,   -1.7f, -2.2f,  0.7f, -2.92f, 0.f, 6.6f,
              0.f,   0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,  0.f,    0.f}},
    // enforcer, a pistol, Run
    {117020, {-0.25f, 4.12f, -1.55f, -0.3f, 13.f,  2.6f,  0.f, -1.53f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,    0.f,   2.21f, 3.78f, 0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Idle / Carry
    {118000, {5.08f, 4.17f,  -0.69f, -15.1f, -17.2f, 30.2f, 2.f,    -6.36f, -5.19f, 0.f, 0.f,
              0.f,   -1.02f, -0.36f, -1.05f, 0.15f,  0.89f, -0.42f, 0.f,    0.f,    0.f, 10.74f,
              1.67f, 0.28f,  -44.3f, 0.f,    0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Aim
    {118010, {10.34f, 9.18f, 14.3f, 2.9f,   4.4f,  -2.8f, 26.86f, -18.57f, 12.05f, 0.f, 0.f,
              0.f,    0.45f, -0.7f, -0.55f, 0.68f, 0.67f, -0.3f,  0.f,     0.f,    0.f, 7.38f,
              0.f,    4.9f,  0.f,   0.f,    0.f,   1.f,   0.f,    0.f,     0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Run
    {118020, {0.66f, 0.f, 0.f, 0.f, 0.f, 0.f, 2.36f, -0.49f, -1.83f, 0.f, 0.f, 0.f, -0.03f, 0.f, -0.03f, -0.2f, 0.11f,
              0.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f, 1.f, 0.f, 0.f,    0.f, 0.f,    0.f}},
    // enforcer, a shoulder launcher, Dazzle Shield
    {118050,
     {-2.8f, 2.66f, -5.58f, 5.2f, 2.9f, 56.6f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f,  0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, wind-up
    {118200, {-10.4f, 0.06f,  -3.52f, 0.f,    0.f,    80.f,   -21.35f, 12.33f, 2.38f, 0.f, 0.f,
              10.8f,  -0.41f, 0.11f,  -0.35f, -0.19f, -0.13f, -0.38f,  0.f,    -5.f,  0.f, -13.06f,
              -9.04f, -3.59f, 0.f,    0.f,    0.f,    2.f,    0.f,     0.f,    0.f,   0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, push
    {118201,
     {10.f, 0.f, -1.1f, 0.f, 0.f,     85.f,    -3.27f, 8.67f, 0.82f,  0.f, 0.f, 0.f, 0.f, 0.58f, -0.89f, 0.f, 0.f,
      0.f,  0.f, 12.f,  0.f, -21.42f, -13.82f, -4.76f, 0.f,   125.2f, 0.f, 2.f, 0.f, 0.f, 0.f,   0.f,    0.f}},
    // enforcer, a shoulder launcher, Shove, recover
    {118202, {-3.64f,  6.44f, -3.84f, -2.1f, 1.5f,  70.f,   -12.19f, 10.15f, -0.44f, -1.3f, 0.f,
              0.f,     0.f,   0.f,    0.f,   0.03f, -0.05f, -0.04f,  0.f,    5.f,    0.f,   0.f,
              -11.55f, 0.f,   0.f,    0.f,   0.f,   2.f,    0.f,     0.f,    0.f,    0.f,   0.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, draw back
    {118210, {-9.01f, -0.08f, -11.99f, 0.f,    -8.f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, extension
    {118211, {22.36f, 0.54f, -20.84f, 1.1f, -14.2f, -20.5f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f,  0.f,    0.f,    0.f, 15.3f, 18.3f, 4.9f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, follow-through
    {118212, {28.33f, 0.64f, -14.93f, 0.f, -7.3f, 0.f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,   0.f, 0.f, 13.9f, 23.8f, 5.7f}},
    // enforcer, a sprayer, Aim
    {119010, {14.39f, 6.06f, 6.85f, 3.1f,   2.3f,   -1.8f, 3.56f,  -2.37f, -2.49f, 0.f, 19.9f,
              0.f,    0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,    0.f,    0.f}},
    // enforcer, a sprayer, Run
    {119020,
     {6.76f, 2.65f, -0.45f, 0.f, 0.f,    0.f,    0.f,  0.f,    0.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, 0.1f,
      0.44f, 0.f,   0.f,    0.f, 25.87f, -1.55f, -4.f, -20.4f, 65.f, -30.8f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Aim
    {120010,
     {-1.61f, 6.61f, -4.18f, 3.5f, -0.4f,  -2.5f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.45f, -0.7f, -0.55f, -0.83f, 0.1f,
      -0.55f, 0.f,   0.f,    0.f,  -7.29f, -5.96f, -1.16f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // enforcer, a pole weapon, Idle / Carry
    {122000,
     {1.21f, 0.f, 0.f, 0.f, 0.f, 3.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pole weapon, Ready
    {122010, {-0.61f, -0.31f, -2.62f, 0.f, 0.f, 0.f, 3.42f, -4.88f, -2.58f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, wind-up
    {122140, {6.86f, -6.29f, 1.51f, -25.5f, 14.3f, 26.9f, 0.09f, -2.59f, -1.85f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f,    0.f,   0.f,   0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, blow
    {122141, {22.39f, 1.28f, 6.16f, -16.6f, -25.f, 4.3f, 0.f, 0.f, 0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,   0.f,  0.f, 0.f, 20.7f, 0.f}},
    // enforcer, a pole weapon, Overhead, follow-through
    {122142, {22.42f, 0.49f, 9.54f,  -7.8f, -19.9f, -0.5f, 0.f, 0.f,  0.f,   0.f, 0.f,
              0.f,    0.f,   -0.02f, 0.f,   0.f,    0.f,   0.f, 1.4f, 14.2f, 3.5f}},
    // knight, fists, Dazzle Shield
    {200050,
     {5.2f,  5.5f, -1.3f, 11.2f, -28.2f, 83.5f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,  0.f,   0.f,   0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Idle / Carry
    {201000, {10.12f, 2.43f,  7.36f, -23.8f, -9.f,   49.4f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.99f, 0.56f, -1.07f, -0.41f, 0.54f, -0.74f, 0.f, 0.f, 0.f, -0.86f,
              -1.82f, -1.06f, 0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Aim
    {201010,
     {11.85f, 7.46f, 12.16f, 15.9f, 3.6f,   -2.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, -0.48f, 0.78f, -0.39f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   -3.87f, -2.03f, -1.3f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a rifle, Run
    {201020, {-0.58f, 1.89f, 3.45f, 5.3f, -10.1f, -17.2f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,  -0.9f,  0.f,    -0.58f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Dazzle Shield
    {201050,
     {-6.54f, 0.56f, -6.89f, 28.4f, 13.9f, -17.7f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,   0.f,   0.16f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, wind-up
    {201200, {-4.39f, -4.82f, -4.37f, -16.9f,  -26.2f, 83.8f, 11.91f, -6.18f, 13.91f, 0.f, 4.7f,
              0.f,    0.78f,  -1.62f, -0.04f,  0.f,    0.f,   0.f,    0.f,    -5.f,   0.f, 1.09f,
              -0.38f, 0.6f,   -12.4f, -159.2f, -9.4f,  0.f,   0.f,    0.f,    0.01f,  1.f, 0.f}},
    // knight, a rifle, Shove, push
    {201201, {4.04f, -2.91f, -4.56f, -40.f, -88.9f, 64.8f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    12.f,   0.f,   1.26f,  1.27f, 0.03f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, recover
    {201202, {-6.23f, -1.77f, -5.6f, -20.1f, -15.f, 67.3f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,    0.f,    5.f,   0.f,    1.28f, 0.f,   -4.01f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 2.99f, 1.f, 0.f}},
    // knight, a rifle, Bayonet Thrust, draw back
    {201210, {-8.44f, -5.64f, -8.36f, 4.9f,   10.5f, 20.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f, -0.14f, 0.f,   0.f,   0.f, -14.f, -7.f, -3.f}},
    // knight, a rifle, Bayonet Thrust, extension
    {201211, {6.59f, -5.77f, -2.64f, 5.3f, -26.3f, -18.3f, 0.f,    0.f,   0.f,   0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  -0.09f, -0.21f, -0.62f, 16.2f, 26.7f, 7.4f}},
    // knight, a rifle, Bayonet Thrust, follow-through
    {201212, {8.6f, -6.25f, -1.61f, -0.6f, -35.2f, -20.6f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,  0.f,    0.f,    0.f,   0.f,    0.f,    0.f, 15.3f, 35.f, 8.8f}},
    // knight, a one-handed melee weapon, Dazzle Shield
    {202050,
     {6.49f, -0.57f, -0.92f, -3.8f, 0.5f, 14.4f, -0.96f, -6.03f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,    0.f,    0.f,   0.f,  0.15f, 0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Backhand, blow
    {202171, {1.73f, -9.4f, -7.62f, 8.4f,   30.5f, 25.4f, 1.35f, 4.08f, -2.93f, 0.f, 0.f,
              0.f,   0.26f, -1.03f, -0.25f, 0.f,   0.f,   0.f,   0.f,   0.f,    0.f}},
    // knight, a one-handed melee weapon, Backhand, follow-through
    {202172, {4.79f, -10.16f, -22.66f, 12.1f,  32.6f, 78.9f, 0.f, -4.74f, 3.19f, 0.f, 0.f,
              0.f,   -0.66f,  -0.42f,  -0.72f, 0.f,   0.f,   0.f, 0.f,    0.f,   0.f}},
    // knight, two melee weapons, Idle / Carry
    {205000, {3.27f, 2.85f, -3.19f, -27.8f, -25.1f, 4.1f, 2.09f, 3.21f, -0.84f, 28.1f, -25.1f,
              9.3f,  0.f,   0.f,    0.f,    0.f,    0.f,  0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Ready
    {205010, {8.56f, -0.91f, 7.61f,  25.4f,  6.5f, 13.6f, 6.47f, 4.9f, 8.38f, -29.4f, -5.f,
              -3.5f, -0.28f, -0.55f, -0.79f, 0.f,  0.f,   0.f,   0.f,  0.f,   0.f}},
    // knight, two melee weapons, Run
    {205020, {10.56f, 1.06f, 9.92f, -6.8f, -47.4f, -2.2f, 8.47f, -3.23f, 10.69f, 18.8f, -46.6f,
              7.1f,   0.f,   0.f,   0.f,   -0.55f, 0.78f, -0.3f, 0.f,    0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, wind-up
    {205190, {5.75f, 9.73f, 11.66f, -41.6f, 68.f, -82.5f, 1.91f, -8.2f, 11.83f, 31.7f, 59.5f,
              52.4f, 1.19f, 0.33f,  -0.18f, 0.f,  0.f,    0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, blow
    {205191, {-5.74f, -0.72f, -16.44f, -112.7f, -34.6f, -27.9f, -1.6f, -2.56f, -17.11f, 100.2f, -27.8f,
              23.5f,  0.17f,  -0.77f,  0.61f,   0.f,    0.f,    0.f,   0.f,    0.f,     0.f}},
    // knight, two melee weapons, Dual Strike, follow-through
    {205192, {-3.66f, -10.88f, -22.1f, -15.1f, 41.3f,  -68.2f, -4.63f, 10.67f, -22.49f, 27.7f, 49.7f,
              53.2f,  -0.26f,  -0.92f, -0.31f, -0.54f, 0.32f,  -0.78f, 0.f,    0.f,     0.f}},
    // knight, two guns, Idle / Carry
    {206000, {4.19f,  8.74f,  -4.22f, 5.4f,  3.9f,   13.8f, 5.16f, -4.43f, -4.41f, -7.1f, 20.5f,
              -13.6f, -0.78f, -0.55f, -0.3f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // knight, two guns, Run
    {206020, {0.11f, 0.11f,  4.83f, 0.3f,   0.f, 0.f, -4.28f, -2.07f, 2.12f, 0.f, 0.f,
              0.f,   -0.05f, 0.49f, -0.31f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // knight, two guns, Dazzle Shield
    {206050, {-1.27f, 1.68f, 0.55f, 0.f, 0.f,  26.1f,  1.66f,  -5.89f, 3.75f, 75.3f, 42.8f,
              -89.9f, 0.f,   0.f,   0.f, 0.3f, -0.11f, -0.26f, 0.f,    0.f,   0.f}},
    // knight, a pistol, Run
    {217020,
     {-0.04f, 0.53f, 1.37f, -5.1f, -5.3f, -1.8f,  -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
      0.32f,  0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Dazzle Shield
    {217050, {-5.73f, -4.85f, -2.15f, -24.9f, 41.2f, 34.2f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f,
              0.f,    0.01f,  0.61f,  0.01f,  -0.3f, -0.03f, 0.53f,  0.f,   0.f,    0.f, 0.f,
              0.16f,  0.f,    0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f}},
    // knight, a pistol, Shove, wind-up
    {217200,
     {-0.63f, -0.04f, -1.5f, 0.f, 15.5f, 0.f, 10.82f, -6.3f, 14.46f, -70.f, 27.1f, -96.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,    8.f,    -3.f,  0.f, 0.f,   0.f, 0.f,    0.f,   0.f,    0.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Bayonet Thrust, draw back
    {217210, {-11.12f, -2.55f, -10.03f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // knight, a shoulder launcher, Idle / Carry
    {218000,
     {10.8f,  3.82f, 9.14f, -36.f, 22.f,  58.8f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.52f, -0.8f, -0.53f, 0.02f, 0.59f,
      -0.87f, 0.f,   0.f,   0.f,   0.57f, -2.15f, -2.07f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Aim
    {218010,
     {5.83f,  5.94f, 12.1f, -2.8f, 3.1f,   -1.9f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,   -0.14f, -1.21f, -3.77f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Run
    {218020,
     {1.09f, -1.77f, 0.35f, -3.4f, -39.8f, -17.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.7f, 1.24f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,   0.f,    0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Dazzle Shield
    {218050,
     {-5.71f, 2.01f, -5.42f, -8.f, -26.5f, 3.9f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,  0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Idle / Carry
    {219000,
     {11.03f, 8.96f, 9.77f, -33.f, 19.8f,  59.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, -0.34f, 0.8f,
      -0.82f, 0.f,   0.f,   0.f,   -0.72f, -4.1f, -2.33f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // knight, the laser cannon, Shove, wind-up
    {220200,
     {0.4f, -3.24f, 3.28f, -35.7f, -42.8f, 74.2f,  0.9f,   0.87f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,    -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, the laser cannon, Shove, push
    {220201,
     {12.89f, -3.53f, 10.53f, -56.5f, -61.5f, 70.9f, 0.f,    0.f, 0.f,  0.f, 0.f, 0.f, 0.12f, 0.49f, -0.62f, 0.f, 0.f,
      0.f,    0.f,    12.f,   0.f,    -0.16f, 0.33f, -0.52f, 0.f, 0.5f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, the Widowmaker, Idle / Carry
    {221000, {11.1f, 0.04f,  6.24f,  -40.4f, 15.2f,  56.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, -0.29f,
              -0.4f, -0.46f, 0.5f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Run
    {221020, {-1.45f, -2.84f, 0.42f, -1.3f, -7.6f, -5.f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f,   1.54f, 0.f,  0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Shove, wind-up
    {221200, {-5.f, 0.f, -3.f, 0.f, 0.f,   80.f,  0.f,    0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 1.05f, -2.7f, -1.21f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pole weapon, Ready
    {222010, {1.77f, -3.61f, -0.31f, 0.7f, 2.8f, 7.6f, 1.31f, -2.12f, -1.63f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // knight, a pole weapon, Overhead, wind-up
    {222140, {-5.16f, -1.04f, 4.18f, 21.3f, 14.2f, 40.4f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    0.06f,  1.94f, -0.2f, 0.f,   0.f,   0.f, -30.3f, 0.f, 0.f}},
    // knight, a pole weapon, Overhead, blow
    {222141, {10.05f, 5.81f, 5.57f, -33.6f, 9.3f, -38.3f, -7.86f, -0.81f, 2.54f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,  0.f,    0.f,    26.6f,  0.f,   0.f}},
    // death knight, fists, Dazzle Shield
    {300050,
     {10.1f, 8.31f, -3.95f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.18f, -0.1f, 0.07f, 1.06f, 0.f,
      0.55f, 0.f,   0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // death knight, a rifle, Dazzle Shield
    {301050,
     {-1.58f, 7.47f, -8.04f, 26.f, -52.9f, -78.1f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,    0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Bayonet Thrust, draw back
    {301210, {-5.69f, -5.89f, -10.78f, 2.7f,   -4.8f, 5.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,   0.f,  0.f, -14.f, -7.f, -3.f}},
    // death knight, a rifle, Bayonet Thrust, extension
    {301211, {14.92f, -13.f, -13.79f, 2.f, -20.2f, -8.5f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,    0.f,   0.f, 15.f, 15.f, 4.f}},
    // death knight, a rifle, Bayonet Thrust, follow-through
    {301212, {15.45f, -14.52f, -9.83f, -2.4f, -19.6f, -13.6f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,     0.f,    0.f,   0.f,    0.f,    0.f, 13.f, 13.f, 3.f}},
    // death knight, a one-handed melee weapon, Dazzle Shield
    {302050, {20.13f, 10.73f, -29.04f, 14.3f, -6.8f, 65.1f, 4.69f, -7.f, 2.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.55f,  0.f,    0.f,     0.f,   0.f,   0.5f,  0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, two guns, Dazzle Shield
    {306050,
     {0.3f,  2.02f, -2.36f, 0.f, 0.f, 0.f,  5.82f, -10.37f, 2.96f, 94.1f, 33.9f, -61.f, 0.f, 0.f, 0.f, -0.03f, -0.02f,
      0.93f, 0.f,   0.f,    0.f, 0.f, 0.5f, 0.f,   0.f,     0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // death knight, a pistol, Dazzle Shield
    {317050,
     {10.03f, -0.08f, -7.98f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,    0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Dazzle Shield
    {318050,
     {-8.52f, 5.82f, -33.17f, 8.2f, -14.1f, -37.3f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,     0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Idle / Carry
    {319000, {18.79f, -0.9f,  1.36f,  -16.4f, 26.7f, 68.1f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Run
    {319020, {2.42f, 5.85f, 5.87f, 13.7f, 12.6f, 19.4f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   2.4f,  0.08f, -0.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Idle / Carry
    {401000,
     {14.18f, 3.56f, 10.26f, -53.3f, 18.f, 86.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.18f, -0.66f, -0.62f, -0.41f, 0.54f,
      -0.74f, 0.f,   0.f,    0.f,    0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a rifle, Aim
    {401010, {14.55f, 6.55f,  12.75f, -7.f,   3.3f,   -1.6f, 1.98f,  -1.3f, 1.23f, 0.f, 0.f,
              0.f,    -0.08f, -0.44f, -0.67f, -0.59f, 0.66f, -0.63f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,    0.f,    0.f,    0.f,    1.f,   0.f,    0.f,   0.f,   0.f, 0.f}},
    // AD Knight, a rifle, Run
    {401020, {1.66f, 1.99f, -0.45f, 3.7f, -8.9f, 2.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f,  -0.9f, 0.f,  -0.58f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Dazzle Shield
    {401050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -2.95f, 2.18f, 4.58f, 0.f, 0.f, 0.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Shove, wind-up
    {401200,
     {-3.26f, -1.2f, -3.67f, -17.4f, -21.7f, 72.7f, 0.f, 0.f,  0.f,  0.f, 0.f, 0.f, 0.89f, -1.67f, 0.2f, 0.f, 0.f,
      0.f,    0.f,   -5.f,   0.f,    0.f,    0.f,   0.f, 0.5f, 1.2f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,  0.f}},
    // AD Knight, a one-handed melee weapon, Idle / Carry
    {402000, {8.48f, 4.07f, 2.06f, -46.6f, -68.7f, 6.2f,  4.16f,  -2.48f, -0.17f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,    -0.96f, 0.12f, -0.27f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Ready
    {402010, {8.68f, 2.81f, 10.8f, 16.2f, 0.f,    0.f,   3.45f,  -2.23f, -1.45f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   -0.73f, 0.28f, -0.62f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Run
    {402020, {3.48f, 1.66f,  7.25f,  31.8f,  0.f, 0.f, -2.7f, 2.35f, 0.77f, 0.f, 0.f,
              0.f,   -0.62f, -0.43f, -0.31f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // AD Knight, a one-handed melee weapon, Dazzle Shield
    {402050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.32f, -3.f, 1.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, two guns, Idle / Carry
    {406000, {4.26f,  5.71f,  -4.07f, 5.4f,   3.9f,   13.8f, 4.47f, -4.99f, -3.47f, -7.1f, 20.5f,
              -13.6f, -0.45f, -0.75f, -0.22f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, two guns, Aim
    {406010, {2.05f, 5.42f, 5.62f,  0.7f,   1.6f,   -1.5f, 4.5f,   -3.06f, 6.63f, 14.6f, 1.5f,
              0.2f,  0.08f, -0.29f, -0.58f, -0.07f, 0.43f, -0.87f, 0.f,    0.f,   0.f}},
    // AD Knight, two guns, Dazzle Shield
    {406050, {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -3.46f, -1.82f, 0.72f, 30.4f, 0.f,
              0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // AD Knight, every weapon (the shared Pickup), Pickup
    {407030, {3.51f, 2.86f, 3.47f,  -54.5f, 48.8f, 68.5f, 7.83f,  -7.42f, -5.44f, 0.f,  0.f,
              -0.3f, 0.83f, -0.26f, 0.49f,  -0.8f, 0.35f, -0.48f, 25.5f,  23.7f,  24.3f}},
    // AD Knight, every weapon (the shared Pickup), Cast
    {407040,
     {9.43f, 2.63f, -1.22f, -41.f, 20.7f, 25.6f, 16.2f, -13.1f, 12.79f, -163.7f, 74.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,   0.f,   0.f,    0.f,   0.f,   0.f,   0.f,   0.f,    0.f,    0.f,     2.f,   0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Idle / Carry
    {417000, {2.97f, 6.89f,  -3.06f, 0.f,    14.6f,  0.f,   2.47f,  -1.99f, -2.84f, 0.f, 0.f,
              0.f,   -0.25f, -0.92f, -0.31f, -0.24f, 0.95f, -0.19f, 0.f,    0.f,    0.f, 0.f,
              0.f,   0.f,    0.f,    5.3f,   0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // AD Knight, a pistol, Aim
    {417010,
     {3.21f,  7.56f, 7.81f, -2.1f, 5.3f,  -1.8f,  0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.21f, -0.55f, -0.77f, 0.4f, 0.71f,
      -0.58f, 0.f,   0.f,   0.f,   0.54f, -1.26f, 1.18f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a pistol, Run
    {417020, {5.75f, 4.09f, 5.73f, 29.1f, 0.f,   0.f,    -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
              0.32f, 0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Dazzle Shield
    {417050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -1.89f, -2.71f, 2.31f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Idle / Carry
    {418000,
     {13.82f, 5.39f, 7.91f, -41.1f, 35.4f, 86.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, 0.67f, 0.74f,
      -0.05f, 0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a shoulder launcher, Aim
    {418010,
     {12.81f, 3.95f, 16.34f, -2.9f, 7.9f, 0.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Run
    {418020,
     {5.39f, -3.47f, 2.21f, -12.3f, -77.f, -27.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.61f, 0.73f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Dazzle Shield
    {418050, {-6.9f, 2.84f, -6.22f, 0.f, -24.1f, -33.6f, -1.65f, -3.79f, 3.11f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f, 0.f,    0.f,    0.f,    0.f,    0.f,   0.f}},
    // AD Knight, a shoulder launcher, Shove, wind-up
    {418200, {-5.32f, 0.08f, -2.f, -0.1f, -0.8f, 76.7f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -5.f, 0.f,   2.99f, -3.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Bayonet Thrust, draw back
    {418210, {-20.06f, -2.26f, -23.2f, -4.3f,  0.8f, -11.1f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f,    0.f, -14.f, -7.f, -3.f}},
    // AD Knight, a sprayer, Aim
    {419010,
     {7.97f,  0.46f, 2.89f, 0.3f, 0.1f,  2.7f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.01f, -0.98f, -0.25f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,  0.71f, -1.56f, -2.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a sprayer, Run
    {419020, {2.7f, 1.38f, -1.42f, 0.f, 0.f, 18.f, 0.f, 0.f,    0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f,   0.f,    0.f, 0.f, 0.f,  0.f, -10.8f, 22.f, 2.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Idle / Carry
    {420000, {15.41f, -5.35f, 4.52f,  -29.6f, 26.3f, 63.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f, 0.5f,
              3.71f,  0.39f,  87.f,   -73.f,  -12.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Aim
    {420010, {3.17f, 1.61f,  0.03f,  -1.6f,  -1.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.41f, -0.81f, -0.36f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
              1.45f, 0.f,    87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Shove, wind-up
    {420200,
     {0.8f, 3.28f, 3.09f, -39.9f, -41.1f, 70.1f,  0.9f,   0.78f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,   -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, the Widowmaker, Idle / Carry
    {421000, {11.23f, -2.42f, 2.71f,  -44.8f, 14.f,   72.7f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, 3.06f,
              0.99f,  0.74f,  0.4f,   -0.3f,  -68.7f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Aim
    {421010, {4.9f,   1.71f, 2.61f, -3.f, 0.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, -0.47f, -0.88f, -0.5f, 0.85f,
              -0.16f, 0.f,   0.f,   0.f,  1.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, the Widowmaker, Run
    {421020, {-1.45f, -2.54f, 0.42f, 5.f, -16.f, -6.8f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f, 1.54f, 0.f,   0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Shove, wind-up
    {421200, {-5.f, 0.f, -3.f, 0.f, 0.f, 80.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pole weapon, Idle / Carry
    {422000,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.36f, -0.45f, 0.07f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Aim
    {17010, {5.88f, 6.6f,  6.39f,  -1.8f,  1.8f,   -1.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.43f, 0.94f, -0.06f, 0.f, 0.f, 0.f, -0.35f,
             -2.5f, 1.9f,  23.2f,  -3.2f,  41.7f,  1.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Dazzle Shield
    {17050, {0.87f, 0.48f, -0.1f, 10.1f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a shoulder launcher, Aim
    {18010, {3.48f, 4.79f, 10.34f, -29.3f, 1.6f,  -1.f,  0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Dazzle Shield
    {18050, {0.81f, -2.53f, -0.94f, 14.5f, -1.9f, -5.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,   0.f,   0.f,  0.48f,  0.f,    0.f,  0.f}},
    // grunt, the laser cannon, Aim
    {20010, {-4.42f, 3.5f,  -4.46f, -1.4f,  -0.9f,  -1.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,    0.01f, -0.98f, -0.25f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
             1.45f,  0.f,   87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Ready
    {22010, {1.77f, -3.41f, -0.31f, 0.7f, 2.8f, 7.6f, 1.08f, -2.28f, -1.41f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Run
    {22020, {3.f, 0.44f, 4.04f, -0.8f, -8.2f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Overhead, wind-up
    {22140, {-4.78f, 2.37f, 3.11f, -14.5f, 3.f, 0.9f, 0.14f, -1.69f, 0.2f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f, 0.f,  0.f,   0.f,    0.f,  0.f}},
    // grunt, a pole weapon, Overhead, blow
    {22141, {11.68f, 5.43f, 3.67f, -28.3f, -6.2f, -17.f, 0.f, 0.39f, -1.35f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 1.536f, 1.f, 0.f}},
    // grunt, a pole weapon, Overhead, follow-through
    {22142, {6.51f, 3.27f, 2.77f, -28.8f, -14.7f, -8.8f, 2.6f, -1.59f, -1.73f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,    0.f,    0.f,   0.f,  0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Shove, wind-up
    {22200, {3.31f, 7.95f, 7.07f, 62.7f, 18.4f, 80.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, push
    {22201, {16.99f, 3.14f, 8.34f, 24.2f, 24.9f, 77.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, recover
    {22202, {5.71f, 4.42f, 7.22f, 41.7f, 31.6f, 74.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Idle
    {100000, {6.47f, 3.7f,   1.68f, 0.f,    0.f, 0.f, 3.59f, -7.08f, 0.05f, 0.f, 0.f,
              0.f,   -0.76f, -0.4f, -0.68f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Guard
    {100010, {7.76f, 3.09f,  5.26f, 0.f,    0.f, 0.f, 5.81f, -3.61f, 3.82f, 0.f, 0.f,
              0.f,   -0.14f, 0.2f,  -0.12f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Run
    {100020, {5.19f, 4.68f,  16.03f, 0.f,    0.f, 0.f, 7.63f, -1.27f, 18.25f, 0.f, 0.f,
              0.f,   -0.53f, -0.58f, -0.62f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, fists, Dazzle Shield
    {100050,
     {1.7f,  3.06f, -3.29f, 5.f, 3.4f, 67.5f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f, 0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Run
    {101020, {-0.16f, 5.82f, 2.53f, -19.f, 3.7f, 22.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,   0.f,   -1.f, -1.45f, -0.55f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Idle / Carry
    {102000, {8.25f, 5.65f,  3.09f,  -2.3f,  -51.2f, -5.7f, 7.74f, -6.68f, -3.42f, 0.f, 0.f,
              0.f,   -0.35f, -0.69f, -0.63f, 0.11f,  0.14f, 0.04f, 0.f,    0.f,    0.f}},
    // enforcer, a one-handed melee weapon, Ready
    {102010, {8.93f, 2.6f,   9.97f, -6.1f,  14.9f, 19.2f, 2.57f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.79f, 0.01f, -0.61f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Dazzle Shield
    {102050, {4.61f, 2.26f, -3.35f, 28.2f, 13.6f,  13.5f,  6.02f, -7.32f, -0.36f, 15.1f, -51.7f,
              5.1f,  0.f,   0.f,    0.f,   -0.39f, -0.48f, 0.19f, 0.f,    0.f,    0.f,   0.f,
              0.5f,  0.f,   0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f}},
    // enforcer, two melee weapons, Idle / Carry
    {105000, {5.23f, 2.34f, 0.58f, -10.6f, -13.4f, 0.6f,  6.13f,  -0.6f, -0.03f, 4.3f, -9.1f,
              -3.4f, -0.3f, 0.35f, -0.12f, -0.63f, 0.67f, -0.38f, 0.f,   0.f,    0.f}},
    // enforcer, two melee weapons, Ready
    {105010, {4.96f,  0.75f, 5.26f, 6.4f,   26.3f, 34.5f, 3.76f, 0.71f, 3.16f, -8.8f, 18.1f,
              -34.6f, -0.5f, 0.48f, -0.45f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Dazzle Shield
    {105050, {0.f,   0.f, 0.f, 0.f, 0.f, 0.f,  5.24f, -9.05f, 1.44f, 118.5f, 25.6f, -64.5f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.08f, 0.f, 0.f, 0.f, 0.f, 0.5f, 0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two guns, Idle / Carry
    {106000, {6.78f,  6.13f,  -3.82f, 0.3f,   21.6f,  16.4f, 7.3f,  -5.19f, -2.37f, -15.5f, 18.5f,
              -22.3f, -0.75f, 0.09f,  -0.41f, -0.74f, 0.67f, -0.4f, 0.f,    0.f,    0.f}},
    // enforcer, two guns, Aim
    {106010, {8.58f, 3.33f,  3.89f, -0.1f, 1.2f,  -0.9f, 7.79f,  -0.46f, 3.46f, 0.f, 1.1f,
              -0.5f, -0.24f, 0.41f, -0.8f, 0.01f, 0.84f, -0.55f, 0.f,    0.f,   0.f}},
    // enforcer, two guns, Run
    {106020, {0.41f,  2.91f,  -1.31f, -14.2f, 3.6f,  28.3f, 1.34f, -2.7f, -1.71f, 0.f, 0.f,
              -27.5f, -1.12f, -0.44f, -0.42f, 0.18f, 0.52f, 0.01f, 0.f,   0.f,    0.f}},
    // enforcer, two guns, Dazzle Shield
    {106050, {0.f,    0.f, 0.f, 0.f, 0.f,    0.f,   5.43f, -7.77f, 3.05f, 103.4f, 27.2f,
              -55.9f, 0.f, 0.f, 0.f, -0.06f, 0.04f, 0.25f, 0.f,    0.f,   0.f}},
    // enforcer, a pistol, Idle / Carry
    {117000, {5.49f,  3.17f, -4.49f, 0.f,    0.f,    0.f,   2.06f,  -1.69f, -4.34f, 0.f, 0.f,
              -37.4f, -0.8f, -0.55f, -0.19f, -0.64f, 0.75f, -0.14f, 0.f,    0.f,    0.f}},
    // enforcer, a pistol, Aim
    {117010, {9.37f, 5.59f, 6.45f, 3.f,    2.1f,   -1.7f, -2.2f,  0.7f, -2.92f, 0.f, 6.6f,
              0.f,   0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,  0.f,    0.f}},
    // enforcer, a pistol, Run
    {117020, {-0.25f, 4.12f, -1.55f, -0.3f, 13.f,  2.6f,  0.f, -1.53f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,    0.f,   2.21f, 3.78f, 0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Idle / Carry
    {118000, {5.08f, 4.17f,  -0.69f, -15.1f, -17.2f, 30.2f, 2.f,    -6.36f, -5.19f, 0.f, 0.f,
              0.f,   -1.02f, -0.36f, -1.05f, 0.15f,  0.89f, -0.42f, 0.f,    0.f,    0.f, 10.74f,
              1.67f, 0.28f,  -44.3f, 0.f,    0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Aim
    {118010, {10.34f, 9.18f, 14.3f, 2.9f,   4.4f,  -2.8f, 26.86f, -18.57f, 12.05f, 0.f, 0.f,
              0.f,    0.45f, -0.7f, -0.55f, 0.68f, 0.67f, -0.3f,  0.f,     0.f,    0.f, 7.38f,
              0.f,    4.9f,  0.f,   0.f,    0.f,   1.f,   0.f,    0.f,     0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Run
    {118020, {0.66f, 0.f, 0.f, 0.f, 0.f, 0.f, 2.36f, -0.49f, -1.83f, 0.f, 0.f, 0.f, -0.03f, 0.f, -0.03f, -0.2f, 0.11f,
              0.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f, 1.f, 0.f, 0.f,    0.f, 0.f,    0.f}},
    // enforcer, a shoulder launcher, Dazzle Shield
    {118050,
     {-2.8f, 2.66f, -5.58f, 5.2f, 2.9f, 56.6f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f,  0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, wind-up
    {118200, {-10.4f, 0.06f,  -3.52f, 0.f,    0.f,    80.f,   -21.35f, 12.33f, 2.38f, 0.f, 0.f,
              10.8f,  -0.41f, 0.11f,  -0.35f, -0.19f, -0.13f, -0.38f,  0.f,    -5.f,  0.f, -13.06f,
              -9.04f, -3.59f, 0.f,    0.f,    0.f,    2.f,    0.f,     0.f,    0.f,   0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, push
    {118201,
     {10.f, 0.f, -1.1f, 0.f, 0.f,     85.f,    -3.27f, 8.67f, 0.82f,  0.f, 0.f, 0.f, 0.f, 0.58f, -0.89f, 0.f, 0.f,
      0.f,  0.f, 12.f,  0.f, -21.42f, -13.82f, -4.76f, 0.f,   125.2f, 0.f, 2.f, 0.f, 0.f, 0.f,   0.f,    0.f}},
    // enforcer, a shoulder launcher, Shove, recover
    {118202, {-3.64f,  6.44f, -3.84f, -2.1f, 1.5f,  70.f,   -12.19f, 10.15f, -0.44f, -1.3f, 0.f,
              0.f,     0.f,   0.f,    0.f,   0.03f, -0.05f, -0.04f,  0.f,    5.f,    0.f,   0.f,
              -11.55f, 0.f,   0.f,    0.f,   0.f,   2.f,    0.f,     0.f,    0.f,    0.f,   0.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, draw back
    {118210, {-9.01f, -0.08f, -11.99f, 0.f,    -8.f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, extension
    {118211, {22.36f, 0.54f, -20.84f, 1.1f, -14.2f, -20.5f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f,  0.f,    0.f,    0.f, 15.3f, 18.3f, 4.9f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, follow-through
    {118212, {28.33f, 0.64f, -14.93f, 0.f, -7.3f, 0.f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,   0.f, 0.f, 13.9f, 23.8f, 5.7f}},
    // enforcer, a sprayer, Aim
    {119010, {14.39f, 6.06f, 6.85f, 3.1f,   2.3f,   -1.8f, 3.56f,  -2.37f, -2.49f, 0.f, 19.9f,
              0.f,    0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,    0.f,    0.f}},
    // enforcer, a sprayer, Run
    {119020,
     {6.76f, 2.65f, -0.45f, 0.f, 0.f,    0.f,    0.f,  0.f,    0.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, 0.1f,
      0.44f, 0.f,   0.f,    0.f, 25.87f, -1.55f, -4.f, -20.4f, 65.f, -30.8f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Aim
    {120010,
     {-1.61f, 6.61f, -4.18f, 3.5f, -0.4f,  -2.5f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.45f, -0.7f, -0.55f, -0.83f, 0.1f,
      -0.55f, 0.f,   0.f,    0.f,  -7.29f, -5.96f, -1.16f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // enforcer, a pole weapon, Idle / Carry
    {122000,
     {1.21f, 0.f, 0.f, 0.f, 0.f, 3.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pole weapon, Ready
    {122010, {-0.61f, -0.31f, -2.62f, 0.f, 0.f, 0.f, 3.42f, -4.88f, -2.58f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, wind-up
    {122140, {6.86f, -6.29f, 1.51f, -25.5f, 14.3f, 26.9f, 0.09f, -2.59f, -1.85f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f,    0.f,   0.f,   0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, blow
    {122141, {22.39f, 1.28f, 6.16f, -16.6f, -25.f, 4.3f, 0.f, 0.f, 0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,   0.f,  0.f, 0.f, 20.7f, 0.f}},
    // enforcer, a pole weapon, Overhead, follow-through
    {122142, {22.42f, 0.49f, 9.54f,  -7.8f, -19.9f, -0.5f, 0.f, 0.f,  0.f,   0.f, 0.f,
              0.f,    0.f,   -0.02f, 0.f,   0.f,    0.f,   0.f, 1.4f, 14.2f, 3.5f}},
    // knight, fists, Dazzle Shield
    {200050,
     {5.2f,  5.5f, -1.3f, 11.2f, -28.2f, 83.5f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,  0.f,   0.f,   0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Idle / Carry
    {201000, {10.12f, 2.43f,  7.36f, -23.8f, -9.f,   49.4f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.99f, 0.56f, -1.07f, -0.41f, 0.54f, -0.74f, 0.f, 0.f, 0.f, -0.86f,
              -1.82f, -1.06f, 0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Aim
    {201010,
     {11.85f, 7.46f, 12.16f, 15.9f, 3.6f,   -2.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, -0.48f, 0.78f, -0.39f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   -3.87f, -2.03f, -1.3f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a rifle, Run
    {201020, {-0.58f, 1.89f, 3.45f, 5.3f, -10.1f, -17.2f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,  -0.9f,  0.f,    -0.58f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Dazzle Shield
    {201050,
     {-6.54f, 0.56f, -6.89f, 28.4f, 13.9f, -17.7f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,   0.f,   0.16f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, wind-up
    {201200, {-4.39f, -4.82f, -4.37f, -16.9f,  -26.2f, 83.8f, 11.91f, -6.18f, 13.91f, 0.f, 4.7f,
              0.f,    0.78f,  -1.62f, -0.04f,  0.f,    0.f,   0.f,    0.f,    -5.f,   0.f, 1.09f,
              -0.38f, 0.6f,   -12.4f, -159.2f, -9.4f,  0.f,   0.f,    0.f,    0.01f,  1.f, 0.f}},
    // knight, a rifle, Shove, push
    {201201, {4.04f, -2.91f, -4.56f, -40.f, -88.9f, 64.8f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    12.f,   0.f,   1.26f,  1.27f, 0.03f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, recover
    {201202, {-6.23f, -1.77f, -5.6f, -20.1f, -15.f, 67.3f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,    0.f,    5.f,   0.f,    1.28f, 0.f,   -4.01f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 2.99f, 1.f, 0.f}},
    // knight, a rifle, Bayonet Thrust, draw back
    {201210, {-8.44f, -5.64f, -8.36f, 4.9f,   10.5f, 20.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f, -0.14f, 0.f,   0.f,   0.f, -14.f, -7.f, -3.f}},
    // knight, a rifle, Bayonet Thrust, extension
    {201211, {6.59f, -5.77f, -2.64f, 5.3f, -26.3f, -18.3f, 0.f,    0.f,   0.f,   0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  -0.09f, -0.21f, -0.62f, 16.2f, 26.7f, 7.4f}},
    // knight, a rifle, Bayonet Thrust, follow-through
    {201212, {8.6f, -6.25f, -1.61f, -0.6f, -35.2f, -20.6f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,  0.f,    0.f,    0.f,   0.f,    0.f,    0.f, 15.3f, 35.f, 8.8f}},
    // knight, a one-handed melee weapon, Dazzle Shield
    {202050,
     {6.49f, -0.57f, -0.92f, -3.8f, 0.5f, 14.4f, -0.96f, -6.03f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,    0.f,    0.f,   0.f,  0.15f, 0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Backhand, blow
    {202171, {1.73f, -9.4f, -7.62f, 8.4f,   30.5f, 25.4f, 1.35f, 4.08f, -2.93f, 0.f, 0.f,
              0.f,   0.26f, -1.03f, -0.25f, 0.f,   0.f,   0.f,   0.f,   0.f,    0.f}},
    // knight, a one-handed melee weapon, Backhand, follow-through
    {202172, {4.79f, -10.16f, -22.66f, 12.1f,  32.6f, 78.9f, 0.f, -4.74f, 3.19f, 0.f, 0.f,
              0.f,   -0.66f,  -0.42f,  -0.72f, 0.f,   0.f,   0.f, 0.f,    0.f,   0.f}},
    // knight, two melee weapons, Idle / Carry
    {205000, {3.27f, 2.85f, -3.19f, -27.8f, -25.1f, 4.1f, 2.09f, 3.21f, -0.84f, 28.1f, -25.1f,
              9.3f,  0.f,   0.f,    0.f,    0.f,    0.f,  0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Ready
    {205010, {8.56f, -0.91f, 7.61f,  25.4f,  6.5f, 13.6f, 6.47f, 4.9f, 8.38f, -29.4f, -5.f,
              -3.5f, -0.28f, -0.55f, -0.79f, 0.f,  0.f,   0.f,   0.f,  0.f,   0.f}},
    // knight, two melee weapons, Run
    {205020, {10.56f, 1.06f, 9.92f, -6.8f, -47.4f, -2.2f, 8.47f, -3.23f, 10.69f, 18.8f, -46.6f,
              7.1f,   0.f,   0.f,   0.f,   -0.55f, 0.78f, -0.3f, 0.f,    0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, wind-up
    {205190, {5.75f, 9.73f, 11.66f, -41.6f, 68.f, -82.5f, 1.91f, -8.2f, 11.83f, 31.7f, 59.5f,
              52.4f, 1.19f, 0.33f,  -0.18f, 0.f,  0.f,    0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, blow
    {205191, {-5.74f, -0.72f, -16.44f, -112.7f, -34.6f, -27.9f, -1.6f, -2.56f, -17.11f, 100.2f, -27.8f,
              23.5f,  0.17f,  -0.77f,  0.61f,   0.f,    0.f,    0.f,   0.f,    0.f,     0.f}},
    // knight, two melee weapons, Dual Strike, follow-through
    {205192, {-3.66f, -10.88f, -22.1f, -15.1f, 41.3f,  -68.2f, -4.63f, 10.67f, -22.49f, 27.7f, 49.7f,
              53.2f,  -0.26f,  -0.92f, -0.31f, -0.54f, 0.32f,  -0.78f, 0.f,    0.f,     0.f}},
    // knight, two guns, Idle / Carry
    {206000, {4.19f,  8.74f,  -4.22f, 5.4f,  3.9f,   13.8f, 5.16f, -4.43f, -4.41f, -7.1f, 20.5f,
              -13.6f, -0.78f, -0.55f, -0.3f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // knight, two guns, Run
    {206020, {0.11f, 0.11f,  4.83f, 0.3f,   0.f, 0.f, -4.28f, -2.07f, 2.12f, 0.f, 0.f,
              0.f,   -0.05f, 0.49f, -0.31f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // knight, two guns, Dazzle Shield
    {206050, {-1.27f, 1.68f, 0.55f, 0.f, 0.f,  26.1f,  1.66f,  -5.89f, 3.75f, 75.3f, 42.8f,
              -89.9f, 0.f,   0.f,   0.f, 0.3f, -0.11f, -0.26f, 0.f,    0.f,   0.f}},
    // knight, a pistol, Run
    {217020,
     {-0.04f, 0.53f, 1.37f, -5.1f, -5.3f, -1.8f,  -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
      0.32f,  0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Dazzle Shield
    {217050, {-5.73f, -4.85f, -2.15f, -24.9f, 41.2f, 34.2f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f,
              0.f,    0.01f,  0.61f,  0.01f,  -0.3f, -0.03f, 0.53f,  0.f,   0.f,    0.f, 0.f,
              0.16f,  0.f,    0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f}},
    // knight, a pistol, Shove, wind-up
    {217200,
     {-0.63f, -0.04f, -1.5f, 0.f, 15.5f, 0.f, 10.82f, -6.3f, 14.46f, -70.f, 27.1f, -96.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,    8.f,    -3.f,  0.f, 0.f,   0.f, 0.f,    0.f,   0.f,    0.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Bayonet Thrust, draw back
    {217210, {-11.12f, -2.55f, -10.03f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // knight, a shoulder launcher, Idle / Carry
    {218000,
     {10.8f,  3.82f, 9.14f, -36.f, 22.f,  58.8f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.52f, -0.8f, -0.53f, 0.02f, 0.59f,
      -0.87f, 0.f,   0.f,   0.f,   0.57f, -2.15f, -2.07f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Aim
    {218010,
     {5.83f,  5.94f, 12.1f, -2.8f, 3.1f,   -1.9f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,   -0.14f, -1.21f, -3.77f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Run
    {218020,
     {1.09f, -1.77f, 0.35f, -3.4f, -39.8f, -17.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.7f, 1.24f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,   0.f,    0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Dazzle Shield
    {218050,
     {-5.71f, 2.01f, -5.42f, -8.f, -26.5f, 3.9f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,  0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Idle / Carry
    {219000,
     {11.03f, 8.96f, 9.77f, -33.f, 19.8f,  59.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, -0.34f, 0.8f,
      -0.82f, 0.f,   0.f,   0.f,   -0.72f, -4.1f, -2.33f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // knight, the laser cannon, Shove, wind-up
    {220200,
     {0.4f, -3.24f, 3.28f, -35.7f, -42.8f, 74.2f,  0.9f,   0.87f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,    -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, the laser cannon, Shove, push
    {220201,
     {12.89f, -3.53f, 10.53f, -56.5f, -61.5f, 70.9f, 0.f,    0.f, 0.f,  0.f, 0.f, 0.f, 0.12f, 0.49f, -0.62f, 0.f, 0.f,
      0.f,    0.f,    12.f,   0.f,    -0.16f, 0.33f, -0.52f, 0.f, 0.5f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, the Widowmaker, Idle / Carry
    {221000, {11.1f, 0.04f,  6.24f,  -40.4f, 15.2f,  56.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, -0.29f,
              -0.4f, -0.46f, 0.5f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Run
    {221020, {-1.45f, -2.84f, 0.42f, -1.3f, -7.6f, -5.f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f,   1.54f, 0.f,  0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Shove, wind-up
    {221200, {-5.f, 0.f, -3.f, 0.f, 0.f,   80.f,  0.f,    0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 1.05f, -2.7f, -1.21f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pole weapon, Ready
    {222010, {1.77f, -3.61f, -0.31f, 0.7f, 2.8f, 7.6f, 1.31f, -2.12f, -1.63f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // knight, a pole weapon, Overhead, wind-up
    {222140, {-5.16f, -1.04f, 4.18f, 21.3f, 14.2f, 40.4f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    0.06f,  1.94f, -0.2f, 0.f,   0.f,   0.f, -30.3f, 0.f, 0.f}},
    // knight, a pole weapon, Overhead, blow
    {222141, {10.05f, 5.81f, 5.57f, -33.6f, 9.3f, -38.3f, -7.86f, -0.81f, 2.54f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,  0.f,    0.f,    26.6f,  0.f,   0.f}},
    // death knight, fists, Dazzle Shield
    {300050,
     {10.1f, 8.31f, -3.95f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.18f, -0.1f, 0.07f, 1.06f, 0.f,
      0.55f, 0.f,   0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // death knight, a rifle, Dazzle Shield
    {301050,
     {-1.58f, 7.47f, -8.04f, 26.f, -52.9f, -78.1f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,    0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Bayonet Thrust, draw back
    {301210, {-5.69f, -5.89f, -10.78f, 2.7f,   -4.8f, 5.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,   0.f,  0.f, -14.f, -7.f, -3.f}},
    // death knight, a rifle, Bayonet Thrust, extension
    {301211, {14.92f, -13.f, -13.79f, 2.f, -20.2f, -8.5f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,    0.f,   0.f, 15.f, 15.f, 4.f}},
    // death knight, a rifle, Bayonet Thrust, follow-through
    {301212, {15.45f, -14.52f, -9.83f, -2.4f, -19.6f, -13.6f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,     0.f,    0.f,   0.f,    0.f,    0.f, 13.f, 13.f, 3.f}},
    // death knight, a one-handed melee weapon, Dazzle Shield
    {302050, {20.13f, 10.73f, -29.04f, 14.3f, -6.8f, 65.1f, 4.69f, -7.f, 2.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.55f,  0.f,    0.f,     0.f,   0.f,   0.5f,  0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, two guns, Dazzle Shield
    {306050,
     {0.3f,  2.02f, -2.36f, 0.f, 0.f, 0.f,  5.82f, -10.37f, 2.96f, 94.1f, 33.9f, -61.f, 0.f, 0.f, 0.f, -0.03f, -0.02f,
      0.93f, 0.f,   0.f,    0.f, 0.f, 0.5f, 0.f,   0.f,     0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // death knight, a pistol, Dazzle Shield
    {317050,
     {10.03f, -0.08f, -7.98f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,    0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Dazzle Shield
    {318050,
     {-8.52f, 5.82f, -33.17f, 8.2f, -14.1f, -37.3f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,     0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Idle / Carry
    {319000, {18.79f, -0.9f,  1.36f,  -16.4f, 26.7f, 68.1f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Run
    {319020, {2.42f, 5.85f, 5.87f, 13.7f, 12.6f, 19.4f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   2.4f,  0.08f, -0.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Idle / Carry
    {401000,
     {14.18f, 3.56f, 10.26f, -53.3f, 18.f, 86.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.18f, -0.66f, -0.62f, -0.41f, 0.54f,
      -0.74f, 0.f,   0.f,    0.f,    0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a rifle, Aim
    {401010, {14.55f, 6.55f,  12.75f, -7.f,   3.3f,   -1.6f, 1.98f,  -1.3f, 1.23f, 0.f, 0.f,
              0.f,    -0.08f, -0.44f, -0.67f, -0.59f, 0.66f, -0.63f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,    0.f,    0.f,    0.f,    1.f,   0.f,    0.f,   0.f,   0.f, 0.f}},
    // AD Knight, a rifle, Run
    {401020, {1.66f, 1.99f, -0.45f, 3.7f, -8.9f, 2.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f,  -0.9f, 0.f,  -0.58f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Dazzle Shield
    {401050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -2.95f, 2.18f, 4.58f, 0.f, 0.f, 0.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Shove, wind-up
    {401200,
     {-3.26f, -1.2f, -3.67f, -17.4f, -21.7f, 72.7f, 0.f, 0.f,  0.f,  0.f, 0.f, 0.f, 0.89f, -1.67f, 0.2f, 0.f, 0.f,
      0.f,    0.f,   -5.f,   0.f,    0.f,    0.f,   0.f, 0.5f, 1.2f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,  0.f}},
    // AD Knight, a one-handed melee weapon, Idle / Carry
    {402000, {8.48f, 4.07f, 2.06f, -46.6f, -68.7f, 6.2f,  4.16f,  -2.48f, -0.17f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,    -0.96f, 0.12f, -0.27f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Ready
    {402010, {8.68f, 2.81f, 10.8f, 16.2f, 0.f,    0.f,   3.45f,  -2.23f, -1.45f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   -0.73f, 0.28f, -0.62f, 0.f,    0.f,    0.f}},
    // AD Knight, a one-handed melee weapon, Run
    {402020, {3.48f, 1.66f,  7.25f,  31.8f,  0.f, 0.f, -2.7f, 2.35f, 0.77f, 0.f, 0.f,
              0.f,   -0.62f, -0.43f, -0.31f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // AD Knight, a one-handed melee weapon, Dazzle Shield
    {402050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.32f, -3.f, 1.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, two guns, Idle / Carry
    {406000, {4.26f,  5.71f,  -4.07f, 5.4f,   3.9f,   13.8f, 4.47f, -4.99f, -3.47f, -7.1f, 20.5f,
              -13.6f, -0.45f, -0.75f, -0.22f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, two guns, Aim
    {406010, {2.05f, 5.42f, 5.62f,  0.7f,   1.6f,   -1.5f, 4.5f,   -3.06f, 6.63f, 14.6f, 1.5f,
              0.2f,  0.08f, -0.29f, -0.58f, -0.07f, 0.43f, -0.87f, 0.f,    0.f,   0.f}},
    // AD Knight, two guns, Dazzle Shield
    {406050, {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -3.46f, -1.82f, 0.72f, 30.4f, 0.f,
              0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // AD Knight, every weapon (the shared Pickup), Pickup
    {407030, {3.51f, 2.86f, 3.47f,  -54.5f, 48.8f, 68.5f, 7.83f,  -7.42f, -5.44f, 0.f,  0.f,
              -0.3f, 0.83f, -0.26f, 0.49f,  -0.8f, 0.35f, -0.48f, 25.5f,  23.7f,  24.3f}},
    // AD Knight, every weapon (the shared Pickup), Cast
    {407040,
     {9.43f, 2.63f, -1.22f, -41.f, 20.7f, 25.6f, 16.2f, -13.1f, 12.79f, -163.7f, 74.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,   0.f,   0.f,    0.f,   0.f,   0.f,   0.f,   0.f,    0.f,    0.f,     2.f,   0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Idle / Carry
    {417000, {2.97f, 6.89f,  -3.06f, 0.f,    14.6f,  0.f,   2.47f,  -1.99f, -2.84f, 0.f, 0.f,
              0.f,   -0.25f, -0.92f, -0.31f, -0.24f, 0.95f, -0.19f, 0.f,    0.f,    0.f, 0.f,
              0.f,   0.f,    0.f,    5.3f,   0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // AD Knight, a pistol, Aim
    {417010,
     {3.21f,  7.56f, 7.81f, -2.1f, 5.3f,  -1.8f,  0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.21f, -0.55f, -0.77f, 0.4f, 0.71f,
      -0.58f, 0.f,   0.f,   0.f,   0.54f, -1.26f, 1.18f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a pistol, Run
    {417020, {5.75f, 4.09f, 5.73f, 29.1f, 0.f,   0.f,    -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
              0.32f, 0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pistol, Dazzle Shield
    {417050,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -1.89f, -2.71f, 2.31f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Idle / Carry
    {418000,
     {13.82f, 5.39f, 7.91f, -41.1f, 35.4f, 86.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, 0.67f, 0.74f,
      -0.05f, 0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a shoulder launcher, Aim
    {418010,
     {12.81f, 3.95f, 16.34f, -2.9f, 7.9f, 0.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Run
    {418020,
     {5.39f, -3.47f, 2.21f, -12.3f, -77.f, -27.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.61f, 0.73f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, a shoulder launcher, Dazzle Shield
    {418050, {-6.9f, 2.84f, -6.22f, 0.f, -24.1f, -33.6f, -1.65f, -3.79f, 3.11f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f, 0.f,    0.f,    0.f,    0.f,    0.f,   0.f}},
    // AD Knight, a shoulder launcher, Shove, wind-up
    {418200, {-5.32f, 0.08f, -2.f, -0.1f, -0.8f, 76.7f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -5.f, 0.f,   2.99f, -3.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Bayonet Thrust, draw back
    {418210, {-20.06f, -2.26f, -23.2f, -4.3f,  0.8f, -11.1f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f, -0.14f, 0.f,  0.f,    0.f, -14.f, -7.f, -3.f}},
    // AD Knight, a sprayer, Aim
    {419010,
     {7.97f,  0.46f, 2.89f, 0.3f, 0.1f,  2.7f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.01f, -0.98f, -0.25f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,  0.71f, -1.56f, -2.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a sprayer, Run
    {419020, {2.7f, 1.38f, -1.42f, 0.f, 0.f, 18.f, 0.f, 0.f,    0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f,   0.f,    0.f, 0.f, 0.f,  0.f, -10.8f, 22.f, 2.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Idle / Carry
    {420000, {15.41f, -5.35f, 4.52f,  -29.6f, 26.3f, 63.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f, 0.5f,
              3.71f,  0.39f,  87.f,   -73.f,  -12.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Aim
    {420010, {3.17f, 1.61f,  0.03f,  -1.6f,  -1.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.41f, -0.81f, -0.36f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
              1.45f, 0.f,    87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the laser cannon, Shove, wind-up
    {420200,
     {0.8f, 3.28f, 3.09f, -39.9f, -41.1f, 70.1f,  0.9f,   0.78f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,   -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD Knight, the Widowmaker, Idle / Carry
    {421000, {11.23f, -2.42f, 2.71f,  -44.8f, 14.f,   72.7f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, 3.06f,
              0.99f,  0.74f,  0.4f,   -0.3f,  -68.7f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Aim
    {421010, {4.9f,   1.71f, 2.61f, -3.f, 0.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, -0.47f, -0.88f, -0.5f, 0.85f,
              -0.16f, 0.f,   0.f,   0.f,  1.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, the Widowmaker, Run
    {421020, {-1.45f, -2.54f, 0.42f, 5.f, -16.f, -6.8f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f, 1.54f, 0.f,   0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, the Widowmaker, Shove, wind-up
    {421200, {-5.f, 0.f, -3.f, 0.f, 0.f, 80.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a pole weapon, Idle / Carry
    {422000,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.36f, -0.45f, 0.07f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a chainsaw, Ready
    {4010, {8.9f, -1.17f, 2.89f, 0.f, -56.9f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,  0.f,    0.f,   0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a chainsaw, Run
    {4020, {3.81f, -0.15f, 1.55f, 0.f, -77.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.f,    0.f,   0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a chainsaw, Saw Thrust, wind-up
    {4180, {0.2f, -7.05f, 8.47f, -0.9f, 11.1f, 6.8f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,  0.f,    0.f,   0.f,   0.f,   0.f,  0.f, 0.f, 0.f, 0.f}},
    // grunt, a chainsaw, Saw Thrust, blow
    {4181, {7.66f, 0.06f, 0.02f, 0.f, 18.9f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f,
            0.f,   0.f,   0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 12.5f, 0.f}},
    // grunt, a chainsaw, Saw Thrust, follow-through
    {4182, {-1.39f, -2.27f, -5.12f, -13.2f, 84.6f, 15.1f, 0.f, 0.f, 0.f,   0.f, 0.f,
            0.f,    0.f,    0.f,    0.f,    0.f,   0.f,   0.f, 0.f, -9.5f, 0.f}},
    // grunt, a chainsaw, Shove, wind-up
    {4200, {-5.f, 0.f, -3.f, 0.f, 0.f, 80.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,  0.f, -5.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a chainsaw, Shove, push
    {4201, {10.f, 0.f, -1.f, 0.f, 0.f, 85.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,  0.f, 12.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a chainsaw, Shove, recover
    {4202, {3.f, 0.f, -2.f, 0.f, 0.f, 70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f, 0.f, 5.f,  0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Ready
    {5010, {4.62f, -2.16f, 7.14f, -3.5f, 11.4f, 14.9f, 5.19f, 3.68f, 8.85f, 11.4f, 11.9f,
            12.5f, 0.f,    0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f}},
    // grunt, two melee weapons, Run
    {5020, {6.53f,  0.83f, 6.98f, -40.4f, -29.f, 20.2f, 7.1f, -0.45f, 7.57f, 33.f, -43.1f,
            -11.4f, 0.f,   0.f,   0.f,    0.f,   0.f,   0.f,  0.f,    0.f,   0.f}},
    // grunt, two melee weapons, Dazzle Shield
    {5050, {0.f,       3.1973f, 0.f, 21.3203f, 0.f,     0.f,     -2.2608f, -7.2574f, 2.1735f, 87.2981f, 80.404f,
            -66.2663f, 0.f,     0.f, 0.f,      0.2962f, 0.0891f, 0.3414f,  0.f,      0.f,     0.f,      0.f,
            0.25f,     0.f,     0.f, 0.f,      0.f,     0.f,     0.f,      0.f,      0.f,     0.f,      0.f}},
    // grunt, two melee weapons, Overhead, wind-up
    {5140,
     {0.f, 0.f, 0.f, 0.f, 0.f, -33.9f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -3.8f, 0.f, 0.f}},
    // grunt, two melee weapons, Overhead, blow
    {5141, {-0.39f, 2.89f, -0.31f, 19.2f,  -20.5f, 9.6f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,    0.34f, -0.58f, -0.74f, 0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Overhead, follow-through
    {5142, {-2.4f, 3.85f, -12.27f, 50.8f,  -28.6f, -43.4f, 0.f, 0.f,  0.f, 0.f, 0.f,
            0.f,   0.07f, -0.98f,  -0.22f, 0.f,    0.f,    0.f, 9.4f, 0.f, 0.f}},
    // grunt, two melee weapons, Diagonal, wind-up
    {5150, {4.36f, -11.86f, -2.61f, 26.9f, 30.4f, 33.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.f,     0.f,    0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Diagonal, blow
    {5151, {0.81f, 2.77f, -3.87f, 14.4f, 5.5f, 8.1f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.f,   0.f,    0.f,   0.f,  0.f,  0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Diagonal, follow-through
    {5152, {0.18f, 4.94f, -12.13f, 16.6f, -14.f, -10.6f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.42f, -0.88f,  0.22f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Horizontal, wind-up
    {5160, {4.48f, -5.52f, -3.81f, 27.5f, 80.8f, 7.7f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.f,    0.f,    0.f,   0.f,   0.f,  0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Horizontal, blow
    {5161, {3.5f, 1.72f, -8.35f, 3.4f, -5.5f, -18.6f, 0.f, 0.f,   0.f, 0.f, 0.f,
            0.f,  0.f,   0.f,    0.f,  0.f,   0.f,    0.f, 15.4f, 0.f, 0.f}},
    // grunt, two melee weapons, Horizontal, follow-through
    {5162, {5.3f, 4.77f, -12.7f, -44.1f, 60.f, -5.8f, 0.f, 0.f,  0.f, 0.f, 0.f,
            0.f,  0.25f, -0.97f, -0.07f, 0.f,  0.f,   0.f, 7.9f, 0.f, 0.f}},
    // grunt, two melee weapons, Backhand, wind-up
    {5170, {4.89f, -0.02f, -5.7f, 27.2f, 10.7f, -20.5f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.f,    0.f,   0.f,   0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Backhand, blow
    {5171, {4.15f, -4.95f, -7.49f, 30.2f, 2.2f, -14.8f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,   0.11f,  -0.95f, 0.29f, 0.f,  0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Backhand, follow-through
    {5172, {-7.69f, -10.93f, -16.98f, 20.9f,  -8.5f, -11.8f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f,    -0.53f,  -0.82f,  -0.23f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, two melee weapons, Dual Strike, wind-up
    {5190, {3.91f, 8.28f, 6.53f, -37.f, 53.4f, -54.f, 0.58f, -6.83f, 7.13f, 15.9f, 51.8f,
            50.1f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f,    0.f,   0.f}},
    // grunt, two melee weapons, Dual Strike, blow
    {5191, {3.06f, -0.18f, -3.13f, -60.8f, -33.1f, -32.8f, 2.89f, 3.44f, -4.76f, 52.3f, -18.3f,
            7.6f,  0.17f,  -0.77f, 0.61f,  0.f,    0.f,    0.f,   0.f,   0.f,    0.f}},
    // grunt, two melee weapons, Dual Strike, follow-through
    {5192, {1.79f, -12.31f, -22.23f, -9.4f,  30.1f,  -79.f, 4.65f,  9.66f, -26.7f, -1.2f, 31.1f,
            49.3f, -0.26f,  -0.92f,  -0.31f, -0.54f, 0.32f, -0.78f, 0.f,   0.f,    0.f}},
    // grunt, two melee weapons, Shove, wind-up
    {5200, {-8.77f, 0.f, 2.f, -69.3f, -69.3f, -69.3f, -8.79f, 0.02f, 2.11f, 67.6f, -68.1f,
            68.4f,  0.f, 0.f, 0.f,    0.f,    0.f,    0.f,    0.f,   -4.f,  0.f}},
    // grunt, two melee weapons, Shove, push
    {5201, {10.f,  1.f, 4.f, -69.3f, -69.3f, -69.3f, 10.f, -1.f, 4.f,  69.3f, -69.3f,
            69.3f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f,  0.f,  10.f, 0.f}},
    // grunt, two melee weapons, Shove, recover
    {5202, {2.37f, 3.66f, 5.34f, -69.3f, -65.f, -67.5f, 3.44f, -3.38f, 4.29f, 81.1f, -63.4f,
            68.8f, 0.f,   0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    4.f,   0.f}},
    // grunt, two guns, Idle / Carry
    {6000, {2.95f,  1.65f,  -1.42f, 5.4f,   3.9f,   14.3f, 3.92f,  -2.9f, -1.1f, -0.5f, 1.1f,
            -20.5f, -0.97f, -0.18f, -0.14f, -0.84f, 0.34f, -0.42f, 0.f,   0.f,   0.f}},
    // grunt, two guns, Aim
    {6010, {7.13f, 2.09f, 5.29f, 0.7f, 1.5f,   -0.5f, 6.4f,   -2.65f, 4.89f, 2.2f, 1.3f,
            0.2f,  0.f,   0.f,   0.f,  -0.33f, 0.19f, -0.92f, 0.f,    0.f,   0.f}},
    // grunt, two guns, Run
    {6020, {3.46f, 3.87f, 0.17f, 0.f, 0.f, 0.f, 0.f, -2.95f, 0.f, 0.f, 0.f,
            0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f,    0.f, 0.f}},
    // grunt, two guns, Dazzle Shield
    {6050, {0.f,       3.1973f, 0.f, 21.3203f, 0.f,     0.f,     -2.7247f, -5.671f, 2.177f, 104.7927f, 18.2407f,
            -44.0272f, 0.f,     0.f, 0.f,      0.1834f, 0.1234f, 0.3065f,  0.f,     0.f,    0.f}},
    // grunt, two guns, Shove, wind-up
    {6200, {-10.05f, 0.02f,  2.01f, -69.3f, -69.3f, -69.3f, -12.69f, -0.16f, 1.78f, 76.1f, -67.2f,
            69.f,    -0.15f, -0.3f, -0.94f, 0.f,    0.f,    0.f,     0.f,    -4.f,  0.f}},
    // grunt, two guns, Shove, push
    {6201, {1.15f, 3.19f, 5.77f,  -68.4f, -65.4f, -62.7f, 2.16f, -2.01f, 6.32f, 53.6f, -60.2f,
            56.6f, 0.1f,  -0.22f, -0.97f, 0.f,    0.f,    0.f,   0.f,    10.f,  0.f}},
    // grunt, two guns, Shove, recover
    {6202, {-6.62f, 0.58f, 0.43f, -59.5f, -59.4f, -37.5f, -8.51f, 0.78f, 2.42f, 49.5f, -56.5f,
            38.7f,  0.f,   0.f,   0.f,    0.f,    0.f,    0.f,    0.f,   4.f,   0.f}},
    // grunt, every weapon (the shared Pickup), Pickup
    {7030, {-3.05f, 4.71f, 12.36f, -7.4f, 23.2f, 25.8f, 7.83f,  -7.81f, -5.44f, 0.f,  0.f,
            -0.3f,  0.83f, -0.26f, 0.49f, -0.8f, 0.35f, -0.48f, 9.f,    -46.8f, 25.8f}},
    // grunt, every weapon (the shared Pickup), ?
    {7040, {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 25.02f, -13.79f, 12.79f, -163.7f, 74.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
            0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,     0.f,    0.f,     2.f,   0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Idle / Carry
    {17000, {6.21f,  10.8f,  1.72f,  0.f,    0.f,    0.f,   1.14f,  -7.3f, -1.57f, 0.f, 0.f,
             0.f,    -0.25f, -0.92f, -0.31f, -0.24f, 0.95f, -0.19f, 0.f,   0.f,    0.f, -1.95f,
             -0.97f, 1.91f,  1.3f,   0.f,    0.f,    1.f,   0.f,    0.f,   0.f,    0.f, 0.f}},
    // grunt, a pistol, Aim
    {17010, {5.88f, 6.6f,  6.39f,  -1.8f,  1.8f,   -1.8f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.43f, 0.94f, -0.06f, 0.f, 0.f, 0.f, -0.35f,
             -2.5f, 1.9f,  23.2f,  -3.2f,  41.7f,  1.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Run
    {17020, {3.34f, -0.52f, 1.87f, 0.f, 0.f, 0.f, -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
             0.32f, 0.f,    0.f,   0.f, 0.f, 0.f, 0.f,    0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Dazzle Shield
    {17050, {0.87f, 0.48f, -0.1f, 10.1f, 0.f, 0.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.48f,  0.f,    0.f,  0.f}},
    // grunt, a pistol, Shove, wind-up
    {17200, {-1.f, 0.f, 0.f,  0.f, 0.f, 0.f, 2.58f, -5.89f, 13.5f, -75.8f, 52.8f, -135.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,  8.f, -3.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f,    2.f,   0.f,     0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Shove, push
    {17201, {-3.f,  0.f,    0.f,  0.f, 0.f, 0.f, 21.f, -16.28f, 10.39f, 88.5f, -104.7f, 52.f, 0.f, 0.f, 0.f, 0.f, 0.6f,
             -0.3f, -26.3f, 10.f, 0.f, 0.f, 0.f, 0.f,  0.f,     0.f,    0.f,   2.f,     0.f,  0.f, 0.f, 0.f, 0.f}},
    // grunt, a pistol, Shove, recover
    {17202,
     {-1.f,   0.f,  0.f, 0.f, 0.f, 0.f, 11.99f, -9.73f, 12.95f, 77.f, -124.7f, 25.7f, 0.f, 0.f, 0.f, 0.48f, 0.08f,
      -0.21f, -4.f, 4.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f,  2.f,     0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Idle / Carry
    {18000, {2.45f, 0.f,    0.f,    0.f,   0.f,   12.1f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   -0.57f, -0.72f, -0.4f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Aim
    {18010, {3.48f, 4.79f, 10.34f, -29.3f, 1.6f,  -1.f,  0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   0.01f, -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Run
    {18020,
     {4.12f, 0.98f, 0.86f, 0.f, 0.f, 12.9f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a shoulder launcher, Dazzle Shield
    {18050, {0.81f, -2.53f, -0.94f, 14.5f, -1.9f, -5.f, -1.54f, -3.73f, 0.9f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,   0.f,   0.f,  0.48f,  0.f,    0.f,  0.f}},
    // grunt, a sprayer, Idle / Carry
    {19000, {5.12f, 4.21f,  1.19f,  0.f,    0.f,   17.f,  0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,   -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // grunt, a sprayer, Aim
    {19010, {-1.59f, 3.04f, -3.88f, 0.3f,   -1.2f, -1.1f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,    0.01f, -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f}},
    // grunt, a sprayer, Run
    {19020, {-0.41f, 0.03f, 0.6f, 0.1f, 1.4f,  11.1f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,  0.f,  4.39f, -0.27f, 3.82f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a sprayer, Shove, wind-up
    {19200, {-3.78f, 7.37f, 3.59f, 0.f, 0.f, 80.f, -0.96f, -5.5f, 5.53f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   -5.f,  0.f, 0.f, 0.f,  0.f,    0.f,   0.f,   0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a sprayer, Shove, push
    {19201, {10.06f, 3.91f, 10.53f, 0.f, 0.f, 85.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   12.f,   0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a sprayer, Shove, recover
    {19202, {-1.02f, 2.01f, 2.92f, 0.f, 0.f, 70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   5.f,   0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, the laser cannon, Idle / Carry
    {20000,
     {8.04f,  -1.17f, 0.f, 0.f, 0.f, 33.6f, 0.f, 0.f,  0.f,   0.f,   0.f, 0.f, -0.25f, -0.92f, -0.31f, 0.67f, 0.74f,
      -0.05f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f, 87.f, -73.f, -12.f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // grunt, the laser cannon, Aim
    {20010, {-4.42f, 3.5f,  -4.46f, -1.4f,  -0.9f,  -1.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
             0.f,    0.01f, -0.98f, -0.25f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
             1.45f,  0.f,   87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // grunt, the laser cannon, Run
    {20020, {-3.19f, -1.14f, 0.85f, 0.f, 0.f, -17.8f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,    0.f,   0.f, 0.f, 2.7f,   -0.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, the laser cannon, Shove, wind-up
    {20200, {0.43f, -3.05f, 0.78f, -16.6f, -20.1f, 78.7f, 0.9f, 0.82f, 1.88f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,    -5.f,  0.f,    0.f,    0.f,   0.f,  0.f,   0.f,   0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, the laser cannon, Shove, push
    {20201, {13.86f, 0.08f, 9.01f, -49.4f, -53.8f, 74.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   12.f,  0.f,    0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, the laser cannon, Shove, recover
    {20202, {6.35f, 1.98f, 4.28f, -20.3f, -29.f, 67.9f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   5.f,   0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, the Widowmaker, Idle / Carry
    {21000, {7.74f,  0.f, 0.f, 0.f, 0.f,   26.2f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, -0.04f, 0.99f,
             -0.12f, 0.f, 0.f, 0.f, 2.46f, 0.83f, 0.98f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // grunt, the Widowmaker, Aim
    {21010,
     {2.53f,  6.18f, 6.25f, -3.1f, 1.6f,  -1.9f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, -0.47f, -0.88f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,   2.63f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // grunt, the Widowmaker, Run
    {21020, {0.74f, 0.03f, 0.63f, 0.f, 0.f,   0.f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f, 1.54f, 0.f, 0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Ready
    {22010, {1.77f, -3.41f, -0.31f, 0.7f, 2.8f, 7.6f, 1.08f, -2.28f, -1.41f, 0.f, 0.f,
             0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Run
    {22020, {3.f, 0.44f, 4.04f, -0.8f, -8.2f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Overhead, wind-up
    {22140, {-4.78f, 2.37f, 3.11f, -14.5f, 3.f, 0.9f, 0.14f, -1.69f, 0.2f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f, 0.f,  0.f,   0.f,    0.f,  0.f}},
    // grunt, a pole weapon, Overhead, blow
    {22141, {11.68f, 5.43f, 3.67f, -28.3f, -6.2f, -17.f, 0.f, 0.39f, -1.35f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,    0.f,   0.f,   0.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 1.536f, 1.f, 0.f}},
    // grunt, a pole weapon, Overhead, follow-through
    {22142, {6.51f, 3.27f, 2.77f, -28.8f, -14.7f, -8.8f, 2.6f, -1.59f, -1.73f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,    0.f,    0.f,   0.f,  0.f,    0.f,    0.f}},
    // grunt, a pole weapon, Shove, wind-up
    {22200, {3.31f, 7.95f, 7.07f, 62.7f, 18.4f, 80.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, push
    {22201, {16.99f, 3.14f, 8.34f, 24.2f, 24.9f, 77.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,    0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // grunt, a pole weapon, Shove, recover
    {22202, {5.71f, 4.42f, 7.22f, 41.7f, 31.6f, 74.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
             0.f,   0.f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Idle
    {100000, {6.47f, 3.7f,   1.68f, 0.f,    0.f, 0.f, 3.59f, -7.08f, 0.05f, 0.f, 0.f,
              0.f,   -0.76f, -0.4f, -0.68f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Guard
    {100010, {7.76f, 3.09f,  5.26f, 0.f,    0.f, 0.f, 5.81f, -3.61f, 3.82f, 0.f, 0.f,
              0.f,   -0.14f, 0.2f,  -0.12f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // enforcer, fists, Run
    {100020, {5.19f, 4.68f,  16.03f, 0.f,    0.f, 0.f, 7.63f, -1.27f, 18.25f, 0.f, 0.f,
              0.f,   -0.53f, -0.58f, -0.62f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, fists, Dazzle Shield
    {100050,
     {1.7f,  3.06f, -3.29f, 5.f, 3.4f, 67.5f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f, 0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Jab, blow
    {100101,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.77f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -20.1f, 0.f, 0.f}},
    // enforcer, fists, Jab, follow-through
    {100102, {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 3.81f, 0.43f,  3.71f, 0.f, 0.f,
              0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   -24.5f, 0.f,   0.f}},
    // enforcer, fists, Cross, wind-up
    {100110,
     {6.68f, -8.46f, -1.5f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Cross, blow
    {100111,
     {0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 12.3f, 0.f, 0.f}},
    // enforcer, fists, Cross, follow-through
    {100112, {4.03f, -7.29f, 4.27f,  0.f,    0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f,
              0.f,   -0.48f, -0.87f, -0.13f, 0.f, 0.f, 0.f, 7.7f, 0.f, 0.f}},
    // enforcer, fists, Hook, wind-up
    {100120, {7.35f, -7.5f,  -10.23f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.46f, 0.32f,   -0.99f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Hook, blow
    {100121, {0.24f, 0.8f,  -0.27f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,   0.09f, -0.37f, -0.93f, 0.f, 0.f, 0.f, 12.9f, 0.f, 0.f}},
    // enforcer, fists, Hook, follow-through
    {100122,
     {3.18f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 5.6f, 0.f, 0.f}},
    // enforcer, fists, Uppercut, wind-up
    {100130,
     {0.03f, -5.91f, -6.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Uppercut, blow
    {100131, {0.97f, 2.25f,  0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.25f, 0.71f, -0.66f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Uppercut, follow-through
    {100132, {-0.96f, 0.12f, 4.31f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.26f, -0.73f, -0.63f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, fists, Shove, wind-up
    {100200,
     {-3.f, 0.f, -1.1f, 0.f, 0.f, 0.f, -3.f, 0.f, -1.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -4.f, 0.f}},
    // enforcer, fists, Shove, push
    {100201,
     {10.f, 2.7f, 4.4f, 0.f, 0.f, 0.f, 10.f, -2.7f, 4.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 10.f, 0.f}},
    // enforcer, fists, Shove, recover
    {100202,
     {4.f, 1.35f, 2.2f, 0.f, 0.f, 0.f, 4.f, -1.35f, 2.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 4.f, 0.f}},
    // enforcer, a rifle, Idle / Carry
    {101000,
     {7.12f,  0.84f, 0.04f, 0.f, 0.f,     -24.1f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.34f, -0.86f, -0.38f, 0.15f, 0.89f,
      -0.42f, 0.f,   0.f,   0.f, -13.36f, -8.05f, -2.98f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // enforcer, a rifle, Aim
    {101010, {18.43f, 6.26f, 6.46f, 3.f,    2.1f,   -1.7f, 1.26f,  -7.45f, -3.6f, 0.f, 13.9f,
              0.f,    0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,    0.f,   0.f}},
    // enforcer, a rifle, Run
    {101020, {-0.16f, 5.82f, 2.53f, -19.f, 3.7f, 22.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,   0.f,   -1.f, -1.45f, -0.55f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Dazzle Shield
    {101050, {0.2991f, 6.1593f, -3.2901f, 5.012f, 3.353f,  67.5065f, 6.3809f, -7.6026f, -1.5272f, 15.1489f, -51.7363f,
              5.1138f, 0.f,     0.f,      0.f,    -0.389f, -0.4828f, 0.1907f, 0.f,      0.f,      0.f,      0.f,
              0.5f,    0.f,     0.f,      0.f,    0.f,     0.f,      0.f,     0.f,      0.f,      0.f,      0.f}},
    // enforcer, a rifle, Shove, wind-up
    {101200,
     {-13.3f, 8.39f, -0.1f, 0.f, 0.f,     80.f, 5.43f,  2.4f, 11.86f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.34f, -0.24f,
      -0.31f, 0.f,   -5.f,  0.f, -14.98f, -6.f, -0.93f, 0.f,  -10.5f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Shove, push
    {101201, {10.f, 0.f, -1.1f, 0.f, 0.f,     85.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, 12.f,  0.f, -13.55f, -10.78f, -2.28f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Shove, recover
    {101202, {-8.92f, 5.49f, -0.09f, 0.f, 0.f,     69.9f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   5.f,    0.f, -15.81f, -10.85f, -1.47f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a rifle, Bayonet Thrust, draw back
    {101210, {-9.f, 0.f,    -3.f,   0.f,    -8.f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,  -0.68f, -0.41f, -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // enforcer, a rifle, Bayonet Thrust, extension
    {101211,
     {18.f, 0.f, -1.f, 0.f, 3.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 15.f, 15.f, 4.f}},
    // enforcer, a rifle, Bayonet Thrust, follow-through
    {101212,
     {16.f, 0.f, -1.5f, 0.f, 3.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 13.f, 13.f, 3.f}},
    // enforcer, a one-handed melee weapon, Idle / Carry
    {102000, {8.25f, 5.65f,  3.09f,  -2.3f,  -51.2f, -5.7f, 7.74f, -6.68f, -3.42f, 0.f, 0.f,
              0.f,   -0.35f, -0.69f, -0.63f, 0.11f,  0.14f, 0.04f, 0.f,    0.f,    0.f}},
    // enforcer, a one-handed melee weapon, Ready
    {102010, {8.93f, 2.6f,   9.97f, -6.1f,  14.9f, 19.2f, 2.57f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.79f, 0.01f, -0.61f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Dazzle Shield
    {102050, {4.61f, 2.26f, -3.35f, 28.2f, 13.6f,  13.5f,  6.02f, -7.32f, -0.36f, 15.1f, -51.7f,
              5.1f,  0.f,   0.f,    0.f,   -0.39f, -0.48f, 0.19f, 0.f,    0.f,    0.f,   0.f,
              0.5f,  0.f,   0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f}},
    // enforcer, a one-handed melee weapon, Overhead, wind-up
    {102140, {-5.7f, -7.34f, 7.78f, 47.4f, -6.3f, -36.6f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f,   0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Overhead, blow
    {102141, {8.81f, 1.36f, -4.96f, 25.7f, -18.2f, -1.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.09f, -0.8f,  0.59f, 0.f,    0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Overhead, follow-through
    {102142, {1.89f, -1.48f, -7.79f, 60.4f, -58.8f, -29.6f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.18f, -0.94f, -0.3f, 0.f,    0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Diagonal, wind-up
    {102150, {10.54f, -17.52f, 1.83f, 29.7f, 28.8f, 21.4f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    0.f,     0.f,   0.f,   0.f,   0.f,   0.f, -12.1f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Diagonal, blow
    {102151, {7.15f, 2.41f, -5.93f, 20.7f, -10.2f, -6.8f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Diagonal, follow-through
    {102152, {4.59f, 6.38f,  -8.87f, 23.4f,  -6.8f, -29.6f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,   -0.16f, -0.91f, -0.37f, 0.f,   0.f,    0.f, 12.2f, 1.6f, 1.4f}},
    // enforcer, a one-handed melee weapon, Horizontal, wind-up
    {102160, {5.12f, -12.77f, -6.03f, 75.7f, 83.3f, -13.2f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,   0.f,     0.f,    0.f,   0.f,   0.f,    0.f, -13.3f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Horizontal, blow
    {102161, {2.31f, -0.06f, -7.4f,  9.3f,   -1.3f, -13.6f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.13f,  -0.87f, -0.48f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Horizontal, follow-through
    {102162, {-6.45f, 4.27f, -13.24f, -39.8f, 88.1f, 18.4f, 0.f, 0.f,  0.f, 0.f, 0.f,
              0.f,    0.35f, -0.67f,  -0.66f, 0.f,   0.f,   0.f, 17.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Horizontal, in-between
    {102163, {14.01f, -2.52f, -6.71f, 12.3f, 22.9f, 24.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.83f, 1.3f,   -0.02f, 0.f, 0.f,
              0.f,    2.5f,   0.f,    0.f,   0.f,   0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   1.263f, 1.f,    0.f}},
    // enforcer, a one-handed melee weapon, Horizontal, in-between
    {102164, {6.97f, -9.29f, -6.03f, 37.f, 44.5f, 31.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.57f, 0.1f,   -0.64f, 0.f, 0.f,
              0.f,   -10.4f, 0.f,    0.f,  0.f,   0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   1.167f, 1.f,    0.f}},
    // enforcer, a one-handed melee weapon, Horizontal, in-between
    {102165, {-2.8f, 5.47f, -8.76f, 9.2f, 5.3f, 5.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.33f, -0.69f, -0.64f, 0.f, 0.f,
              0.f,   3.8f,  0.f,    0.f,  0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   1.767f, 1.f,    0.f}},
    // enforcer, a one-handed melee weapon, Backhand, wind-up
    {102170, {2.2f, 6.84f,  -9.95f, 7.8f,   -17.f, -18.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,  -0.02f, -0.29f, -0.91f, 0.f,   0.f,   0.f, 21.7f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Backhand, blow
    {102171, {1.76f, -11.07f, -6.84f, 8.6f,   6.7f, -6.1f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.23f,  -0.97f, -0.06f, 0.f,  0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Backhand, follow-through
    {102172, {-7.85f, -4.49f, -6.92f, 3.1f,  -2.2f, -20.f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    -0.62f, -0.58f, 0.53f, 0.f,   0.f,   0.f, -11.2f, 0.f, 0.f}},
    // enforcer, a one-handed melee weapon, Shove, wind-up
    {102200,
     {-1.f, 0.f, 0.f, 0.f, 0.f, 0.f, 2.f, 0.f, 6.6f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 8.f, -3.f, 0.f}},
    // enforcer, a one-handed melee weapon, Shove, push
    {102201, {-4.f, 0.f, -1.1f, 0.f, 0.f, 0.f, 16.f, 0.f,   13.2f, 0.f, 0.f,
              0.f,  0.f, 0.f,   0.f, 0.f, 0.f, 0.f,  -10.f, 10.f,  0.f}},
    // enforcer, a one-handed melee weapon, Shove, recover
    {102202,
     {-2.f, 0.f, 0.f, 0.f, 0.f, 0.f, 7.f, -1.35f, 6.6f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -4.f, 4.f, 0.f}},
    // enforcer, a two-handed melee weapon, Port Arms
    {103000, {3.09f, -1.05f, 0.47f, 0.f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f, -0.86f, 0.37f, -0.36f, 0.f, 0.f, 0.f}},
    // enforcer, a two-handed melee weapon, Shove, wind-up
    {103200,
     {-4.f, 0.f, -4.4f, -80.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -5.f, 0.f}},
    // enforcer, a two-handed melee weapon, Shove, push
    {103201,
     {8.f, 0.f, -3.3f, -85.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 12.f, 0.f}},
    // enforcer, a two-handed melee weapon, Shove, recover
    {103202,
     {2.f, 0.f, -3.3f, -70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 5.f, 0.f}},
    // enforcer, a chainsaw, Idle / Carry
    {104000, {5.86f, 1.03f, -6.28f, 0.f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f, 0.45f, 0.84f, -0.3f, 0.f, 0.f, 0.f}},
    // enforcer, a chainsaw, Ready
    {104010, {14.73f, -4.98f, 0.71f, 0.f, -39.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a chainsaw, Saw Thrust, wind-up
    {104180, {-1.88f, -3.26f, 10.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a chainsaw, Saw Thrust, blow
    {104181,
     {0.19f, -0.07f, 0.01f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a chainsaw, Saw Thrust, follow-through
    {104182, {4.58f, 3.42f, -10.39f, -28.5f, 56.4f, 51.8f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,     0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, a chainsaw, Shove, wind-up
    {104200, {-5.f, 0.f, -3.3f, 0.f, 0.f, 80.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f,  0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a chainsaw, Shove, push
    {104201, {10.f, 0.f, -1.1f, 0.f, 0.f, 85.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, 12.f,  0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a chainsaw, Shove, recover
    {104202, {3.f, 0.f, -2.2f, 0.f, 0.f, 70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f, 0.f, 5.f,   0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, two melee weapons, Idle / Carry
    {105000, {5.23f, 2.34f, 0.58f, -10.6f, -13.4f, 0.6f,  6.13f,  -0.6f, -0.03f, 4.3f, -9.1f,
              -3.4f, -0.3f, 0.35f, -0.12f, -0.63f, 0.67f, -0.38f, 0.f,   0.f,    0.f}},
    // enforcer, two melee weapons, Ready
    {105010, {4.96f,  0.75f, 5.26f, 6.4f,   26.3f, 34.5f, 3.76f, 0.71f, 3.16f, -8.8f, 18.1f,
              -34.6f, -0.5f, 0.48f, -0.45f, 0.f,   0.f,   0.f,   0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Dazzle Shield
    {105050, {0.f,   0.f, 0.f, 0.f, 0.f, 0.f,  5.24f, -9.05f, 1.44f, 118.5f, 25.6f, -64.5f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.08f, 0.f, 0.f, 0.f, 0.f, 0.5f, 0.f,   0.f,    0.f,   0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two melee weapons, Overhead, wind-up
    {105140, {5.27f, -2.19f, 0.31f,  4.f,    30.3f, -22.1f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.58f,  -0.45f, -0.73f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two melee weapons, Overhead, blow
    {105141, {-1.45f, 4.14f, -9.45f, -3.7f, -16.7f, -10.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   0.f,    0.f,   0.f,    0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two melee weapons, Overhead, follow-through
    {105142, {-1.77f, 4.05f, -10.01f, 26.2f,  -33.3f, -39.8f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.1f,  -0.92f,  -0.38f, 0.f,    0.f,    0.f, 0.f, 0.f, 0.f}},
    // enforcer, two melee weapons, Diagonal, wind-up
    {105150, {7.32f, -6.86f, -5.67f, -4.8f,  36.5f, 21.4f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.59f,  -0.35f, -0.74f, 0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, two melee weapons, Diagonal, blow
    {105151, {-1.52f, 4.46f, -10.23f, -11.7f, -14.4f, -7.4f, -8.81f, 10.03f, -3.08f, -24.f, 12.4f,
              13.9f,  0.22f, -0.87f,  -0.43f, 0.f,    0.f,   0.f,    0.f,    0.f,    0.f}},
    // enforcer, two melee weapons, Diagonal, follow-through
    {105152, {2.7f, -2.63f, -14.03f, -19.2f, -19.4f, -17.8f, -3.06f, 6.47f, 6.79f, -11.8f, -11.f,
              -2.f, 0.39f,  -0.92f,  0.05f,  0.f,    0.f,    0.f,    0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Horizontal, wind-up
    {105160, {9.4f, -5.27f, -4.9f, 11.3f, 88.8f, -6.2f, -0.13f, 11.03f, 3.44f, 1.3f, 2.f,
              8.f,  0.f,    0.f,   0.f,   0.f,   0.f,   0.f,    0.f,    0.f,   0.f}},
    // enforcer, two melee weapons, Horizontal, blow
    {105161, {0.36f, -1.17f, -11.69f, -7.7f,  -6.8f, -18.1f, -3.25f, 7.78f, 1.3f, -8.7f, -0.8f,
              2.5f,  0.34f,  -0.86f,  -0.38f, 0.f,   0.f,    0.f,    0.f,   0.f,  0.f}},
    // enforcer, two melee weapons, Horizontal, follow-through
    {105162, {8.76f,  -1.15f, -17.03f, -39.f,  52.2f, -57.8f, -3.81f, 3.49f, 9.77f, 36.1f, -3.8f,
              -17.2f, 0.03f,  -0.82f,  -0.57f, 0.f,   0.f,    0.f,    0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Backhand, wind-up
    {105170, {5.19f, 3.08f, -2.95f, 18.9f, 10.4f, -34.5f, -8.37f, 8.03f, 4.03f, -0.1f, 8.2f,
              13.6f, 0.f,   0.f,    0.f,   0.f,   0.f,    0.f,    0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Backhand, blow
    {105171, {1.93f, -3.79f, -13.39f, 16.3f,  1.4f, -5.6f, -0.17f, 5.12f, 0.25f, 11.4f, 7.5f,
              -1.3f, -0.01f, -0.84f,  -0.55f, 0.f,  0.f,   0.f,    0.f,   0.f,   0.f}},
    // enforcer, two melee weapons, Backhand, follow-through
    {105172, {-7.53f, -7.57f, -18.87f, 9.3f,   -22.7f, -13.2f, -0.35f, -8.41f, -3.42f, 20.4f, 4.4f,
              -24.4f, -0.86f, -0.49f,  -0.12f, 0.f,    0.f,    0.f,    0.f,    0.f,    0.f}},
    // enforcer, two melee weapons, Dual Strike, wind-up
    {105190, {5.45f, 8.66f, 10.11f, -76.9f, 46.7f, -35.7f, 1.14f, -5.21f, 11.06f, 70.7f, 65.8f,
              46.1f, 0.f,   0.f,    0.f,    0.f,   0.f,    0.f,   0.f,    0.f,    0.f}},
    // enforcer, two melee weapons, Dual Strike, blow
    {105191, {-0.16f, -1.13f, -17.36f, -36.4f, -76.2f, -28.2f, -0.54f, 0.81f, -15.84f, 51.1f, -74.1f,
              55.1f,  -0.02f, -0.8f,   -0.6f,  -0.08f, 1.f,    -0.03f, 0.f,   0.f,     0.f}},
    // enforcer, two melee weapons, Dual Strike, follow-through
    {105192, {12.89f, -20.68f, -30.38f, -33.6f, -0.2f,  -90.3f, 3.35f,  20.39f, -21.96f, 30.f, 41.4f,
              73.f,   -0.38f,  -0.9f,   -0.22f, -0.29f, 0.96f,  -0.05f, 0.f,    0.f,     0.f}},
    // enforcer, two melee weapons, Shove, wind-up
    {105200, {-3.f,  0.f, 2.2f, -69.3f, -69.3f, -69.3f, -3.f, 0.f, 2.2f, 69.3f, -69.3f,
              69.3f, 0.f, 0.f,  0.f,    0.f,    0.f,    0.f,  0.f, -4.f, 0.f}},
    // enforcer, two melee weapons, Shove, push
    {105201, {10.f,  1.35f, 4.4f, -69.3f, -69.3f, -69.3f, 10.f, -1.35f, 4.4f, 69.3f, -69.3f,
              69.3f, 0.f,   0.f,  0.f,    0.f,    0.f,    0.f,  0.f,    10.f, 0.f}},
    // enforcer, two melee weapons, Shove, recover
    {105202, {4.f,   0.f, 3.3f, -69.3f, -69.3f, -69.3f, 4.f, 0.f, 3.3f, 69.3f, -69.3f,
              69.3f, 0.f, 0.f,  0.f,    0.f,    0.f,    0.f, 0.f, 4.f,  0.f}},
    // enforcer, two guns, Idle / Carry
    {106000, {6.78f,  6.13f,  -3.82f, 0.3f,   21.6f,  16.4f, 7.3f,  -5.19f, -2.37f, -15.5f, 18.5f,
              -22.3f, -0.75f, 0.09f,  -0.41f, -0.74f, 0.67f, -0.4f, 0.f,    0.f,    0.f}},
    // enforcer, two guns, Aim
    {106010, {8.58f, 3.33f,  3.89f, -0.1f, 1.2f,  -0.9f, 7.79f,  -0.46f, 3.46f, 0.f, 1.1f,
              -0.5f, -0.24f, 0.41f, -0.8f, 0.01f, 0.84f, -0.55f, 0.f,    0.f,   0.f}},
    // enforcer, two guns, Run
    {106020, {0.41f,  2.91f,  -1.31f, -14.2f, 3.6f,  28.3f, 1.34f, -2.7f, -1.71f, 0.f, 0.f,
              -27.5f, -1.12f, -0.44f, -0.42f, 0.18f, 0.52f, 0.01f, 0.f,   0.f,    0.f}},
    // enforcer, two guns, Dazzle Shield
    {106050, {0.f,    0.f, 0.f, 0.f, 0.f,    0.f,   5.43f, -7.77f, 3.05f, 103.4f, 27.2f,
              -55.9f, 0.f, 0.f, 0.f, -0.06f, 0.04f, 0.25f, 0.f,    0.f,   0.f}},
    // enforcer, two guns, Shove, wind-up
    {106200, {-9.84f, 3.29f, 2.01f, -68.4f, -65.7f, -59.2f, -10.76f, -4.16f, 1.91f, 69.3f, -69.3f,
              69.3f,  0.f,   0.f,   0.f,    0.f,    0.f,    0.f,     0.f,    -4.f,  0.f}},
    // enforcer, two guns, Shove, push
    {106201, {0.28f, 5.51f, 6.25f, -68.f, -67.6f, -60.4f, -1.72f, -5.97f, 6.21f, 69.3f, -69.3f,
              69.3f, 0.f,   0.f,   0.f,   0.f,    0.f,    0.f,    0.f,    10.f,  0.f}},
    // enforcer, two guns, Shove, recover
    {106202, {-7.02f, 1.77f, 2.56f, -68.3f, -67.5f, -62.8f, -8.21f, -1.14f, 3.61f, 69.3f, -69.3f,
              69.3f,  0.f,   0.f,   0.f,    0.f,    0.f,    0.f,    0.f,    4.f,   0.f}},
    // enforcer, every weapon (the shared Pickup), Pickup
    {107030, {0.f, -0.12f, 16.46f, 0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f, 0.f,    0.f,    0.f, -4.96f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pistol, Idle / Carry
    {117000, {5.49f,  3.17f, -4.49f, 0.f,    0.f,    0.f,   2.06f,  -1.69f, -4.34f, 0.f, 0.f,
              -37.4f, -0.8f, -0.55f, -0.19f, -0.64f, 0.75f, -0.14f, 0.f,    0.f,    0.f}},
    // enforcer, a pistol, Aim
    {117010, {9.37f, 5.59f, 6.45f, 3.f,    2.1f,   -1.7f, -2.2f,  0.7f, -2.92f, 0.f, 6.6f,
              0.f,   0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,  0.f,    0.f}},
    // enforcer, a pistol, Run
    {117020, {-0.25f, 4.12f, -1.55f, -0.3f, 13.f,  2.6f,  0.f, -1.53f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f,  0.f,   0.f,    0.f,   2.21f, 3.78f, 0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pistol, Shove, wind-up
    {117200, {-1.f, 0.f, 0.f,  0.f, 0.f, 0.f, 7.45f, -2.8f, 13.2f, 77.f, -124.9f, 25.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  8.f, -3.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f,  2.f,     0.f,   0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pistol, Shove, push
    {117201, {-4.98f, -3.92f, -10.81f, 0.1f, 8.5f, 0.5f, 26.37f, -14.32f, 10.9f, 76.6f, -124.9f,
              25.6f,  0.f,    0.f,     0.f,  0.f,  0.6f, -0.3f,  -38.3f,  10.f,  0.f,   0.f,
              0.f,    0.f,    0.f,     0.f,  0.f,  2.f,  0.f,    0.f,     0.f,   0.f,   0.f}},
    // enforcer, a pistol, Shove, recover
    {117202, {-0.72f, 3.f,  -7.72f, 0.f, 6.8f, 0.f, 11.78f, -6.37f, 7.58f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.22f, 0.62f,
              0.25f,  -4.f, 4.f,    0.f, 0.f,  0.f, 0.f,    0.f,    0.f,   0.f, 2.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Idle / Carry
    {118000, {5.08f, 4.17f,  -0.69f, -15.1f, -17.2f, 30.2f, 2.f,    -6.36f, -5.19f, 0.f, 0.f,
              0.f,   -1.02f, -0.36f, -1.05f, 0.15f,  0.89f, -0.42f, 0.f,    0.f,    0.f, 10.74f,
              1.67f, 0.28f,  -44.3f, 0.f,    0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Aim
    {118010, {10.34f, 9.18f, 14.3f, 2.9f,   4.4f,  -2.8f, 26.86f, -18.57f, 12.05f, 0.f, 0.f,
              0.f,    0.45f, -0.7f, -0.55f, 0.68f, 0.67f, -0.3f,  0.f,     0.f,    0.f, 7.38f,
              0.f,    4.9f,  0.f,   0.f,    0.f,   1.f,   0.f,    0.f,     0.f,    0.f, 0.f}},
    // enforcer, a shoulder launcher, Run
    {118020, {0.66f, 0.f, 0.f, 0.f, 0.f, 0.f, 2.36f, -0.49f, -1.83f, 0.f, 0.f, 0.f, -0.03f, 0.f, -0.03f, -0.2f, 0.11f,
              0.39f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f, 1.f, 0.f, 0.f,    0.f, 0.f,    0.f}},
    // enforcer, a shoulder launcher, Dazzle Shield
    {118050,
     {-2.8f, 2.66f, -5.58f, 5.2f, 2.9f, 56.6f, 6.38f, -7.6f, -1.53f, 15.1f, -51.7f, 5.1f, 0.f, 0.f, 0.f, -0.39f, -0.48f,
      0.19f, 0.f,   0.f,    0.f,  0.f,  0.5f,  0.f,   0.f,   0.f,    0.f,   0.f,    0.f,  0.f, 0.f, 0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, wind-up
    {118200, {-10.4f, 0.06f,  -3.52f, 0.f,    0.f,    80.f,   -21.35f, 12.33f, 2.38f, 0.f, 0.f,
              10.8f,  -0.41f, 0.11f,  -0.35f, -0.19f, -0.13f, -0.38f,  0.f,    -5.f,  0.f, -13.06f,
              -9.04f, -3.59f, 0.f,    0.f,    0.f,    2.f,    0.f,     0.f,    0.f,   0.f, 0.f}},
    // enforcer, a shoulder launcher, Shove, push
    {118201,
     {10.f, 0.f, -1.1f, 0.f, 0.f,     85.f,    -3.27f, 8.67f, 0.82f,  0.f, 0.f, 0.f, 0.f, 0.58f, -0.89f, 0.f, 0.f,
      0.f,  0.f, 12.f,  0.f, -21.42f, -13.82f, -4.76f, 0.f,   125.2f, 0.f, 2.f, 0.f, 0.f, 0.f,   0.f,    0.f}},
    // enforcer, a shoulder launcher, Shove, recover
    {118202, {-3.64f,  6.44f, -3.84f, -2.1f, 1.5f,  70.f,   -12.19f, 10.15f, -0.44f, -1.3f, 0.f,
              0.f,     0.f,   0.f,    0.f,   0.03f, -0.05f, -0.04f,  0.f,    5.f,    0.f,   0.f,
              -11.55f, 0.f,   0.f,    0.f,   0.f,   2.f,    0.f,     0.f,    0.f,    0.f,   0.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, draw back
    {118210, {-9.01f, -0.08f, -11.99f, 0.f,    -8.f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, extension
    {118211, {22.36f, 0.54f, -20.84f, 1.1f, -14.2f, -20.5f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f,  0.f,    0.f,    0.f, 15.3f, 18.3f, 4.9f}},
    // enforcer, a shoulder launcher, Bayonet Thrust, follow-through
    {118212, {28.33f, 0.64f, -14.93f, 0.f, -7.3f, 0.f, 0.f, 0.f,   0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,   0.f, 0.f, 13.9f, 23.8f, 5.7f}},
    // enforcer, a sprayer, Idle / Carry
    {119000,
     {3.25f,  7.95f, -1.92f, 0.f, 0.f,     0.f,     0.f,    0.f, 0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, 0.89f,
      -0.42f, 0.f,   0.f,    0.f, -14.43f, -11.98f, -3.66f, 0.f, 0.f, -22.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a sprayer, Aim
    {119010, {14.39f, 6.06f, 6.85f, 3.1f,   2.3f,   -1.8f, 3.56f,  -2.37f, -2.49f, 0.f, 19.9f,
              0.f,    0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,    0.f,    0.f}},
    // enforcer, a sprayer, Run
    {119020,
     {6.76f, 2.65f, -0.45f, 0.f, 0.f,    0.f,    0.f,  0.f,    0.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, 0.1f,
      0.44f, 0.f,   0.f,    0.f, 25.87f, -1.55f, -4.f, -20.4f, 65.f, -30.8f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a sprayer, Shove, wind-up
    {119200, {-12.14f, 8.37f, -2.61f, 0.f, 0.f,     80.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,     0.f,   -5.f,   0.f, -12.65f, -12.12f, -3.11f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a sprayer, Shove, push
    {119201, {-3.37f, 5.98f, 2.1f, 0.f, 0.f,     85.f,   0.f,    0.f,    0.f,   0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   12.f, 0.f, -12.13f, -11.9f, -0.03f, -56.1f, -0.2f, 0.4f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a sprayer, Shove, recover
    {119202, {-8.46f, 5.29f, -1.82f, 0.f, 0.f,     70.f,    0.f,    0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   5.f,    0.f, -14.29f, -10.21f, -3.23f, 0.f, 77.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Idle / Carry
    {120000, {8.93f,  0.f, 0.f, -0.4f, -0.2f,   5.1f,  0.f,    0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, 0.89f,
              -0.42f, 0.f, 0.f, 0.f,   -13.97f, -6.5f, -0.29f, 0.f, 69.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Aim
    {120010,
     {-1.61f, 6.61f, -4.18f, 3.5f, -0.4f,  -2.5f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.45f, -0.7f, -0.55f, -0.83f, 0.1f,
      -0.55f, 0.f,   0.f,    0.f,  -7.29f, -5.96f, -1.16f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // enforcer, the laser cannon, Run
    {120020, {0.56f, -1.79f, -3.44f, 0.f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f, -0.2f, 0.11f, 0.39f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Shove, wind-up
    {120200, {5.47f, 0.03f, 3.34f, -22.1f, -26.3f, 77.8f,  0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   -5.f,  0.f,    -4.36f, -1.73f, 1.15f, 0.f, 77.4f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the laser cannon, Shove, push
    {120201,
     {14.46f, -2.22f, 10.12f, -48.3f, -56.2f, 72.5f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.59f, -0.18f, 0.1f, 0.f, 0.f,
      0.f,    0.f,    12.f,   0.f,    -5.96f, -1.09f, -0.27f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,  0.f}},
    // enforcer, the laser cannon, Shove, recover
    {120202, {2.57f, 1.66f, 2.64f, -20.7f, -29.6f, 67.8f,  0.f,    0.f,  0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   5.f,   0.f,    -5.1f,  -1.04f, -0.47f, 1.6f, 0.f, -2.4f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the Widowmaker, Idle / Carry
    {121000,
     {7.14f,  2.64f, 0.06f, 0.f, 0.f,     5.2f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.34f, -0.86f, -0.38f, 0.15f, 0.89f,
      -0.42f, 0.f,   0.f,   0.f, -12.65f, -8.39f, -1.34f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // enforcer, the Widowmaker, Aim
    {121010, {16.33f, 5.66f, 7.19f, 3.f,    2.4f,   -1.6f, 3.48f,  -5.75f, -2.08f, 0.f, 13.2f,
              0.f,    0.45f, -0.7f, -0.55f, -0.83f, 0.1f,  -0.55f, 0.f,    0.f,    0.f}},
    // enforcer, the Widowmaker, Run
    {121020, {0.f,   0.f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.2f, 0.11f,
              0.39f, 0.f, 0.f, 0.f, -0.13f, -0.61f, 0.42f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the Widowmaker, Shove, wind-up
    {121200, {-10.26f, 5.25f, -2.74f, 0.f, 0.f,     80.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,     0.f,   -5.f,   0.f, -13.26f, -9.1f, -2.48f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the Widowmaker, Shove, push
    {121201, {10.f, 0.f, -1.1f, 0.f, 0.f,     85.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, 12.f,  0.f, -11.68f, -10.04f, -0.16f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, the Widowmaker, Shove, recover
    {121202, {-4.92f, 7.25f, -0.23f, 0.f, 0.f,    70.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   5.f,    0.f, -12.4f, -9.76f, -0.69f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pole weapon, Idle / Carry
    {122000,
     {1.21f, 0.f, 0.f, 0.f, 0.f, 3.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // enforcer, a pole weapon, Ready
    {122010, {-0.61f, -0.31f, -2.62f, 0.f, 0.f, 0.f, 3.42f, -4.88f, -2.58f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, wind-up
    {122140, {6.86f, -6.29f, 1.51f, -25.5f, 14.3f, 26.9f, 0.09f, -2.59f, -1.85f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f,    0.f,   0.f,   0.f,   0.f,    0.f,    0.f}},
    // enforcer, a pole weapon, Overhead, blow
    {122141, {22.39f, 1.28f, 6.16f, -16.6f, -25.f, 4.3f, 0.f, 0.f, 0.f,   0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,   0.f,  0.f, 0.f, 20.7f, 0.f}},
    // enforcer, a pole weapon, Overhead, follow-through
    {122142, {22.42f, 0.49f, 9.54f,  -7.8f, -19.9f, -0.5f, 0.f, 0.f,  0.f,   0.f, 0.f,
              0.f,    0.f,   -0.02f, 0.f,   0.f,    0.f,   0.f, 1.4f, 14.2f, 3.5f}},
    // knight, fists, Dazzle Shield
    {200050,
     {5.2f,  5.5f, -1.3f, 11.2f, -28.2f, 83.5f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,  0.f,   0.f,   0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, fists, Jab, follow-through
    {200102, {0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   5.54f,  0.36f,  2.28f, 0.f, 0.f,
              0.f, 0.f, 0.f, 0.f, 0.06f, 0.93f, -0.37f, -21.4f, 0.f,   0.f}},
    // knight, fists, Cross, follow-through
    {200112,
     {-0.24f, 0.93f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 2.9f, 0.f, 0.f}},
    // knight, a rifle, Idle / Carry
    {201000, {10.12f, 2.43f,  7.36f, -23.8f, -9.f,   49.4f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.99f, 0.56f, -1.07f, -0.41f, 0.54f, -0.74f, 0.f, 0.f, 0.f, -0.86f,
              -1.82f, -1.06f, 0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Aim
    {201010,
     {11.85f, 7.46f, 12.16f, 15.9f, 3.6f,   -2.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, -0.48f, 0.78f, -0.39f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,    0.f,   -3.87f, -2.03f, -1.3f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a rifle, Run
    {201020, {-0.58f, 1.89f, 3.45f, 5.3f, -10.1f, -17.2f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,  -0.9f,  0.f,    -0.58f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Dazzle Shield
    {201050,
     {-6.54f, 0.56f, -6.89f, 28.4f, 13.9f, -17.7f, -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,   0.f,   0.16f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, wind-up
    {201200, {-4.39f, -4.82f, -4.37f, -16.9f,  -26.2f, 83.8f, 11.91f, -6.18f, 13.91f, 0.f, 4.7f,
              0.f,    0.78f,  -1.62f, -0.04f,  0.f,    0.f,   0.f,    0.f,    -5.f,   0.f, 1.09f,
              -0.38f, 0.6f,   -12.4f, -159.2f, -9.4f,  0.f,   0.f,    0.f,    0.01f,  1.f, 0.f}},
    // knight, a rifle, Shove, push
    {201201, {4.04f, -2.91f, -4.56f, -40.f, -88.9f, 64.8f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    12.f,   0.f,   1.26f,  1.27f, 0.03f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a rifle, Shove, recover
    {201202, {-6.23f, -1.77f, -5.6f, -20.1f, -15.f, 67.3f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,    0.f,    5.f,   0.f,    1.28f, 0.f,   -4.01f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 2.99f, 1.f, 0.f}},
    // knight, a rifle, Bayonet Thrust, draw back
    {201210, {-8.44f, -5.64f, -8.36f, 4.9f,   10.5f, 20.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f, -0.14f, 0.f,   0.f,   0.f, -14.f, -7.f, -3.f}},
    // knight, a rifle, Bayonet Thrust, extension
    {201211, {6.59f, -5.77f, -2.64f, 5.3f, -26.3f, -18.3f, 0.f,    0.f,   0.f,   0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  -0.09f, -0.21f, -0.62f, 16.2f, 26.7f, 7.4f}},
    // knight, a rifle, Bayonet Thrust, follow-through
    {201212, {8.6f, -6.25f, -1.61f, -0.6f, -35.2f, -20.6f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,  0.f,    0.f,    0.f,   0.f,    0.f,    0.f, 15.3f, 35.f, 8.8f}},
    // knight, a one-handed melee weapon, Idle / Carry
    {202000, {5.85f, 5.9f, -1.64f, -46.6f, -68.7f, 6.2f,  4.16f,  -2.77f, -0.17f, 0.f, 0.f,
              0.f,   0.f,  0.f,    0.f,    -0.96f, 0.12f, -0.27f, 0.f,    0.f,    0.f}},
    // knight, a one-handed melee weapon, Ready
    {202010, {4.68f, 6.02f, 10.8f, 16.2f, 0.f,    0.f,   3.45f,  -2.49f, -1.45f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   -0.73f, 0.28f, -0.62f, 0.f,    0.f,    0.f}},
    // knight, a one-handed melee weapon, Run
    {202020, {3.49f, 1.78f,  7.24f, -7.5f,  0.f, 0.f, -2.7f, 2.62f, 0.77f, 0.f, 0.f,
              0.f,   -0.89f, 0.19f, -0.41f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // knight, a one-handed melee weapon, Dazzle Shield
    {202050,
     {6.49f, -0.57f, -0.92f, -3.8f, 0.5f, 14.4f, -0.96f, -6.03f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f, 0.f,    0.f,    0.f,   0.f,  0.15f, 0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Overhead, wind-up
    {202140, {5.95f, -4.08f, 0.04f,  -7.f,   16.3f, -3.4f, 0.f, 0.f,   0.f,    0.f, 0.f,
              0.f,   0.33f,  -0.34f, -0.02f, 0.f,   0.f,   0.f, -0.9f, -12.3f, 3.3f}},
    // knight, a one-handed melee weapon, Overhead, blow
    {202141, {7.1f, 2.33f,  -13.95f, 12.4f, 8.f,   -4.1f, 2.78f,  0.f, 3.25f, 0.f, 0.f,
              0.f,  -0.17f, -0.94f,  0.29f, 0.09f, 0.14f, -0.02f, 0.f, 6.1f,  0.f}},
    // knight, a one-handed melee weapon, Overhead, follow-through
    {202142, {-1.96f, 0.64f,  -12.03f, 43.4f,  -34.7f, -20.3f, 5.74f,  0.f, 5.54f, 0.f, 0.f,
              0.f,    -0.26f, -0.86f,  -0.43f, 0.63f,  0.44f,  -0.06f, 0.f, 0.f,   0.f}},
    // knight, a one-handed melee weapon, Diagonal, wind-up
    {202150, {6.51f, -13.36f, -2.7f, 7.3f,  13.4f, 24.3f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,   -0.32f,  0.37f, 0.27f, 0.f,   0.f,   0.f, -8.8f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Diagonal, blow
    {202151, {2.04f, 2.94f,  -11.29f, 13.8f,  1.6f, 14.7f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   -0.09f, -0.98f,  -0.17f, 0.f,  0.f,   0.f, 0.f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Horizontal, wind-up
    {202160, {4.38f, -21.35f, -6.2f, 87.1f,  69.9f, 2.2f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,   -0.5f,   0.34f, -0.29f, 0.f,   0.f,  0.f, -21.8f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Horizontal, blow
    {202161, {3.4f, -1.21f, -7.8f, -7.3f, 4.6f, -33.6f, 0.f, 0.f,  0.f, 0.f, 0.f,
              0.f,  0.f,    0.f,   0.f,   0.f,  0.f,    0.f, 4.4f, 0.f, 0.f}},
    // knight, a one-handed melee weapon, Horizontal, follow-through
    {202162, {2.69f, 2.39f, -14.41f, -32.6f, 127.1f, -10.f, -0.42f, 6.26f, -0.14f, 0.f, 0.f,
              0.f,   0.55f, -0.83f,  0.09f,  0.f,    0.f,   0.f,    8.5f,  0.f,    0.f}},
    // knight, a one-handed melee weapon, Horizontal, in-between
    {202163,
     {16.78f, -21.17f, -7.32f, 23.4f, 19.4f, 21.5f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.44f, 0.3f,   -0.25f, 0.f, 0.f,
      0.f,    -18.4f,  0.f,    0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    1.271f, 1.f,    0.f}},
    // knight, a one-handed melee weapon, Horizontal, in-between
    {202164, {5.09f, 0.25f, -11.89f, -20.9f, 18.3f, -24.7f, -0.35f, 5.22f, -0.12f, 0.f, 0.f,
              0.f,   0.46f, -0.69f,  0.08f,  0.f,   0.f,    0.f,    7.8f,  0.f,    0.f, 0.f,
              0.f,   0.f,   0.f,     0.f,    0.f,   0.f,    0.f,    0.f,   1.74f,  1.f, 0.f}},
    // knight, a one-handed melee weapon, Backhand, wind-up
    {202170, {4.67f, 0.5f,  -7.77f, 3.8f,   9.f, -17.5f, -9.79f, 3.89f, -4.63f, 0.f, 0.f,
              0.f,   0.36f, -0.18f, -0.35f, 0.f, 0.f,    0.f,    0.f,   0.f,    0.f}},
    // knight, a one-handed melee weapon, Backhand, blow
    {202171, {1.73f, -9.4f, -7.62f, 8.4f,   30.5f, 25.4f, 1.35f, 4.08f, -2.93f, 0.f, 0.f,
              0.f,   0.26f, -1.03f, -0.25f, 0.f,   0.f,   0.f,   0.f,   0.f,    0.f}},
    // knight, a one-handed melee weapon, Backhand, follow-through
    {202172, {4.79f, -10.16f, -22.66f, 12.1f,  32.6f, 78.9f, 0.f, -4.74f, 3.19f, 0.f, 0.f,
              0.f,   -0.66f,  -0.42f,  -0.72f, 0.f,   0.f,   0.f, 0.f,    0.f,   0.f}},
    // knight, a one-handed melee weapon, Shove, push
    {202201, {-3.03f, -1.62f, -4.17f, 0.f, 0.f,   0.f,   14.2f,  -2.35f, 14.71f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.55f, 0.37f, -0.12f, -37.6f, 10.f,   0.f}},
    // knight, a two-handed melee weapon, Port Arms
    {203000,
     {1.19f, 5.19f, 4.23f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a two-handed melee weapon, Ready
    {203010,
     {0.66f, 3.86f, 0.f, -23.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a two-handed melee weapon, Overhead, blow
    {203141, {11.46f, 2.69f, -3.1f,  -0.2f,  -1.6f, 0.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.38f, -0.89f, -0.27f, 0.f,   0.f,  0.f, 0.f, 0.f, 0.f}},
    // knight, a two-handed melee weapon, Overhead, follow-through
    {203142, {10.16f, 0.3f,  5.74f,  47.4f,  -53.2f, -51.5f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.37f, -0.77f, -0.52f, 0.f,    0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, two melee weapons, Idle / Carry
    {205000, {3.27f, 2.85f, -3.19f, -27.8f, -25.1f, 4.1f, 2.09f, 3.21f, -0.84f, 28.1f, -25.1f,
              9.3f,  0.f,   0.f,    0.f,    0.f,    0.f,  0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Ready
    {205010, {8.56f, -0.91f, 7.61f,  25.4f,  6.5f, 13.6f, 6.47f, 4.9f, 8.38f, -29.4f, -5.f,
              -3.5f, -0.28f, -0.55f, -0.79f, 0.f,  0.f,   0.f,   0.f,  0.f,   0.f}},
    // knight, two melee weapons, Run
    {205020, {10.56f, 1.06f, 9.92f, -6.8f, -47.4f, -2.2f, 8.47f, -3.23f, 10.69f, 18.8f, -46.6f,
              7.1f,   0.f,   0.f,   0.f,   -0.55f, 0.78f, -0.3f, 0.f,    0.f,    0.f}},
    // knight, two melee weapons, Dazzle Shield
    {205050, {-0.7575f,  6.9826f, 3.5465f, 0.f, 0.f,     26.1416f, -1.2286f, -8.1156f, 2.9842f, 55.7939f, 79.1984f,
              -80.1322f, 0.f,     0.f,     0.f, 0.2959f, -0.1128f, -0.258f,  0.f,      0.f,     0.f}},
    // knight, two melee weapons, Dual Strike, wind-up
    {205190, {5.75f, 9.73f, 11.66f, -41.6f, 68.f, -82.5f, 1.91f, -8.2f, 11.83f, 31.7f, 59.5f,
              52.4f, 1.19f, 0.33f,  -0.18f, 0.f,  0.f,    0.f,   0.f,   0.f,    0.f}},
    // knight, two melee weapons, Dual Strike, blow
    {205191, {-5.74f, -0.72f, -16.44f, -112.7f, -34.6f, -27.9f, -1.6f, -2.56f, -17.11f, 100.2f, -27.8f,
              23.5f,  0.17f,  -0.77f,  0.61f,   0.f,    0.f,    0.f,   0.f,    0.f,     0.f}},
    // knight, two melee weapons, Dual Strike, follow-through
    {205192, {-3.66f, -10.88f, -22.1f, -15.1f, 41.3f,  -68.2f, -4.63f, 10.67f, -22.49f, 27.7f, 49.7f,
              53.2f,  -0.26f,  -0.92f, -0.31f, -0.54f, 0.32f,  -0.78f, 0.f,    0.f,     0.f}},
    // knight, two guns, Idle / Carry
    {206000, {4.19f,  8.74f,  -4.22f, 5.4f,  3.9f,   13.8f, 5.16f, -4.43f, -4.41f, -7.1f, 20.5f,
              -13.6f, -0.78f, -0.55f, -0.3f, -0.45f, 0.89f, 0.f,   0.f,    0.f,    0.f}},
    // knight, two guns, Aim
    {206010, {1.94f, 6.84f,  6.02f, 0.7f,   1.8f,  -1.9f, 4.71f,  -3.53f, 6.18f, 14.6f, 1.2f,
              0.9f,  -0.32f, 0.9f,  -0.28f, -0.1f, 0.24f, -0.97f, 0.f,    0.f,   0.f}},
    // knight, two guns, Run
    {206020, {0.11f, 0.11f,  4.83f, 0.3f,   0.f, 0.f, -4.28f, -2.07f, 2.12f, 0.f, 0.f,
              0.f,   -0.05f, 0.49f, -0.31f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f}},
    // knight, two guns, Dazzle Shield
    {206050, {-1.27f, 1.68f, 0.55f, 0.f, 0.f,  26.1f,  1.66f,  -5.89f, 3.75f, 75.3f, 42.8f,
              -89.9f, 0.f,   0.f,   0.f, 0.3f, -0.11f, -0.26f, 0.f,    0.f,   0.f}},
    // knight, two guns, Shove, push
    {206201, {2.53f, 0.88f, 4.67f,  -68.4f, -65.4f, -62.7f, 2.16f, -2.13f, 6.32f, 53.6f, -60.2f,
              56.6f, 0.1f,  -0.22f, -0.97f, 0.f,    0.f,    0.f,   0.f,    10.f,  0.f}},
    // knight, a pistol, Idle / Carry
    {217000, {6.71f, 12.08f, 0.82f,  20.8f,  28.6f,  4.f,   2.47f,  -2.22f, -2.84f, 0.f, 0.f,
              0.f,   -0.41f, -0.84f, -0.36f, -0.24f, 0.95f, -0.19f, 0.f,    0.f,    0.f, -2.27f,
              -0.4f, 0.48f,  0.f,    0.f,    0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // knight, a pistol, Aim
    {217010,
     {3.21f,  8.43f, 7.81f, -1.8f, 2.3f,  -2.4f,  0.f,   0.f,   0.f, 0.f, 0.f, 0.f, -0.24f, 0.45f, -0.86f, 0.4f, 0.71f,
      -0.58f, 0.f,   0.f,   0.f,   0.54f, -1.26f, 1.18f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a pistol, Run
    {217020,
     {-0.04f, 0.53f, 1.37f, -5.1f, -5.3f, -1.8f,  -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
      0.32f,  0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Dazzle Shield
    {217050, {-5.73f, -4.85f, -2.15f, -24.9f, 41.2f, 34.2f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f,
              0.f,    0.01f,  0.61f,  0.01f,  -0.3f, -0.03f, 0.53f,  0.f,   0.f,    0.f, 0.f,
              0.16f,  0.f,    0.f,    0.f,    0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f}},
    // knight, a pistol, Shove, wind-up
    {217200,
     {-0.63f, -0.04f, -1.5f, 0.f, 15.5f, 0.f, 10.82f, -6.3f, 14.46f, -70.f, 27.1f, -96.9f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,    8.f,    -3.f,  0.f, 0.f,   0.f, 0.f,    0.f,   0.f,    0.f,   2.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Shove, push
    {217201,
     {-1.11f, -1.71f, -2.01f, 0.f, 0.f, 0.f, 21.1f, -16.92f, 10.57f, 88.5f, -104.7f, 52.f, 0.f, 0.f, 0.f, 0.f, 0.6f,
      -0.3f,  -36.6f, 10.f,   0.f, 0.f, 0.f, 0.f,   0.f,     0.f,    0.f,   2.f,     0.f,  0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Shove, recover
    {217202,
     {0.74f,  -0.38f, -3.01f, 0.f, 0.f, 0.f, 8.21f, -3.58f, 3.17f, 77.f, -124.7f, 25.7f, 0.f, 0.f, 0.f, 0.48f, 0.08f,
      -0.21f, -4.f,   4.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f,  2.f,     0.f,   0.f, 0.f, 0.f, 0.f}},
    // knight, a pistol, Bayonet Thrust, draw back
    {217210, {-11.12f, -2.55f, -10.03f, 0.f,    8.1f, 0.f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,     -0.68f, -0.41f,  -0.14f, 0.f,  0.f, 0.f, -14.f, -7.f, -3.f}},
    // knight, a shoulder launcher, Idle / Carry
    {218000,
     {10.8f,  3.82f, 9.14f, -36.f, 22.f,  58.8f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.52f, -0.8f, -0.53f, 0.02f, 0.59f,
      -0.87f, 0.f,   0.f,   0.f,   0.57f, -2.15f, -2.07f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Aim
    {218010,
     {5.83f,  5.94f, 12.1f, -2.8f, 3.1f,   -1.9f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,   -0.14f, -1.21f, -3.77f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Run
    {218020,
     {1.09f, -1.77f, 0.35f, -3.4f, -39.8f, -17.7f, 0.f,   0.f,    0.f, 0.f,  0.f, 0.f, -0.7f, 1.24f, -0.18f, 0.f, 0.f,
      0.f,   0.f,    0.f,   0.f,   0.f,    0.f,    2.53f, -18.2f, 0.f, 1.5f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, a shoulder launcher, Dazzle Shield
    {218050,
     {-5.71f, 2.01f, -5.42f, -8.f, -26.5f, 3.9f,  -1.71f, -4.6f, -1.95f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.3f, -0.03f,
      0.53f,  0.f,   0.f,    0.f,  0.f,    0.16f, 0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a shoulder launcher, Shove, wind-up
    {218200, {-1.43f, -1.64f, -2.f, 0.f, 0.f,   80.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    -5.f, 0.f, 2.99f, -3.f, 0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Idle / Carry
    {219000,
     {11.03f, 8.96f, 9.77f, -33.f, 19.8f,  59.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, -0.34f, 0.8f,
      -0.82f, 0.f,   0.f,   0.f,   -0.72f, -4.1f, -2.33f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // knight, a sprayer, Aim
    {219010,
     {8.49f,  5.02f, 9.79f, 0.2f, 2.8f,  -1.2f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.01f, -0.98f, -0.25f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,  0.71f, -1.56f, -2.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // knight, a sprayer, Run
    {219020, {1.06f, -0.32f, 1.38f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,  0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, -10.8f, 22.f, 2.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Shove, wind-up
    {219200,
     {-5.2f,  3.23f, -2.53f, 0.f, 0.f,    80.f,   -0.96f, -5.83f, 5.53f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.61f, -0.31f,
      -0.67f, 0.f,   -5.f,   0.f, -2.18f, -2.78f, -0.12f, 0.f,    0.f,   0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Shove, push
    {219201, {8.67f, 3.86f, 2.53f, -8.4f, -15.5f, 74.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   13.9f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a sprayer, Shove, recover
    {219202, {-2.46f, 3.67f, -0.2f, 0.f, 0.f, 70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   5.f,   0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the laser cannon, Idle / Carry
    {220000, {13.33f, -1.04f, 4.54f,  -25.7f, 29.1f, 50.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    87.f,   -73.f,  -12.f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, the laser cannon, Aim
    {220010, {3.17f, 1.8f,  0.03f,  -1.5f,  0.2f,   -0.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   0.01f, -0.98f, -0.25f, -0.5f,  0.85f, -0.16f, 0.f, 0.f, 0.f, 1.7f,
              1.45f, 0.f,   87.3f,  -73.9f, -12.4f, 0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, the laser cannon, Run
    {220020, {0.54f, 6.39f, 2.99f, 0.f, 0.f, 15.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f, 0.f, 2.7f,  -0.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the laser cannon, Shove, wind-up
    {220200,
     {0.4f, -3.24f, 3.28f, -35.7f, -42.8f, 74.2f,  0.9f,   0.87f, 1.88f, 0.f, 0.f, 0.f, -0.16f, 0.11f, -0.27f, 0.f, 0.f,
      0.f,  0.f,    -5.f,  0.f,    -0.69f, -0.61f, -0.18f, 0.f,   0.f,   0.f, 1.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // knight, the laser cannon, Shove, push
    {220201,
     {12.89f, -3.53f, 10.53f, -56.5f, -61.5f, 70.9f, 0.f,    0.f, 0.f,  0.f, 0.f, 0.f, 0.12f, 0.49f, -0.62f, 0.f, 0.f,
      0.f,    0.f,    12.f,   0.f,    -0.16f, 0.33f, -0.52f, 0.f, 0.5f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // knight, the laser cannon, Shove, recover
    {220202, {6.35f, 2.1f, 4.28f, -20.3f, -29.f,  67.9f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,  5.f,   0.f,    -1.18f, -0.83f, -0.39f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Idle / Carry
    {221000, {11.1f, 0.04f,  6.24f,  -40.4f, 15.2f,  56.5f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,   -0.89f, -0.16f, -0.43f, -0.04f, 0.99f, -0.12f, 0.f, 0.f, 0.f, -0.29f,
              -0.4f, -0.46f, 0.5f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Aim
    {221010,
     {8.84f,  6.3f, 10.7f, -3.1f, 3.f,    -1.7f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, -0.47f, -0.88f, -0.5f, 0.85f,
      -0.16f, 0.f,  0.f,   0.f,   -0.86f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // knight, the Widowmaker, Run
    {221020, {-1.45f, -2.84f, 0.42f, -1.3f, -7.6f, -5.f, 0.f,   0.f,  0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f,   1.54f, 0.f,  0.09f, 47.f, -37.7f, -17.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Shove, wind-up
    {221200, {-5.f, 0.f, -3.f, 0.f, 0.f,   80.f,  0.f,    0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f, -5.f, 0.f, 1.05f, -2.7f, -1.21f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Shove, push
    {221201, {7.54f, -3.48f, 0.27f, -6.4f, -9.5f, 76.2f,  0.f,    0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    12.f,  0.f,   1.92f, -0.18f, -0.51f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, the Widowmaker, Shove, recover
    {221202, {2.04f, -0.08f, -1.99f, 0.f, 0.f, 70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    5.f,    0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // knight, a pole weapon, Ready
    {222010, {1.77f, -3.61f, -0.31f, 0.7f, 2.8f, 7.6f, 1.31f, -2.12f, -1.63f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,  0.f,  0.f,  0.f,   0.f,    0.f,    0.f}},
    // knight, a pole weapon, Overhead, wind-up
    {222140, {-5.16f, -1.04f, 4.18f, 21.3f, 14.2f, 40.4f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    0.06f,  1.94f, -0.2f, 0.f,   0.f,   0.f, -30.3f, 0.f, 0.f}},
    // knight, a pole weapon, Overhead, blow
    {222141, {10.05f, 5.81f, 5.57f, -33.6f, 9.3f, -38.3f, -7.86f, -0.81f, 2.54f, 0.f, 0.f,
              0.f,    0.f,   0.f,   0.f,    0.f,  0.f,    0.f,    26.6f,  0.f,   0.f}},
    // death knight, fists, Idle
    {300000, {2.39f, 2.08f, -6.31f, 0.f, 0.f, 0.f, 1.66f, -2.32f, -4.23f, 0.f, 0.f,
              0.f,   0.f,   0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // death knight, fists, Guard
    {300010, {5.22f, -0.77f, 6.45f, 0.f, 0.f, 0.f, 5.51f, -5.77f, 4.6f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,    0.f,  0.f}},
    // death knight, the pickup's legs (any weapon)
    {300031, {0.f,    0.f,   7.16f,  -11.7f, -22.3f, -13.f, 3.58f, 0.f, -2.2f, 0.16f, 0.03f,
              -5.53f, -3.2f, -0.59f, 0.92f,  0.f,    0.f,   0.f,   0.f, 0.f,   0.f}},
    // death knight, fists, Dazzle Shield
    {300050,
     {10.1f, 8.31f, -3.95f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.18f, -0.1f, 0.07f, 1.06f, 0.f,
      0.55f, 0.f,   0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f}},
    // death knight, a rifle, Idle / Carry
    {301000,
     {23.22f, -2.35f, 1.29f, 5.1f, 45.7f, 98.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, 0.67f, 0.74f,
      -0.05f, 0.f,    4.1f,  0.f,  0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // death knight, a rifle, Aim
    {301010, {17.46f, 14.14f, 12.65f, 2.2f,   4.f,   -3.9f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    0.41f,  -0.59f, -0.71f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f, -1.84f,
              -0.77f, -1.04f, 0.f,    -36.9f, 0.f,   0.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Run
    {301020, {-0.89f, -0.61f, 4.25f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,   0.f, 0.f, 0.33f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Dazzle Shield
    {301050,
     {-1.58f, 7.47f, -8.04f, 26.f, -52.9f, -78.1f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,    0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Shove, wind-up
    {301200, {-4.99f, -2.6f, -3.44f, 0.f, 0.f,   80.f, 0.f, 0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -5.f,   0.f, 2.99f, -3.f, 0.f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Shove, push
    {301201, {5.6f, -0.39f, 1.44f, 0.f, 0.f,   85.f,  0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f,    12.f,  0.f, 1.34f, 1.99f, 1.17f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Shove, recover
    {301202, {-1.23f, -0.48f, -0.64f, 0.f, 0.f,   70.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    5.f,    0.f, 3.16f, 1.79f, -0.16f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a rifle, Bayonet Thrust, draw back
    {301210, {-5.69f, -5.89f, -10.78f, 2.7f,   -4.8f, 5.8f, 0.f, 0.f,   0.f,  0.f, 0.f,
              0.f,    -0.68f, -0.41f,  -0.14f, 0.f,   0.f,  0.f, -14.f, -7.f, -3.f}},
    // death knight, a rifle, Bayonet Thrust, extension
    {301211, {14.92f, -13.f, -13.79f, 2.f, -20.2f, -8.5f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,   0.f,     0.f, 0.f,    0.f,   0.f, 15.f, 15.f, 4.f}},
    // death knight, a rifle, Bayonet Thrust, follow-through
    {301212, {15.45f, -14.52f, -9.83f, -2.4f, -19.6f, -13.6f, 0.f, 0.f,  0.f,  0.f, 0.f,
              0.f,    0.f,     0.f,    0.f,   0.f,    0.f,    0.f, 13.f, 13.f, 3.f}},
    // death knight, a one-handed melee weapon, Idle / Carry
    {302000, {3.52f, -0.08f, -5.7f, 0.f, 0.f,    0.f,   5.44f,  -3.45f, -2.08f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f, -0.96f, 0.12f, -0.27f, 0.f,    0.f,    0.f}},
    // death knight, a one-handed melee weapon, Ready
    {302010, {8.51f, -2.58f, 1.85f, 16.4f, 0.f,    0.f,   4.04f,  -2.24f, -2.81f, 0.f, 0.f,
              0.f,   0.f,    0.f,   0.f,   -0.73f, 0.28f, -0.62f, 0.f,    0.f,    0.f}},
    // death knight, a one-handed melee weapon, Run
    {302020, {3.51f, -2.49f, 5.53f, -13.9f, -22.1f, 2.7f, -2.7f, 3.56f, 0.89f, 0.f, 0.f,
              0.f,   -0.89f, 0.19f, -0.41f, 0.f,    0.f,  0.f,   0.f,   0.f,   0.f}},
    // death knight, a one-handed melee weapon, Dazzle Shield
    {302050, {20.13f, 10.73f, -29.04f, 14.3f, -6.8f, 65.1f, 4.69f, -7.f, 2.35f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.55f,  0.f,    0.f,     0.f,   0.f,   0.5f,  0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a one-handed melee weapon, Overhead, wind-up
    {302140, {-0.44f, -5.8f, 15.92f, 38.4f,  6.9f, -21.7f, 0.f, 0.f,    0.f, 0.f, 0.f,
              0.f,    0.07f, -0.47f, -0.73f, 0.f,  0.f,    0.f, -29.2f, 0.f, 0.f}},
    // death knight, a one-handed melee weapon, Overhead, blow
    {302141, {4.07f, 3.04f,  -17.31f, 11.8f, 23.1f, -5.8f, 2.78f,  0.f,   3.74f, 0.f, 0.f,
              0.f,   -0.17f, -0.94f,  0.29f, 0.09f, 0.14f, -0.02f, 21.5f, 0.f,   0.f}},
    // death knight, a one-handed melee weapon, Overhead, follow-through
    {302142, {-0.99f, 2.2f,   -9.71f, 28.9f,  -18.7f, -25.7f, 5.74f,  0.f, 6.37f, 0.f, 0.f,
              0.f,    -0.26f, -0.86f, -0.43f, 0.63f,  0.44f,  -0.06f, 0.f, 0.f,   0.f}},
    // death knight, a one-handed melee weapon, Diagonal, wind-up
    {302150, {2.18f, -20.44f, 2.4f,   17.4f,  -0.7f, 25.f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,   -0.29f,  -0.02f, -0.91f, 0.f,   0.f,  0.f, -6.9f, 0.f, 0.f}},
    // death knight, a one-handed melee weapon, Diagonal, blow
    {302151, {-1.03f, 7.1f,   -13.03f, 11.8f,  14.7f, 3.4f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,    -0.09f, -0.98f,  -0.17f, 0.f,   0.f,  0.f, 27.3f, 0.f, 0.f}},
    // death knight, a one-handed melee weapon, Diagonal, follow-through
    {302152, {0.29f, 6.1f,  -8.53f, 20.7f, -3.4f, -4.8f, 0.3f, -2.42f, -0.33f, 0.f, 0.f,
              0.f,   0.81f, -0.5f,  0.31f, 0.f,   0.f,   0.f,  0.f,    0.f,    0.f}},
    // death knight, a one-handed melee weapon, Horizontal, wind-up
    {302160, {4.7f, -12.37f, 0.72f, 85.1f,  82.5f, -12.9f, 0.f, 0.f,   0.f, 0.f, 0.f,
              0.f,  -0.5f,   0.34f, -0.29f, 0.f,   0.f,    0.f, -7.5f, 0.f, 0.f}},
    // death knight, a one-handed melee weapon, Horizontal, blow
    {302161, {3.4f, -1.64f, -8.97f, -7.3f, 4.6f, -33.6f, 0.f, 0.f,  0.f, 0.f, 0.f,
              0.f,  0.f,    0.f,    0.f,   0.f,  0.f,    0.f, 2.5f, 0.f, 0.f}},
    // death knight, a one-handed melee weapon, Horizontal, follow-through
    {302162,
     {-2.55f, 11.8f, -11.09f, -74.f, 103.4f, 7.9f, -0.42f, 8.51f, -0.16f, 0.f, 0.f, 0.f, 0.55f, -0.83f, 0.09f, 0.f, 0.f,
      0.f,    14.1f, 0.f,     0.f,   0.f,    0.f,  0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f,   1.991f, 1.f,   0.f}},
    // death knight, a one-handed melee weapon, Horizontal, in-between
    {302163, {10.68f, -11.29f, 1.8f, 13.5f, 10.1f, 16.2f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.45f, 0.31f, -0.26f, 0.f, 0.f,
              0.f,    -6.5f,   0.f,  0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    1.25f, 1.f,    0.f}},
    // death knight, a one-handed melee weapon, Horizontal, in-between
    {302164,
     {8.37f, 4.47f, -13.13f, -4.6f, 27.4f, -27.6f, -0.35f, 7.11f, -0.13f, 0.f, 0.f, 0.f, 0.46f, -0.69f, 0.08f, 0.f, 0.f,
      0.f,   12.2f, 0.f,     0.f,   0.f,   0.f,    0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f,   1.732f, 1.f,   0.f}},
    // death knight, a one-handed melee weapon, Horizontal, in-between
    {302165,
     {-0.37f, 9.39f, -11.79f, -33.6f, 53.f, -1.2f, -0.41f, 8.37f, -0.16f, 0.f, 0.f, 0.f, 0.54f, -0.82f, 0.09f, 0.f, 0.f,
      0.f,    13.9f, 0.f,     0.f,    0.f,  0.f,   0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f,   1.839f, 1.f,   0.f}},
    // death knight, a one-handed melee weapon, Horizontal, in-between
    {302166, {3.24f, -12.79f, 2.39f, 46.1f, 30.9f, 20.8f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.5f, 0.34f,  -0.29f, 0.f, 0.f,
              0.f,   -7.4f,   0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   1.125f, 1.f,    0.f}},
    // death knight, a one-handed melee weapon, Backhand, wind-up
    {302170, {6.68f, 8.06f, -3.36f, 30.9f,  17.9f, -11.7f, -9.79f, 5.28f, -5.32f, 0.f, 0.f,
              0.f,   0.36f, -0.18f, -0.35f, 0.f,   0.f,    0.f,    8.1f,  0.f,    0.f}},
    // death knight, a one-handed melee weapon, Backhand, blow
    {302171, {-0.62f, -2.98f, -8.28f, 44.7f, 22.4f, -8.6f, 1.35f, 5.54f, -3.37f, 0.f, 0.f,
              0.f,    0.21f,  -0.97f, 0.16f, 0.f,   0.f,   0.f,   -8.3f, 0.f,    0.f}},
    // death knight, a one-handed melee weapon, Backhand, follow-through
    {302172, {-1.94f, -8.57f, -20.4f, 31.8f,  34.4f, 56.9f, 0.f, -6.44f, 3.67f, 0.f, 0.f,
              0.f,    -0.62f, -0.77f, -0.16f, 0.f,   0.f,   0.f, -13.f,  0.f,   0.f}},
    // death knight, a one-handed melee weapon, Shove, wind-up
    {302200, {-1.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.52f, -3.12f, 13.26f, 0.f, 0.f,
              0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   17.6f,  -3.f,   0.f}},
    // death knight, a one-handed melee weapon, Shove, push
    {302201, {-4.f, 0.f, -1.15f, 0.f, 0.f, 0.f, 14.88f, -4.37f, 13.95f, 0.f, 0.f,
              0.f,  0.f, 0.f,    0.f, 0.f, 0.f, 0.f,    -40.2f, 10.f,   0.f}},
    // death knight, a one-handed melee weapon, Shove, recover
    {302202, {-2.f, 0.f, 0.f, 0.f, 0.f, 0.f, 4.6f, -0.68f, 13.01f, 0.f, 0.f,
              0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f,  -17.1f, 4.f,    0.f}},
    // death knight, two melee weapons, Dazzle Shield
    {305050, {0.f,      0.f, 0.f, 0.f, 0.f,      0.f,      5.8244f, -10.3721f, 2.9597f, 94.0668f, 33.8923f,
              -60.951f, 0.f, 0.f, 0.f, -0.0282f, -0.0227f, 0.9331f, 0.f,       0.f,     0.f,      0.f,
              0.5f,     0.f, 0.f, 0.f, 0.f,      0.f,      0.f,     0.f,       0.f,     0.f,      0.f}},
    // death knight, two guns, Idle / Carry
    {306000, {2.95f,  2.38f,  -1.63f, 5.4f,   3.9f,   14.3f, 5.75f,  -3.37f, -1.1f, -1.3f, 5.2f,
              -20.5f, -0.97f, -0.18f, -0.14f, -0.84f, 0.34f, -0.42f, 0.f,    0.f,   0.f}},
    // death knight, two guns, Aim
    {306010, {13.08f, 4.57f, 8.53f, -6.9f, 2.4f,   -0.5f, 13.3f,  -6.76f, 8.5f, 8.7f, 2.5f,
              0.4f,   0.f,   0.f,   0.f,   -0.33f, 0.19f, -0.92f, 0.f,    0.f,  0.f}},
    // death knight, two guns, Dazzle Shield
    {306050,
     {0.3f,  2.02f, -2.36f, 0.f, 0.f, 0.f,  5.82f, -10.37f, 2.96f, 94.1f, 33.9f, -61.f, 0.f, 0.f, 0.f, -0.03f, -0.02f,
      0.93f, 0.f,   0.f,    0.f, 0.f, 0.5f, 0.f,   0.f,     0.f,   0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f}},
    // death knight, two guns, Shove, push
    {306201, {1.15f, 4.59f, 6.64f,  -68.4f, -65.4f, -62.7f, 2.16f, -2.89f, 7.27f, 53.6f, -60.2f,
              56.6f, 0.1f,  -0.22f, -0.97f, 0.f,    0.f,    0.f,   0.f,    17.1f, 0.1f}},
    // death knight, every weapon (the shared Pickup), Pickup
    {307030, {11.4f, 7.65f, 9.6f,   17.8f, 54.1f,  21.1f, 3.3f,  -5.06f, -19.8f, 0.f,   0.f,
              0.f,   0.83f, -0.26f, 0.49f, -0.13f, 0.99f, 0.07f, 9.1f,   -46.f,  20.1f, 0.f,
              0.f,   0.f,   0.f,    0.f,   0.f,    2.f,   0.f,   0.f,    0.f,    0.f,   0.f}},
    // death knight, every weapon (the shared Pickup), ?
    {307040, {6.65f, -5.65f, -6.45f, 6.4f,   29.f, -24.4f, 42.89f, -19.47f, 16.9f, -148.2f, 102.1f,
              0.f,   -0.92f, -0.32f, -0.23f, 0.f,  0.f,    0.f,    0.f,     0.f,   0.f,     0.f,
              0.f,   0.f,    0.f,    0.f,    0.f,  2.f,    0.f,    0.f,     0.f,   0.f,     0.f}},
    // death knight, a pistol, Idle / Carry
    {317000, {7.18f, 7.64f,  -2.26f, 29.6f,  2.8f,   14.1f, 2.75f,  -4.41f, -3.19f, 0.f, 0.f,
              0.f,   -0.25f, -0.92f, -0.31f, -0.24f, 0.95f, -0.19f, 0.f,    0.f,    0.f}},
    // death knight, a pistol, Aim
    {317010, {10.82f, 10.05f, 7.57f,  -1.7f,  2.5f,  -2.6f, 4.65f,  -6.37f, -2.45f, 0.f, 0.f,
              0.f,    0.01f,  -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, 0.f,    0.f,    0.f, 0.f,
              -1.15f, 2.55f,  16.3f,  0.f,    0.f,   1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // death knight, a pistol, Run
    {317020, {4.36f, 8.08f, 5.19f, 0.f, 0.f,    0.f,    -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
              0.32f, 0.f,   0.f,   0.f, -0.68f, -1.24f, 1.24f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a pistol, Dazzle Shield
    {317050,
     {10.03f, -0.08f, -7.98f, -26.3f, -46.f, 20.7f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,    0.f,    0.f,    0.f,   0.5f,  0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a pistol, Shove, wind-up
    {317200, {-1.f, 0.f,   0.f,  0.f, 0.f, 0.f, 7.59f, -1.74f, 13.46f, -75.8f, 52.8f, -135.3f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  19.4f, -3.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f,    2.f,   0.f,     0.f, 0.f, 0.f, 0.f}},
    // death knight, a pistol, Shove, push
    {317201, {-2.15f, -2.66f, -5.35f, 1.9f, -7.9f, 14.7f, 16.63f, -17.78f, 7.92f, 63.8f, -116.7f,
              40.9f,  0.f,    0.f,    0.f,  0.f,   0.6f,  -0.3f,  -38.1f,  10.f,  0.f,   0.f,
              0.f,    0.f,    0.f,    0.f,  0.f,   2.f,   0.f,    0.f,     0.f,   0.f,   0.f}},
    // death knight, a pistol, Shove, recover
    {317202,
     {-1.f,   0.f,  0.f, 0.f, 0.f, 0.f, 6.71f, -7.44f, 11.58f, 77.f, -124.7f, 25.7f, 0.f, 0.f, 0.f, 0.48f, 0.08f,
      -0.21f, -4.f, 4.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f,  2.f,     0.f,   0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Idle / Carry
    {318000, {22.32f, -2.58f, 4.35f,  5.5f,   45.6f, 96.6f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Aim
    {318010, {12.81f, 10.16f, 12.93f, -55.8f, 0.7f,  0.3f,  0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    0.39f,  -0.58f, -0.73f, -0.5f, 0.85f, -0.16f, 0.f, 0.f, 0.f, 6.91f,
              -2.26f, -0.13f, 0.f,    0.f,    0.f,   1.f,   0.f,    0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Run
    {318020,
     {0.83f, -1.17f, 5.57f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Dazzle Shield
    {318050,
     {-8.52f, 5.82f, -33.17f, 8.2f, -14.1f, -37.3f, 6.08f, -9.96f, 1.48f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 1.06f, 0.f,
      0.55f,  0.f,   0.f,     0.f,  0.f,    0.5f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Shove, wind-up
    {318200, {-5.f, -3.83f, -3.51f, 22.4f, -18.8f, 78.4f, 0.f,    0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,  0.f,    -5.f,   0.f,   -3.73f, 2.69f, -0.43f, 0.f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Shove, push
    {318201, {5.82f, -0.7f, 1.66f, 33.f, -30.3f, 81.1f, 0.f,   0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.1f,  21.8f, 0.2f, 0.f,    0.f,   0.23f, 0.f, -0.3f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a shoulder launcher, Shove, recover
    {318202, {-0.72f, -0.78f, -2.68f, 24.f, -34.f,  97.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    5.f,    0.f,  -5.31f, 1.31f, -0.86f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Idle / Carry
    {319000, {18.79f, -0.9f,  1.36f,  -16.4f, 26.7f, 68.1f, 0.f,    0.f, 0.f, 0.f, 0.f,
              0.f,    -0.25f, -0.92f, -0.31f, 0.67f, 0.74f, -0.05f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Aim
    {319010,
     {12.37f, 8.56f, 2.66f, 0.8f, 0.9f,  -2.3f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.01f, -0.98f, -0.25f, -0.5f, 0.85f,
      -0.16f, 0.f,   0.f,   0.f,  1.15f, -2.2f, 1.68f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // death knight, a sprayer, Run
    {319020, {2.42f, 5.85f, 5.87f, 13.7f, 12.6f, 19.4f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f,   2.4f,  0.08f, -0.1f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Shove, wind-up
    {319200, {-3.78f, 10.61f, 4.13f, 0.f, 0.f,  80.f,   -0.96f, -7.92f, 6.36f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    -5.f,  0.f, 0.8f, -0.15f, -2.1f,  0.f,    0.f,   0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Shove, push
    {319201, {10.06f, 5.63f, 12.11f, 0.f,   0.f,    85.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    -0.1f, 20.f,   -0.3f, -0.16f, -0.19f, -1.87f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, a sprayer, Shove, recover
    {319202, {-2.27f, 7.44f, 3.05f, 0.f, 0.f, 70.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   5.f,   0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, the laser cannon, Idle / Carry
    {320000, {20.45f, -14.05f, -6.17f, 0.5f,   4.5f,   122.f, 0.f,    0.f,   0.f, 0.f, 0.f,
              0.f,    -0.25f,  -0.92f, -0.31f, 0.67f,  0.74f, -0.05f, -14.f, 0.f, 0.f, 1.57f,
              3.71f,  2.18f,   47.9f,  1.6f,   -64.6f, 1.f,   0.f,    0.f,   0.f, 0.f, 0.f}},
    // death knight, the laser cannon, Aim
    {320010, {17.17f, 6.05f, 2.01f,  -22.4f, 7.3f,  36.2f, 0.f,    0.f,    0.f, 0.f, 0.f,
              0.f,    0.01f, -0.98f, -0.25f, -0.5f, 0.85f, -0.16f, -38.3f, 0.f, 0.f, 1.7f,
              1.45f,  0.f,   50.5f,  -51.2f, -1.6f, 0.f,   0.f,    0.f,    0.f, 0.f, 0.f}},
    // death knight, the laser cannon, Shove, wind-up
    {320200, {3.97f, -7.42f, 0.54f, -16.6f, -20.1f, 78.7f,  0.9f,  1.18f, 2.16f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    -5.f,  0.f,    9.07f,  -0.65f, 4.72f, -1.5f, 0.f,   0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, the laser cannon, Shove, push
    {320201, {7.03f, -2.26f, 10.57f, -35.f, -63.7f, 63.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   25.5f,  12.f,   0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, the Widowmaker, Idle / Carry
    {321000,
     {17.87f, -7.22f, -1.44f, 2.2f, 7.1f,  97.8f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, -0.04f, 0.99f,
      -0.12f, 0.f,    0.f,    0.f,  2.46f, 0.83f, 0.98f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // death knight, the Widowmaker, Aim
    {321010,
     {12.04f, 9.31f,  10.46f, -2.4f, 3.3f,  13.4f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.15f, -0.47f, -0.88f, -0.5f, 0.85f,
      -0.16f, -15.8f, 0.f,    0.f,   2.63f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // death knight, the Widowmaker, Run
    {321020, {4.06f, 1.38f, 1.f, 0.f, 0.f,   0.f, 0.f,   0.f,   0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   0.f, 0.f, 1.54f, 0.f, 0.09f, 30.9f, 20.7f, -38.5f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // death knight, the Widowmaker, Shove, wind-up
    {321200, {-1.88f, -2.3f, -4.35f, 0.f, 0.f,    63.f,  0.f, 0.f,  0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -5.f,   0.f, -0.75f, 1.61f, 0.f, 0.2f, 0.f, 0.7f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD's knights (agpose::adKnight; adposekind, 2026-11-27): the keys where the knight's, retargeted (fitKey), left a
    // hand out of reach on the death guard or the crossbow knight (vr_agrunt_test 231): the knight's key with its target
    // moved by the wrist's shortfall (both rows' averaged), Misc/quakevr's adposekind retarget (ROUND26.md, "adposekind").
    // AD knight, class 0, pose 1, phase 0 (the knight's retargeted: its reach brought in)
    {400010, {1.27f, 1.85f, 6.09f, 0.f, 0.f, 0.f, 0.61f, -2.39f, 5.41f, 0.f, 0.f, 0.f, 0.33f, -0.08f, -0.94f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 0, pose 10, phase 0 (the knight's retargeted: its reach brought in)
    {400100, {0.38f, 0.88f,  -0.07f, 0.f, 0.f, 0.f, 3.49f, 5.46f, -1.70f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.95f, 0.73f,
              0.12f, 20.10f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 0, pose 10, phase 1 (the knight's retargeted: its reach brought in)
    {400101, {1.08f,  0.52f,   -0.18f, 0.f, 0.f, 0.f, 6.65f, -1.68f, 0.02f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.02f, 1.f,
              -0.05f, -17.30f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 0, pose 10, phase 2 (the knight's retargeted: its reach brought in)
    {400102, {1.43f,  0.27f,   -0.49f, 0.f, 0.f, 0.f, 5.54f, 0.32f, 2.28f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.06f, 0.93f,
              -0.37f, -21.40f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 0, pose 11, phase 0 (the knight's retargeted: its reach brought in)
    {400110,
     {7.15f, -4.93f, -0.92f, 0.f, 0.f, 0.f, 0.39f, -0.52f, 0.27f, 0.f, 0.f, 0.f, 1.09f, -0.52f, -0.24f, 0.f, 0.f,
      0.f,   -8.50f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 0, pose 11, phase 1 (the knight's retargeted: its reach brought in)
    {400111,
     {3.63f, 3.25f,  -1.58f, 0.f, 0.f, 0.f, 1.39f, -0.33f, 0.44f, 0.f, 0.f, 0.f, 0.19f, -0.80f, -0.57f, 0.f, 0.f,
      0.f,   20.70f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 0, pose 11, phase 2 (the knight's retargeted: its reach brought in)
    {400112, {-0.24f, 0.83f, 0.f, 0.f, 0.f, 0.f, 2.81f, -0.45f, -0.46f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    2.90f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 0, pose 12, phase 0 (the knight's retargeted: its reach brought in)
    {400120,
     {3.03f, -2.23f, -10.24f, 0.f, 0.f, 0.f, 0.40f, -0.62f, 0.26f, 0.f, 0.f, 0.f, -0.64f, 0.36f, -0.76f, 0.f, 0.f,
      0.f,   -6.10f, 0.f,     0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,    0.f,   0.f,    0.f}},
    // AD knight, class 0, pose 12, phase 1 (the knight's retargeted: its reach brought in)
    {400121, {1.63f, 6.80f, -4.13f, 0.f, 0.f, 0.f, 1.14f, -0.46f, 0.43f, 0.f, 0.f, 0.f, 0.13f, -0.40f, -0.91f, 0.f, 0.f,
              0.f,   11.f,  0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 0, pose 12, phase 2 (the knight's retargeted: its reach brought in)
    {400122, {-4.56f, 6.82f,  -2.03f, 0.f, 0.f, 0.f, 2.93f, 0.39f, -0.73f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    12.10f, 0.f,    0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 0, pose 13, phase 0 (the knight's retargeted: its reach brought in)
    {400130, {-5.57f, -4.15f, -4.38f, 0.f, 0.f, 0.f, 0.99f, -1.f, 0.19f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f,   0.f,  0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 0, pose 13, phase 1 (the knight's retargeted: its reach brought in)
    {400131, {-1.76f, 4.60f, 5.62f, 0.f, 0.f, 0.f, 1.12f, -0.50f, 0.43f, 0.f, 0.f, 0.f, 0.08f, 0.32f, -0.84f, 0.f, 0.f,
              0.f,    9.40f, 0.f,   0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // AD knight, class 0, pose 13, phase 2 (the knight's retargeted: its reach brought in)
    {400132, {-11.47f, 3.90f, 9.25f, 0.f, 0.f, 0.f, 0.93f, -0.16f, 0.52f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,     6.20f, 0.f,   0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 0, pose 20, phase 0 (the knight's retargeted: its reach brought in)
    {400200, {-0.78f, 0.49f, -1.90f, 0.f, 0.f, 0.f, -1.77f, -3.13f, -1.87f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -4.f,   0.f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a rifle, Idle / Carry
    {401000,
     {16.86f, 3.83f, 13.79f, -22.f, -11.6f, 84.3f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.18f, -0.66f, -0.62f, -0.41f, 0.54f,
      -0.74f, 0.f,   0.f,    0.f,   0.f,    0.f,   0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a rifle, Aim
    {401010, {19.22f, 8.83f, 9.63f,  -7.f,  2.5f,  -2.2f, 1.98f,  -1.3f, 1.23f, 0.f, 0.f,
              0.f,    0.12f, -0.75f, 0.07f, -0.5f, 0.85f, -0.16f, 0.f,   0.f,   0.f, -3.87f,
              -2.03f, -1.3f, 0.f,    0.f,   0.f,   1.f,   0.f,    0.f,   0.f,   0.f, 0.f}},
    // AD knight, class 1, pose 20, phase 0 (the knight's retargeted: its reach brought in)
    {401200, {-3.26f, -1.20f, -3.67f, -17.40f, -21.70f, 72.70f, 0.f, 0.f, 0.f,  0.f, 0.f,
              0.f,    0.89f,  -1.67f, 0.20f,   0.f,     0.f,    0.f, 0.f, -5.f, 0.f, -4.39f,
              -2.31f, -0.15f, 0.50f,  1.20f,   0.f,     0.f,    0.f, 0.f, 0.f,  0.f, 0.f}},
    // AD knight, class 1, pose 20, phase 1 (the knight's retargeted: its reach brought in)
    {401201,
     {3.56f, -0.43f, -5.77f, -40.f, -88.90f, 64.80f, 0.f,    0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
      0.f,   0.f,    12.f,   0.f,   -2.91f,  1.62f,  -0.18f, 0.f, -0.30f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 2, pose 14, phase 1 (the knight's retargeted: its reach brought in)
    {402141, {1.90f, -0.52f, -13.28f, 12.40f, 8.f,   -4.10f, 2.78f,  0.f, 3.25f, 0.f, 0.f,
              0.f,   -0.17f, -0.94f,  0.29f,  0.09f, 0.14f,  -0.02f, 0.f, 6.10f, 0.f, 0.f,
              0.f,   0.f,    0.f,     0.f,    0.f,   0.f,    0.f,    0.f, 0.f,   0.f, 0.f}},
    // AD knight, class 2, pose 14, phase 2 (the knight's retargeted: its reach brought in)
    {402142, {-2.94f, -0.98f, -10.79f, 43.40f, -34.70f, -20.30f, 5.74f,  0.f, 5.54f, 0.f, 0.f,
              0.f,    -0.26f, -0.86f,  -0.43f, 0.63f,   0.44f,   -0.06f, 0.f, 0.f,   0.f, 0.f,
              0.f,    0.f,    0.f,     0.f,    0.f,     0.f,     0.f,    0.f, 0.f,   0.f, 0.f}},
    // AD knight, class 2, pose 15, phase 2 (the knight's retargeted: its reach brought in)
    {402152, {-0.94f, -2.79f, -9.57f, -0.40f, -4.20f, -4.10f, 0.30f, -1.60f, -0.29f, 0.f, 0.f,
              0.f,    0.81f,  -0.50f, 0.31f,  0.f,    0.f,    0.f,   0.f,    0.f,    0.f, 0.f,
              0.f,    0.f,    0.f,    0.f,    0.f,    0.f,    0.f,   0.f,    0.f,    0.f, 0.f}},
    // AD knight, class 2, pose 16, phase 1 (the knight's retargeted: its reach brought in)
    {402161, {2.87f, -1.35f, -7.77f, -7.30f, 4.60f, -33.60f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   4.40f,  0.f,    0.f,    0.f,   0.f,     0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 2, pose 16, phase 2 (the knight's retargeted: its reach brought in)
    {402162, {2.32f, -1.62f, -13.43f, -32.60f, 127.10f, -10.f, -0.42f, 5.61f, -0.14f, 0.f, 0.f,
              0.f,   0.55f,  -0.83f,  0.09f,   0.f,     0.f,   0.f,    8.50f, 0.f,    0.f, 0.f,
              0.f,   0.f,    0.f,     0.f,     0.f,     0.f,   0.f,    0.f,   0.f,    0.f, 0.f}},
    // AD knight, class 2, pose 17, phase 0 (the knight's retargeted: its reach brought in)
    {402170,
     {3.51f, -3.44f, -6.64f, 3.80f, 9.f, -17.50f, -9.79f, 3.49f, -4.63f, 0.f, 0.f, 0.f, 0.36f, -0.18f, -0.35f, 0.f, 0.f,
      0.f,   0.f,    0.f,    0.f,   0.f, 0.f,     0.f,    0.f,   0.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 2, pose 20, phase 0 (the knight's retargeted: its reach brought in)
    {402200, {-1.f,   0.f, 0.f,  0.f, 0.f, 0.f, 0.80f, -3.08f, 12.02f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.53f, -0.06f,
              -0.34f, 8.f, -3.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 4, pose 20, phase 1 (the knight's retargeted: its reach brought in)
    {404201, {8.31f, -0.13f, -0.33f, 0.f, 0.f, 85.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    12.f,   0.f, 0.f, 0.f,  0.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 5, pose 0, phase 0 (the knight's retargeted: its reach brought in)
    {405000, {2.97f, 2.43f, -2.50f, -27.80f, -25.10f, 4.10f, 2.09f, 2.88f, -0.84f, 28.10f, -25.10f,
              9.30f, 0.f,   0.f,    0.f,     0.f,     0.f,   0.f,   0.f,   0.f,    0.f,    0.f,
              0.f,   0.f,   0.f,    0.f,     0.f,     0.f,   0.f,   0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 5, pose 2, phase 0 (the knight's retargeted: its reach brought in)
    {405020, {9.05f, 0.55f, 10.76f, -6.80f, -47.40f, -2.20f, 8.47f,  -2.89f, 10.69f, 18.80f, -46.60f,
              7.10f, 0.f,   0.f,    0.f,    -0.55f,  0.78f,  -0.30f, 0.f,    0.f,    0.f,    0.f,
              0.f,   0.f,   0.f,    0.f,    0.f,     0.f,    0.f,    0.f,    0.f,    0.f,    0.f}},
    // AD knight, class 5, pose 14, phase 1 (the knight's retargeted: its reach brought in)
    {405141,
     {-3.41f, 1.96f, -1.69f, 19.20f, -20.50f, 9.60f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.34f, -0.58f, -0.74f, 0.f, 0.f,
      0.f,    0.f,   0.f,    0.f,    0.f,     0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 5, pose 14, phase 2 (the knight's retargeted: its reach brought in)
    {405142,
     {-5.91f, 0.18f, -7.88f, 50.80f, -28.60f, -43.40f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.07f, -0.98f, -0.22f, 0.f, 0.f,
      0.f,    9.40f, 0.f,    0.f,    0.f,     0.f,     0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 5, pose 15, phase 0 (the knight's retargeted: its reach brought in)
    {405150, {3.67f, -9.92f, -3.63f, 26.90f, 30.40f, 33.30f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,    0.f,    0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 5, pose 15, phase 1 (the knight's retargeted: its reach brought in)
    {405151, {-3.23f, 1.97f, -3.99f, 14.40f, 5.50f, 8.10f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   0.f,    0.f,    0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 5, pose 15, phase 2 (the knight's retargeted: its reach brought in)
    {405152,
     {-2.73f, -0.79f, -8.25f, 16.60f, -14.f, -10.60f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.42f, -0.88f, 0.22f, 0.f, 0.f,
      0.f,    0.f,    0.f,    0.f,    0.f,   0.f,     0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // AD knight, class 5, pose 16, phase 1 (the knight's retargeted: its reach brought in)
    {405161, {-3.11f, -0.66f, -6.92f, 3.40f, -5.50f, -18.60f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    15.40f, 0.f,    0.f,   0.f,    0.f,     0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 5, pose 16, phase 2 (the knight's retargeted: its reach brought in)
    {405162,
     {3.44f, 0.12f, -11.10f, -44.10f, 60.f, -5.80f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.25f, -0.97f, -0.07f, 0.f, 0.f,
      0.f,   7.90f, 0.f,     0.f,     0.f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD knight, class 5, pose 17, phase 0 (the knight's retargeted: its reach brought in)
    {405170, {2.81f, -3.32f, -4.33f, 27.20f, 10.70f, -20.50f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,    0.f,    0.f,    0.f,    0.f,     0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 5, pose 17, phase 1 (the knight's retargeted: its reach brought in)
    {405171,
     {-4.98f, -6.05f, -6.01f, 30.20f, 2.20f, -14.80f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.11f, -0.95f, 0.29f, 0.f, 0.f,
      0.f,    0.f,    0.f,    0.f,    0.f,   0.f,     0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f}},
    // AD knight, class 5, pose 17, phase 2 (the knight's retargeted: its reach brought in)
    {405172,
     {-9.70f, -6.28f, -16.08f, 20.90f, -8.50f, -11.80f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, -0.53f, -0.82f, -0.23f, 0.f, 0.f,
      0.f,    0.f,    0.f,     0.f,    0.f,    0.f,     0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD knight, class 5, pose 19, phase 0 (the knight's retargeted: its reach brought in)
    {405190, {5.42f,  8.67f, 11.10f, -41.60f, 68.f, -82.50f, 1.91f, -7.35f, 11.83f, 31.70f, 59.50f,
              52.40f, 1.19f, 0.33f,  -0.18f,  0.f,  0.f,     0.f,   0.f,    0.f,    0.f,    0.f,
              0.f,    0.f,   0.f,    0.f,     0.f,  0.f,     0.f,   0.f,    0.f,    0.f,    0.f}},
    // AD knight, class 5, pose 19, phase 1 (the knight's retargeted: its reach brought in)
    {405191, {-6.96f, -1.24f, -15.42f, -112.70f, -34.60f, -27.90f, -2.36f, -2.06f, -16.69f, 100.20f, -27.80f,
              23.50f, 0.17f,  -0.77f,  0.61f,    0.f,     0.f,     0.f,    0.f,    0.f,     0.f,     0.f,
              0.f,    0.f,    0.f,     0.f,      0.f,     0.f,     0.f,    0.f,    0.f,     0.f,     0.f}},
    // AD knight, class 5, pose 19, phase 2 (the knight's retargeted: its reach brought in)
    {405192, {-5.81f, -11.23f, -18.69f, -15.10f, 41.30f, -68.20f, -5.17f, 9.86f, -21.60f, 27.70f, 49.70f,
              53.20f, -0.26f,  -0.92f,  -0.31f,  -0.54f, 0.32f,   0.f,    0.f,   0.f,     0.f,    0.f,
              0.f,    0.f,     0.f,     0.f,     0.f,    0.f,     0.f,    0.f,   0.f,     0.f,    0.f}},
    // AD knight, class 5, pose 20, phase 1 (the knight's retargeted: its reach brought in)
    {405201, {0.95f,  -0.14f, 5.64f, -69.30f, -69.30f, -69.30f, 7.27f, -0.85f, 4.27f, 69.30f, -69.30f,
              69.30f, 0.f,    0.f,   0.f,     0.f,     0.f,     0.f,   0.f,    10.f,  0.f,    0.f,
              0.f,    0.f,    0.f,   0.f,     0.f,     0.f,     0.f,   0.f,    0.f,   0.f,    0.f}},
    // AD knight, class 5, pose 20, phase 2 (the knight's retargeted: its reach brought in)
    {405202, {-0.14f, 2.72f, 5.69f, -69.30f, -65.f, -67.50f, 3.44f, -3.21f, 4.29f, 81.10f, -63.40f,
              68.80f, 0.f,   0.f,   0.f,     0.f,   0.f,     0.f,   0.f,    4.f,   0.f,    0.f,
              0.f,    0.f,   0.f,   0.f,     0.f,   0.f,     0.f,   0.f,    0.f,   0.f,    0.f}},
    // AD knight, class 6, pose 2, phase 0 (the knight's retargeted: its reach brought in)
    {406020, {1.51f, 3.51f, 5.04f, 0.f, 0.f, 0.f, -4.28f, -1.86f, 2.12f, 0.f, 0.f, 0.f, 0.13f, 0.06f, -0.28f, 0.f, 0.f,
              0.f,   0.f,   0.f,   0.f, 0.f, 0.f, 0.f,    0.f,    0.f,   0.f, 0.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // AD knight, class 6, pose 20, phase 1 (the knight's retargeted: its reach brought in)
    {406201, {1.67f,  0.43f, 4.53f,  -68.40f, -65.40f, -62.70f, 0.55f, -1.29f, 5.91f, 53.60f, -60.20f,
              56.60f, 0.10f, -0.22f, -0.97f,  0.f,     0.f,     0.f,   0.f,    10.f,  0.f,    0.f,
              0.f,    0.f,   0.f,    0.f,     0.f,     0.f,     0.f,   0.f,    0.f,   0.f,    0.f}},
    // AD knight, class 7, pose 3, phase 0 (the knight's retargeted: its reach brought in)
    {407030, {-4.91f, 2.43f, 14.83f, -7.40f, 23.20f, 25.80f, 7.83f,  -7.42f, -5.44f,  0.f, 0.f,
              -0.30f, 0.83f, -0.26f, 0.49f,  -0.80f, 0.35f,  -0.48f, 9.f,    -46.80f, 0.f, 0.f,
              0.f,    0.f,   0.f,    0.f,    0.f,    0.f,    0.f,    0.f,    0.f,     0.f, 0.f}},
    // AD knight, class 17, pose 0, phase 0 (the knight's retargeted: its reach brought in)
    {417000, {2.97f, 6.89f,  -3.06f, 0.f,    14.6f,  0.f,   2.47f,  -1.99f, -2.84f, 0.f, 0.f,
              0.f,   -0.25f, -0.92f, -0.31f, -0.24f, 0.95f, -0.19f, 0.f,    0.f,    0.f, 0.f,
              0.f,   0.f,    0.f,    5.3f,   0.f,    1.f,   0.f,    0.f,    0.f,    0.f, 0.f}},
    // AD Knight, a pistol, Aim
    {417010,
     {3.21f,  7.56f, 7.81f, -3.1f, -2.8f, -44.2f, 0.f,   0.f,   0.f, 0.f, 0.f, 0.f, 0.21f, -0.55f, -0.77f, 0.4f, 0.71f,
      -0.58f, 0.f,   0.f,   0.f,   0.54f, -1.26f, 1.18f, 16.3f, 0.f, 0.f, 0.f, 0.f, 0.f,   0.f,    0.f,    0.f}},
    // AD Knight, a pistol, Run
    {417020, {5.75f, 4.09f, 5.73f, 29.1f, 0.f,   0.f,    -1.72f, 0.f, 0.f, 0.f, 5.8f, 0.f, 0.f, 0.f, 0.f, -0.31f, 0.16f,
              0.32f, 0.f,   0.f,   0.f,   -1.4f, -0.62f, 0.33f,  0.f, 0.f, 0.f, 1.f,  0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 17, pose 20, phase 1 (the knight's retargeted: its reach brought in)
    {417201, {-1.11f, -1.53f, -2.01f, 0.f, 0.f, 0.f,   14.67f, -12.76f, 13.86f, 88.50f, -104.70f,
              52.f,   0.f,    0.f,    0.f, 0.f, 0.60f, -0.30f, -36.60f, 10.f,   0.f,    0.f,
              0.f,    0.f,    0.f,    0.f, 0.f, 2.f,   0.f,    0.f,     0.f,    0.f,    0.f}},
    // AD knight, class 17, pose 20, phase 2 (the knight's retargeted: its reach brought in)
    {417202,
     {0.74f,  -0.34f, -3.01f, 0.f, 0.f, 0.f, 7.73f, -3.28f, 3.88f, 77.f, -124.70f, 25.70f, 0.f, 0.f, 0.f, 0.48f, 0.08f,
      -0.21f, -4.f,   4.f,    0.f, 0.f, 0.f, 0.f,   0.f,    0.f,   0.f,  2.f,      0.f,    0.f, 0.f, 0.f, 0.f}},
    // AD Knight, a shoulder launcher, Idle / Carry
    {418000,
     {11.77f, 0.21f, 7.88f, -9.9f, 3.4f,   90.7f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, -0.25f, -0.92f, -0.31f, 0.67f, 0.74f,
      -0.05f, 0.f,   0.f,   0.f,   -0.49f, -2.f,  -3.48f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,    0.f,    0.f,    0.f}},
    // AD Knight, a shoulder launcher, Aim
    {418010,
     {13.86f, 6.9f, 16.46f, -2.8f, 4.6f,   -1.7f,  0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.31f, 0.13f, -0.94f, -0.5f, 0.85f,
      -0.16f, 0.f,  0.f,    0.f,   -0.14f, -1.26f, -3.77f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // AD knight, class 18, pose 20, phase 0 (the knight's retargeted: its reach brought in)
    {418200, {-0.15f, 0.10f, -2.02f, 0.f, 0.f,   80.f, 0.f, 0.f, 0.f, 0.f,   0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,    0.f,   -5.f,   0.f, 2.99f, -3.f, 0.f, 0.f, 0.f, 0.70f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 18, pose 20, phase 1 (the knight's retargeted: its reach brought in)
    {418201, {9.12f, 0.01f, 0.82f, 0.f, 0.f, 85.f, 0.f,   0.f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f,
              0.f,   0.f,   12.f,  0.f, 0.f, 0.f,  0.23f, 0.f, -0.30f, 0.f, 1.f, 0.f, 0.f, 0.f, 0.f, 0.f}},
    // AD knight, class 20, pose 20, phase 1 (the knight's retargeted: its reach brought in)
    {420201,
     {10.86f, -2.55f, 10.23f, -56.50f, -61.50f, 70.90f, 0.f,    0.f, 0.f, 0.f, 0.f, 0.f, 0.12f, 0.49f, -0.62f, 0.f, 0.f,
      0.f,    0.f,    12.f,   0.f,     -0.83f,  0.21f,  -0.30f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f,   0.f,   0.f,    0.f}},
    // (AD's knights' rows end)
    {-1, {}}, // (the end)
};

// QC's grunt-made fit of each kind (vr_armedmon.qc VR_AM_Row: vr_am_fit_scale): a place on the grunt times this is the
// enforcer's.
// (the death knight: his shoulders 26.5 apart (the grunt's 18.4, the enforcer's 24), his arm 16.4 (15.2, 15))
constexpr glm::vec3 fitScale[agpose::numKinds] =
    {glm::vec3{1.f, 1.f, 1.f},
     glm::vec3{1.f, 1.35f, 1.1f},
     glm::vec3{1.f, 1.06f, 1.f},
     glm::vec3{1.f, 1.44f, 1.15f},
     glm::vec3{1.f, 0.95f, 1.f},
     glm::vec3{1.f, 0.95f, 1.f}};

// The kind whose shipped keys and IK stretch each kind ships (its own: itself): a kind with none of its own, the
// knight, ships the grunt's, fitted to its body as the Pose Studio's "Copy to the other kind" fits them (fitKey: its
// places by fitScale's ratio), until his own are tuned and shipped (archive/ROUND23.md, "Armed knights: shipped poses
// and every weapon class"). The death knight ships the grunt's too, fitted (1 1.44 1.15): measured against the
// enforcer's (fitted 1 1.07 1.05), the grunt's rest hold put his sword 8 units from his own fist, the enforcer's 16
// (test 95's spawn check; the Pose Keys test 9/3 either way; archive/ROUND23.md, "Death knights as armed humanoids"). A
// row of the kind's own (his keys of 2026-10-31) replaces the followed kind's for its code alone (shippedOf,
// shippedStretchOf). AD's knights (agpose::adKnight; adposekind) ship the knight's keys as he has them (its own rows,
// else the grunt's fitted to him: shippedOf follows the chain), retargeted to their bodies by fitKey: QC's fits put the
// poses' base on their shoulders (vr_am_fit_scale 1 0.95 1 and their shifts), the keys' places scale by width (0.95
// / 1.06), their turns and the elbows' poles (the chest's frame, the same axes on both rigs) carry as they are. The
// knight's rig is the closest (adrigfix's bone lengths and rest angles: 28 against the grunt's 31); their arms
// (17.6, 15.1) against his 16.7: the IK stretch carries the crossbow knight's shorter reach (shippedStretch's AD rows).
// AD's crossbow knight (agpose::adCrossbow; retarget2) ships the AD Knight kind's keys and IK stretch (its rows; his
// fit the same, so they carry as they are): split from the death guard's, seeded so nothing moved.
constexpr int shippedFrom[agpose::numKinds] = {0, 1, 0, 0, 2, 4};

// Key `k` of code `code`, made for kind `from`'s body, fitted to kind `to`'s (its places scaled; its turns as they are).
void fitKey(agpose::Key& k, int code, int from, int to)
{
    const glm::vec3 s = fitScale[to] / fitScale[from];
    k.v[agpose::RPos] *= s;
    k.v[agpose::LPos] *= s;
    if (agpose::isLegCode(code))
    {
        k.v[agpose::LegKneelKnee] *= s; // (the legs' places: all but the pelvis's turn)
        k.v[agpose::LegKneelFoot] *= s;
        k.v[agpose::LegPlantKnee] *= s;
    }
}

struct Entry
{
    int         code{-1};
    agpose::Key k;
};

constexpr int maxEntries = 512;

struct AgposeState
{
    za::Vector<Entry> over; // vr_agrunt_poses parsed
    za::String        parsed;
    bool              everParsed{false};
    unsigned          parsedSerial{0}; // posesSerial when last compared
    int               previewCode{-1};
    agpose::Key       previewKey;
};
AgposeState agposeState;

// questopt5-7: bumped by vr_agrunt_poses' / vr_agrunt_ik_stretch's callbacks (registerCommands): parse() and
// parseStretch() compare the whole string (long with many keys) only after a change, not at every key lookup
unsigned posesSerial   = 1; // seat-shared: the archived pose keys are the game's, not a seat's
unsigned stretchSerial = 1; // seat-shared: likewise

[[nodiscard]] bool validCode(int c)
{
    // (a strike's in-between keys: its phases 3..9)
    return (c >= 0 && agpose::kindOf(c) < agpose::numKinds && agpose::isClass(agpose::classOf(c)) &&
            agpose::poseOf(c) < agpose::NumPoses &&
            agpose::phaseOf(c) < (agpose::isStrike(agpose::poseOf(c)) ? agpose::maxStrikeKeys : agpose::numPhases)) ||
           (agpose::isSharedKey(c) && agpose::kindOf(c) < agpose::numKinds);
}

// (an old-format code read as the new: agpose::codeFromOld; written back new by the next write)
void agposeParse()
{
    if (agposeState.everParsed && agposeState.parsedSerial == posesSerial && !(static_cast<int>(sv_perf_off.value) & 2048))
    {
        return;
    }
    agposeState.parsedSerial = posesSerial;
    const char* text         = vr_agrunt_poses.string ? vr_agrunt_poses.string : "";
    if (agposeState.everParsed && ZA_STRCMP(agposeState.parsed.cStr(), text) == 0)
    {
        return;
    }
    agposeState.everParsed = true;
    agposeState.parsed     = za::String{text};
    agposeState.over.clear();
    const char* p = text;
    while (*p && static_cast<int>(agposeState.over.size()) < maxEntries)
    {
        Entry e;
        char* end = nullptr;
        e.code    = agpose::codeFromOld(static_cast<int>(strtol(p, &end, 10)));
        bool ok   = end != p;
        p         = end;
        for (int i = 0; i < agpose::NumParts * 3 && ok; i++)
        {
            const float f = strtof(p, &end);
            if (end == p && i >= agpose::numOldParts * 3)
            {
                break; // (an entry from before the off-hand parts: the rest zero, no change and Auto)
            }
            ok                  = end != p;
            e.k.v[i / 3][i % 3] = f;
            p                   = end;
        }
        if (ok && validCode(e.code))
        {
            agposeState.over.pushBack(e);
        }
        const char* semi = ZA_STRCHR(p, ';');
        if (!semi)
        {
            break;
        }
        p = semi + 1;
    }
}

// How many of key `k`'s parts its text and dump rows carry: the first seven, the off hand's too when any is set (older
// builds read the first seven and skip the rest of an entry).
[[nodiscard]] int partsOf(const agpose::Key& k)
{
    for (int i = agpose::numOldParts; i < agpose::NumParts; i++)
    {
        if (k.v[i] != glm::vec3{0.f})
        {
            return agpose::NumParts;
        }
    }
    return agpose::numOldParts;
}

void write()
{
    za::String text;
    for (const Entry& e : agposeState.over)
    {
        text += va("%d", e.code);
        for (int i = 0; i < partsOf(e.k) * 3; i++)
        {
            text += va(" %g", static_cast<double>(e.k.v[i / 3][i % 3]));
        }
        text += ";";
    }
    Cvar_SetQuick(&vr_agrunt_poses, text.cStr());
    agposeParse();
}

// shippedRow's index (questopt5-6): each code's first row, sorted by code, made at the first lookup (the table is
// fixed): a binary search instead of a walk of the 466 rows (~41 KB; a code with no row walked them all) for each of
// the armed humanoids' key lookups, ~4 of agpose's ~8 us a call on the PC in ad_sepulcher. sv_perf_off 1024: the walk.
struct ShippedAt
{
    int code;
    int row;
};
constexpr int shippedCount = static_cast<int>(sizeof(shipped) / sizeof(shipped[0]));
ShippedAt     shippedIndex[shippedCount]; // seat-shared: a fixed table's index (the same for every seat)
int           shippedIndexed = -1;        // seat-shared: its count; -1 not made yet

void makeShippedIndex()
{
    shippedIndexed = 0;
    for (int r = 0; r < shippedCount; r++)
    {
        const int code = shipped[r].code;
        if (code < 0)
        {
            continue;
        }
        // (insertion by code; a code already in keeps its first row, as the walk found it)
        int at = shippedIndexed;
        while (at > 0 && shippedIndex[at - 1].code > code)
        {
            at--;
        }
        if (at > 0 && shippedIndex[at - 1].code == code)
        {
            continue;
        }
        for (int i = shippedIndexed; i > at; i--)
        {
            shippedIndex[i] = shippedIndex[i - 1];
        }
        shippedIndex[at] = {code, r};
        shippedIndexed++;
    }
}

[[nodiscard]] int shippedRowOf(int code)
{
    if (static_cast<int>(sv_perf_off.value) & 1024)
    {
        for (int r = 0; r < shippedCount; r++)
        {
            if (shipped[r].code == code && code >= 0)
            {
                return r;
            }
        }
        return -1;
    }
    if (shippedIndexed < 0)
    {
        makeShippedIndex();
    }
    int lo = 0, hi = shippedIndexed;
    while (lo < hi)
    {
        const int mid = (lo + hi) / 2;
        if (shippedIndex[mid].code < code)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }
    return lo < shippedIndexed && shippedIndex[lo].code == code ? shippedIndex[lo].row : -1;
}

[[nodiscard]] bool shippedRow(int code, agpose::Key& out)
{
    const int r = shippedRowOf(code);
    if (r < 0)
    {
        return false;
    }
    for (int i = 0; i < agpose::NumParts * 3; i++)
    {
        out.v[i / 3][i % 3] = shipped[r].v[i];
    }
    return true;
}

// The rifle's (Gun's) code for a gun category's (the same kind, pose and phase); -1 for any other class, and for the
// Pickup (a class with no Pickup of its own takes the shared key: agpose::editTarget).
[[nodiscard]] int rifleOf(int code)
{
    const int klass = agpose::classOf(code);
    return klass != agpose::Gun && agpose::isGunCategory(klass) && !agpose::isSharedPose(agpose::poseOf(code))
               ? agpose::code(agpose::kindOf(code), agpose::Gun, agpose::poseOf(code), agpose::phaseOf(code))
               : -1;
}

} // namespace

int qvr::agpose::shippedKind(int kind)
{
    return kind >= 0 && kind < agpose::numKinds ? shippedFrom[kind] : kind;
}

namespace
{

// Code `code`'s shipped key: its row, else a gun category's rifle row; a kind that ships another's (shippedFrom: the
// knight) its own row of that code if it has one (his own keys, shipped as he set them), else that kind's, fitted (as
// an archived key of its own replaces only its code: its own rifle row is not laid on its gun categories).
[[nodiscard]] bool shippedOf(int code, agpose::Key& out)
{
    const int kind = agpose::kindOf(code);
    // (the Dazzle Shield: each kind its own, never another kind's fitted: the dazzle's tweaks were per kind)
    const int from = kind >= 0 && kind < agpose::numKinds && agpose::poseOf(code) != agpose::Dazzle ? shippedFrom[kind] : kind;
    if (from != kind)
    {
        // (its own row; else the followed kind's as that kind ships it (AD's knights: the knight's, his own row or the
        // grunt's fitted to him), fitted)
        if (shippedRow(code, out))
        {
            return true;
        }
        if (!shippedOf(from * agpose::kindStride + agpose::withinKind(code), out))
        {
            return false;
        }
        fitKey(out, code, from, kind);
        return true;
    }
    const int rifle = rifleOf(code);
    return shippedRow(code, out) || (rifle >= 0 && shippedRow(rifle, out));
}

[[nodiscard]] float rounded(float f, float per)
{
    return static_cast<float>(static_cast<int>(f * per + (f < 0.f ? -0.5f : 0.5f))) / per;
}

// Whether key `code`'s part is a turn (degrees: kept to 0.1) or a place (units: 0.01); the legs' key: its pelvis's turn.
[[nodiscard]] bool isTurn(int code, int part)
{
    if (agpose::isLegCode(code))
    {
        return part == agpose::LegPelvisTurn;
    }
    return part == agpose::RTurn || part == agpose::LTurn || part == agpose::Torso || part == agpose::GripTurn;
}

// The steps key `code`'s part is kept to (set, the dump's rows): a turn 0.1 degree, a place 0.01 unit, a strike key's
// time 0.001 of a phase; and the decimals that prints.
[[nodiscard]] float perOf(int code, int part)
{
    return part == agpose::Time && !agpose::isLegCode(code) ? 1000.f : isTurn(code, part) ? 10.f : 100.f;
}
[[nodiscard]] int decimalsOf(int code, int part)
{
    const float per = perOf(code, part);
    return per >= 1000.f ? 3 : per >= 100.f ? 2 : 1;
}

[[nodiscard]] bool same(int code, const agpose::Key& a, const agpose::Key& b)
{
    for (int i = 0; i < agpose::NumParts; i++)
    {
        const float eps = 0.5f / perOf(code, i);
        for (int c = 0; c < 3; c++)
        {
            if (za::abs(a.v[i][c] - b.v[i][c]) > eps)
            {
                return false;
            }
        }
    }
    return true;
}

void dropCode(int code)
{
    za::Vector<Entry> kept;
    for (const Entry& e : agposeState.over)
    {
        if (e.code != code)
        {
            kept.pushBack(e);
        }
    }
    agposeState.over = static_cast<za::Vector<Entry>&&>(kept);
}

// Whether class `klass` of `kind` ships a Pickup override (its row, else the followed kind's, fitted; none where the
// kind's own "no override" row says so), and its key.
[[nodiscard]] bool shippedOverride(int kind, int klass, int pose, agpose::Key& out)
{
    out = agpose::Key{};
    agpose::Key mark;
    return !shippedRow(agpose::noOverrideCode(kind, klass, pose), mark) &&
           shippedOf(agpose::code(kind, klass, pose, 0), out);
}

// A class's "no override" mark (its Pickup's phase 2: agpose::noOverrideCode).
[[nodiscard]] bool isNoOverrideCode(int c)
{
    return c >= 0 && agpose::isClass(agpose::classOf(c)) && agpose::isSharedPose(agpose::poseOf(c)) &&
           agpose::phaseOf(c) == 2;
}

[[nodiscard]] bool archived(int c)
{
    for (const Entry& e : agposeState.over)
    {
        if (e.code == c)
        {
            return true;
        }
    }
    return false;
}

// QC constants that are a stance's place (the grunt's: vr_agarms' pose places them from its chest, fitted): the key's
// part moves them by its change, exactly (its direction turned by the part's turn). Their values are the QC's own,
// read by name from the loaded progs (progs::globalVec; design review 10: one source, no copy here; FTEQCC cannot
// build a global vector from shared #defines, ROUND23 "One hit record, part 5").
struct QcConstant
{
    int         klass, pose, part;
    const char* name;
    const char* fwName; // ("" none)
};
constexpr QcConstant qcConstants[] = {
    {agpose::Melee, agpose::Carry, agpose::RPos, "VR_AGP_CARRY_R", "VR_AGP_CARRY_R_FW"},
    {agpose::Melee2, agpose::Carry, agpose::RPos, "VR_AGP_PORT", "VR_AGP_PORT_FW"},
    {agpose::Pole, agpose::Carry, agpose::RPos, "VR_AGP_PORT", "VR_AGP_PORT_FW"},
    {agpose::Melee, agpose::Aim, agpose::RPos, "VR_AGP_READY", "VR_AGP_READY_FW"},
    {agpose::Melee, agpose::Aim, agpose::LPos, "VR_AGP_FREE_L", ""},
    {agpose::Pole, agpose::Aim, agpose::RPos, "VR_AGP_POLE_READY", ""},
    {agpose::Fists, agpose::Aim, agpose::RPos, "VR_AGP_GUARD_R", ""},
    {agpose::Fists, agpose::Aim, agpose::LPos, "VR_AGP_GUARD_L", ""},
};

[[nodiscard]] glm::vec3 turned(const glm::vec3& v, const glm::vec3& rotDeg)
{
    const float a = glm::length(rotDeg);
    if (a < 1e-4f)
    {
        return v;
    }
    return glm::angleAxis(a * (3.14159265f / 180.f), rotDeg / a) * v;
}

// The IK stretch per kind and class (agpose::stretch): the shipped factors (vr_agrunt_pose_dump prints rows to paste
// here: {kind, class, factor}; a kind and class with no row 1, no stretch), then vr_agrunt_ik_stretch's changes.
struct StretchRow
{
    int   kind, klass;
    float by;
};
constexpr StretchRow shippedStretch[] = {
    {0, 0, 1.20f},  // grunt, fists
    {0, 1, 1.30f},  // grunt, a rifle
    {0, 2, 1.20f},  // grunt, a one-handed melee weapon
    {0, 3, 1.25f},  // grunt, a two-handed melee weapon
    {0, 4, 1.14f},  // grunt, a chainsaw
    {0, 5, 1.05f},  // grunt, two melee weapons
    {0, 6, 1.20f},  // grunt, two guns
    {0, 17, 1.15f}, // grunt, a pistol
    {0, 18, 1.20f}, // grunt, a shoulder launcher
    {0, 19, 1.25f}, // grunt, a sprayer
    {0, 20, 1.20f}, // grunt, the laser cannon
    {0, 21, 1.25f}, // grunt, the Widowmaker
    {0, 22, 1.30f}, // grunt, a pole weapon
    {1, 0, 1.15f},  // enforcer, fists
    {1, 1, 1.30f},  // enforcer, a rifle
    {1, 2, 1.15f},  // enforcer, a one-handed melee weapon
    {1, 4, 1.25f},  // enforcer, a chainsaw
    {1, 5, 1.20f},  // enforcer, two melee weapons
    {1, 6, 1.29f},  // enforcer, two guns
    {1, 17, 1.12f}, // enforcer, a pistol
    {1, 18, 1.32f}, // enforcer, a shoulder launcher
    {1, 19, 1.23f}, // enforcer, a sprayer
    {1, 20, 1.34f}, // enforcer, the laser cannon
    {1, 21, 1.20f}, // enforcer, the Widowmaker
    {1, 22, 1.50f}, // enforcer, a pole weapon
    {2, 0, 1.20f},  // knight, fists
    {2, 1, 1.41f},  // knight, a rifle
    {2, 2, 1.25f},  // knight, a one-handed melee weapon
    {2, 3, 1.20f},  // knight, a two-handed melee weapon
    {2, 6, 1.26f},  // knight, two guns
    {2, 17, 1.20f}, // knight, a pistol
    {2, 18, 1.25f}, // knight, a shoulder launcher
    {2, 20, 1.30f}, // knight, the laser cannon
    {2, 21, 1.40f}, // knight, the Widowmaker
    {2, 22, 1.30f}, // knight, a pole weapon
    {3, 0, 1.39f},  // death knight, fists
    {3, 1, 1.50f},  // death knight, a rifle
    {3, 2, 1.20f},  // death knight, a one-handed melee weapon
    {3, 6, 1.40f},  // death knight, two guns
    {3, 17, 1.25f}, // death knight, a pistol
    {3, 18, 1.50f}, // death knight, a shoulder launcher
    {3, 19, 1.50f}, // death knight, a sprayer
    {3, 20, 1.34f}, // death knight, the laser cannon
    {3, 21, 1.50f}, // death knight, the Widowmaker
    {4, 1, 1.25f},  // AD Knight, a rifle
    {4, 17, 1.50f}, // AD Knight, a pistol
    {4, 21, 1.25f}, // AD Knight, the Widowmaker
    {-1, -1, 1.f},  // (the end)
};

struct StretchState
{
    za::String parsed;
    bool       everParsed{false};
    unsigned   parsedSerial{0};                            // stretchSerial when last compared
    float      by[agpose::numKinds][agpose::NumClasses]{}; // (0: none archived)
};
StretchState stretchState;

[[nodiscard]] float shippedStretchOf(int kind, int klass)
{
    // (its own row, else the kind it ships the keys of: the knight's, the grunt's; AD's knights the knight's, his the grunt's)
    const int from  = kind >= 0 && kind < agpose::numKinds ? shippedFrom[kind] : kind;
    const int from2 = from >= 0 && from < agpose::numKinds ? shippedFrom[from] : from;
    for (const int k : {kind, from, from2})
    {
        for (const StretchRow& r : shippedStretch)
        {
            if (r.kind == k && r.klass == klass && r.kind >= 0)
            {
                return r.by;
            }
        }
    }
    return 1.f;
}

void parseStretch()
{
    if (stretchState.everParsed && stretchState.parsedSerial == stretchSerial &&
        !(static_cast<int>(sv_perf_off.value) & 2048))
    {
        return;
    }
    stretchState.parsedSerial = stretchSerial;
    const char* text          = vr_agrunt_ik_stretch.string ? vr_agrunt_ik_stretch.string : "";
    if (stretchState.everParsed && ZA_STRCMP(stretchState.parsed.cStr(), text) == 0)
    {
        return;
    }
    stretchState.everParsed = true;
    stretchState.parsed     = za::String{text};
    for (auto& row : stretchState.by)
    {
        for (float& f : row)
        {
            f = 0.f;
        }
    }
    const char* p   = text;
    const auto  sep = [&p]
    {
        while (*p == ',' || *p == ' ')
        {
            p++; // (commas as spaces: "0,1,1.15" set from a script line, where quotes are awkward)
        }
    };
    while (*p)
    {
        char* end = nullptr;
        sep();
        const int kind = static_cast<int>(strtol(p, &end, 10));
        bool      ok   = end != p;
        p              = end;
        sep();
        const int klass = ok ? static_cast<int>(strtol(p, &end, 10)) : -1;
        ok              = ok && end != p;
        p               = ok ? end : p;
        sep();
        const float by = ok ? strtof(p, &end) : 0.f;
        ok             = ok && end != p;
        p              = ok ? end : p;
        if (ok && kind >= 0 && kind < agpose::numKinds && agpose::isClass(klass) && by > 0.f)
        {
            stretchState.by[kind][klass] = za::clamp(by, 1.f, agpose::stretchMost);
        }
        const char* semi = ZA_STRCHR(p, ';');
        if (!semi)
        {
            break;
        }
        p = semi + 1;
    }
}

void writeStretch()
{
    za::String text;
    for (int k = 0; k < agpose::numKinds; k++)
    {
        for (const int c : agpose::classOrder)
        {
            if (stretchState.by[k][c] > 0.f)
            {
                text += va("%d %d %g;", k, c, static_cast<double>(stretchState.by[k][c]));
            }
        }
    }
    Cvar_SetQuick(&vr_agrunt_ik_stretch, text.cStr());
    parseStretch();
}

// vr_agrunt_pose_key <code> [<21 numbers> | reset]: key `code` printed; set (as the Pose Studio's drag keeps it); or
// its archived change dropped (the shipped key again). Old-format codes are read as the new (codeFromOld).
void key_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_agrunt_pose_key <code> [<21 numbers> | reset]\n");
        return;
    }
    const int c = agpose::codeFromOld(Q_atoi(Cmd_Argv(1)));
    if (!validCode(c))
    {
        Con_Printf("vr_agrunt_pose_key: %d is no key's code\n", c);
        return;
    }
    if (Cmd_Argc() == 3 && !ZA_STRCMP(Cmd_Argv(2), "reset"))
    {
        const int t = agpose::editTarget(c); // (a class's Pickup with no override: the shared key's)
        agposeParse();
        dropCode(t);
        write();
    }
    else if (Cmd_Argc() >= 2 + agpose::numOldParts * 3)
    {
        // (21 numbers, the first seven parts: the off hand's left as zero; or all 30)
        agpose::Key k;
        for (int i = 0; i < agpose::NumParts * 3 && 2 + i < Cmd_Argc(); i++)
        {
            k.v[i / 3][i % 3] = static_cast<float>(Q_atof(Cmd_Argv(2 + i)));
        }
        agpose::set(c, k);
    }
    const agpose::Key k = agpose::value(c);
    Con_Printf("agpose key %d (%s, %s, %s): R %g %g %g turn %g %g %g\n",
               c,
               agpose::kindName(agpose::kindOf(c)),
               agpose::className(agpose::classOf(c)),
               agpose::poseName(agpose::classOf(c), agpose::poseOf(c)),
               static_cast<double>(k.v[0].x),
               static_cast<double>(k.v[0].y),
               static_cast<double>(k.v[0].z),
               static_cast<double>(k.v[1].x),
               static_cast<double>(k.v[1].y),
               static_cast<double>(k.v[1].z));
    Con_Printf("agpose key %d off hand: %s, grip offset %g %g %g turn %g %g %g, free L %g %g %g turn %g %g %g\n",
               c,
               agpose::offModeName(agpose::offModeOf(k.v[agpose::OffHand])),
               static_cast<double>(k.v[agpose::GripPos].x),
               static_cast<double>(k.v[agpose::GripPos].y),
               static_cast<double>(k.v[agpose::GripPos].z),
               static_cast<double>(k.v[agpose::GripTurn].x),
               static_cast<double>(k.v[agpose::GripTurn].y),
               static_cast<double>(k.v[agpose::GripTurn].z),
               static_cast<double>(k.v[agpose::LPos].x),
               static_cast<double>(k.v[agpose::LPos].y),
               static_cast<double>(k.v[agpose::LPos].z),
               static_cast<double>(k.v[agpose::LTurn].x),
               static_cast<double>(k.v[agpose::LTurn].y),
               static_cast<double>(k.v[agpose::LTurn].z));
}

// vr_agrunt_pose_dump all: every key in effect (archived, else shipped; every kind, class, pose and phase that has one)
// and every kind and class's IK stretch, raw: the same lines whether a key is archived or shipped (the check that
// promoting his archived keys to the shipped tables changed nothing: archive/ROUND23.md, "His poses of 2026-10-31 shipped").
void dumpAll()
{
    int n = 0;
    for (int k = 0; k < agpose::numKinds; k++)
    {
        for (const int sp : agpose::sharedPoses)
        {
            agpose::Key shared;
            if (!agpose::get(agpose::sharedCode(k, sp), shared))
            {
                continue;
            }
            za::String line{va("posekey %d", agpose::sharedCode(k, sp))};
            for (int i = 0; i < agpose::NumParts * 3; i++)
            {
                line += va(" %g", static_cast<double>(shared.v[i / 3][i % 3]));
            }
            Con_Printf("%s\n", line.cStr());
            n++;
        }
        for (int klass = 0; klass < agpose::NumClasses; klass++)
        {
            if (!agpose::isClass(klass))
            {
                continue;
            }
            for (int pose = 0; pose < agpose::NumPoses; pose++)
            {
                for (int ph = 0; ph < (agpose::isStrike(pose) ? agpose::maxStrikeKeys : agpose::numPhases); ph++)
                {
                    const int   c = agpose::code(k, klass, pose, ph);
                    agpose::Key key;
                    if (!agpose::get(c, key) || same(c, key, agpose::Key{}))
                    {
                        continue;
                    }
                    za::String line{va("posekey %d", c)};
                    for (int i = 0; i < agpose::NumParts * 3; i++)
                    {
                        line += va(" %g", static_cast<double>(key.v[i / 3][i % 3]));
                    }
                    Con_Printf("%s\n", line.cStr());
                    n++;
                }
            }
        }
        for (const int klass : agpose::classOrder)
        {
            Con_Printf("posestretch %d %d %g\n", k, klass, static_cast<double>(agpose::stretch(k, klass)));
        }
    }
    Con_Printf("vr_agrunt_pose_dump all: %d keys\n", n);
}

// vr_agrunt_pose_override <kind> <class> [1 | 0]: whether class `class` of kind `kind` has its own Pickup (an override
// of the shared key) printed; 1 makes one (starting as the shared key), 0 puts it back on the shared key.
void override_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf("vr_agrunt_pose_override <kind> <class> [1 | 0]\n");
        return;
    }
    const int kind = Q_atoi(Cmd_Argv(1)), klass = Q_atoi(Cmd_Argv(2));
    if (kind < 0 || kind >= agpose::numKinds || !agpose::isClass(klass))
    {
        Con_Printf("vr_agrunt_pose_override: no kind %d or class %d\n", kind, klass);
        return;
    }
    if (Cmd_Argc() >= 4)
    {
        if (Q_atoi(Cmd_Argv(3)) != 0)
        {
            agpose::makeOverride(kind, klass, agpose::Pickup);
        }
        else
        {
            agpose::removeOverride(kind, klass, agpose::Pickup);
        }
    }
    Con_Printf("agpose pickup %s, %s: %s\n",
               agpose::kindName(kind),
               agpose::className(klass),
               agpose::hasOverride(kind, klass, agpose::Pickup) ? "its own (override)" : "the shared key");
}

// vr_agrunt_pose_dump pickup: each kind's Pickup per class as in effect, and whose (the class's override or the shared
// key), then the shared key's: `pickupkey <kind> <class> override|shared <30 numbers>`.
void dumpPickup()
{
    for (int k = 0; k < agpose::numKinds; k++)
    {
        int overrides = 0;
        for (const int klass : agpose::classOrder)
        {
            const bool own = agpose::hasOverride(k, klass, agpose::Pickup);
            overrides += own ? 1 : 0;
            const agpose::Key key = agpose::value(agpose::code(k, klass, agpose::Pickup, 0));
            za::String        line{va("pickupkey %d %d %s", k, klass, own ? "override" : "shared")};
            for (int i = 0; i < agpose::NumParts * 3; i++)
            {
                line += va(" %g", static_cast<double>(key.v[i / 3][i % 3]));
            }
            Con_Printf("%s\n", line.cStr());
        }
        Con_Printf("pickup %s: %d overrides of %d classes\n", agpose::kindName(k), overrides, agpose::numClassOrder);
    }
}

void dump_f()
{
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "all"))
    {
        dumpAll();
        return;
    }
    if (Cmd_Argc() == 2 && !ZA_STRCMP(Cmd_Argv(1), "pickup"))
    {
        dumpPickup();
        return;
    }
    za::String text;
    agpose::dumpText(text);
    Con_Printf("%s", text.cStr());
}

} // namespace

namespace qvr::agpose
{

bool hasOverride(int kind, int klass, int pose)
{
    if (kind < 0 || kind >= numKinds || !isClass(klass) || !isSharedPose(pose))
    {
        return false;
    }
    agposeParse();
    if (archived(code(kind, klass, pose, 0)))
    {
        return true;
    }
    if (archived(noOverrideCode(kind, klass, pose)))
    {
        return false;
    }
    Key k;
    return shippedOverride(kind, klass, pose, k);
}

int editTarget(int c)
{
    if (c >= 0 && poseOf(c) == Dazzle && isClass(classOf(c)) && dazzleClass(classOf(c)) != classOf(c))
    {
        return code(kindOf(c), dazzleClass(classOf(c)), Dazzle, phaseOf(c)); // (the classes held alike: one Dazzle Shield key)
    }
    return isClassShared(c) && !hasOverride(kindOf(c), classOf(c), poseOf(c)) ? sharedCode(kindOf(c), poseOf(c)) : c;
}

void makeOverride(int kind, int klass, int pose)
{
    if (hasOverride(kind, klass, pose) || kind < 0 || kind >= numKinds || !isClass(klass) || !isSharedPose(pose))
    {
        return;
    }
    const Key shared = value(sharedCode(kind, pose)); // (as it is now: its preview too)
    agposeParse();
    dropCode(noOverrideCode(kind, klass, pose));
    dropCode(code(kind, klass, pose, 0));
    if (static_cast<int>(agposeState.over.size()) < maxEntries)
    {
        agposeState.over.pushBack(Entry{code(kind, klass, pose, 0), shared});
    }
    write();
}

void removeOverride(int kind, int klass, int pose)
{
    if (kind < 0 || kind >= numKinds || !isClass(klass) || !isSharedPose(pose))
    {
        return;
    }
    agposeParse();
    dropCode(code(kind, klass, pose, 0));
    dropCode(noOverrideCode(kind, klass, pose));
    Key k;
    if (shippedOverride(kind, klass, pose, k) && static_cast<int>(agposeState.over.size()) < maxEntries)
    {
        agposeState.over.pushBack(Entry{noOverrideCode(kind, klass, pose), Key{}}); // (its shipped override set aside)
    }
    write();
}

const char* poseTitle(int kind, int klass, int pose)
{
    if (!isSharedPose(pose))
    {
        return poseName(klass, pose);
    }
    const bool shared = klass == sharedClass || !hasOverride(kind, klass, pose);
    if (pose == Cast)
    {
        return shared ? "Cast (shared)" : "Cast (override)";
    }
    return shared ? "Pickup (shared)" : "Pickup (override)";
}

bool get(int c, Key& out)
{
    out = Key{};
    c   = editTarget(c);
    if (c == agposeState.previewCode && c >= 0)
    {
        out = agposeState.previewKey;
        return true;
    }
    agposeParse();
    for (const Entry& e : agposeState.over)
    {
        if (e.code == c)
        {
            out = e.k;
            return true;
        }
    }
    return shippedOf(c, out);
}

Key shippedValue(int c)
{
    Key k;
    (void)shippedOf(editTarget(c), k);
    return k;
}

Key value(int c)
{
    Key k;
    (void)get(c, k);
    return k;
}

void setPreview(int c, const Key& k)
{
    agposeState.previewCode = editTarget(c);
    agposeState.previewKey  = k;
}

void clearPreview()
{
    agposeState.previewCode = -1;
}

void set(int c, const Key& k)
{
    c = editTarget(c);
    if (!validCode(c))
    {
        return;
    }
    agposeParse();
    Key r;
    for (int i = 0; i < NumParts; i++)
    {
        for (int a = 0; a < 3; a++)
        {
            r.v[i][a] = rounded(k.v[i][a], perOf(c, i));
        }
    }
    // (a class's own Pickup, its override: kept whatever it is unless it ships one, and that equal to it)
    Key ship;
    const bool hasShip = isClassShared(c) ? shippedOverride(kindOf(c), classOf(c), poseOf(c), ship) : shippedOf(c, ship);
    const bool keep = isClassShared(c) && !hasShip;
    dropCode(c);
    if ((keep || !same(c, r, hasShip ? ship : Key{})) && static_cast<int>(agposeState.over.size()) < maxEntries)
    {
        agposeState.over.pushBack(Entry{c, r});
    }
    write();
}

void resetPose(int kind, int klass, int pose)
{
    if (isSharedPose(pose))
    {
        // (the key its edits keep: the class's override back to the shipped one, or none; else the shared key)
        const int t = editTarget(code(kind, klass, pose, 0));
        agposeParse();
        dropCode(t);
        write();
        return;
    }
    agposeParse();
    for (int ph = 0; ph < (isStrike(pose) ? maxStrikeKeys : numPhases); ph++)
    {
        dropCode(code(kind, klass, pose, ph)); // (a strike's in-between keys too: back to the shipped ones)
    }
    write();
}

void resetLegs(int kind)
{
    agposeParse();
    dropCode(legCode(kind, Pickup));
    write();
}

float stretch(int kind, int klass)
{
    if (kind < 0 || kind >= numKinds || !isClass(klass))
    {
        return 1.f;
    }
    parseStretch();
    const float by = stretchState.by[kind][klass];
    return za::clamp(by > 0.f ? by : shippedStretchOf(kind, klass), 1.f, stretchMost);
}

float shippedStretch(int kind, int klass)
{
    return za::clamp(shippedStretchOf(kind, klass), 1.f, stretchMost);
}

void setStretch(int kind, int klass, float by)
{
    if (kind < 0 || kind >= numKinds || !isClass(klass))
    {
        return;
    }
    parseStretch();
    const float r                = rounded(za::clamp(by, 1.f, stretchMost), 100.f);
    stretchState.by[kind][klass] = za::abs(r - shippedStretch(kind, klass)) < 0.005f ? 0.f : r;
    writeStretch();
}

int copyKind(int from, int to)
{
    if (from < 0 || from >= numKinds || to < 0 || to >= numKinds || from == to)
    {
        return 0;
    }
    // (the IK stretch as it is: the arms' own proportion, not a place)
    for (const int c : classOrder)
    {
        setStretch(to, c, stretch(from, c));
    }
    agposeParse();
    // The keys `from` has in effect (archived, else shipped), by their code within the kind; and the codes `to` ships
    // (each then the copy's, or none: its shipped key overridden by zeros where `from` has none).
    za::Vector<int> codes;
    const auto      note = [&codes](int within)
    {
        if (isClassShared(within) || isNoOverrideCode(within))
        {
            return; // (the classes' Pickup overrides: below)
        }
        for (const int c : codes)
        {
            if (c == within)
            {
                return;
            }
        }
        codes.pushBack(within);
    };
    for (const Entry& e : agposeState.over)
    {
        if (kindOf(e.code) == from)
        {
            note(withinKind(e.code));
        }
    }
    for (const ShippedRow& r : shipped)
    {
        // (a kind that ships another's keys: that kind's rows are its, and its own rows too)
        const int rk = kindOf(r.code);
        if (r.code >= 0 && (rk == from || rk == to || rk == shippedFrom[from] || rk == shippedFrom[to]))
        {
            note(withinKind(r.code));
            if (classOf(r.code) == Gun)
            {
                // (a rifle's shipped key is each gun category's with no row of its own: theirs copied too)
                for (const int cat : gunCategories)
                {
                    note(code(0, cat, poseOf(r.code), phaseOf(r.code)));
                }
            }
        }
    }
    za::Vector<Entry> kept;
    for (const Entry& e : agposeState.over)
    {
        if (kindOf(e.code) != to)
        {
            kept.pushBack(e);
        }
    }
    int n = 0;
    for (const int within : codes)
    {
        Entry c;
        c.code         = to * kindStride + within;
        const bool has = get(from * kindStride + within, c.k) && !same(c.code, c.k, Key{});
        fitKey(c.k, c.code, from, to);
        Key        ship;
        const bool hasShip = shippedOf(c.code, ship);
        if (!same(c.code, c.k, hasShip ? ship : Key{}) && static_cast<int>(kept.size()) < maxEntries)
        {
            kept.pushBack(c);
        }
        n += has ? 1 : 0;
    }
    // The Pickup overrides: `from`'s each `to`'s (fitted), and where `from` has none `to` none either (the shared key)
    for (const int sp : sharedPoses)
    {
        for (const int klass : classOrder)
        {
            const int  oc = code(to, klass, sp, 0);
            Key        ship;
            const bool toShips = shippedOverride(to, klass, sp, ship);
            if (hasOverride(from, klass, sp))
            {
                Entry c{oc, value(code(from, klass, sp, 0))};
                fitKey(c.k, oc, from, to);
                if ((!toShips || !same(oc, c.k, ship)) && static_cast<int>(kept.size()) < maxEntries)
                {
                    kept.pushBack(c);
                }
                n++;
            }
            else if (toShips && static_cast<int>(kept.size()) < maxEntries)
            {
                kept.pushBack(Entry{noOverrideCode(to, klass, sp), Key{}});
            }
        }
    }
    agposeState.over = static_cast<za::Vector<Entry>&&>(kept);
    write();
    return n;
}

int dropShippedEqual()
{
    // The IK stretch rows equal to the shipped ones go too (configVersion 213: his stretch shipped).
    parseStretch();
    int stretchDropped = 0;
    for (int k = 0; k < numKinds; k++)
    {
        for (int c = 0; c < NumClasses; c++)
        {
            float& by = stretchState.by[k][c];
            if (by > 0.f && isClass(c) &&
                za::abs(rounded(za::clamp(by, 1.f, stretchMost), 100.f) - shippedStretch(k, c)) < 0.005f)
            {
                by = 0.f;
                stretchDropped++;
            }
        }
    }
    if (stretchDropped > 0)
    {
        writeStretch();
    }
    agposeParse();
    const char* text    = vr_agrunt_poses.string ? vr_agrunt_poses.string : "";
    int         entries = 0; // (each ';'-ended, and a last one without)
    bool        open    = false;
    for (const char* p = text; *p; p++)
    {
        if (*p == ';')
        {
            entries++;
            open = false;
        }
        else if (*p != ' ')
        {
            open = true;
        }
    }
    entries += open ? 1 : 0;
    if (entries != static_cast<int>(agposeState.over.size()))
    {
        return stretchDropped;
    }
    za::Vector<Entry> kept;
    for (const Entry& e : agposeState.over)
    {
        Key ship;
        if (isNoOverrideCode(e.code) || isClassShared(e.code))
        {
            // (a "no override" mark kept while an override ships; an override kept unless one ships equal to it)
            const bool ships = shippedOverride(kindOf(e.code), classOf(e.code), poseOf(e.code), ship);
            if (isNoOverrideCode(e.code) ? ships : (!ships || !same(e.code, e.k, ship)))
            {
                kept.pushBack(e);
            }
            continue;
        }
        const bool hasShip = shippedOf(e.code, ship);
        if (!same(e.code, e.k, hasShip ? ship : Key{}))
        {
            kept.pushBack(e);
        }
    }
    const int dropped = static_cast<int>(agposeState.over.size() - kept.size());
    if (dropped > 0)
    {
        agposeState.over = static_cast<za::Vector<Entry>&&>(kept);
        write();
    }
    return dropped + stretchDropped;
}

int migrateCategories(int* widened)
{
    agposeParse();
    // (the old codes: parse read them as the new, write puts them so)
    int         old = 0;
    const char* p   = vr_agrunt_poses.string ? vr_agrunt_poses.string : "";
    while (*p)
    {
        char*     end = nullptr;
        const int c   = static_cast<int>(strtol(p, &end, 10));
        old += end != p && codeFromOld(c) != c ? 1 : 0;
        const char* semi = ZA_STRCHR(p, ';');
        if (!semi)
        {
            break;
        }
        p = semi + 1;
    }
    if (widened)
    {
        *widened = old;
    }
    za::Vector<Entry> added;
    for (const Entry& e : agposeState.over)
    {
        if (classOf(e.code) != Gun)
        {
            continue;
        }
        for (const int cat : gunCategories)
        {
            const int c   = code(kindOf(e.code), cat, poseOf(e.code), phaseOf(e.code));
            bool      has = cat == Gun;
            for (const Entry& o : agposeState.over)
            {
                has = has || o.code == c;
            }
            if (!has)
            {
                added.pushBack(Entry{c, e.k});
            }
        }
    }
    for (const Entry& a : added)
    {
        if (static_cast<int>(agposeState.over.size()) < maxEntries)
        {
            agposeState.over.pushBack(a);
        }
    }
    if (old > 0 || !added.empty())
    {
        write();
    }
    return static_cast<int>(added.size());
}

void dumpText(za::String& out)
{
    agposeParse();
    out += "// vr_agrunt_pose_dump: rows for Quake/vr/vr_agpose.cpp's shipped[] (the changes laid on QC's poses):\n";
    out += "// {code (kind*100000 + class*1000 + pose*10 + phase), {right place, right turn, left place, left turn,\n";
    out += "//  right elbow's pole, left elbow's pole, torso yaw pitch roll[, off hand's grip place, its grip turn (the gun's\n";
    out += "//  frame), off hand mode 0 Auto 1 On the Gun 2 Free, 0, 0, a strike key's time: its place in the act, 1, 0:\n";
    out += "//  when any is set]}} (a strike's phases 3..9: its in-between keys)\n";
    for (const Entry& e : agposeState.over)
    {
        const int kind = kindOf(e.code), klass = classOf(e.code), pose = poseOf(e.code), phase = phaseOf(e.code);
        out += va("    {%d, {", e.code);
        for (int i = 0; i < partsOf(e.k) * 3; i++)
        {
            out += va("%s%.*ff", i ? ", " : "", decimalsOf(e.code, i / 3), static_cast<double>(e.k.v[i / 3][i % 3]));
        }
        if (isLegCode(e.code))
        {
            // (vr_aglegs: pelvis place, pelvis turn, planted foot, kneeling knee's pole, kneeling foot, planted knee's pole)
            out += va("}}, // %s, the pickup's legs (any weapon)\n", kindName(kind));
            continue;
        }
        if (isNoOverrideCode(e.code))
        {
            out += va("}}, // %s, %s, %s: no override (the shared key; drop its shipped override row)\n",
                      kindName(kind),
                      className(klass),
                      poseName(klass, pose));
            continue;
        }
        if (isClassShared(e.code))
        {
            out += va("}}, // %s, %s, %s (its override of the shared key)\n",
                      kindName(kind),
                      className(klass),
                      poseName(klass, pose));
            continue;
        }
        out += va("}}, // %s, %s, %s%s%s\n",
                  kindName(kind),
                  className(klass),
                  poseName(klass, pose),
                  isStrike(pose) ? ", " : "",
                  isStrike(pose) ? phaseName(pose, phase) : "");
        // (a stance whose place is one QC constant: that constant moved, instead of the row; the grunt's units)
        for (const QcConstant& q : qcConstants)
        {
            if (q.klass != klass || q.pose != pose || phase != 0)
            {
                continue;
            }
            glm::vec3 value{0.f};
            if (!progs::globalVec(q.name, value))
            {
                continue; // (no progs loaded, or not this one's)
            }
            const glm::vec3 d = e.k.v[q.part] / fitScale[kind];
            const glm::vec3 v = value + d;
            out += va("    //   QC instead (%s): vector %s = '%.2f %.2f %.2f';",
                      kindName(kind),
                      q.name,
                      static_cast<double>(v.x),
                      static_cast<double>(v.y),
                      static_cast<double>(v.z));
            if (q.fwName[0])
            {
                glm::vec3 qfw{1.f, 0.f, 0.f};
                (void)progs::globalVec(q.fwName, qfw);
                const glm::vec3 fw = turned(glm::normalize(qfw), e.k.v[q.part + 1]);
                out += va(" vector %s = '%.2f %.2f %.2f';",
                          q.fwName,
                          static_cast<double>(fw.x),
                          static_cast<double>(fw.y),
                          static_cast<double>(fw.z));
            }
            out += "\n";
        }
    }
    if (agposeState.over.empty())
    {
        out += "// (no pose keys changed)\n";
    }
    // The IK stretch (vr_agrunt_ik_stretch): rows for shippedStretch[], every kind and class not at 1.
    bool any = false;
    for (int k = 0; k < numKinds; k++)
    {
        for (const int c : classOrder)
        {
            const float by = stretch(k, c);
            if (by > 1.0001f)
            {
                if (!any)
                {
                    out += "// IK stretch: rows for Quake/vr/vr_agpose.cpp's shippedStretch[] ({kind, class, factor}):\n";
                    any = true;
                }
                out += va("    {%d, %d, %.2ff}, // %s, %s\n", k, c, static_cast<double>(by), kindName(k), className(c));
            }
        }
    }
    if (!any)
    {
        out += "// (no IK stretch: every kind and class 1)\n";
    }
}

const char* kindName(int kind)
{
    return kind == 0   ? "grunt"
           : kind == 1 ? "enforcer"
           : kind == 2 ? "knight"
           : kind == 3 ? "death knight"
           : kind == 4 ? "AD knight"
           : kind == 5 ? "AD crossbow knight"
                       : "?";
}

const char* kindsName(int kind)
{
    return kind == 0   ? "grunts"
           : kind == 1 ? "enforcers"
           : kind == 2 ? "knights"
           : kind == 3 ? "death knights"
           : kind == 4 ? "AD knights"
           : kind == 5 ? "AD crossbow knights"
                       : "?";
}

const char* kindTitle(int kind)
{
    return kind == 0   ? "Grunt"
           : kind == 1 ? "Enforcer"
           : kind == 2 ? "Knight"
           : kind == 3 ? "Death Knight"
           : kind == 4 ? "AD Knight"
           : kind == 5 ? "AD Crossbow Knight"
                       : "?";
}

const char* offModeName(int mode)
{
    return mode == OffGun ? "On the Gun" : mode == OffFree ? "Free" : "Auto (the Weapon Holds)";
}

const char* className(int klass)
{
    switch (klass)
    {
        case Fists:
            return "fists";
        case Gun:
            return "a rifle";
        case Melee:
            return "a one-handed melee weapon";
        case Melee2:
            return "a two-handed melee weapon";
        case Saw:
            return "a chainsaw";
        case TwoMelee:
            return "two melee weapons";
        case TwoGuns:
            return "two guns";
        case sharedClass:
            return "every weapon (the shared Pickup and Cast)";
        case Pistol:
            return "a pistol";
        case Launcher:
            return "a shoulder launcher";
        case Sprayer:
            return "a sprayer";
        case LaserCannon:
            return "the laser cannon";
        case Widowmaker:
            return "the Widowmaker";
        case Pole:
            return "a pole weapon";
        default:
            return "?";
    }
}

const char* classTitle(int klass)
{
    switch (klass)
    {
        case Fists:
            return "Fists";
        case Gun:
            return "Rifle";
        case Melee:
            return "One-Handed Melee";
        case Melee2:
            return "Two-Handed Melee";
        case Saw:
            return "Chainsaw";
        case TwoMelee:
            return "Two Melee Weapons";
        case TwoGuns:
            return "Two Guns";
        case sharedClass:
            return "Every Weapon (Shared Pickup, Cast)";
        case Pistol:
            return "Pistol";
        case Launcher:
            return "Shoulder Launcher";
        case Sprayer:
            return "Sprayer";
        case LaserCannon:
            return "Laser Cannon";
        case Widowmaker:
            return "Widowmaker";
        case Pole:
            return "Pole Weapon (Spear)";
        default:
            return "?";
    }
}

const char* poseName(int klass, int pose)
{
    switch (pose)
    {
        case Carry:
            return klass == Fists ? "Idle" : (klass == Melee2 || klass == Pole) ? "Port Arms" : "Idle / Carry";
        case Aim:
            return klass == Fists ? "Guard" : isGunClass(klass) ? "Aim" : "Ready";
        case Run:
            return "Run";
        case Pickup:
            return "Pickup";
        case Cast:
            return "Cast";
        case Dazzle:
            return "Dazzle Shield";
        case Jab:
            return "Jab";
        case Cross:
            return "Cross";
        case Hook:
            return "Hook";
        case Uppercut:
            return "Uppercut";
        case Overhead:
            return klass == Pole ? "Thrust" : "Overhead";
        case Diagonal:
            return "Diagonal";
        case Horizontal:
            return "Horizontal";
        case Backhand:
            return "Backhand";
        case SawThrust:
            return "Saw Thrust";
        case Dual:
            return "Dual Strike";
        case Shove:
            return "Shove";
        case Bayonet:
            return "Bayonet Thrust";
        default:
            return "?";
    }
}

const char* phaseName(int phase)
{
    return phase == 0 ? "wind-up" : phase == 1 ? "blow" : phase == 2 ? "follow-through" : "in-between";
}

const char* phaseName(int pose, int phase)
{
    if (pose == Shove && phase < numPhases)
    {
        return phase == 0 ? "wind-up" : phase == 1 ? "push" : "recover";
    }
    if (pose == Bayonet && phase < numPhases)
    {
        return phase == 0 ? "draw back" : phase == 1 ? "extension" : "follow-through";
    }
    return phaseName(phase);
}

int posesOf(int klass, int* out, int max)
{
    int        n   = 0;
    const auto add = [&](int p)
    {
        if (n < max)
        {
            out[n++] = p;
        }
    };
    add(Carry);
    add(Aim);
    add(Run);
    add(Pickup); // (every class, the fists too: the shared key, or the class's override)
    add(Cast);   // (the same: the death knight's volley, his off hand's palm at you)
    add(Dazzle); // (every class: the flashlight dazzle's shield; the classes held alike share one key, dazzleClass)
    if (klass == Fists)
    {
        add(Jab);
        add(Cross);
        add(Hook);
        add(Uppercut);
    }
    if (klass == Melee || klass == Melee2 || klass == TwoMelee)
    {
        add(Overhead);
        add(Diagonal);
        add(Horizontal);
        add(Backhand);
    }
    if (klass == Pole)
    {
        add(Thrust); // (its one strike: drawn back, driven out at the target; QC VR_AGP_Melee)
    }
    if (klass == Saw)
    {
        add(SawThrust);
    }
    if (klass == TwoMelee)
    {
        add(Dual);
    }
    if (isGunCategory(klass))
    {
        add(Bayonet); // (a single gun: its thrust with a bayonet on it; QC VR_AGP_ThrustPose)
    }
    add(Shove); // (every class: its push of the player up close)
    return n;
}

// ---- A strike's keys: their times and in-betweens (agent/posekeys) ----

float placeTime(const ActTimes& a, float place)
{
    place         = za::clamp(place, 0.f, 4.f);
    const int seg = za::min(static_cast<int>(place), 3);
    float     at  = 0.f;
    for (int i = 0; i < seg; i++)
    {
        at += a.t[i];
    }
    return at + (place - static_cast<float>(seg)) * a.t[seg];
}

float actPlace(const ActTimes& a, float s)
{
    float at = 0.f;
    for (int i = 0; i < 4; i++)
    {
        if (a.t[i] > 0.f && s < at + a.t[i])
        {
            return static_cast<float>(i) + za::max(0.f, s - at) / a.t[i];
        }
        at += a.t[i];
    }
    return 4.f;
}

namespace
{
[[nodiscard]] float smooth(float x)
{
    x = za::clamp(x, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}
[[nodiscard]] bool isPunch(int pose)
{
    return pose >= Jab && pose <= Uppercut;
}
} // namespace

// (QC's VR_AGK_Phases as it was, its shares' sum: ww the wind-up's, wb the blow's, wf the follow-through's)
float actProgress(int pose, const ActTimes& a, float s)
{
    const float tw = za::max(a.t[0], 1e-4f), ts = za::max(a.t[1], 1e-4f), th = a.t[2], tr = za::max(a.t[3], 0.01f);
    const float tS = tw + ts;
    if (s < tw)
    {
        return -1.f + smooth(s / tw);
    }
    if (pose == Shove || pose == Bayonet)
    {
        // (into the wind-up, from it into the push, from that into the recover key, then back to the stance; a
        // bayonet's draw back, its extension, its follow-through)
        if (s < tS)
        {
            return smooth((s - tw) / ts);
        }
        if (s < tS + th)
        {
            return 1.f + smooth((s - tS) / th);
        }
        return 2.f + smooth((s - tS - th) / tr);
    }
    if (s < tS)
    {
        const bool punch = isPunch(pose);
        float      u     = (s - tw) / ts;
        if (!punch)
        {
            u = smooth(u);
        }
        const float     h      = punch ? 0.8f : 0.55f;
        const bool      pe     = punch; // (a punch: no kink at the blow)
        constexpr float halfPi = 1.5707963f;
        if (u < h)
        {
            return pe ? smooth(u / h) : 1.f - za::cos(halfPi * u / h);
        }
        return 1.f + (pe ? smooth((u - h) / (1.f - h)) : za::sin(halfPi * (u - h) / (1.f - h)));
    }
    if (s < tS + th)
    {
        return 2.f;
    }
    return 2.f + smooth((s - tS - th) / tr);
}

// (QC's VR_AGK_KeyTime as it was: the wind-up's end, the blow (a punch's 0.8 of its strike, a swing's 0.5334: its
// smoothed 0.55), the hold's middle; the shove's push's end and its recover's)
float defaultPlace(int pose, int phase)
{
    if (phase == 0)
    {
        return 1.f;
    }
    if (pose == Shove || pose == Bayonet)
    {
        return phase == 1 ? 2.f : 3.f;
    }
    return phase == 1 ? (isPunch(pose) ? 1.8f : 1.5334f) : 2.5f;
}

bool hasKey(int c)
{
    if (c < 0 || !isStrike(poseOf(c)) || phaseOf(c) >= maxStrikeKeys)
    {
        return false;
    }
    Key k;
    return phaseOf(c) < numPhases || (get(c, k) && k.v[Time].y != 0.f);
}

float keyPlace(int c)
{
    const Key k = value(c);
    return k.v[Time].y != 0.f ? za::clamp(k.v[Time].x, placeGap, 4.f - placeGap) : defaultPlace(poseOf(c), phaseOf(c));
}

float keyTime(int c, const ActTimes& a)
{
    if (poseOf(c) == Cast)
    {
        return a.t[0] + 0.01f; // (QC's: past its raise)
    }
    return placeTime(a, keyPlace(c));
}

int actKeys(int kind, int klass, int pose, const ActTimes& a, ActKey* out)
{
    int n = 0;
    for (int ph = 0; ph < maxStrikeKeys && isStrike(pose); ph++)
    {
        const int  c = code(kind, klass, pose, ph);
        Key        k;
        const bool has   = get(c, k);
        const bool timed = has && k.v[Time].y != 0.f;
        if (ph >= numPhases && !timed)
        {
            continue;
        }
        ActKey e;
        e.phase = ph;
        e.timed = timed;
        e.place = timed ? za::clamp(k.v[Time].x, placeGap, 4.f - placeGap) : defaultPlace(pose, ph);
        // (a named key on its own place: whole exactly where it always was)
        e.progress = timed ? actProgress(pose, a, placeTime(a, e.place)) : static_cast<float>(ph);
        int i      = n++;
        for (; i > 0 && (out[i - 1].place > e.place || (out[i - 1].place == e.place && out[i - 1].phase > e.phase)); i--)
        {
            out[i] = out[i - 1];
        }
        out[i] = e;
    }
    return n;
}

ActBlend actBlend(int kind, int klass, int pose, const ActTimes& a, float s)
{
    ActKey    keys[maxStrikeKeys];
    const int n = actKeys(kind, klass, pose, a, keys);
    // (the stance before the first key, at the act's start, and after the last, at its end)
    int   pa = -1;
    float ka = -1.f, ta = 0.f;
    int   pb = -1;
    float kb = 3.f, tb = a.length();
    for (int i = 0; i < n; i++)
    {
        const float t = placeTime(a, keys[i].place);
        if (s >= t)
        {
            pa = keys[i].phase;
            ka = keys[i].progress;
            ta = t;
            continue;
        }
        pb = keys[i].phase;
        kb = keys[i].progress;
        tb = t;
        break;
    }
    ActBlend b;
    b.a = pa;
    b.b = pb;
    if (kb - ka > 1e-5f)
    {
        b.f = (actProgress(pose, a, s) - ka) / (kb - ka);
    }
    else
    {
        // (two keys where the act's progress stands still: a chainsaw's cut; eased between by time)
        b.f = tb - ta > 1e-6f ? smooth((s - ta) / (tb - ta)) : 1.f;
    }
    b.f = za::clamp(b.f, 0.f, 1.f);
    return b;
}

Key keyAt(int kind, int klass, int pose, const ActTimes& a, float s)
{
    const ActBlend b = actBlend(kind, klass, pose, a, s);
    Key            out;
    const Key      ka = b.a >= 0 ? value(code(kind, klass, pose, b.a)) : Key{};
    const Key      kb = b.b >= 0 ? value(code(kind, klass, pose, b.b)) : Key{};
    for (int p = 0; p < Time; p++)
    {
        out.v[p] = ka.v[p] * (1.f - b.f) + kb.v[p] * b.f;
    }
    out.v[OffHand] = b.f < 0.5f ? ka.v[OffHand] : kb.v[OffHand]; // (a hold, not a blend: the nearer key's)
    out.v[Time]    = glm::vec3{0.f};
    return out;
}

int addKey(int kind, int klass, int pose, const ActTimes& a, float s)
{
    if (!isStrike(pose))
    {
        return -1;
    }
    const float place = rounded(za::clamp(actPlace(a, s), placeGap, 4.f - placeGap), 1000.f);
    ActKey      keys[maxStrikeKeys];
    const int   n = actKeys(kind, klass, pose, a, keys);
    bool        used[maxStrikeKeys]{};
    for (int i = 0; i < n; i++)
    {
        used[keys[i].phase] = true;
        if (za::abs(keys[i].place - place) < placeGap)
        {
            return -1; // (a key there already)
        }
    }
    for (int ph = numPhases; ph < maxStrikeKeys; ph++)
    {
        if (!used[ph])
        {
            Key k     = keyAt(kind, klass, pose, a, placeTime(a, place));
            k.v[Time] = glm::vec3{place, 1.f, 0.f};
            set(code(kind, klass, pose, ph), k);
            return ph;
        }
    }
    return -1;
}

bool removeKey(int c)
{
    if (!hasKey(c) || phaseOf(c) < numPhases)
    {
        return false;
    }
    set(c, Key{}); // (none: dropped, or an all-zero entry over a shipped in-between)
    return true;
}

float setKeyPlace(int c, float place)
{
    if (!hasKey(c))
    {
        return keyPlace(c);
    }
    // (between its neighbours: the act's order kept)
    const int kind = kindOf(c), klass = classOf(c), pose = poseOf(c);
    ActKey    keys[maxStrikeKeys];
    const int n  = actKeys(kind, klass, pose, ActTimes{}, keys);
    float     lo = placeGap, hi = 4.f - placeGap;
    for (int i = 0; i < n; i++)
    {
        if (keys[i].phase != phaseOf(c))
        {
            continue;
        }
        lo = i > 0 ? keys[i - 1].place + placeGap : lo;
        hi = i + 1 < n ? keys[i + 1].place - placeGap : hi;
    }
    place     = rounded(za::clamp(place, lo, za::max(lo, hi)), 1000.f);
    Key k     = value(c);
    k.v[Time] = glm::vec3{place, 1.f, 0.f};
    set(c, k);
    return place;
}

void clearKeyTime(int c)
{
    if (!hasKey(c) || phaseOf(c) >= numPhases)
    {
        return;
    }
    Key k     = value(c);
    k.v[Time] = glm::vec3{0.f};
    set(c, k);
}

void registerCommands()
{
    Cmd_AddCommand("vr_agrunt_pose_dump", dump_f);
    Cmd_AddCommand("vr_agrunt_pose_key", key_f);
    Cmd_AddCommand("vr_agrunt_pose_override", override_f);
    Cvar_SetCallback(&vr_agrunt_poses, [](cvar_t*) { posesSerial++; });
    Cvar_SetCallback(&vr_agrunt_ik_stretch, [](cvar_t*) { stretchSerial++; });
}

} // namespace qvr::agpose
