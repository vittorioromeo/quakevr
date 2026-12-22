#include "vr_pose_hosts.hpp"
// vr_avatar_lie.cpp -- the lying body's probe (archive/ROUND24.md, "Lying body: slide and prone, on the floor"): the local body
// as last posed (avatar::pose captures it while a report or the test asks), measured against the real floor under the
// player and the drawn eye. vr_body_lie_report prints it once; vr_body_lie_test lies down, gets up and slides (a
// flat-screen game you host, a long gun held, the script holding +forward) and checks the pose: the trunk on the floor
// lying down, the legs straight, the feet on the floor, the holsters and pouches carried with the body (never in front
// of the camera), sliding with no two-handed stance turn and no walk bob. Since "Lying body 2" (archive/ROUND24.md): flat, the
// chest low, the knees and feet resting on the floor (not sunk), the shotgun sighted lying down with its elbows under
// the eye; the slide's buttocks on the floor, the hips' holsters by the legs, the ammo pouch at the belt, the hips
// eased round after a turn of the view past the legs' most twist. Prints "body_lie_test: N passed, M failed".

#include "vr_local_motion.hpp"
#include "vr_avatar_hosted.hpp"
#include "vr_avatar.hpp"
#include "vr_avatar_internal.hpp"
#include "vr_body.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "world.h"
#include "glquake.h"
#include "vr_geom_closest.hpp"
#include "vr_hands.hpp"
#include "vr_flatmove.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_hull.hpp"
#include "vr_slidesound.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_host.h"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>

#include <cstdarg>

namespace qvr::avatar::detail
{

namespace
{

// The worn items checked: the six holsters, the grenade pouch, the ammo pouch; each against the bone that carries it.
constexpr int ITEMS = body::HolsterCount + 2;
constexpr const char* itemNames[ITEMS] = {"lshoulder", "rshoulder", "lhip", "rhip", "lupper", "rupper", "grenpouch", "ammopouch"};

// (The hips' holsters ride the thighs, about the hip joints: in a slide they turn with the legs out in front.)
[[nodiscard]] int carrierOf(int item)
{
    return item == body::LeftHip        ? ThighL
           : item == body::RightHip     ? ThighR
           : item >= body::HolsterCount ? Pelvis
                                        : Chest;
}

struct Probe
{
    bool      armed{false};
    unsigned  frames{0};
    Body      body;
    glm::vec3 eye{0.f}; // the posed head (the eye the body is posed under)
};

Probe probe;

struct Measure
{
    float floorZ{0.f};                         // the real floor under the player (a trace down)
    float pelvis{0.f}, spine{0.f}, chest{0.f}; // joints over the floor, units
    float knee[2]{}, foot[2]{};                // calf joint (the knee) and foot joint over the floor
    float bend[2]{};                           // knee bend, degrees (0 straight)
    float itemDist[ITEMS]{};                   // each item from its carrying bone, units
    float itemCone[ITEMS]{};                   // degrees off the view's forward
    float itemNear[ITEMS]{};                   // units from the eye
    float itemZ[ITEMS]{};                      // over the floor
    float elbowZ[2]{}, elbowCone[2]{},
        elbowNear[2]{}; // the elbows (the forearms' joints): over the floor, off the view, from the eye
    float     m2w{1.f};
    float     yawOff{0.f}; // the body's yaw off the view's, degrees
    glm::vec3 ride{0.f};   // the posed head off the state's (flatplay::bodyRide: the drawn body's ride on the view)
    float     eyeOverFloor{0.f}; // the drawn eye over the floor
    float     followOff[2]{};    // the Follower's pelvis and chest (torso of the state) off the drawn ones, units
};

[[nodiscard]] float floorUnder(const glm::vec3& p)
{
    const trace_t tr = worldtrace::world(p, p - glm::vec3{0.f, 0.f, 256.f}, true);
    return tr.endpos[2];
}

[[nodiscard]] float angleDeg(const glm::vec3& a, const glm::vec3& b)
{
    const float d = glm::dot(geom::safeNormalize(a, UP), geom::safeNormalize(b, UP));
    return glm::degrees(glm::acos(glm::clamp(d, -1.f, 1.f)));
}

[[nodiscard]] Measure measure()
{
    Measure     m;
    const Body& b = probe.body;
    m.m2w         = b.m2w;
    const glm::vec3 org{cl_entities[cl.viewentity].origin[0],
                        cl_entities[cl.viewentity].origin[1],
                        cl_entities[cl.viewentity].origin[2]};
    m.floorZ = floorUnder(org);
    m.pelvis = b.bones[Pelvis].pos.z - m.floorZ;
    m.spine  = b.bones[Spine].pos.z - m.floorZ;
    m.chest  = b.bones[Chest].pos.z - m.floorZ;
    for (int side = 0; side < 2; side++)
    {
        const int thigh = side == 0 ? ThighL : ThighR;
        m.knee[side]    = b.bones[thigh + 1].pos.z - m.floorZ;
        m.foot[side]    = b.bones[thigh + 2].pos.z - m.floorZ;
        m.bend[side] = angleDeg(b.bones[thigh + 1].pos - b.bones[thigh].pos, b.bones[thigh + 2].pos - b.bones[thigh + 1].pos);
    }
    const hands::State&          s = hands::current();
    const body::HolsterPositions h = body::holsterPositions(s);
    glm::vec3                    items[ITEMS];
    for (int i = 0; i < body::HolsterCount; i++)
    {
        items[i] = h[i];
    }
    items[body::HolsterCount]     = body::pouchPosition(s);
    items[body::HolsterCount + 1] = body::ammoPouchPosition(s);
    glm::vec3 fwd, right, up;
    hands::angleVectors({r_refdef.viewangles[0], r_refdef.viewangles[1], r_refdef.viewangles[2]}, fwd, right, up);
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    for (int i = 0; i < ITEMS; i++)
    {
        m.itemDist[i] = glm::distance(items[i], b.bones[carrierOf(i)].pos);
        m.itemCone[i] = angleDeg(items[i] - eye, fwd);
        m.itemNear[i] = glm::distance(items[i], eye);
        m.itemZ[i]    = items[i].z - m.floorZ;
    }
    for (int side = 0; side < 2; side++)
    {
        const glm::vec3 e = b.bones[side == 0 ? ForearmL : ForearmR].pos;
        m.elbowZ[side]    = e.z - m.floorZ;
        m.elbowCone[side] = angleDeg(e - eye, fwd);
        m.elbowNear[side] = glm::distance(e, eye);
    }
    m.yawOff       = geom::yawDelta(geom::yawOf(b.fwd), cl.viewangles[YAW]);
    m.ride         = probe.eye - s.head;
    const Torso tr = torso(s);
    m.followOff[0] = glm::distance(tr.pelvis.pos, b.bones[Pelvis].pos);
    m.followOff[1] = glm::distance(tr.chest.pos, b.bones[Chest].pos);
    m.eyeOverFloor = eye.z - m.floorZ;
    return m;
}

void printMeasure(const char* tag, const Measure& m)
{
    Con_Printf(
        "%s: over the floor (units): pelvis %.1f spine %.1f chest %.1f knees %.1f %.1f feet %.1f %.1f; knee bend %.0f %.0f "
        "deg; body yaw off the view %.1f; m2w %.1f; eye %.1f; ride %.1f %.1f %.1f; follower off %.1f %.1f\n",
        tag,
        m.pelvis,
        m.spine,
        m.chest,
        m.knee[0],
        m.knee[1],
        m.foot[0],
        m.foot[1],
        m.bend[0],
        m.bend[1],
        m.yawOff,
        m.m2w,
        m.eyeOverFloor,
        m.ride.x,
        m.ride.y,
        m.ride.z,
        m.followOff[0],
        m.followOff[1]);
    Con_Printf("%s: elbows over the floor %.1f %.1f, off the view %.0f %.0f deg, from the eye %.1f %.1f\n",
               tag,
               m.elbowZ[0],
               m.elbowZ[1],
               m.elbowCone[0],
               m.elbowCone[1],
               m.elbowNear[0],
               m.elbowNear[1]);
    for (int i = 0; i < ITEMS; i++)
    {
        Con_Printf("%s:   %s: %.1f from its bone, %.1f from the eye, %.0f deg off the view, %.1f over the floor\n",
                   tag,
                   itemNames[i],
                   m.itemDist[i],
                   m.itemNear[i],
                   m.itemCone[i],
                   m.itemZ[i]);
    }
}

// An item in front of the camera: within this cone off the view's forward and this close to the eye.
constexpr float FRONT_CONE = 35.f;
constexpr float FRONT_NEAR = 30.f;

struct LieTest
{
    int            phase{0};
    double         phaseAt{0.0};
    int            settle{0};
    bool           vr{false}; // the headset (the mock's head lowered to the floor), lying down only
    testkit::Tally tally;
    Measure        standing;
    // The slide's frames: the pelvis over the floor (its range: the bob), the eye over the box's origin.
    int   slideFrames{0};
    float pelvisMin{1e9f}, pelvisMax{-1e9f};
    int   pelvisMinAt{0}, pelvisMaxAt{0}; // the slide's frames they were at
    float pelvisTop{-1e9f},
        pelvisFell{0.f}; // its highest so far, from the pose's first frame, and the most it came down from that
    float leanLast{0.f}; // the last frame's lean: settled when it no longer turns
    float eyeMin{1e9f}, eyeMax{-1e9f};
    float yawMax{0.f}, bendMax{0.f}, footMax{0.f};
    int   bendAt{0};
    float bendPelvis{0.f};
    float bentMin{1e9f}; // the leg with its knee bent up on purpose (vr_flat_slide_knee_bend, _knee_leg): its least bend

