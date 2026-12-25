#pragma once
// Optional synchronous local-client presentation, debug overlay, studio, and listen-view sink.
// Attached once by interactive hosts during VR_ClientAttach(). Left empty on dedicated servers.
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_agfeet.hpp"
#include "vr_agshot_view.hpp"
#include "vr_audiocarve_probe.hpp"
#include "vr_avatar.hpp"
#include "vr_axestick_pose.hpp"
#include "vr_box3d_diag_view.hpp"
#include "vr_drawnpose.hpp"
#include "vr_flatpress_internal.hpp"
#include "vr_local_effects.hpp"
#include "vr_model_observations.hpp"
#include "vr_modelcollide_hosted.hpp"
#include "vr_selfshot.hpp"
#include <glm/gtc/quaternion.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

struct qmodel_s;

namespace qvr
{
namespace climbrope::observation
{
struct RopeView;
const RopeView& bindRopes();
} // namespace climbrope::observation
namespace playerhit
{
struct Pose;
}
namespace ragdoll
{
struct Rig;
}
namespace rigpose
{
struct Rigid;
}
namespace text3d
{
struct OverlayBar;
}
namespace motion
{
struct Event;
}
namespace dirparryviz
{
struct Segment;
struct Span;
struct Verdict;
} // namespace dirparryviz
namespace carveview
{
struct IslandBit;
using See = za::FunctionRef<void(const char*, const float*, const float*, int, int, bool)>;
} // namespace carveview
namespace carvesupport
{
struct Item;
}

namespace clientview
{
struct Hooks
{
    const climbrope::observation::RopeView* ropes      = nullptr;
    audio::CarveProbe                       audioCarve = nullptr;
    // Map loading panel progress
    int (*mapLoadingWanted)()                                                                    = nullptr;
    int (*mapLoadingFrame)(const char* heading, const char* detail, double done, double seconds) = nullptr;
    void (*mapLoadingDone)(const char* map, double seconds)                                      = nullptr;

    // Debug overlays & lines
    bool (*debugViewInGame)()                                                  = nullptr;
    void (*linesPoint)(const glm::vec3& p, float size, const glm::vec4& color) = nullptr;
    void (*linesLine)(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& ca, const glm::vec4& cb) = nullptr;
    void (*linesSceneLine)(const glm::vec3& a, const glm::vec3& b, float w, const glm::vec4& ca, const glm::vec4& cb) = nullptr;
    void (*linesTriangle)(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec4& col, bool x) = nullptr;
    void (*text3dQueueOverlay)(za::StringView                     text,
                               const glm::vec3&                   pos,
                               const glm::vec3&                   angles,
                               float                              scale,
                               za::Span<const text3d::OverlayBar> bars,
                               float                              backing,
                               const glm::vec3*                   tint) = nullptr;
    void (*stealthDrawMeter)(const glm::vec3& head,
                             const glm::vec3& top,
                             float            dist,
                             const char*      text,
                             float            meter,
                             const glm::vec4& color)                    = nullptr;
    void (*axestickOverlayLines)(const char* text, glm::vec3 at, const glm::vec3& eye, float scale, int wrap, float step) = nullptr;

    // Local notifications & diagnostics
    void (*tipsClearLocalHistory)(const char* mapName) = nullptr;
    void (*cheatsClientParts)(int bits, bool clear)    = nullptr;
    void (*adSkyFogInfo)()                             = nullptr;
    void (*adTintInfo)()                               = nullptr;
    bool (*highlightsActive)()                         = nullptr;
    void (*highlightsEvent)(const char* kind, float score, const char* subject, const char* detail, double since) = nullptr;
    void (*ragdollWatchGetup)(int num, double from, double until) = nullptr;
    void (*drillObserveCarve)(int seat, const glm::vec3& centre)  = nullptr;
    void (*foegrabPrintPins)()                                    = nullptr;

    // Motion recorder / playback
    bool (*motionGameClockFixed)()               = nullptr;
    int (*motionPlaybackTarget)()                = nullptr;
    bool (*motionWantsEvents)()                  = nullptr;
    void (*motionRecordEvent)(motion::Event&& e) = nullptr;

    // Melee / parry / disarm visualizers
    bool (*disarmvizOn)()                                                                               = nullptr;
    bool (*dirparryvizOn)()                                                                             = nullptr;
    void (*dirparryvizObserveSegment)(const dirparryviz::Segment& line)                                 = nullptr;
    float (*dirparryvizObserveSpan)(double now, const dirparryviz::Span& span)                          = nullptr;
    bool (*dirparryvizObserveVerdict)(double now, const dirparryviz::Verdict& note)                     = nullptr;
    void (*meleeshowAdd)(int seat, int hand, int what, const glm::vec3& a, const glm::vec3& b, float v) = nullptr;
    void (*meleeshowHostedFoe)(int ent, int what, const glm::vec3& a, const glm::vec3& b, float v)      = nullptr;
    int (*meleeshowFoeDrawnFrames)()                                                                    = nullptr;
    int (*meleeshowFoeDrawnSegments)()                                                                  = nullptr;
    void (*meleeauditTrail)(const glm::vec3& from, const glm::vec3& to)                                 = nullptr;

