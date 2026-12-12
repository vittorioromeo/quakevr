// vr_caldemo.cpp -- the calibration's demonstration figure: see vr_caldemo.hpp.

#include "quakedef.h"
#include "vr_caldemo.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include <stdio.h> // sscanf
#include "client.h"
#include "cmd.h"
#include "console.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "render.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_avatar.hpp"
#include "vr_bodycal.hpp"
#include "vr_hand.hpp"
#include "vr_handrig.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_move.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"

namespace qvr::caldemo
{
namespace
{

constexpr const char* controllerModel = "progs/vrcontroller.mdl";
constexpr float       aheadMetres     = 1.7f; // the stickman's distance

// The figure's state: what was asked this frame (show, or the vr_caldemo command's), its entities, its hands' bones.
struct Figure
{
    int              askedFrame{-100};
    Pose             pose;
    hands::State     viewer;   // the head it is shown to, and where its floor is
    float            yaw{0.f}; // where the viewer looked when it was placed
    view::ViewEntity body, bridge, cap[2], arm[2];
    view::ViewEntity hand[2], weapon[2], holster[VrDrawnHolsters::count];
    view::ViewEntity controller[2];
    float            bones[2][handrig::data::numJoints * 12]{};
    int              drawnFrame{-100};
    glm::vec3        floor{0.f};     // the floor point under its middle, as last drawn (the test's)
    glm::vec3        head{0.f};      // the head it was posed under
    glm::vec3        gripAt[2]{};    // each controller's grip, world ([0] the figure's off hand, [1] its main)
    glm::vec3        triggerAt[2]{}; // ... and its trigger (lit: a glow there too, seen from afar)
    bool             triggerLit[2]{};
    avatar::HandPose wrists[2]; // its hands as drawn (remoteHandPose)
    // Its arms as last posed (Pose::arms: where the next frame's wrists go), in the pose's frame (metres of the
    // modelled body, as Pose's), by hand ([HAND_OFF] the figure's left: the one on your right).
    bool      armsKnown{false};
    glm::vec3 shoulder[2]{};
    float     upperLen[2]{0.29f, 0.29f}, foreLen[2]{0.26f, 0.26f};
    glm::vec3 upperAsked[2]{}, foreAsked[2]{}; // the pose's ways for them, world (the test's)
    // Where it stands (calibux2: anchor): fixed in the world from when it is first shown.
    bool      anchored{false};
    bool      reanchor{false};   // (the vr_caldemo command or its test begun: placed afresh)
    bool      ignoreSpot{false}; // (the test's: placed as anywhere but the calibration room)
    double    anchorSeen{-1.0};  // realtime it was last asked for
    glm::vec3 centre{0.f};       // the floor point under its middle
    float     facing{0.f};       // the yaw it faces you from (it faces the other way: a mirror)
    float     zOff{0.f};         // its entity origin over that floor (the viewer's, as placed)
};

// The calibration room's place for the figure (the map's "_caldemo" point: make_vrcalibration_map.py), read off the
// map's entities once a map.
struct Spot
{
    const qmodel_t* readFor{nullptr};
    const char*     readEnts{nullptr};
    bool            found{false};
    glm::vec3       origin{0.f};
    float           angle{0.f}; // the way it faces
};
Spot   spot; // seat-shared (the client's map)
Figure fig;  // seat-shared: one figure, the first seat's view

// The vr_caldemo command's demonstration (-1 none; 0 standing, 1 the floor, 2.. Body Calibration's step - 2).
struct Command
{
    int    demo{-1};
    double start{0.0};
    float  hold{-1.f}; // >= 0: held at this many seconds into it (the screenshots)
    float  yaw{0.f};
};
Command command; // seat-shared

[[nodiscard]] float smooth(float a, float b, float t)
{
    const float x = za::clamp((t - a) / (b - a), 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

[[nodiscard]] glm::vec3 lerp3(const glm::vec3& a, const glm::vec3& b, float k)
{
    return a + (b - a) * k;
}

// The controller's up from where it points: the top towards the figure's up (or its front when it points up or down).
[[nodiscard]] glm::vec3 topFor(const glm::vec3& point)
{
    const glm::vec3 up{0.f, 0.f, 1.f};
    const glm::vec3 ref = za::abs(point.z) > 0.9f ? glm::vec3{point.z > 0.f ? -1.f : 1.f, 0.f, 0.f} : up;
    return glm::normalize(ref - point * glm::dot(ref, point));
}

// The least turn taking unit `from` to unit `to`.
[[nodiscard]] glm::quat turnBetween(const glm::vec3& from, const glm::vec3& to)
{
    const glm::vec3 axis = glm::cross(from, to);
    const float     c    = za::clamp(glm::dot(from, to), -1.f, 1.f);
    if (glm::length(axis) < 1e-6f)
    {
        return glm::quat{1.f, 0.f, 0.f, 0.f}; // (the same way; a half turn never asked here)
    }
    return glm::angleAxis(glm::acos(c), glm::normalize(axis));
}

// A held trigger's glow on the figure as last drawn (the lit skin alone is a few pixels from where you stand). Lines
// are queued with the texts (show, from the calibrations' frames).
void glow()
{
    if (host_framecount - fig.drawnFrame > 1)
    {
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        if (fig.triggerLit[h])
        {
            lines::point(fig.triggerAt[h], 0.035f * units::metresToUnits(), glm::vec4{1.f, 0.15f, 0.1f, 0.9f});
        }
    }
}

const Spot& mapSpot()
{
    const char* ents = cl.worldmodel ? cl.worldmodel->entities : nullptr;
    if (spot.readFor == cl.worldmodel && spot.readEnts == ents)
    {
        return spot;
    }
    spot             = Spot{};
    spot.readFor     = cl.worldmodel;
    spot.readEnts    = ents;
    const char* data = ents;
    while (data && !spot.found)
    {
        data = COM_Parse(data);
        if (!data || com_token[0] != '{')
        {
            break;
        }
        bool      ours = false;
        glm::vec3 origin{0.f};
        float     angle = 0.f;
        while (data)
        {
            data = COM_Parse(data);
            if (!data || com_token[0] == '}')
            {
                break;
            }
            char key[64];
            q_strlcpy(key, com_token, sizeof(key));
            data = COM_Parse(data);
            if (!data)
            {
                break;
            }
            if (!q_strcasecmp(key, "_caldemo"))
            {
                ours = true;
            }
            else if (!q_strcasecmp(key, "origin"))
            {
                (void)sscanf(com_token, "%f %f %f", &origin.x, &origin.y, &origin.z);
            }
            else if (!q_strcasecmp(key, "angle"))
            {
                angle = static_cast<float>(Q_atof(com_token));
            }
        }
        if (ours)
        {
            spot.found  = true;
            spot.origin = origin;
            spot.angle  = angle;
        }
    }
    return spot;
}

} // namespace

float textDrop(float drop)
{
    constexpr float roomTextRise = 0.14f; // (9 degrees up at 0.9 m: the words' block clear of the figure's head)
    return mapSpot().found ? -roomTextRise : drop;
}

Pose standing()
{
    return Pose{};
}

Pose floorDemo(float t)
{
    t = t - floorDemoSeconds * static_cast<float>(static_cast<int>(t / floorDemoSeconds));
    Pose p;
    // The trigger on your right (the figure's left) is squeezed standing, kept held all the way down and while it rubs
    // the floor, let go of at the floor, then it stands.
    p.trigger[1]     = t >= 0.6f && t < 4.5f;
    const float down = smooth(1.f, 2.6f, t) * (1.f - smooth(4.7f, 6.2f, t));
    p.eye            = lerp3(glm::vec3{0.f, 0.f, 1.646f}, glm::vec3{0.18f, 0.f, 0.86f}, down);
    p.pitch          = 45.f * down;
    // The touching hand: from its side down to the floor in front, the controller's tip down; rubbing there.
    const float rub = (t > 2.7f && t < 4.4f) ? 0.035f * za::sin(glm::two_pi<float>() * (t - 2.7f) / 0.55f) : 0.f;
    p.grip[1]       = lerp3(glm::vec3{0.02f, -0.26f, 0.84f}, glm::vec3{0.46f + rub, -0.26f, 0.1f}, down);
    p.point[1]      = glm::normalize(lerp3(glm::vec3{0.f, 0.f, -1.f}, glm::vec3{0.45f, 0.f, -1.f}, down));
    p.up[1]         = topFor(p.point[1]);
    // The other on its knee.
    p.grip[0]  = lerp3(glm::vec3{0.02f, 0.26f, 0.84f}, glm::vec3{0.34f, 0.2f, 0.5f}, down);
    p.point[0] = glm::normalize(lerp3(glm::vec3{0.f, 0.f, -1.f}, glm::vec3{1.f, 0.f, -0.3f}, down));
    p.up[0]    = topFor(p.point[0]);
    return p;
}

bool show(const hands::State& s, float yaw, const Pose& p)
{
    qmodel_t* hand = view::viewModel(handrig::modelName());
    if (!s.valid || !cl.worldmodel || !handrig::usable(hand) || !view::bodyModel(avatar::bodyBuild(), false) ||
        !view::viewModel(controllerModel))
    {
        return false;
    }
    glow();
    if (command.demo >= 0)
    {
        return true; // (the vr_caldemo command's figure shown instead)
    }
    fig.askedFrame = host_framecount;
    fig.pose       = p;
    fig.viewer     = s;
    fig.yaw        = yaw;
    return true;
}

namespace
{

// The vr_caldemo command's pose now.
[[nodiscard]] Pose commandPose()
{
    const float t = command.hold >= 0.f ? command.hold : static_cast<float>(realtime - command.start);
    if (command.demo == 1)
    {
        return floorDemo(t);
    }
    Pose p;
    if (command.demo >= 2)
    {
        (void)bodycal::demoPose(command.demo - 2, t, p);
    }
    return p;
}

void add(view::ViewEntity& ve)
{
    if (ve.visible && ve.ent.model && cl_numvisedicts < MAX_VISEDICTS)
    {
        cl_visedicts[cl_numvisedicts++] = &ve.ent;
    }
}

void hideAll()
{
    for (view::ViewEntity* ve :
         {&fig.body,
          &fig.bridge,
          &fig.cap[0],
          &fig.cap[1],
          &fig.arm[0],
          &fig.arm[1],
          &fig.hand[0],
          &fig.hand[1],
          &fig.weapon[0],
          &fig.weapon[1],
          &fig.controller[0],
          &fig.controller[1]})
    {
        ve->visible = false;
    }
    for (view::ViewEntity& ve : fig.holster)
    {
        ve.visible = false;
    }
}

constexpr double anchorGapSeconds = 0.3; // unseen this long: placed afresh where it is next shown

// Where the figure stands (calibux2, the author 2026-12-04: "I would also prefer the VR calibration dummy to stay still
// in place and not move along with the player"): fixed in the world when it is first shown (unseen for
// anchorGapSeconds, or the vr_caldemo command begun), aheadMetres in front of where the viewer looked then, on the
// floor under him; in the calibration room at its place there (just in front of the front board, facing the calibration
// spot), whatever the player does.
void anchor()
{
    const hands::State& v   = fig.viewer;
    const float         m2u = units::metresToUnits();
    const glm::vec3     floor{v.head.x, v.head.y, v.head.z - v.headHeight * m2u};
    const Spot&         sp     = mapSpot();
    const bool          afresh = !fig.anchored || fig.reanchor || realtime < fig.anchorSeen ||
                                 realtime - fig.anchorSeen > anchorGapSeconds;
    fig.anchorSeen             = realtime;
    if (!afresh)
    {
        return;
    }
    if (sp.found && !fig.ignoreSpot)
    {
        fig.centre = sp.origin;
        fig.facing = sp.angle + 180.f;
    }
    else
    {
        fig.facing = fig.yaw;
        fig.centre = floor + hands::forward(glm::vec3{0.f, fig.yaw, 0.f}) * (aheadMetres * m2u);
    }
    fig.zOff     = za::clamp(v.playerOrigin.z - floor.z, 0.f, 64.f);
    fig.anchored = true;
    fig.reanchor = false;
}

// The figure posed from `fig` and drawn: false if it can't be.
bool pose()
{
    const float     m2u = units::metresToUnits();
    const float     k   = units::bodyScale();
    const glm::vec3 fwd = hands::forward(glm::vec3{0.f, fig.facing, 0.f});
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    const glm::vec3 up{0.f, 0.f, 1.f};
    const glm::vec3 centre = fig.centre; // (where it was placed: anchor)
    // Your body's frame as a mirror shows it (the stickman's).
    const auto  at  = [&](const glm::vec3& p) { return centre + (-fwd * p.x + left * p.y + up * p.z) * (k * m2u); };
    const auto  dir = [&](const glm::vec3& d) { return glm::normalize(-fwd * d.x + left * d.y + up * d.z); };
    const Pose& p   = fig.pose;

    // Its controllers: the one on your left is the figure's right (its main hand: HAND_OFF is the left controller).
    // Each one's grip, pointing way and top's way (world).
    glm::vec3  pos[2], point[2], top[2], wristAt[2];
    const bool exact = p.arms && fig.armsKnown;
    for (int side = 0; side < 2; side++)
    {
        const int h       = side == 0 ? HAND_MAIN : HAND_OFF;
        point[h]          = dir(p.point[side]);
        top[h]            = dir(p.up[side]);
        fig.upperAsked[h] = dir(p.upper[side]);
        fig.foreAsked[h]  = dir(p.fore[side]);
        if (exact)
        {
            // The wrist at the end of the arm as asked, from its shoulder as last posed (the grip a first guess)
            wristAt[h] = at(fig.shoulder[h] + p.upper[side] * fig.upperLen[h] + p.fore[side] * fig.foreLen[h]);
            pos[h]     = wristAt[h] + point[h] * (0.08f * k * m2u);
        }
        else
        {
            pos[h] = at(p.grip[side]);
        }
    }
    const auto placeHands = [&]
    {
        glm::vec3 rot[2];
        for (int h = 0; h < 2; h++)
        {
            rot[h] = hands::anglesFromVectors(point[h], top[h]);
        }
        const int   noModel[2]{0, 0}, noFrame[2]{0, 0};
        VrDrawnHand drawn[2];
        view::solveHands(view::demoHandsKey, pos, rot, noModel, noFrame, drawn, nullptr);
        // Its fingers round the controller's handle, the index on the trigger.
        for (VrDrawnHand& d : drawn)
        {
            d.flags &= static_cast<za::U8>(~(VrDrawnHand::weaponBit | VrDrawnHand::weaponMirrorBit));
            for (int f = 0; f < VrDrawnHand::fingers; f++)
            {
                for (int j = 0; j < VrDrawnHand::joints; j++)
                {
                    d.curl[f][j] = f == 0 ? 1.5f : f == 1 ? 2.2f : 3.2f;
                }
            }
        }
        if (!(drawn[0].flags & VrDrawnHand::handBit) || !(drawn[1].flags & VrDrawnHand::handBit))
        {
            return false;
        }
        VrDrawnHolsters none;
        view::HandsDraw in;
        in.hands    = drawn;
        in.holsters = &none;
        view::HandsEntities out;
        out.hand     = fig.hand;
        out.weapon   = fig.weapon;
        out.holster  = fig.holster;
        out.bones[0] = fig.bones[0];
        out.bones[1] = fig.bones[1];
        view::drawHands(in, out);
        return fig.hand[0].visible && fig.hand[1].visible;
    };
    if (!placeHands())
    {
        return false;
    }
    if (exact)
    {
        // The hand is rigid on its controller: turned so the hand (not the controller) points as asked, and moved so
        // its wrist is where the arm ends (calibux2: the wrist circles moved the forearms and elbows with the hand).
        for (int h = 0; h < 2; h++)
        {
            avatar::HandPose hp;
            view::remoteHandPose(fig.hand[h], hp);
            const glm::quat q = turnBetween(glm::length(hp.forward) > 0.5f ? glm::normalize(hp.forward) : point[h],
                                            point[h]);
            pos[h]            = wristAt[h] - q * (hp.wrist - pos[h]);
            top[h]            = q * top[h];
            point[h]          = q * point[h];
        }
        if (!placeHands())
        {
            return false;
        }
    }
    for (int h = 0; h < 2; h++)
    {
        fig.gripAt[h] = pos[h];
    }

    // The head and the body under it, posed by your body's own code from the hands as drawn.
    hands::State s;
    s.valid          = true;
    s.head           = at(p.eye);
    s.headAngles     = glm::vec3{p.pitch, fig.facing + 180.f, 0.f};
    s.playerOrigin   = glm::vec3{centre.x, centre.y, centre.z + fig.zOff};
    s.lean           = glm::vec3{s.head.x - centre.x, s.head.y - centre.y, 0.f};
    s.bodyYaw        = fig.facing + 180.f;
    s.standingHeight = units::eyeHeight();
    s.headHeight     = p.eye.z * k;
    s.crouchRatio    = s.headHeight > 0.f ? za::clamp(s.standingHeight / s.headHeight - 1.f, 0.f, 1.f) : 0.f;
    avatar::HandPose poses[2];
    view::remoteHandPose(fig.hand[0], poses[HAND_OFF]);
    view::remoteHandPose(fig.hand[1], poses[HAND_MAIN]);
    avatar::Subject who;
    who.metresToUnits = m2u;
    who.eyeHeight     = units::eyeHeight();
    who.arms          = bodycal::ownArms();
    // (calibux2, the author 2026-12-04: "its shoulders are not wide enough": never narrower than the body model's own,
    // whatever a calibration measured; your arms' lengths kept)
    who.arms.shoulderOffset.z = za::max(who.arms.shoulderOffset.z, bodycal::defaultArms().shoulderOffset.z);
    who.exactArms             = p.arms;
    for (int side = 0; side < 2; side++)
    {
        who.upperWay[side == 0 ? HAND_MAIN : HAND_OFF] = dir(p.upper[side]);
    }
    view::BodyDraw b;
    b.shown  = true;
    b.player = avatar::demoKey;
    b.who    = &who;
    b.s      = s;
    b.poses  = poses;
    b.build  = avatar::bodyBuild();
    b.legs   = true;
    view::BodyEntities be;
    be.body   = &fig.body;
    be.bridge = &fig.bridge;
    be.cap    = fig.cap;
    be.arm    = fig.arm;
    if (!view::drawBody(b, be))
    {
        return false;
    }
    // Its arms as posed: the next frame's wrists at the ends of its own (Pose::arms).
    if (avatar::Skeleton sk; p.arms && avatar::otherSkeleton(avatar::demoKey, sk))
    {
        const auto local = [&](const glm::vec3& w)
        {
            const glm::vec3 d = (w - centre) / (k * m2u);
            return glm::vec3{-glm::dot(d, fwd), glm::dot(d, left), d.z};
        };
        for (int h = 0; h < 2; h++)
        {
            fig.shoulder[h] = local(sk.shoulder[h]);
            fig.upperLen[h] = glm::distance(sk.elbow[h], sk.shoulder[h]) / (k * m2u);
            fig.foreLen[h]  = glm::distance(sk.wrist[h], sk.elbow[h]) / (k * m2u);
        }
        fig.armsKnown = true;
    }

    // The controllers in the hands (the left one mirrored: its stick on the thumb's side), a model unit a centimetre.
    qmodel_t* model = view::viewModel(controllerModel);
    for (int h = 0; h < 2; h++)
    {
        const int         side = h == HAND_MAIN ? 0 : 1;
        const glm::vec3   a    = hands::anglesFromVectors(point[h], top[h]);
        view::ViewEntity& c    = fig.controller[h];
        entity_t&         e    = c.ent;
        if (model != c.lastModel)
        {
            e.lerpflags |= LERP_RESETANIM;
            c.lastModel = model;
        }
        e.model    = model;
        e.frame    = 0;
        e.skinnum  = p.trigger[side] ? 1 : 0;
        e.colormap = vid.colormap;
        e.scale    = ENTSCALE_DEFAULT;
        e.alpha    = ENTALPHA_DEFAULT;
        for (int i = 0; i < 3; i++)
        {
            e.origin[i] = pos[h][i];
            e.angles[i] = i == 0 ? -a[i] : a[i]; // (an alias model's pitch)
        }
        c.mirrored = h == HAND_OFF;
        c.scale    = glm::vec3{m2u * 0.01f};
        c.visible  = true;
        // (the trigger in the model: 2.2 cm along the handle, 3.2 under it; make_vrcontroller.py)
        fig.triggerLit[h] = p.trigger[side];
        fig.triggerAt[h]  = pos[h] + (point[h] * 2.2f - top[h] * 3.2f) * (m2u * 0.01f);
    }
    fig.wrists[HAND_OFF]  = poses[HAND_OFF];
    fig.wrists[HAND_MAIN] = poses[HAND_MAIN];
    fig.floor             = centre;
    fig.head              = s.head;
    fig.drawnFrame        = host_framecount;
    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_caldemo_test

struct TestCase
{
    int   demo;  // as the command's
    float t;     // seconds into it
    float sweep; // > 0: a motion swept from t over this many seconds across sweepFrames frames, its arms measured each
};
// (demo 2.. Body Calibration's poses: 2 Stand, 3 T-Pose, 4 Forward, 5 Up, 6 Circles, 7 Elbows, 8 Wrists)
constexpr TestCase testCases[] =
    {{0, 0.f, 0.f},
     {1, 0.3f, 0.f},
     {1, 2.f, 0.f},
     {1, 3.3f, 0.f},
     {1, 5.f, 0.f},
     {2, 0.f, 0.f},
     {3, 0.f, 0.f},
     {4, 0.f, 0.f},
     {5, 0.f, 0.f},
     {6, 1.f, 0.f},
     {7, 1.f, 0.f},
     {8, 1.f, 0.f},
     {6, 0.f, 2.6f},
     {7, 0.f, 3.1f},
     {8, 0.f, 2.7f}};
constexpr int testCount   = static_cast<int>(sizeof(testCases) / sizeof(testCases[0]));
constexpr int testFrames  = 8;  // frames each case is shown before it is checked (the feet and eases settle)
constexpr int sweepFrames = 48; // a motion's frames after those

// A motion case's arms over its frames, by hand: the first frame's ways, how far each part turned from them at most,
// and the most the elbow bent.
struct Sweep
{
    bool      started{false};
    glm::vec3 upper0[2]{}, fore0[2]{}, hand0[2]{};
    float     upperMoved{0.f}, foreMoved{0.f}, handMoved{0.f}, bentMost{0.f};
};

struct Test
{
    bool           running{false};
    int            index{0};
    int            frames{0};
    Sweep          sweep;
    testkit::Tally tally;
    // After the cases (calibux2): the figure placed in front of you as anywhere but the room (Figure::ignoreSpot), then
    // you turn 90 degrees and walk over a metre; it stays where it was.
    int       stage{0};
    int       stageFrames{0};
    glm::vec3 centre0{0.f}, origin0{0.f};
    float     facing0{0.f}, yaw0{0.f};
};
Test test; // seat-shared

constexpr const char* testName = "caldemo_test";

[[nodiscard]] float degreesBetween(const glm::vec3& a, const glm::vec3& b)
{
    return glm::degrees(glm::acos(za::clamp(glm::dot(glm::normalize(a), glm::normalize(b)), -1.f, 1.f)));
}

// A motion case's frame: its arms measured.
void testSample()
{
    avatar::Skeleton k;
    if (fig.drawnFrame != host_framecount || !avatar::otherSkeleton(avatar::demoKey, k))
    {
        return;
    }
    Sweep& w = test.sweep;
    for (int h = 0; h < 2; h++)
    {
        const glm::vec3 upper = k.elbow[h] - k.shoulder[h], fore = k.wrist[h] - k.elbow[h], hand = k.handAxis[h];
        if (!w.started)
        {
            w.upper0[h] = upper;
            w.fore0[h]  = fore;
            w.hand0[h]  = hand;
        }
        w.upperMoved = za::max(w.upperMoved, degreesBetween(upper, w.upper0[h]));
        w.foreMoved  = za::max(w.foreMoved, degreesBetween(fore, w.fore0[h]));
        w.handMoved  = za::max(w.handMoved, degreesBetween(hand, w.hand0[h]));
        w.bentMost   = za::max(w.bentMost, degreesBetween(upper, fore));
    }
    w.started = true;
}

void testCheck()
{
    const TestCase& c   = testCases[test.index];
    const float     m2u = units::metresToUnits();
    char            what[128];
    const auto      check = [&](bool ok, const char* name)
    {
        q_snprintf(what,
                   sizeof(what),
                   "case %d (demo %d at %.1f s%s): %s",
                   test.index,
                   c.demo,
                   static_cast<double>(c.t),
                   c.sweep > 0.f ? ", moving" : "",
                   name);
        test.tally.check(ok, testName, what);
    };
    avatar::Skeleton k;
    const bool       posed = fig.drawnFrame == host_framecount && avatar::otherSkeleton(avatar::demoKey, k);
    check(posed, "the body posed and drawn");
    if (!posed)
    {
        return;
    }
    check(fig.hand[0].visible && fig.hand[1].visible && fig.controller[0].visible && fig.controller[1].visible,
          "both hands and controllers drawn");
    check(glm::distance(k.headJoint, fig.head) < 0.3f * m2u, "its head under the pose's eyes");
    if (mapSpot().found)
    {
        check(glm::distance(fig.centre, mapSpot().origin) < 0.5f, "it stands at the room's place for it");
    }
    for (int h = 0; h < 2; h++)
    {
        const float gap = glm::distance(k.wrist[h], fig.wrists[h].wrist);
        check(gap < 0.06f * m2u, h == HAND_OFF ? "the off arm reaches its hand" : "the main arm reaches its hand");
        check(glm::distance(fig.wrists[h].wrist, fig.gripAt[h]) < 0.2f * m2u,
              h == HAND_OFF ? "the off hand at its controller" : "the main hand at its controller");
    }
    const Pose p = fig.pose;
    if (c.demo == 1)
    {
        // (the figure's left hand: the one on your right, [1])
        const bool held = c.t >= 0.6f && c.t < 4.5f;
        check(fig.controller[HAND_OFF].ent.skinnum == (held ? 1 : 0), "the trigger lit only while held");
        check(p.trigger[1] == held, "the pose holds the trigger from before the crouch to the floor's end");
        if (c.t > 2.7f && c.t < 4.4f)
        {
            const float over = (fig.gripAt[HAND_OFF].z - fig.floor.z) / m2u;
            check(over > 0.f && over < 0.2f, "its controller at the floor while it rubs");
            check(k.pelvis.z - fig.floor.z < 0.75f * m2u, "it crouches to the floor");
        }
    }
    // calibux2: Body Calibration's poses exactly as asked: each upper arm and forearm along the pose's ways (straight
    // arms straight), the wrist where the hand is.
    float upperOff = 0.f, foreOff = 0.f, wristGap = 0.f;
    if (c.demo >= 2)
    {
        for (int h = 0; h < 2; h++)
        {
            upperOff = za::max(upperOff, degreesBetween(k.elbow[h] - k.shoulder[h], fig.upperAsked[h]));
            foreOff  = za::max(foreOff, degreesBetween(k.wrist[h] - k.elbow[h], fig.foreAsked[h]));
            wristGap = za::max(wristGap, glm::distance(k.wrist[h], fig.wrists[h].wrist) / m2u);
        }
        check(upperOff < 3.f, "each upper arm along the pose's");
        check(foreOff < 3.f, "each forearm along the pose's");
        check(wristGap < 0.01f, "each arm's wrist at its hand's (within a centimetre)");
    }
    const Sweep& w = test.sweep;
    if (c.sweep > 0.f)
    {
        if (c.demo == 6)
        {
            check(w.bentMost < 3.f, "the arm circles' elbows straight all round");
            check(w.upperMoved > 20.f, "the arm circles move the arms");
        }
        else
        {
            check(w.upperMoved < 2.f, "the upper arms still");
            if (c.demo == 7)
            {
                check(w.foreMoved > 30.f, "the forearms wave about the elbows");
            }
            else
            {
                check(w.foreMoved < 2.f, "the forearms still");
                check(w.handMoved > 25.f, "the hands bend at the wrists");
            }
        }
        Con_Printf("caldemo motion demo %d: upper arm moved %.2f deg, forearm %.2f, hand %.2f; elbow bent at most %.2f\n",
                   c.demo,
                   static_cast<double>(w.upperMoved),
                   static_cast<double>(w.foreMoved),
                   static_cast<double>(w.handMoved),
                   static_cast<double>(w.bentMost));
    }
    avatar::Skeleton own;
    const float      ownWidth = avatar::skeleton(own) ? glm::distance(own.shoulder[0], own.shoulder[1]) / m2u : 0.f;
    Con_Printf(
        "caldemo case %d: demo %d t=%.1f head %.2f m wrists %.3f %.3f m skin %d %d; upper off %.2f fore off %.2f "
        "deg; shoulders %.3f m apart (your body's %.3f)\n",
        test.index,
        c.demo,
        static_cast<double>(c.t),
        static_cast<double>((fig.head.z - fig.floor.z) / m2u),
        static_cast<double>(glm::distance(k.wrist[0], fig.wrists[0].wrist) / m2u),
        static_cast<double>(glm::distance(k.wrist[1], fig.wrists[1].wrist) / m2u),
        fig.controller[0].ent.skinnum,
        fig.controller[1].ent.skinnum,
        static_cast<double>(upperOff),
        static_cast<double>(foreOff),
        static_cast<double>(glm::distance(k.shoulder[0], k.shoulder[1]) / m2u),
        static_cast<double>(ownWidth));
}

constexpr int staticGiveUpFrames = 1200; // (a stage taking longer: FAIL "timed out")

// The figure fixed in the world (calibux2): shown standing in front of you as anywhere but the room, you turn 90
// degrees and walk over a metre (vr_mock_turn_to, vr_mock_walk_to); it stays where it was, facing as it did. Then the
// verdict.
void testStatic()
{
    const hands::State& s   = hands::current();
    const float         m2u = units::metresToUnits();
    command.demo            = 2; // (Stand)
    command.hold            = 0.f;
    test.stageFrames++;
    const auto finish = [&]
    {
        Cbuf_AddText("vr_mock_walk_to off\n");
        fig.ignoreSpot = false;
        test.running   = false;
        command.demo   = -1;
        test.tally.verdict(testName);
    };
    if (test.stageFrames > staticGiveUpFrames)
    {
        test.tally.check(false, testName, va("the static figure's stage %d: timed out", test.stage));
        finish();
        return;
    }
    const auto horizontal = [](const glm::vec3& a, const glm::vec3& b)
    { return glm::length(glm::vec2{a.x - b.x, a.y - b.y}); };
    switch (test.stage)
    {
        case 0: // placed afresh in front of you, as anywhere but the room
            fig.ignoreSpot   = true;
            fig.reanchor     = true;
            command.yaw      = s.headAngles.y;
            test.stage       = 1;
            test.stageFrames = 0;
            break;
        case 1: // (its frames settle) where it stands; turn left 90
            if (test.stageFrames < testFrames || fig.drawnFrame != host_framecount - 1)
            {
                break;
            }
            test.centre0     = fig.centre;
            test.facing0     = fig.facing;
            test.origin0     = s.playerOrigin;
            test.yaw0        = s.headAngles.y;
            test.stage       = 2;
            test.stageFrames = 0;
            Cbuf_AddText(va("vr_mock_turn_to %.1f\n", static_cast<double>(test.yaw0 + 90.f)));
            break;
        case 2: // turned: walk 1.5 m that way
            if (za::abs(za::remainder(s.headAngles.y - (test.yaw0 + 90.f), 360.f)) > 4.f)
            {
                break;
            }
            {
                const glm::vec3 to = s.playerOrigin + hands::forward(glm::vec3{0.f, test.yaw0 + 90.f, 0.f}) * (1.5f * m2u);
                Cbuf_AddText(va("vr_mock_walk_to %.1f %.1f 8\n", static_cast<double>(to.x), static_cast<double>(to.y)));
            }
            test.stage       = 3;
            test.stageFrames = 0;
            break;
        default: // over a metre walked: it hasn't moved
        {
            const float moved = horizontal(s.playerOrigin, test.origin0) / m2u;
            if (moved < 1.f || fig.drawnFrame != host_framecount - 1)
            {
                break;
            }
            const float turned = za::abs(za::remainder(s.headAngles.y - test.yaw0, 360.f));
            const float drift  = glm::distance(fig.centre, test.centre0) / m2u;
            const float spun   = za::abs(za::remainder(fig.facing - test.facing0, 360.f));
            test.tally.check(turned > 80.f, testName, "the static figure: you turned 90 degrees");
            test.tally.check(drift < 0.005f, testName, "the static figure stays where it was placed");
            test.tally.check(spun < 0.5f, testName, "the static figure faces as it did");
            Con_Printf("caldemo static: you walked %.2f m and turned %.1f deg; the figure moved %.3f m and turned %.1f deg\n",
                       static_cast<double>(moved),
                       static_cast<double>(turned),
                       static_cast<double>(drift),
                       static_cast<double>(spun));
            finish();
            break;
        }
    }
}

void testStep()
{
    if (!test.running)
    {
        return;
    }
    if (test.index >= testCount)
    {
        testStatic();
        return;
    }
    const TestCase& c    = testCases[test.index];
    const int       past = za::max(0, test.frames - testFrames);
    command.demo         = c.demo;
    command.hold         = c.t + c.sweep * static_cast<float>(past) / static_cast<float>(sweepFrames);
    test.frames++;
}

void test_f()
{
    const hands::State& s = hands::current();
    if (cls.state != ca_connected || !s.valid)
    {
        Con_Printf("%s: FAIL not in a game with a headset\n", testName);
        testkit::verdict(testName, 0, 1);
        return;
    }
    test         = Test{};
    test.running = true;
    command.yaw  = s.headAngles.y;
    fig.reanchor = true;
}

void command_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_caldemo <off | stand | floor | 0..%d (Body Calibration's poses)> [seconds: held there]\n",
                   bodycal::demoSteps() - 1);
        return;
    }
    command.hold  = Cmd_Argc() >= 3 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : -1.f;
    const char* a = Cmd_Argv(1);
    if (!ZA_STRCMP(a, "off"))
    {
        command.demo = -1;
        return;
    }
    command.demo  = !ZA_STRCMP(a, "stand")   ? 0
                    : !ZA_STRCMP(a, "floor") ? 1
                                             : 2 + za::clamp(Q_atoi(a), 0, bodycal::demoSteps() - 1);
    command.start = realtime;
    command.yaw   = hands::current().headAngles.y;
    fig.reanchor  = true; // (in front of you again)
}

} // namespace

void addEntities()
{
    testStep();
    if (command.demo >= 0 && hands::current().valid)
    {
        fig.askedFrame = host_framecount;
        fig.pose       = commandPose();
        fig.viewer     = hands::current();
        fig.yaw        = command.yaw;
    }
    hideAll();
    const bool asked = cls.state == ca_connected && host_framecount - fig.askedFrame <= 1;
    if (asked)
    {
        anchor();
    }
    const bool drawn = asked && pose();
    // (the test's check after the case's frames, on the figure as posed this frame; a motion's frames measured first)
    if (test.running && test.index < testCount)
    {
        const bool sweeps = testCases[test.index].sweep > 0.f;
        if (sweeps && test.frames > testFrames)
        {
            testSample();
        }
        if (test.frames >= testFrames + (sweeps ? sweepFrames : 0))
        {
            testCheck();
            test.index++;
            test.frames = 0;
            test.sweep  = Sweep{};
        }
    }
    if (!drawn)
    {
        hideAll();
        return;
    }
    for (view::ViewEntity* ve : {&fig.body, &fig.hand[0], &fig.hand[1], &fig.controller[0], &fig.controller[1]})
    {
        add(*ve);
    }
}

int bonePoses(const entity_t* e, const float** matrices)
{
    for (int side = 0; side < 2; side++)
    {
        if (e && e == &fig.hand[side].ent && fig.hand[side].visible)
        {
            if (matrices)
            {
                *matrices = fig.bones[side];
            }
            return handrig::data::numJoints;
        }
    }
    return 0;
}

const view::ViewEntity* find(const entity_t* e)
{
    for (const view::ViewEntity* ve : {&fig.hand[0], &fig.hand[1], &fig.controller[0], &fig.controller[1]})
    {
        if (e && e == &ve->ent)
        {
            return ve;
        }
    }
    return nullptr;
}

int lookKind(const entity_t* e)
{
    if (!e)
    {
        return 0;
    }
    return e == &fig.body.ent ? 2 : (e == &fig.hand[0].ent || e == &fig.hand[1].ent) ? 1 : 0;
}

void init()
{
    Cmd_AddCommand("vr_caldemo", command_f);
    Cmd_AddCommand("vr_caldemo_test", test_f);
}

} // namespace qvr::caldemo