    float stanceBefore{0.f};
    // The slide's sound: slides started before, the scrape's level at the first and last frames of the full pose.
    int   startsBefore{0};
    float levelFirst{-1.f}, levelLast{0.f};
    // The second slide, the view turned off its way: the legs' yaw off the slide's, the chest's off the view's (degrees).
    int   turnFrames{0};
    float legsOffMax{0.f}, chestOffMax{0.f};
    // Then the view turned 60 more, past the legs' most twist: the hips dragged round, eased
    // (vr_flat_slide_turn_smooth): their largest step in a frame, and how far they went.
    bool  turned2{false};
    int   turn2Frames{0};
    float hipYawLast{0.f}, hipYawFrom{0.f}, hipStepMax{0.f}, hipWent{0.f};
    bool  frontSeen{false};
    char  frontWhat[96]{};
};

LieTest test;

void check(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("body_lie_test: PASS %s\n", line);
    }
    test.tally.check(ok, "body_lie_test", line);
}

void next(int phase)
{
    test.phase   = phase;
    test.phaseAt = vr_gametime;
    test.settle  = 0;
}

[[nodiscard]] bool itemsOnBody(const Measure& m, const char* what)
{
    float worst   = 0.f;
    int   worstAt = 0;
    for (int i = 0; i < ITEMS; i++)
    {
        const float d = za::abs(m.itemDist[i] - test.standing.itemDist[i]);
        if (d > worst)
        {
            worst   = d;
            worstAt = i;
        }
    }
    int front = -1;
    for (int i = 0; i < ITEMS; i++)
    {
        if (m.itemCone[i] < FRONT_CONE && m.itemNear[i] < FRONT_NEAR)
        {
            front = i;
        }
    }
    check(worst < 3.f,
          "%s: the holsters and pouches stay with their bones (worst %s, %.1f units off standing's)",
          what,
          itemNames[worstAt],
          worst);
    check(front < 0,
          "%s: nothing worn in front of the camera (%s)",
          what,
          front < 0 ? "none within 35 deg and 30 units" : itemNames[front]);
    return worst < 3.f && front < 0;
}

void testFrame()
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    if (test.phase == 0)
    {
        return;
    }
    const int  player = CL_SeatIndex();
    const auto pl     = localmotion::host().sample(player);
    if (!pl.valid || flatplay::active() == test.vr)
    {
        check(false,
              test.vr ? "a headset game you host is needed (vr: not -flatscreenmode)"
                      : "a flat-screen game you host is needed");
        next(99);
    }
    const double in = vr_gametime - test.phaseAt;
    if (in > 12.0 && test.phase != 99)
    {
        check(false,
              "timed out in step %d (lying %.2f, sliding %.2f, angle %.1f; at %.0f %.0f, %.0f u/s, prone %d)",
              test.phase,
              bodyPitch.lying,
              bodyPitch.sliding,
              bodyPitch.angle,
              pl.origin[0],
              pl.origin[1],
              glm::length(glm::vec2{pl.velocity[0], pl.velocity[1]}),
              hull::localProne(player));
        Cbuf_InsertText("-flatcrouch\n-forward\n");
        next(99);
    }
    switch (test.phase)
    {
        case 1: // standing still: the reference
            if (++test.settle >= 20)
            {
                test.standing = measure();
                printMeasure("body_lie_test standing", test.standing);
                // (The headset: the mock's eyes 0.28 m over the floor, looking ahead: lying on the front, the head up.)
                Cbuf_InsertText(test.vr ? "vr_mock_hand head 0 0.28 0 0 0 0\n" : "vr_prone_toggle\n");
                next(2);
            }
            break;
        case 2: // lying down, settled
            if (bodyPitch.lying > 0.995f && za::abs(bodyPitch.rate) < 0.5f && ++test.settle >= 20)
            {
                const Measure m = measure();
                printMeasure("body_lie_test prone", m);
                const float k   = m.m2w;
                const float hip = vr_prone_hip_floor.value;
                check(za::abs(m.pelvis - hip) < 1.f && m.chest > m.pelvis && m.chest < m.eyeOverFloor - 2.f,
                      "prone: the hips on the floor, the trunk sloping up to the neck (pelvis %.1f over it, %.1f wanted; chest %.1f, "
                      "under the eye's %.1f)",
                      m.pelvis,
                      hip,
                      m.chest,
                      m.eyeOverFloor);
                check(m.bend[0] < 15.f && m.bend[1] < 15.f,
                      "prone: the legs straight (knee bend %.0f %.0f deg, under 15)",
                      m.bend[0],
                      m.bend[1]);
                check(za::max(m.foot[0], m.foot[1]) < 0.16f * k && za::max(m.knee[0], m.knee[1]) < 0.16f * k,
                      "prone: the knees and feet on the floor (knees %.1f %.1f, feet %.1f %.1f)",
                      m.knee[0],
                      m.knee[1],
                      m.foot[0],
                      m.foot[1]);
                // (The ankles vr_prone_foot_lift up: the shins and feet resting on the floor, not sunk in: his note 2026-11-08.)
                const float lowest = za::min(za::min(m.foot[0], m.foot[1]), za::min(m.knee[0], m.knee[1]));
                const float lift   = vr_prone_foot_lift.value;
                check(lift <= 0.f || lowest > 0.4f * lift,
                      "prone: the knees and feet not sunk into the floor (lowest joint %.1f over it, "
                      "the ankles asked %.1f)",
                      lowest,
                      lift);
                if (!test.vr)
                {
                    // (The flat eye at vr_flat_prone_eye: the chest almost on the floor: his note 2026-11-08, 8.7 before.)
                    check(m.chest < 0.22f * k,
                          "prone: the chest low, almost on the floor (chest %.1f over it, under %.1f; eye %.1f)",
                          m.chest,
                          0.22f * k,
                          m.eyeOverFloor);
                }
                (void)itemsOnBody(m, "prone");
                // (Flat: the shotgun in the main hand for the next step, his screenshots' gun.)
                Cbuf_InsertText(test.vr ? "vr_mock_hand head\n" : "impulse 154\n");
                next(test.vr ? 99 : 21);
            }
            break;
        case 21: // flat, lying down, the shotgun down the sights (the gun at the eye): the elbows out and down, not over the view
            if (++test.settle == 20)
            {
                Cbuf_InsertText("vr_flat_aim 1\n");
            }
            if (test.settle >= 70)
            {
                const Measure m = measure();
                printMeasure("body_lie_test prone sighted", m);
                const float eyeZ = m.eyeOverFloor;
                const float high = za::max(m.elbowZ[0], m.elbowZ[1]);
                check(high < eyeZ - 1.f,
                      "prone, sighted: the elbows under the eye (%.1f %.1f over the floor; the eye %.1f)",
                      m.elbowZ[0],
                      m.elbowZ[1],
                      eyeZ);
                int front = -1;
                for (int side = 0; side < 2; side++)
                {
                    if (m.elbowCone[side] < FRONT_CONE && m.elbowNear[side] < FRONT_NEAR)
                    {
                        front = side;
                    }
                }
                check(front < 0,
                      "prone, sighted: no elbow in front of the camera (off the view %.0f %.0f deg, %.1f %.1f from the eye)",
                      m.elbowCone[0],
                      m.elbowCone[1],
                      m.elbowNear[0],
                      m.elbowNear[1]);
                Cbuf_InsertText(
                    "vr_flat_aim 0\nimpulse 3\nvr_prone_toggle\n"); // (the super shotgun back: the slide's stance turn)
                next(3);
            }
            break;
        case 3: // up again
            if (bodyPitch.lying < 0.01f && za::abs(bodyPitch.angle) < 0.5f && hull::localProne(player) != 1)
            {
                Cbuf_InsertText("+forward\n");
                next(4);
            }
            break;
        case 4: // running up to speed (the stance turn on a long gun)
        {
            const float speed = glm::length(glm::vec2{pl.velocity[0], pl.velocity[1]});
            if (speed > 300.f && pl.onGround && in > 0.5)
            {
                test.stanceBefore = measure().yawOff;
                test.startsBefore = slidesound::starts();
                Cbuf_InsertText("+flatcrouch\n");
                next(5);
            }
            break;
        }
        case 5: // sliding: every frame of the full pose
            if (!flatmove::sliding() && in > 0.3)
            {
                check(test.slideFrames >= 20, "slide: %d frames in the full pose", test.slideFrames);
                check(test.yawMax < 2.f,
                      "slide: no two-handed stance turn (body yaw off the view at most %.1f deg; %.1f running)",
                      test.yawMax,
                      test.stanceBefore);
                check(test.bendMax < 16.f,
                      "slide: the legs straighter (knee bend at most %.0f deg, under 16; 35 before; frame %d of %d, pelvis %.1f)",
                      test.bendMax,
                      test.bendAt,
                      test.slideFrames,
                      test.bendPelvis);
                if (vr_flat_slide_knee_bend.value >= 0.15f)
                {
                    check(test.bentMin > 30.f && test.bentMin < 150.f,
                          "slide: the %s knee bent up (at least %.0f deg; 30..150 asked)",
                          vr_flat_slide_knee_leg.value != 0.f ? "right" : "left",
                          test.bentMin);
                }
                const float k = probe.body.m2w;
                check(test.footMax < 0.16f * k, "slide: the feet on the floor (at most %.1f units over it)", test.footMax);
                // (Into the pose the hips rise once, with the lean's last degrees, 2.6 to 4.5 over 15 frames: no bob.
                // There they may not come down again; from the lean settled on, they stay.)
                check(test.pelvisMax - test.pelvisMin < 1.f && test.pelvisFell < 0.5f,
                      "slide: no bob (the pelvis over the floor %.2f .. %.2f, frames %d and %d of %d; down again by %.2f at most)",
                      test.pelvisMin,
                      test.pelvisMax,
                      test.pelvisMinAt,
                      test.pelvisMaxAt,
                      test.slideFrames,
                      test.pelvisFell);
                check(test.eyeMax - test.eyeMin < 1.f,
                      "slide: no view bob (the eye over the origin %.2f .. %.2f)",
                      test.eyeMin,
                      test.eyeMax);
                check(!test.frontSeen,
                      "slide: nothing worn in front of the camera (%s)",
                      test.frontSeen ? test.frontWhat : "none");
                check(slidesound::starts() == test.startsBefore + 1 && slidesound::peakLevel() > 0.5f,
                      "slide: its sound started once (%d) and scraped up to %.2f of full",
                      slidesound::starts() - test.startsBefore,
                      slidesound::peakLevel());
                check(test.levelLast < test.levelFirst - 0.1f,
                      "slide: the scrape faded as it slowed (%.2f at the start of the pose, %.2f at its end)",
                      test.levelFirst,
                      test.levelLast);
                Cbuf_InsertText("-flatcrouch\n-forward\n");
                next(6);
                break;
            }
            if (bodyPitch.sliding > 0.995f && flatmove::sliding())
            {
                const Measure m = measure();
                if (test.slideFrames == 10)
                {
                    printMeasure("body_lie_test slide", m);
                    (void)itemsOnBody(m, "slide");
                    // (His note 2026-11-08: the whole body floated, the holsters and the pouch high in front of the view.)
                    const float hip = vr_flat_slide_hip_floor.value;
                    check(za::abs(m.pelvis - hip) < 1.f || bodyPitch.angle <= -vr_flat_slide_body_angle.value + 0.5f,
                          "slide: the buttocks on the floor (pelvis %.1f over it, %.1f wanted; lean back %.1f deg)",
                          m.pelvis,
                          hip,
                          -bodyPitch.angle);
                    const float holsters = za::max(m.itemZ[body::LeftHip], m.itemZ[body::RightHip]);
                    check(holsters < m.pelvis + 1.f,
                          "slide: the hips' holsters down by the legs (%.1f %.1f over the floor, the pelvis %.1f)",
                          m.itemZ[body::LeftHip],
                          m.itemZ[body::RightHip],
                          m.pelvis);
                    const float pouch = m.itemZ[body::HolsterCount + 1];
                    check(pouch < m.spine + 1.f,
                          "slide: the ammo pouch at the belt (%.1f over the floor; the pelvis %.1f, spine %.1f)",
                          pouch,
                          m.pelvis,
                          m.spine);
                }
                test.slideFrames++;
                {
                    Con_DPrintf("body_lie_test slide %d: pelvis %.2f, floor %.2f, origin %.2f, lean %.2f, sliding %.3f, at %.0f %.0f\n",
                                test.slideFrames,
                                m.pelvis,
                                m.floorZ,
                                pl.origin[2],
                                bodyPitch.angle,
                                bodyPitch.sliding,
                                pl.origin[0],
                                pl.origin[1]);
                }
                test.pelvisTop  = za::max(test.pelvisTop, m.pelvis);
                test.pelvisFell = za::max(test.pelvisFell, test.pelvisTop - m.pelvis);
                if (test.slideFrames > 1 && za::abs(bodyPitch.angle - test.leanLast) < 0.1f)
                {
                    test.pelvisMinAt = m.pelvis < test.pelvisMin ? test.slideFrames : test.pelvisMinAt;
                    test.pelvisMaxAt = m.pelvis > test.pelvisMax ? test.slideFrames : test.pelvisMaxAt;
                    test.pelvisMin   = za::min(test.pelvisMin, m.pelvis);
                    test.pelvisMax   = za::max(test.pelvisMax, m.pelvis);
                }
                test.leanLast   = bodyPitch.angle;
                const float eye = r_refdef.vieworg[2] - cl_entities[cl.viewentity].origin[2];
                test.eyeMin     = za::min(test.eyeMin, eye);
                test.eyeMax     = za::max(test.eyeMax, eye);
                test.yawMax     = za::max(test.yawMax, za::abs(m.yawOff));
                // (The straight leg; the other's knee is bent up on purpose, his note 2026-11-10: vr_flat_slide_knee_bend.)
                const int bentLeg = vr_flat_slide_knee_bend.value > 0.f ? (vr_flat_slide_knee_leg.value != 0.f ? 1 : 0) : -1;
                const float straight = bentLeg == 0   ? m.bend[1]
                                       : bentLeg == 1 ? m.bend[0]
                                                      : za::max(m.bend[0], m.bend[1]);
                if (test.slideFrames >= 5 && bentLeg >= 0)
                {
                    test.bentMin = za::min(test.bentMin, m.bend[bentLeg]);
                }
                if (test.slideFrames >= 5 && straight > test.bendMax) // (past the ease in)
                {
                    test.bendMax    = straight;
                    test.bendAt     = test.slideFrames;
                    test.bendPelvis = m.pelvis;
                }
                test.footMax    = za::max(test.footMax, za::max(m.foot[0], m.foot[1]));
                test.levelFirst = test.levelFirst < 0.f ? slidesound::level() : test.levelFirst;
                test.levelLast  = slidesound::level();
                for (int i = 0; i < ITEMS; i++)
                {
                    if (m.itemCone[i] < FRONT_CONE && m.itemNear[i] < FRONT_NEAR && !test.frontSeen)
                    {
                        test.frontSeen = true;
                        q_snprintf(test.frontWhat,
                                   sizeof(test.frontWhat),
                                   "%s, %.0f deg, %.0f units",
                                   itemNames[i],
                                   m.itemCone[i],
                                   m.itemNear[i]);
                    }
                }
            }
            break;
        case 6: // the scrape dies away once the slide is over
            if (slidesound::level() < 0.01f)
            {
                check(in < 0.5, "slide: the scrape stopped %.2f s after the slide ended", in);
                cl.viewangles[YAW] += 180.f; // (back the way he came: open floor)
                Cbuf_InsertText("+forward\n");
                next(7);
            }
            break;
        case 7: // a second slide: up to speed again (past the cooldown)
        {
            const float speed = glm::length(glm::vec2{pl.velocity[0], pl.velocity[1]});
            if (speed > 300.f && pl.onGround && in > 0.8)
            {
                Cbuf_InsertText("+flatcrouch\n");
                next(8);
            }
            break;
        }
        case 8: // sliding: the keys let go (it runs straight on) and the view turned 40 degrees left off its way
            if (flatmove::sliding() && in > 0.1)
            {
                Cbuf_InsertText("-forward\n");
                cl.viewangles[YAW] += 40.f;
                next(9);
            }
            break;
        case 9: // the hips and legs the slide's way, the chest the view's
            if (!flatmove::sliding())
            {
                check(test.turnFrames >= 10, "slide, the view turned: %d frames measured", test.turnFrames);
                check(test.legsOffMax < 5.f,
                      "slide, the view turned 40: the legs point the slide's way (at most %.1f deg off it)",
                      test.legsOffMax);
                check(test.chestOffMax < 8.f,
                      "slide, the view turned 40: the chest turns back to the view (at most %.1f deg off it)",
                      test.chestOffMax);
                // (His note 2026-11-08: turning, the body's rotation stepped, not smoothed.) Eased, a frame's step is a share
                // of the whole turn (the spring's fastest frame: 0.16 of it at 72 fps and 0.15 s; a step, all of it), so the
                // limit scales with how far they went (100 off the slide's way is past vr_flat_slide_back_start: the legs
                // come back towards the view, a longer turn than the twist's most alone).
                const float smooth = vr_flat_slide_turn_smooth.value;
                check(test.turn2Frames >= 10 && test.hipWent > 20.f &&
                          (smooth <= 0.f || test.hipStepMax < 0.25f * test.hipWent),
                      "slide, the view turned 60 more: the hips follow, eased (they went %.1f deg in %d frames, at most %.1f in one; "
                      "under a quarter of it eased over %.2f s)",
                      test.hipWent,
                      test.turn2Frames,
                      test.hipStepMax,
                      smooth);
                Cbuf_InsertText("-flatcrouch\n");
                next(99);
                break;
            }
            if (bodyPitch.sliding > 0.995f && in > 0.3)
            {
                const Body& b      = probe.body;
                const float hipYaw = geom::yawOf(b.fwd);
                if (test.turned2)
                {
                    // The hips dragged round past the twist's most, a step a frame at most so big.
                    test.turn2Frames++;
                    test.hipStepMax = za::max(test.hipStepMax, za::abs(geom::yawDelta(hipYaw, test.hipYawLast)));
                    test.hipWent    = za::abs(geom::yawDelta(hipYaw, test.hipYawFrom));
                    test.hipYawLast = hipYaw;
                    break;
                }
                const glm::vec2 vel{cl.velocity[0], cl.velocity[1]};
                const float     legsOff  = geom::yawDelta(hipYaw, geom::yawOf(glm::vec3{vel, 0.f}));
                const float     chestOff = geom::yawDelta(geom::yawOf(b.bones[Chest].rot[2]), cl.viewangles[YAW]);
                if (test.turnFrames == 5)
                {
                    Con_Printf("body_lie_test: turned: legs %.1f off the slide, chest %.1f off the view\n", legsOff, chestOff);
                }
                test.turnFrames++;
                test.legsOffMax  = za::max(test.legsOffMax, za::abs(legsOff));
                test.chestOffMax = za::max(test.chestOffMax, za::abs(chestOff));
                if (test.turnFrames == 15)
                {
                    test.turned2    = true;
                    test.hipYawFrom = test.hipYawLast = hipYaw;
                    cl.viewangles[YAW] += 60.f; // (100 off the slide's way: past vr_flat_slide_legs_twist's 70)
                }
            }
            break;
        default:
            test.tally.verdict("body_lie_test");
            test        = LieTest{};
            probe.armed = false;
            break;
    }
}