    // Carve visual effects & replica sync
    void (*carveviewReplicaBrushes)(carveview::See see) = nullptr;
    void (*carveviewThrowIslands)(za::Vector<carveview::IslandBit>& bits, const glm::dvec3& from, za::U32 seed) = nullptr;
    void (*carveviewBore)(const glm::vec3& c, const glm::vec3& n, float r, const char* tex, za::U32 seed) = nullptr;
    void (*carveviewRubbleFx)(za::Vector<carveview::IslandBit>& bits,
                              const glm::dvec3&                 centre,
                              const glm::dvec3&                 normal,
                              double                            radius,
                              za::U32                           seed,
                              const char*                       texture,
                              double                            standOff)                                 = nullptr;
    void (*carvesupportApplyToSeats)(const qmodel_s*                 world,
                                     za::U32                         grid,
                                     za::U32                         serial,
                                     za::Vector<carvesupport::Item>& items)                               = nullptr;

    // Interactive studios (Rig Studio, Pose Studio, PoseLive, Death Studio)
    glm::vec3 (*rigstudioStrikeQuery)(int ent)                            = nullptr;
    bool (*rigstudioQcHold)(int ent, int kind, int klass, glm::vec3& out) = nullptr;
    glm::vec3 (*posestudioQcHold)(int ent, int kind, int klass)           = nullptr;
    void (*poseliveQcKey)(int ent, float arg, double time)                = nullptr;
    bool (*deathstudioHolds)()                                            = nullptr;