void report_f()
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    if (probe.frames == 0)
    {
        probe.armed = true;
        Con_Printf("vr_body_lie_report: armed, run it again next frame\n");
        return;
    }
    printMeasure("body_lie", measure());
    Con_Printf("body_lie: lying %.2f sliding %.2f angle %.1f prone %d sliding %d\n",
               bodyPitch.lying,
               bodyPitch.sliding,
               bodyPitch.angle,
               hull::localProne(CL_SeatIndex()),
               flatmove::sliding() ? 1 : 0);
    Con_Printf("body_lie: target %.1f source %d lyingFrom %.2f lyingAngle %.1f ease %.2f rate %.2f updates %u\n",
               bodyPitch.target,
               static_cast<int>(bodyPitch.source),
               bodyPitch.lyingFrom,
               bodyPitch.lyingAngle,
               bodyPitch.easeTime,
               bodyPitch.rate,
               bodyPitch.updates);
}

// vr_body_slideback_test: flat-screen slides away from the view (his note 2026-11-10: "Sliding backwards or diagonally
// backwards while looking ahead looks a bit jittery/funky -- the legs should still stay in front"). Each case runs from
// the test's start spot with its keys, slides, and measures every frame of the full pose: the hips' yaw off the view, its
// flips from one side to the other, its largest step in a frame, and the legs (the feet off the pelvis, in the view's
// frame): their yaw off the view and their largest step in a frame. Straight back and diagonally back: the legs stay out
// in front (within vr_flat_slide_back_full's fade); sideways, the legs still turn the slide's way. Run it at any
// vr_fixed_frames_rate (the tests: 120). "shot": a screenshot of each of the first two, looking down. Prints
// "flatslideback: N passed, M failed".
struct SlideBackCase
{
    const char* name;
    const char* keys; // the movement keys held (the +commands, without the sign)
    float velOff; // the slide's way off the view, degrees (+ left; Quake's back and side keys: 120, cl_backspeed under cl_sidespeed)
    bool legsFront; // the legs stay in front (true) or turn the slide's way (sideways)
};
constexpr SlideBackCase slideBackCases[] = {
    {"back", "back", 180.f, true},
    {"back-left", "back;+moveleft", 120.f, true},
    {"back-right", "back;+moveright", -120.f, true},
    {"left", "moveleft", 90.f, false},
};
constexpr float SLIDEBACK_WOBBLE = 4.f; // degrees
constexpr int   SLIDEBACK_CASES  = static_cast<int>(sizeof(slideBackCases) / sizeof(slideBackCases[0]));

struct SlideBackTest
{
    int       phase{0}; // 0 off, 1 placed (settling), 2 running, 3 sliding, 99 the verdict
    int       at{0};    // the case
    double    phaseAt{0.0};
    glm::vec3 start{0.f};
    float     startYaw{0.f};
    float     viewYaw{0.f}; // the case's view, before the hand's wobble on the mouse
    bool shot{false}; // "shot": a screenshot 50 frames into the full pose straight back and back-left, looking down
    testkit::Tally tally;
    int            frames{0}, flips{0};
    float          offMax{0.f}, offLast{0.f}, hipLast{0.f}, hipStepMax{0.f};
    float          legOffMax{0.f}, legLast[2]{}, legStepMax{0.f};
    glm::vec3      kneeLast[2]{};
    float          kneeStepMax{0.f};
    glm::vec2      velOffSum{0.f}; // the slide's way off the view, summed as unit vectors (straight back is +-180)
};
SlideBackTest sb;

void sbNext(int phase)
{
    sb.phase   = phase;
    sb.phaseAt = vr_gametime;
}

void sbKeys(const SlideBackCase& c, bool down)
{
    char line[96];
    q_snprintf(line, sizeof(line), down ? "+%s\n" : "-%s\n", c.keys);
    // ("back;+moveleft": the second key's own sign flipped too.)
    for (char* p = line + 1; *p; p++)
    {
        if (*p == '+' && !down)
        {
            *p = '-';
        }
    }
    Cbuf_InsertText(line);
}

void sbPlace()
{
    const SlideBackCase& c = slideBackCases[sb.at];
    // The view turned so that the slide heads the way the test started facing (open floor from the start spot).
    // (Not setpos: it turns noclip on.)
    qvr::localpose::host().avatar.place(CL_SeatIndex(), sb.start);
    cl.viewangles[YAW]       = sb.startYaw - c.velOff;
    const int       keep     = sb.at;
    const glm::vec3 start    = sb.start;
    const float     startYaw = sb.startYaw;
    testkit::Tally  tally    = sb.tally;
    const bool      shot     = sb.shot;
    sb                       = SlideBackTest{};
    sb.at                    = keep;
    sb.start                 = start;
    sb.startYaw              = startYaw;
    sb.tally                 = tally;
    sb.shot                  = shot;
    sb.viewYaw               = cl.viewangles[YAW];
    cl.viewangles[PITCH]     = shot ? 30.f : 0.f;
    sbNext(1);
}

void sbCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("flatslideback: PASS %s\n", line);
    }
    sb.tally.check(ok, "flatslideback", line);
}

void slideBackFrame()
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    if (sb.phase == 0)
    {
        return;
    }
    const auto pl = localmotion::host().sample(CL_SeatIndex());
    if (!pl.valid || !flatplay::active())
    {
        sbCheck(false, "a flat-screen game you host is needed");
        sbNext(99);
    }
    const SlideBackCase& c  = slideBackCases[sb.at < SLIDEBACK_CASES ? sb.at : 0];
    const double         in = vr_gametime - sb.phaseAt;
    if (in > 10.0 && sb.phase != 99)
    {
        sbCheck(false, "%s: timed out in step %d (sliding %.2f)", c.name, sb.phase, bodyPitch.sliding);
        sbKeys(c, false);
        Cbuf_InsertText("-flatcrouch\n");
        sbNext(99);
    }
    const float speed = glm::length(glm::vec2{pl.velocity});
    switch (sb.phase)
    {
        case 1: // placed: standing still, out of any slide and its cooldown
            if (in > 0.8 && speed < 20.f && !flatmove::sliding() && bodyPitch.sliding < 0.01f)
            {
                sbKeys(c, true);
                sbNext(2);
            }
            break;
        case 2: // running up to speed
            if (in > 0.6 && speed > vr_flat_slide_min.value + 40.f && pl.onGround)
            {
                Cbuf_InsertText("+flatcrouch\n");
                sbNext(3);
            }
            break;
        case 3: // sliding: every frame of the full pose
        {
            // A hand on the mouse is never still: the view wobbles a few degrees (straight back, across the slide's way).
            cl.viewangles[YAW] = sb.viewYaw +
                                 SLIDEBACK_WOBBLE * za::sin(static_cast<float>(in) * 2.f * glm::pi<float>() * 1.3f);
            if (!flatmove::sliding() && in > 0.3)
            {
                sbKeys(c, false);
                Cbuf_InsertText("-flatcrouch\n");
                const float velOff = glm::degrees(za::atan2(sb.velOffSum.y, sb.velOffSum.x));
                Con_Printf(
                    "flatslideback: %s: %d frames, the slide %.0f deg off the view; hips off the view at most %.1f deg, "
                    "%d flips, step %.2f deg/frame; legs off the view at most %.1f deg, step %.2f deg/frame, knees "
                    "%.2f units/frame\n",
                    c.name,
                    sb.frames,
                    velOff,
                    sb.offMax,
                    sb.flips,
                    sb.hipStepMax,
                    sb.legOffMax,
                    sb.legStepMax,
                    sb.kneeStepMax);
                sbCheck(sb.frames >= 20, "%s: %d frames in the full pose", c.name, sb.frames);
                sbCheck(za::abs(geom::yawDelta(velOff, c.velOff)) < 15.f,
                        "%s: the slide went %.0f deg off the view (%.0f wanted)",
                        c.name,
                        velOff,
                        c.velOff);
                if (c.legsFront)
                {
                    sbCheck(sb.offMax < 10.f, "%s: the hips face the view (at most %.1f deg off it)", c.name, sb.offMax);
                    sbCheck(sb.legOffMax < 25.f,
                            "%s: the legs out in front (at most %.1f deg off the view)",
                            c.name,
                            sb.legOffMax);
                }
                else
                {
                    sbCheck(sb.offMax > 45.f,
                            "%s: the hips still turn the slide's way (%.1f deg off the view)",
                            c.name,
                            sb.offMax);
                }
                sbCheck(sb.flips == 0, "%s: the hips never flip side (%d flips)", c.name, sb.flips);
                sbCheck(sb.hipStepMax < 2.f && sb.legStepMax < 2.f && sb.kneeStepMax < 1.f,
                        "%s: no jitter (a frame's step at most: hips %.2f deg, legs %.2f deg, knees %.2f units)",
                        c.name,
                        sb.hipStepMax,
                        sb.legStepMax,
                        sb.kneeStepMax);
                sb.at++;
                if (sb.at < SLIDEBACK_CASES)
                {
                    sbPlace();
                }
                else
                {
                    sbNext(99);
                }
                break;
            }
            if (bodyPitch.sliding < 0.995f || in < 0.3)
            {
                break;
            }
            const Body&     b      = probe.body;
            const float     view   = cl.viewangles[YAW];
            const float     hip    = geom::yawOf(b.fwd);
            const float     off    = geom::yawDelta(hip, view);
            const glm::vec3 pelvis = b.bones[Pelvis].pos;
            float           leg[2];
            glm::vec3       knee[2];
            for (int side = 0; side < 2; side++)
            {
                const int thigh = side == 0 ? ThighL : ThighR;
                leg[side]       = geom::yawDelta(geom::yawOf(b.bones[thigh + 2].pos - pelvis), view);
                knee[side]      = b.bones[thigh + 1].pos - pelvis;
            }
            if (sb.frames > 0)
            {
                if ((off > 5.f && sb.offLast < -5.f) || (off < -5.f && sb.offLast > 5.f))
                {
                    sb.flips++;
                }
                sb.hipStepMax = za::max(sb.hipStepMax, za::abs(geom::yawDelta(hip, sb.hipLast)));
                for (int side = 0; side < 2; side++)
                {
                    sb.legStepMax  = za::max(sb.legStepMax, za::abs(geom::yawDelta(leg[side], sb.legLast[side])));
                    sb.kneeStepMax = za::max(sb.kneeStepMax, glm::distance(knee[side], sb.kneeLast[side]));
                }
            }
            sb.offMax    = za::max(sb.offMax, za::abs(off));
            sb.legOffMax = za::max(sb.legOffMax, za::max(za::abs(leg[0]), za::abs(leg[1])));
            sb.offLast   = off;
            sb.hipLast   = hip;
            for (int side = 0; side < 2; side++)
            {
                sb.legLast[side]  = leg[side];
                sb.kneeLast[side] = knee[side];
            }
            const float velOff = glm::radians(
                geom::yawDelta(geom::yawOf(glm::vec3{pl.velocity[0], pl.velocity[1], 0.f}), view));
            sb.velOffSum += glm::vec2{za::cos(velOff), za::sin(velOff)};
            sb.frames++;
            if (sb.shot && sb.frames == 50 && sb.at < 2)
            {
                Cbuf_InsertText("screenshot\n");
            }
            break;
        }
        default:
            sb.tally.verdict("flatslideback");
            sb          = SlideBackTest{};
            probe.armed = test.phase != 0;
            break;
    }
}