    // Seat & local-view observations
    bool (*seatobsSignedOn)(int s)                       = nullptr;
    void (*seatobsAim)(int seat, float yaw, float pitch) = nullptr;
    bool (*seatobsDrawnPose)(int seat, int entity, const qmodel_s* model, float (&origin)[3], float (&angles)[3]) = nullptr;
    void (*seatobsRequestJoin)(int pad, bool desk)                                        = nullptr;
    bool (*permanentDrawnAt)(int num, const glm::vec3& at, bool rope)                     = nullptr;
    int (*permanentLabelCount)()                                                          = nullptr;
    bool (*playerstepsLocalStep)(int seatIndex, int ent, bool suppressed)                 = nullptr;
    modelcollide::Contact (*modelcollideLocalContact)(int seat, int hand)                 = nullptr;
    bool (*flatpressLocalWatch)(int button)                                               = nullptr;
    void (*flatpressLocalFired)(int buttonNum, int hand)                                  = nullptr;
    bool (*flatpressLocalClaim)(int player, int button)                                   = nullptr;
    flatpress::detail::ArmSample (*flatpressSampleArm)(int h, bool reset)                 = nullptr;
    avatar::ElbowSteps (*flatpressStepsOf)(int hand)                                      = nullptr;
    void (*flatlegsweepView)(float yaw, glm::vec3& angles, glm::vec3& shift)              = nullptr;
    long long (*decalsLaidCount)()                                                        = nullptr;
    bool (*modelobsStep)(int num, float frameLength, modelobs::Step& out)                 = nullptr;
    bool (*modelobsReacting)(int num)                                                     = nullptr;
    bool (*playerhitDrawnBody)(int                    num,
                               const playerhit::Pose& p,
                               const glm::vec3&       origin,
                               avatar::Skeleton&      k,
                               glm::vec3&             shift)                              = nullptr;
    bool (*disarmviewConnected)()                                                         = nullptr;
    bool (*disarmviewSkinned)(int num)                                                    = nullptr;
    bool (*disarmviewRenderedVertices)(int num, za::Vector<glm::vec3>& out)               = nullptr;
    drawnpose::Source (*drawnposeBone)(int num, int b, rigpose::Rigid& out, float& scale) = nullptr;
    bool (*drawnposeSeen)(int num, drawnpose::Seen& out)                                  = nullptr;
    bool (*drawnposeArmedMesh)(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, za::U32* build) = nullptr;
    bool (*drawnposeArmedPoints)(int num, const int* vertices, int count, glm::vec3* out) = nullptr;
    bool (*drawnposeArmedMeshView)(int num, const glm::vec3*& pos, const glm::vec3*& nor, za::SizeT& count, za::U32& build) = nullptr;
    bool (*drawnposeArmedBox)(int num, glm::vec3& lo, glm::vec3& hi, za::SizeT& count) = nullptr;
    bool (*crosshairTarget)(glm::vec3& from, glm::vec3& dir, glm::vec3& at)            = nullptr;
    const za::Vector<glm::vec4>& (*heldFist)(int hand)                                 = nullptr;
    void (*heldFistInWorld)(int hand, const glm::vec3& pos, const glm::vec3& angles, za::Vector<glm::vec4>& out) = nullptr;
    bool (*selfshotHeadsetOwner)(int seat, int entity)                                                       = nullptr;
    selfshot::Capsules (*selfshotCurrent)()                                                                  = nullptr;
    float (*stealthHostedLight)(const qmodel_s* world, const glm::vec3& point)                               = nullptr;
    axestick::Placement (*axestickDrawnPose)(int seat, int hand, const qmodel_s* model, axestick::Pose& out) = nullptr;
    float (*avatarEmbedArmGapCmOf)(int seatIndex, int hand)                                                  = nullptr;
    float (*avatarEmbedArmPastCmOf)(int seatIndex, int hand)                                                 = nullptr;
    void (*avatarEmbedArmPastFromOf)(int seatIndex, int hand, glm::vec3& seen, glm::vec3& eye)               = nullptr;
    bool (*hitreactDrawnWeapon)(int prop, glm::vec3& at, glm::vec3& fw, glm::vec3& up)                       = nullptr;
    bool (*hitreactDrawnWeaponVel)(int prop, const glm::vec3& point, glm::vec3& vel)                         = nullptr;
    bool (*hitreactDrawnWeaponTurn)(int prop, glm::vec3& turn, glm::vec3& off)                               = nullptr;
    bool (*hitreactDrawnArm)(int ent, int side, glm::vec3& shoulder, glm::vec3& elbow, glm::vec3& hand)      = nullptr;
    bool (*hitreactDrawnHead)(int ent, glm::vec3& head)                                                      = nullptr;
    bool (*hitreactRagdollWeaponStep)(int             num,
                                      const qmodel_s* src,
                                      const qmodel_s* weapon,
                                      int             side,
                                      float           scale,
                                      rigpose::Rigid& out)                                                   = nullptr;
    bool (*rig2DrawnBone)(int num, int b, glm::quat& rot, glm::vec3& pos, bool posedLegs)                    = nullptr;
    void (*heldTraceEntity)(int num)                                                                         = nullptr;
    bool (*agfeetLookOf)(int ent, agfeet::Look& out)                                                         = nullptr;
    int (*agarmsOldWays)()                                                                                   = nullptr;
    bool (*agarmsDrawnArmBone)(int num, const qmodel_s* model, const ragdoll::Rig& rig, int bone, glm::quat& rot, glm::vec3& pos) =
        nullptr;
    bool (*agarmsReachErr)(int tag, float& missR, float& missL, float& second, glm::vec3* by)            = nullptr;
    bool (*agarmsDrawnHandFromHead)(int num, int side, glm::vec3& out, int& frame)                       = nullptr;
    void (*strikeHand)(physicsview::StrikeHand&)                                                         = nullptr;
    float (*physicsviewScale)(int num)                                                                   = nullptr;
    bool (*physicsviewHeldVertices)(int h, const qmodel_s* model, za::FunctionRef<void(glm::vec3)> emit) = nullptr;
    physicsview::Head (*physicsviewHead)()                                                               = nullptr;
    int (*adtankCrossLocalHose)(
        int              seatIndex,
        int              tank,
        int              gun,
        const glm::vec3& p0,
        const glm::vec3& p1,
        float            radius,
        glm::vec3&       at,
        float&           share)                                                              = nullptr;
    agshotmeasure::Observation (*agshotmeasureObserved)(int num, int prop)                   = nullptr;
    bool (*armrunRunningArms)(int seat)                                                      = nullptr;
    bool (*armrunArmsInTurn)(int seat)                                                       = nullptr;
    void (*armrunNoteSwish)(int seat)                                                        = nullptr;
    bool (*localeffectsConnected)()                                                          = nullptr;
    glm::vec3 (*localeffectsRevolver)(int seat, int what, int entity, int part)              = nullptr;
    void (*localeffectsThrowAim)(int seat, int hand, const glm::vec3& at)                    = nullptr;
    glm::vec3 (*localeffectsReleaseShift)(int seat, int hand)                                = nullptr;
    void (*localeffectsAnimation)(int seat, const char* event, int hand, const char* detail) = nullptr;
    selfcollide::FlameTouch (*localeffectsFlameTouch)(
        int              seat,
        const glm::vec3& a,
        const glm::vec3& b,
        float            radius,
        unsigned         mask,
        int              hand,
        int              torch)                                                                     = nullptr;
    bool (*ragdollDrawnTugStretch)(int num, int hand, float& factor, float& gap, float& gapWithout) = nullptr;
    float (*bloodstreamBladeWoundAge)(int blade)                                                    = nullptr;
    float (*gadgetPanelBoardRead)(const char* text, float x, float y, float w, float h, int what)   = nullptr;
    int (*shockSurfaceDrawCount)()                                                                  = nullptr;
};

void attach(const Hooks& hooks);
void attachAll(); // defined in vr_client_view_attach.cpp (qvr_client)
} // namespace clientview
} // namespace qvr