void slideBackTest_f()
{
    const auto pl = localmotion::host().sample(CL_SeatIndex());
    if (!pl.valid)
    {
        Con_Printf("flatslideback: a game you host is needed\n");
        return;
    }
    sb          = SlideBackTest{};
    sb.shot     = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shot");
    sb.start    = pl.origin;
    sb.startYaw = cl.viewangles[YAW];
    Con_Printf("flatslideback: from %.0f %.0f %.0f, the slides heading yaw %.0f\n", sb.start.x, sb.start.y, sb.start.z, sb.startYaw);
    probe.armed = true;
    sbPlace();
}

// vr_flatcrouchlean_test [shot] (crouchlean, his words 2026-11-30: "Leaning while crouched seems to put the player in a
// very extreme angle that looks bad both in first person and third person, please fix that without affecting upright
// leaning"): flat-screen, standing still on open floor (a game you host): upright straight, upright leant right (full),
// crouched straight, crouched leant right; each settled, then the eye's lean (sideways, down, the view's roll) and the
// drawn trunk's sideways tilt (the pelvis to the neck, and the chest to the head: degrees off the body's upright plane)
// and the neck's place beside the pelvis. Checks: upright the lean is the settings' (vr_flat_lean_dist / _angle);
// crouched the trunk's added tilt is no more than upright's, the eye moves no further and the view rolls no more than
// upright (vr_flat_lean_crouch_*). The upright lines print 4 decimals: the same numbers before and after a change prove
// upright lean untouched. "shot": a screenshot at each of the four. Prints "flatcrouchlean: N passed, M failed".
struct CrouchLeanMeasure
{
    float eyeSide{0.f}, eyeDrop{0.f}, roll{0.f}; // flatmove's lean: the eye's move (units) and the view's roll (degrees)
    float trunkTilt{0.f}, upperTilt{0.f};        // degrees: pelvis->neck, chest->head, sideways (+ right)
    float neckSide{0.f};                         // the neck beside the pelvis (units, + right)
    float pelvisSide{0.f};                       // the pelvis beside the box's middle (units, + right)
    float neckOverFloor{0.f};
    float trunkOffUp{0.f}, upperOffUp{0.f}; // the same two, degrees off straight up (the crouch's forward tilt in it)
};

struct CrouchLeanTest
{
    int    phase{0}; // 0 off; 1 upright straight, 2 upright leant, 3 crouched straight, 4 crouched leant; 99 verdict
    double phaseAt{0.0};
    int    settle{0};
    bool   shot{false};
    testkit::Tally    tally;
    CrouchLeanMeasure m[4];
};
CrouchLeanTest clt; // seat-shared: a test's own (one at a time, the local body)

[[nodiscard]] float sideTiltDeg(const glm::vec3& v, const glm::vec3& right)
{
    const float len = glm::length(v);
    return len > 1e-4f ? glm::degrees(za::asin(za::clamp(glm::dot(v, right) / len, -1.f, 1.f))) : 0.f;
}

[[nodiscard]] CrouchLeanMeasure crouchLeanMeasure()
{
    CrouchLeanMeasure m;
    const Body&       b = probe.body;
    glm::vec3         fwd, right, up;
    hands::angleVectors({0.f, cl.viewangles[YAW], 0.f}, fwd, right, up);
    const glm::vec3 shift = flatmove::leanShift();
    m.eyeSide             = glm::dot(shift, right);
    m.eyeDrop             = -shift.z;
    m.roll                = flatmove::leanRoll();
    m.trunkTilt           = sideTiltDeg(b.bones[Neck].pos - b.bones[Pelvis].pos, right);
    m.upperTilt           = sideTiltDeg(b.bones[Head].pos - b.bones[Chest].pos, right);
    m.neckSide            = glm::dot(b.bones[Neck].pos - b.bones[Pelvis].pos, right);
    m.trunkOffUp          = angleDeg(b.bones[Neck].pos - b.bones[Pelvis].pos, UP);
    m.upperOffUp          = angleDeg(b.bones[Head].pos - b.bones[Chest].pos, UP);
    const glm::vec3 org{cl_entities[cl.viewentity].origin[0],
                        cl_entities[cl.viewentity].origin[1],
                        cl_entities[cl.viewentity].origin[2]};
    m.pelvisSide    = glm::dot(b.bones[Pelvis].pos - org, right);
    m.neckOverFloor = b.bones[Neck].pos.z - floorUnder(org);
    return m;
}

void cltCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("flatcrouchlean: PASS %s\n", line);
    }
    clt.tally.check(ok, "flatcrouchlean", line);
}

void cltNext(int phase)
{
    clt.phase   = phase;
    clt.phaseAt = vr_gametime;
    clt.settle  = 0;
}

void crouchLeanFrame()
{
    if (clt.phase == 0)
    {
        return;
    }
    if (clt.phase != 99 && (!localmotion::host().sample(CL_SeatIndex()).valid || !flatplay::active()))
    {
        cltCheck(false, "a flat-screen game you host is needed");
        cltNext(99);
    }
    if (clt.phase != 99 && vr_gametime - clt.phaseAt > 8.0)
    {
        cltCheck(false,
                 "timed out in step %d (crouch %.2f, lean %.2f)",
                 clt.phase,
                 flatplay::crouchRatio(),
                 flatmove::leanShare());
        cltNext(99);
    }
    static constexpr const char* names[4] = {"upright straight", "upright leant", "crouched straight", "crouched leant"};
    static constexpr const char* after[4] = {"+flatleanright\n", "-flatleanright\n+flatcrouch\n", "+flatleanright\n", ""};
    if (clt.phase >= 1 && clt.phase <= 4)
    {
        const int  i        = clt.phase - 1;
        const bool crouched = i >= 2, leant = i == 1 || i == 3;
        const bool there = (crouched ? flatplay::crouchRatio() >= 1.f : flatplay::crouchRatio() <= 0.f) &&
                           (leant ? flatmove::leanShare() >= 0.9999f : za::abs(flatmove::leanShare()) <= 1e-4f);
        clt.settle       = there ? clt.settle + 1 : 0;
        if (clt.settle < 30)
        {
            return;
        }
        const CrouchLeanMeasure m = clt.m[i] = crouchLeanMeasure();
        Con_Printf(
            "flatcrouchlean: %s: eye side %.4f down %.4f roll %.4f; trunk tilt %.4f deg (%.4f off vertical), upper %.4f deg "
            "(%.4f); neck %.4f beside the pelvis, pelvis %.4f beside the box, neck %.4f over the floor\n",
            names[i],
            m.eyeSide,
            m.eyeDrop,
            m.roll,
            m.trunkTilt,
            m.trunkOffUp,
            m.upperTilt,
            m.upperOffUp,
            m.neckSide,
            m.pelvisSide,
            m.neckOverFloor);
        Cbuf_InsertText(after[i]);
        if (clt.shot)
        {
            Cbuf_InsertText("screenshot\n"); // (in front of the keys: the pose measured, before they change it)
        }
        cltNext(clt.phase == 4 ? 5 : clt.phase + 1);
        return;
    }
    if (clt.phase == 5)
    {
        const CrouchLeanMeasure* m      = clt.m;
        const float              upTilt = m[1].trunkTilt - m[0].trunkTilt, crTilt = m[3].trunkTilt - m[2].trunkTilt;
        const float              upUpper = m[1].upperTilt - m[0].upperTilt, crUpper = m[3].upperTilt - m[2].upperTilt;
        cltCheck(za::abs(m[1].eyeSide - vr_flat_lean_dist.value) < 0.01f &&
                     za::abs(m[1].roll - vr_flat_lean_angle.value) < 0.01f,
                 "upright: the eye %.2f to the side, the view rolled %.2f (vr_flat_lean_dist %g, vr_flat_lean_angle %g)",
                 m[1].eyeSide,
                 m[1].roll,
                 vr_flat_lean_dist.value,
                 vr_flat_lean_angle.value);
        cltCheck(crTilt <= upTilt + 0.5f && crUpper <= upUpper + 0.5f,
                 "crouched: the trunk tilts no more than upright (pelvis to neck %.1f deg, upright %.1f; chest to head %.1f, upright %.1f)",
                 crTilt,
                 upTilt,
                 crUpper,
                 upUpper);
        cltCheck(m[3].eyeSide <= m[1].eyeSide + 0.01f && m[3].roll <= m[1].roll + 0.01f,
                 "crouched: the eye moves no further, the view rolls no more than upright (%.1f units, %.1f deg; upright %.1f, %.1f)",
                 m[3].eyeSide,
                 m[3].roll,
                 m[1].eyeSide,
                 m[1].roll);
        Cbuf_InsertText("-flatleanright\n-flatcrouch\n");
        cltNext(99);
        return;
    }
    if (clt.phase == 99)
    {
        Cbuf_InsertText("-flatleanright\n-flatcrouch\n");
        clt.tally.verdict("flatcrouchlean");
        clt         = CrouchLeanTest{};
        probe.armed = test.phase != 0 || sb.phase != 0;
    }
}

void crouchLeanTest_f()
{
    clt         = CrouchLeanTest{};
    clt.shot    = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shot");
    probe.armed = true;
    cltNext(1);
}

// vr_flatcrouchads_test [shot] (crouchads, his words 2026-11-30: "There also was a regression in the flatscreen crouch ADS
// pose, as you can see from the screenshots the elbow/arms are all crooked and in unnatural positions"): flat-screen, a
// two-handed gun held, on the sights (vr_flat_aim 1), standing still: upright, then crouched; each settled, both arms of
// the drawn body: the elbow's bend (degrees, 0 straight), the elbow over the shoulder (units, + above) and the upper arm off
// straight down (degrees). Checks: each arm's elbow no higher than its shoulder plus a little, its bend and upper arm in a
// natural range, and crouched within a margin of upright (the crouched sights pose is the upright one, lower). Run it with
// vr_flat_tp 1 (vr_flat_tp_aim 1) too: the body seen from outside (seenAds). Prints "flatcrouchads: N passed, M failed".
struct CrouchAdsArm
{
    float     bend{0.f}, rise{0.f}, upperOffDown{0.f};
    glm::vec3 wristOff{0.f}; // the wrist off the shoulder: ahead, out at the arm's side, up (units)
};

struct CrouchAdsTest
{
    int    phase{0}; // 0 off; 1 upright, 2 crouched; 3 the checks; 99 verdict
    double phaseAt{0.0};
    int    settle{0};
    bool   shot{false};
    int    seatSlot{-1}; // "seat": seat 2's player (its server slot), measured as seat 1 sees him (otherSkeleton)
    testkit::Tally tally;
    CrouchAdsArm   arm[2][2]; // [stance][side 0 left, 1 right]
};
CrouchAdsTest cat; // seat-shared: a test's own (one at a time, the local body)

[[nodiscard]] CrouchAdsArm crouchAdsArm(int side)
{
    const Body& b    = probe.body;
    const int   clav = side == 0 ? ClavicleL : ClavicleR;
    glm::vec3   sh = b.bones[clav + 1].pos, el = b.bones[clav + 2].pos, wr = b.bones[clav + 3].pos;
    if (Skeleton k; cat.seatSlot >= 0 && seatOtherSkeleton(0, cat.seatSlot + 1, k))
    {
        sh = k.shoulder[side];
        el = k.elbow[side];
        wr = k.wrist[side];
    }
    CrouchAdsArm a;
    a.bend              = angleDeg(el - sh, wr - el);
    a.rise              = el.z - sh.z;
    a.upperOffDown      = angleDeg(el - sh, -UP);
    const glm::vec3 out = side == 0 ? b.left : -b.left;
    a.wristOff          = glm::vec3{glm::dot(wr - sh, b.fwd), glm::dot(wr - sh, out), wr.z - sh.z};
    return a;
}

void catCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("flatcrouchads: PASS %s\n", line);
    }
    cat.tally.check(ok, "flatcrouchads", line);
}

void catNext(int phase)
{
    cat.phase   = phase;
    cat.phaseAt = vr_gametime;
    cat.settle  = 0;
}

void crouchAdsFrame()
{
    if (cat.phase == 0)
    {
        return;
    }
    if (cat.phase != 99 && (!localmotion::host().sample(CL_SeatIndex()).valid || !flatplay::active()))
    {
        catCheck(false, "a flat-screen game you host is needed");
        catNext(99);
    }
    if (cat.phase != 99 && vr_gametime - cat.phaseAt > 8.0)
    {
        Skeleton k;
        catCheck(false,
                 "timed out in step %d (crouch %.2f, sights %.2f; bodies posed of players 1-4: %d %d %d %d)",
                 cat.phase,
                 flatplay::crouchRatio(),
                 flatsight::adsShare(),
                 seatOtherSkeleton(0, 1, k) ? 1 : 0,
                 seatOtherSkeleton(0, 2, k) ? 1 : 0,
                 seatOtherSkeleton(0, 3, k) ? 1 : 0,
                 seatOtherSkeleton(0, 4, k) ? 1 : 0);
        catNext(99);
    }
    static constexpr const char* names[2] = {"upright", "crouched"};
    if (cat.phase == 1 || cat.phase == 2)
    {
        const int i = cat.phase - 1;
        // (seat 2's own sights and crouch are its seat's: from seat 1, 1.5 s of game time on its commands, the sights'
        // and the crouch's eases a few times over)
        Skeleton   k;
        const bool there = cat.seatSlot >= 0
                               ? vr_gametime - cat.phaseAt > 1.5 && seatOtherSkeleton(0, cat.seatSlot + 1, k)
                               : flatsight::adsShare() >= 0.9999f &&
                                     (i == 1 ? flatplay::crouchRatio() >= 1.f : flatplay::crouchRatio() <= 0.f);
        cat.settle       = there ? cat.settle + 1 : 0;
        if (cat.settle < 40)
        {
            return;
        }
        for (int side = 0; side < 2; side++)
        {
            const CrouchAdsArm a = cat.arm[i][side] = crouchAdsArm(side);
            Con_Printf(
                "flatcrouchads: %s %s arm: elbow bend %.2f deg, elbow %.2f over the shoulder, upper arm %.2f deg off down; "
                "wrist off the shoulder %.1f ahead %.1f out %.1f up, %.1f long\n",
                names[i],
                side == 0 ? "left" : "right",
                a.bend,
                a.rise,
                a.upperOffDown,
                a.wristOff.x,
                a.wristOff.y,
                a.wristOff.z,
                glm::length(a.wristOff));
        }
        Cbuf_InsertText(i == 0 ? (cat.seatSlot >= 0 ? "seat 2 +flatcrouch\n" : "+flatcrouch\n") : "");
        if (cat.shot)
        {
            Cbuf_InsertText("screenshot\n");
        }
        catNext(cat.phase + 1);
        return;
    }
    if (cat.phase == 3)
    {
        for (int side = 0; side < 2; side++)
        {
            const CrouchAdsArm& u = cat.arm[0][side];
            const CrouchAdsArm& c = cat.arm[1][side];
            const char*         s = side == 0 ? "left" : "right";
            catCheck(c.rise <= 2.f && c.bend >= 15.f && c.bend <= 150.f && c.upperOffDown <= 110.f,
                     "crouched, the %s arm natural: elbow %.1f over the shoulder (at most 2), bend %.0f deg (15..150), upper arm %.0f deg off "
                     "down (at most 110)",
                     s,
                     c.rise,
                     c.bend,
                     c.upperOffDown);
            catCheck(c.rise <= u.rise + 3.f && za::abs(c.bend - u.bend) <= 30.f && c.upperOffDown <= u.upperOffDown + 25.f,
                     "crouched, the %s arm as upright's: elbow %.1f over the shoulder (upright %.1f), bend %.0f (upright %.0f), upper arm %.0f "
                     "off down (upright %.0f)",
                     s,
                     c.rise,
                     u.rise,
                     c.bend,
                     u.bend,
                     c.upperOffDown,
                     u.upperOffDown);
        }
        catNext(99);
        return;
    }
    if (cat.phase == 99)
    {
        Cbuf_InsertText(cat.seatSlot >= 0 ? "seat 2 -flatcrouch\nseat 2 vr_flat_aim 0\n" : "-flatcrouch\nvr_flat_aim 0\n");
        cat.tally.verdict("flatcrouchads");
        cat         = CrouchAdsTest{};
        probe.armed = test.phase != 0 || sb.phase != 0 || clt.phase != 0;
    }
}

void crouchAdsTest_f()
{
    cat = CrouchAdsTest{};
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        cat.shot     = cat.shot || !q_strcasecmp(Cmd_Argv(i), "shot");
        cat.seatSlot = !q_strcasecmp(Cmd_Argv(i), "seat") ? 1 : cat.seatSlot;
    }
    probe.armed = true;
    if (cat.seatSlot >= 0)
    {
        // Seat 2's player (seat_join first) put 64 units ahead of seat 1, turned to face him: seat 1 sees him from the front.
        cat.seatSlot = qvr::localpose::host().avatar.faceObserver(CL_SeatIndex(), 1, cl.viewangles[YAW]);
        if (cat.seatSlot < 0)
        {
            Con_Printf("flatcrouchads: seat 2 is needed (a local coop game, seat_join)\n");
            cat = CrouchAdsTest{};
            return;
        }
        Cbuf_InsertText("seat 2 -flatcrouch\nseat 2 vr_flat_aim 1\n");
    }
    else
    {
        Cbuf_InsertText("-flatcrouch\nvr_flat_aim 1\n");
    }
    catNext(1);
}

// vr_body_crouch_test (crouchpose, his note e1m1_2026-11-30_17-15-22: "If I crouch, now it's almost impossible to reach my
// ammo pouch ... if I crouch, then my feet end up in a weird position ... if I go all the way down to the floor in real
// life, it seems like my feet stay sort of in front of me instead of getting into the lying down pose"): a headset game
// (the mock's head), standing, then crouched (the head at CROUCH_EYE, his replay's crouch), then down to the floor the way
// a person gets there (FLOOR_STEPS head heights a frame apart from the crouch to FLOOR_EYE, his replay's lowest), each
// settled. Each stance: the body's joints, the ammo pouch and the right hand's rest (the hand hanging from the drawn
// shoulder, HAND_REST_DOWN of the arm's length straight down) in the body's frame from the eye. Checks: the pouch on the
// belt at each (its distance from the pelvis as standing's, within the arm's reach of the shoulder, out in front of the
// pelvis, within POUCH_REST_MOST of the hand's rest, over the floor); crouched, the feet on the floor under the hips (the
// feet's middle within FEET_UNDER of the pelvis, forward or back); on the floor, the lying pose (the trunk turned down,
// the legs straight and behind the hips, the feet on the floor). Prints "body_crouch_test: N passed, M failed".
constexpr float CROUCH_EYE = 0.62f; // metres, the mock's head over the play space's floor: his replay's deep crouch (0.61..0.75, p10)
constexpr int   CROUCH_HOLD     = 144;   // frames held crouched (2 s at 72 Hz)
constexpr float FLOOR_EYE       = 0.30f; // ... on the floor (his replay: 0.14..0.38)
constexpr int   FLOOR_STEPS     = 40;    // frames the head takes from the crouch to the floor
constexpr float HAND_REST_DOWN  = 0.85f; // the hand's rest: this share of the arm's length under the shoulder
constexpr float POUCH_REST_MOST = 0.45f; // metres of the body: the most the pouch may be from the hand's rest
constexpr float FEET_UNDER = 0.30f; // metres of the body: the feet's middle off the pelvis (along the body), crouched
constexpr float LOOK_DOWN  = 85.f;  // degrees: crouched, the head pitched down at the pouch (his replay: 63..89)
constexpr float POUCH_LOOK_MOST = 0.08f; // metres of the body: the most looking down may move the pouch or the feet
constexpr int   WATCH_EVERY     = 18;    // "watch": posed frames between lines (a quarter second at 72 Hz)
constexpr int   WATCH_FRAMES    = 2400;  // ... and in all (his replay: 2694 frames at 90 Hz)

struct CrouchStance
{
    float     eye{0.f};                                                     // over the floor, units
    glm::vec3 pelvis{0.f}, feet{0.f}, pouch{0.f}, rest{0.f}, shoulder{0.f}; // forward, left, up from the eye (units)
    float     feetZ[2]{}, bend[2]{}; // the feet over the floor, the knees' bend (degrees)
    float     pouchFromPelvis{0.f}, pouchFromShoulder{0.f}, pouchFromRest{0.f}, pouchZ{0.f};
    float     arm{0.f}; // the right arm's length as drawn (shoulder to elbow to wrist)
    float     lying{0.f}, crouch{0.f};
    glm::vec3 pouchWorld{0.f}, feetWorld{0.f};
};

struct CrouchTest
{
    // 0 off; 1 standing, 2 crouched, 6 crouched over the look down's neck, 5 looking down, 3 down to the floor, 4 on
    // the floor, 99 verdict
    int    phase{0};
    double phaseAt{0.0};
    int    settle{0};
    int    step{0};
    float  eyes[3]{0.f, CROUCH_EYE, FLOOR_EYE}; // the mock's head: standing (ownStand), crouched, on the floor (metres)
    bool   ownStand{false};
    bool   watching{false};    // "watch"
    glm::vec3 pouchFirst{0.f}; // crouched: the pouch as the crouch settled, the most it moved since, the lying pose's most
    float          pouchDrift{0.f}, lyingMost{0.f};
    bool           proneSeen{false};
    testkit::Tally tally;
    CrouchStance   stance[3];
};
CrouchTest ct; // seat-shared: a test's own (one at a time, the local body)

[[nodiscard]] CrouchStance crouchStance()
{
    auto&           bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    const Body&     b         = probe.body;
    CrouchStance    c;
    const float     floorZ = floorUnder(glm::vec3{cl_entities[cl.viewentity].origin[0],
                                                  cl_entities[cl.viewentity].origin[1],
                                                  cl_entities[cl.viewentity].origin[2]});
    const glm::vec3 eye    = probe.eye;
    const auto      rel    = [&](const glm::vec3& p)
    { return glm::vec3{glm::dot(p - eye, b.fwd), glm::dot(p - eye, b.left), p.z - eye.z}; };
    const glm::vec3 feet  = 0.5f * (b.bones[FootL].pos + b.bones[FootR].pos);
    const glm::vec3 pouch = body::ammoPouchPosition(hands::current());
    const glm::vec3 sh = b.bones[UpperArmR].pos, el = b.bones[ForearmR].pos, wr = b.bones[HandR].pos;
    // (The arm as drawn standing: the mock's hands stay where they stood, so lower down the drawn arms stretch up to them.)
    c.arm = ct.phase > 1 && ct.stance[0].arm > 0.f ? ct.stance[0].arm : glm::distance(sh, el) + glm::distance(el, wr);
    const glm::vec3 rest = sh - UP * (HAND_REST_DOWN * c.arm);
    c.eye                = eye.z - floorZ;
    c.pelvis             = rel(b.bones[Pelvis].pos);
    c.feet               = rel(feet);
    c.pouch              = rel(pouch);
    c.rest               = rel(rest);
    c.shoulder           = rel(sh);
    for (int side = 0; side < 2; side++)
    {
        const int thigh = side == 0 ? ThighL : ThighR;
        c.feetZ[side]   = b.bones[thigh + 2].pos.z - floorZ;
        c.bend[side] = angleDeg(b.bones[thigh + 1].pos - b.bones[thigh].pos, b.bones[thigh + 2].pos - b.bones[thigh + 1].pos);
    }
    c.pouchFromPelvis   = glm::distance(pouch, b.bones[Pelvis].pos);
    c.pouchFromShoulder = glm::distance(pouch, sh);
    c.pouchFromRest     = glm::distance(pouch, rest);
    c.pouchZ            = pouch.z - floorZ;
    c.lying             = bodyPitch.lying;
    c.crouch            = hands::current().crouchRatio;
    c.pouchWorld        = pouch;
    c.feetWorld         = feet;
    return c;
}

void printCrouchStance(const char* name, const CrouchStance& c)
{
    Con_Printf("body_crouch_test: %s: eye %.1f over the floor, crouch %.2f, lying %.2f (forward, left, up from the eye)\n",
               name,
               c.eye,
               c.crouch,
               c.lying);
    Con_Printf(
        "body_crouch_test: %s:   pelvis %.1f %.1f %.1f, feet %.1f %.1f %.1f (over the floor %.1f %.1f, knees bent %.0f %.0f "
        "deg)\n",
        name,
        c.pelvis.x,
        c.pelvis.y,
        c.pelvis.z,
        c.feet.x,
        c.feet.y,
        c.feet.z,
        c.feetZ[0],
        c.feetZ[1],
        c.bend[0],
        c.bend[1]);
    Con_Printf(
        "body_crouch_test: %s:   ammo pouch %.1f %.1f %.1f (over the floor %.1f; from the pelvis %.1f, the shoulder %.1f "
        "of the arm's %.1f, the hand's rest %.1f at %.1f %.1f %.1f)\n",
        name,
        c.pouch.x,
        c.pouch.y,
        c.pouch.z,
        c.pouchZ,
        c.pouchFromPelvis,
        c.pouchFromShoulder,
        c.arm,
        c.pouchFromRest,
        c.rest.x,
        c.rest.y,
        c.rest.z);
}

void ctCheck(bool ok, const char* fmt, ...)
{
    char    line[320];
    va_list args;
    va_start(args, fmt);
    q_vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (ok)
    {
        Con_Printf("body_crouch_test: PASS %s\n", line);
    }
    ct.tally.check(ok, "body_crouch_test", line);
}

void ctNext(int phase)
{
    ct.phase   = phase;
    ct.phaseAt = vr_gametime;
    ct.settle  = 0;
    ct.step    = 0;
}

// (Lying on the front, `lying`: the pouch on the belt only -- it is under the belly, on the floor, as the body lies on
// it: vr_body_lie_test's "ammo pouch at the belt"; its reach printed.)
void ctPouchChecks(const char* name, const CrouchStance& c, bool lying = false)
{
    const CrouchStance& st = ct.stance[0];
    const float         k  = probe.body.m2w;
    ctCheck(za::abs(c.pouchFromPelvis - st.pouchFromPelvis) < 3.f,
            "%s: the ammo pouch on the belt (%.1f from the pelvis, standing %.1f)",
            name,
            c.pouchFromPelvis,
            st.pouchFromPelvis);
    if (lying)
    {
        return;
    }
    ctCheck(c.pouchFromShoulder < c.arm,
            "%s: the ammo pouch within the arm's reach (%.1f from the shoulder, the arm %.1f)",
            name,
            c.pouchFromShoulder,
            c.arm);
    ctCheck(c.pouchFromRest < POUCH_REST_MOST * k,
            "%s: the ammo pouch near the hand's rest (%.1f, at most %.1f)",
            name,
            c.pouchFromRest,
            POUCH_REST_MOST * k);
    ctCheck(c.pouchZ > 0.f, "%s: the ammo pouch over the floor (%.1f)", name, c.pouchZ);
}

void crouchTestFrame()
{
    auto& bodyPitch = qvr::avatar::detail::activeMotion().bodyPitch;
    if (ct.phase == 0)
    {
        return;
    }
    if (ct.phase != 99 && (!localmotion::host().sample(CL_SeatIndex()).valid || flatplay::active()))
    {
        ctCheck(false, "a headset game you host is needed (not -flatscreenmode)");
        ctNext(99);
    }
    if (ct.phase != 99 && vr_gametime - ct.phaseAt > 10.0)
    {
        ctCheck(false,
                "timed out in step %d (crouch %.2f, lying %.2f, angle %.1f, prone %d)",
                ct.phase,
                hands::current().crouchRatio,
                bodyPitch.lying,
                bodyPitch.angle,
                hull::localProne(CL_SeatIndex()));
        ctNext(99);
    }
    const float k = probe.body.m2w;
    switch (ct.phase)
    {
        case 1: // standing still: the reference
            if (++ct.settle >= 30)
            {
                ct.stance[0] = crouchStance();
                printCrouchStance("standing", ct.stance[0]);
                Cbuf_InsertText(va("vr_mock_hand head 0 %g 0\n", ct.eyes[1]));
                ctNext(2);
            }
            break;
        case 2: // crouched, settled; then held there CROUCH_HOLD frames (the pouch and the pose must stay put)
            if (ct.settle < 60)
            {
                ct.settle     = hands::current().crouchRatio >= 0.999f ? ct.settle + 1 : 0;
                ct.pouchFirst = body::ammoPouchPosition(hands::current());
                break;
            }
            ct.lyingMost = za::max(ct.lyingMost, bodyPitch.lying);
            ct.proneSeen = ct.proneSeen || hull::localProne(CL_SeatIndex()) == 1;
            ct.pouchDrift = za::max(ct.pouchDrift, glm::distance(body::ammoPouchPosition(hands::current()), ct.pouchFirst));
            if (++ct.settle >= 60 + CROUCH_HOLD)
            {
                const CrouchStance& c = ct.stance[1] = crouchStance();
                printCrouchStance("crouched", c);
                ctCheck(!ct.proneSeen && ct.lyingMost < 0.01f,
                        "crouched (eyes %.1f over the floor): never lying down over %d frames (prone %s, the lying pose's most %.2f; "
                        "vr_prone_eye %g)",
                        c.eye,
                        CROUCH_HOLD,
                        ct.proneSeen ? "seen" : "never",
                        ct.lyingMost,
                        vr_prone_eye.value);
                ctCheck(ct.pouchDrift < 1.f,
                        "crouched: the ammo pouch stays put (moved at most %.2f over %d frames)",
                        ct.pouchDrift,
                        CROUCH_HOLD);
                ctPouchChecks("crouched", c);
                const float off = c.feet.x - c.pelvis.x;
                ctCheck(za::abs(off) < FEET_UNDER * k,
                        "crouched: the feet under the hips (%.1f %s the pelvis, at most %.1f)",
                        za::abs(off),
                        off >= 0.f ? "ahead of" : "behind",
                        FEET_UNDER * k);
                ctCheck(za::max(c.feetZ[0], c.feetZ[1]) < 0.16f * k && za::min(c.feetZ[0], c.feetZ[1]) > -0.05f * k,
                        "crouched: the feet on the floor (%.1f %.1f over it)",
                        c.feetZ[0],
                        c.feetZ[1]);
                // (small1213) The look down as a real head goes: from a level look, the eyes swung forward and down
                // about the neck's top to the crouch's height (his replay's 0.61..0.75 m are his eyes looking down
                // 63..89 degrees). So first the level look that neck holds up: the eyes that much higher.
                Cbuf_InsertText(va("vr_mock_hand head 0 %g 0\n", ct.eyes[1] - lookAboutNeck(LOOK_DOWN).x));
                ctNext(6);
            }
            break;
        case 6: // crouched, the look level over the neck the look down keeps: the look's reference
            ct.settle = hands::current().crouchRatio >= 0.999f ? ct.settle + 1 : 0;
            if (ct.settle >= 60)
            {
                ct.stance[1] = crouchStance();
                printCrouchStance("crouched before the look down", ct.stance[1]);
                ct.proneSeen = false;
                Cbuf_InsertText(
                    va("vr_mock_hand head 0 %g %g %g 0 0\n", ct.eyes[1], -lookAboutNeck(LOOK_DOWN).y, -LOOK_DOWN));
                ctNext(5);
            }
            break;
        case 5: // crouched, looking down at the pouch (his note's view: pitch 50): the body and its gear stay
            // (small1213: the head about its neck, lookAboutNeck. Turned in place, the eyes still, the neck's top is
            // swung 6 units up about them: a deep crouch's hips hang from the neck since legs5 -- above the squat's
            // floor, which had taken that up in the trunk's tip -- and went with it, the pouch 5.0 and 5.6 units. No
            // head turns so; the hips following a neck that did move are right.)
            ct.settle    = hands::current().crouchRatio >= 0.999f ? ct.settle + 1 : 0;
            ct.proneSeen = ct.proneSeen || hull::localProne(CL_SeatIndex()) == 1;
            if (ct.settle >= 60)
            {
                const CrouchStance& a = ct.stance[1];
                const CrouchStance  c = crouchStance();
                printCrouchStance("crouched looking down", c);
                ctCheck(!ct.proneSeen,
                        "crouched looking down (eyes %.1f over the floor, %.1f before the look): never lying down",
                        c.eye,
                        a.eye);
                ctPouchChecks("crouched looking down", c);
                const float pouchMoved = glm::distance(c.pouchWorld, a.pouchWorld);
                const float feetMoved  = glm::distance(c.feetWorld, a.feetWorld);
                ctCheck(pouchMoved < POUCH_LOOK_MOST * k,
                        "crouched: looking down %.0f deg leaves the ammo pouch where it was (moved %.1f, at most %.1f)",
                        LOOK_DOWN,
                        pouchMoved,
                        POUCH_LOOK_MOST * k);
                ctCheck(feetMoved < POUCH_LOOK_MOST * k,
                        "crouched: looking down leaves the feet where they were (moved %.1f)",
                        feetMoved);
                Cbuf_InsertText(va("vr_mock_hand head 0 %g 0 0 0 0\n", ct.eyes[1]));
                ctNext(3);
            }
            break;
        case 3: // down to the floor, a frame a step
        {
            const float t = static_cast<float>(++ct.step) / FLOOR_STEPS;
            Cbuf_InsertText(va("vr_mock_hand head 0 %g 0\n", ct.eyes[1] + (ct.eyes[2] - ct.eyes[1]) * za::min(1.f, t)));
            if (ct.step >= FLOOR_STEPS)
            {
                ctNext(4);
            }
            break;
        }
        case 4: // on the floor, settled
            ct.settle = bodyPitch.lying > 0.995f && za::abs(bodyPitch.rate) < 0.5f ? ct.settle + 1 : 0;
            if (ct.settle >= 20)
            {
                const CrouchStance& c = ct.stance[2] = crouchStance();
                printCrouchStance("floor", c);
                ctPouchChecks("floor", c, true);
                ctCheck(c.bend[0] < 15.f && c.bend[1] < 15.f,
                        "floor: the legs straight (knees bent %.0f %.0f deg, under 15)",
                        c.bend[0],
                        c.bend[1]);
                ctCheck(c.feet.x < c.pelvis.x - 0.4f * k,
                        "floor: the feet behind the hips (%.1f behind the pelvis, at least %.1f)",
                        c.pelvis.x - c.feet.x,
                        0.4f * k);
                ctCheck(za::max(c.feetZ[0], c.feetZ[1]) < 0.16f * k,
                        "floor: the feet on the floor (%.1f %.1f over it)",
                        c.feetZ[0],
                        c.feetZ[1]);
                ctNext(99);
            }
            break;
        case 50: // watch: a line every WATCH_EVERY posed frames, WATCH_FRAMES of them (a take played: vr_motion_play)
            ct.phaseAt = vr_gametime; // (no time limit)
            if (++ct.step % WATCH_EVERY == 0)
            {
                const CrouchStance c = crouchStance();
                Con_Printf(
                    "body_crouch_watch: eye %.1f crouch %.2f lying %.2f angle %.1f prone %d | pelvis %.1f %.1f feet %.1f %.1f "
                    "(%.1f %.1f over) bend %.0f %.0f | pouch %.1f %.1f %.1f rest %.1f | body yaw off the view %.0f, view "
                    "pitch %.0f\n",
                    c.eye,
                    c.crouch,
                    c.lying,
                    bodyPitch.angle,
                    hull::localProne(CL_SeatIndex()),
                    c.pelvis.x,
                    c.pelvis.z,
                    c.feet.x,
                    c.feet.z,
                    c.feetZ[0],
                    c.feetZ[1],
                    c.bend[0],
                    c.bend[1],
                    c.pouch.x,
                    c.pouch.y,
                    c.pouch.z,
                    c.pouchFromRest,
                    geom::yawDelta(geom::yawOf(probe.body.fwd), cl.viewangles[YAW]),
                    cl.viewangles[PITCH]);
            }
            if (ct.step >= WATCH_FRAMES)
            {
                ct.watching = false;
                ctNext(99);
            }
            break;
        case 99:
            Cbuf_InsertText(ct.watching ? "" : "vr_mock_hand head\n");
            ct.tally.verdict("body_crouch_test");
            ct          = CrouchTest{};
            probe.armed = test.phase != 0 || sb.phase != 0 || clt.phase != 0 || cat.phase != 0;
            break;
        default:
            break;
    }
}

void crouchTest_f()
{
    ct          = CrouchTest{};
    probe.armed = true;
    // "watch": no checks, a line of the stance every WATCH_EVERY posed frames (a take played meanwhile, his replay:
    // vr_motion_play <take> noplace), WATCH_FRAMES of them.
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "watch"))
    {
        ct.watching = true;
        ctNext(50);
        return;
    }
    // (The heights given: the mock's head stood at the first, e.g. his replay's "1.53 0.68 0.30" with
    // vr_height_calibration 1.56; none: the mock's standing pose, CROUCH_EYE and FLOOR_EYE.)
    for (int i = 0; i < 3 && i + 1 < Cmd_Argc(); i++)
    {
        ct.eyes[i] = Q_atof(Cmd_Argv(i + 1));
    }
    ct.ownStand = Cmd_Argc() > 1;
    Cbuf_InsertText(ct.ownStand ? va("vr_mock_hand head 0 %g 0\n", ct.eyes[0]) : "vr_mock_hand head\n");
    ctNext(1);
}

// vr_body_lie_test [vr]: flat-screen play's lying down and slides; "vr": the headset's lying down (the mock's head).
void test_f()
{
    test         = LieTest{};
    test.vr      = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "vr");
    probe.armed  = true;
    probe.frames = 0;
    next(1);
}

} // namespace

void captureLieProbe(const Body& b, const hands::State& s)
{
    rollTestFrame(b, s);
    liebackTestFrame(b, s);
    situpTestFrame(b, s);
    if (!probe.armed)
    {
        return;
    }
    probe.body = b;
    probe.eye  = s.head;
    probe.frames++;
    testFrame();
    slideBackFrame();
    crouchLeanFrame();
    crouchAdsFrame();
    crouchTestFrame();
}

void initLie()
{
    Cmd_AddCommand("vr_body_lie_report", report_f);
    Cmd_AddCommand("vr_body_lie_test", test_f);
    Cmd_AddCommand("vr_body_slideback_test", slideBackTest_f);
    Cmd_AddCommand("vr_flatcrouchlean_test", crouchLeanTest_f);
    Cmd_AddCommand("vr_flatcrouchads_test", crouchAdsTest_f);
    Cmd_AddCommand("vr_body_crouch_test", crouchTest_f);
}

} // namespace qvr::avatar::detail
