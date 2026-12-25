#include "vr_client_view_sink.hpp"
#include "vr_hands.hpp"
#include "vr_handpose.hpp"
#include "vr_hand.hpp"

namespace qvr
{
bool debugViewInGameImpl();
namespace shaderload
{
int  mapLoadingWantedImpl();
int  mapLoadingFrameImpl(const char* heading, const char* detail, double done, double seconds);
void mapLoadingDoneImpl(const char* map, double seconds);
} // namespace shaderload
namespace lines
{
void pointImpl(const glm::vec3& p, float size, const glm::vec4& color);
void lineImpl(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB);
void sceneLineImpl(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& colorA, const glm::vec4& colorB);
void triangleImpl(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec4& color, bool xray);
} // namespace lines
namespace text3d
{
void queueOverlayImpl(za::StringView             text,
                      const glm::vec3&           pos,
                      const glm::vec3&           angles,
                      float                      scale,
                      za::Span<const OverlayBar> bars,
                      float                      backing,
                      const glm::vec3*           tint);
}
namespace stealth
{
void drawMeterImpl(const glm::vec3& head, const glm::vec3& top, float dist, const char* text, float meter, const glm::vec4& color);
}
namespace axestick
{
void overlayLinesImpl(const char* text, glm::vec3 at, const glm::vec3& eye, float scale, int wrap, float step);
}
namespace tips
{
void clearLocalHistoryImpl(const char* mapName);
}
namespace cheats
{
void clientPartsImpl(int bits, bool clear);
}
namespace ad
{
void skyFogInfoImpl();
void tintInfoImpl();
} // namespace ad
namespace highlights
{
bool activeImpl();
void eventImpl(const char* kind, float score, const char* subject, const char* detail, double since);
} // namespace highlights
namespace ragdoll
{
void watchGetupImpl(int num, double from, double until);
}
namespace drill
{
void observeCarveImpl(int seat, const glm::vec3& centre);
}
namespace foegrab
{
void printPinsImpl();
}
namespace motion
{
bool gameClockFixedImpl();
int  playbackTargetImpl();
bool wantsEventsImpl();
void recordEventImpl(Event&& e);
} // namespace motion
namespace disarmviz
{
bool onImpl();
}
namespace dirparryviz
{
bool  onImpl();
void  observeSegmentImpl(const Segment& line);
float observeSpanImpl(double now, const Span& span);
bool  observeVerdictImpl(double now, const Verdict& note);
} // namespace dirparryviz
namespace meleeshow
{
void addImpl(int seatIndex, int hand, int what, const glm::vec3& a, const glm::vec3& b, float v);
void hostedFoeImpl(int ent, int what, const glm::vec3& a, const glm::vec3& b, float v);
int  foeDrawnFramesImpl();
int  foeDrawnSegmentsImpl();
} // namespace meleeshow
namespace meleeaudit
{
void trailImpl(const glm::vec3& from, const glm::vec3& to);
}
namespace carveview
{
void replicaBrushesImpl(See see);
void throwIslandsImpl(za::Vector<IslandBit>& bits, const glm::dvec3& from, za::U32 seed);
void boreImpl(const glm::vec3& centre, const glm::vec3& normal, float radius, const char* texture, za::U32 seed);
void rubbleFxImpl(za::Vector<IslandBit>& bits,
                  const glm::dvec3&      centre,
                  const glm::dvec3&      normal,
                  double                 radius,
                  za::U32                seed,
                  const char*            texture,
                  double                 standOff);
} // namespace carveview
namespace carvesupport
{
void applyToSeatsImpl(const qmodel_s* world, za::U32 grid, za::U32 serial, za::Vector<Item>& items);
}
namespace rigstudio
{
glm::vec3 strikeQueryImpl(int ent);
bool      qcHoldImpl(int ent, int kind, int klass, glm::vec3& out);
} // namespace rigstudio
namespace posestudio
{
glm::vec3 qcHoldImpl(int ent, int kind, int klass);
}
namespace poselive
{
void qcKeyImpl(int ent, float arg, double time);
}
namespace deathstudio
{
bool holdsImpl();
}
namespace seatobs
{
bool signedOnImpl(int s);
void aimImpl(int seat, float yaw, float pitch);
bool drawnPoseImpl(int seat, int entity, const qmodel_s* model, float (&origin)[3], float (&angles)[3]);
void requestJoinImpl(int pad, bool desk);
} // namespace seatobs
namespace permanent
{
bool drawnAtImpl(int num, const glm::vec3& at, bool rope);
int  labelCountImpl();
} // namespace permanent
namespace playersteps
{
bool localStepImpl(int seatIndex, int ent, bool suppressed);
}
namespace modelcollide
{
Contact localContactImpl(int seat, int hand);
}
namespace flatpress::detail
{
bool               localWatchImpl(int button);
void               localFiredImpl(int buttonNum, int hand);
bool               localClaimImpl(int player, int button);
ArmSample          sampleArmImpl(int h, bool reset);
avatar::ElbowSteps stepsOfImpl(int hand);
} // namespace flatpress::detail
namespace flatlegsweep
{
void viewImpl(float yaw, glm::vec3& angles, glm::vec3& shift);
}
namespace decals
{
long long laidCountImpl();
}
namespace modelobs
{
bool stepImpl(int num, float frameLength, Step& out);
bool reactingImpl(int num);
} // namespace modelobs
namespace playerhit
{
bool drawnBodyImpl(int num, const Pose& p, const glm::vec3& origin, avatar::Skeleton& k, glm::vec3& shift);
}
namespace disarmview
{
bool connectedImpl();
bool skinnedImpl(int num);
bool renderedVerticesImpl(int num, za::Vector<glm::vec3>& out);
} // namespace disarmview
namespace drawnpose
{
Source boneImpl(int num, int b, rigpose::Rigid& out, float& scale);
bool   seenImpl(int num, Seen& out);
bool   armedMeshImpl(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, za::U32* build);
bool   armedPointsImpl(int num, const int* vertices, int count, glm::vec3* out);
bool   armedMeshViewImpl(int num, const glm::vec3*& pos, const glm::vec3*& nor, za::SizeT& count, za::U32& build);
bool   armedBoxImpl(int num, glm::vec3& lo, glm::vec3& hi, za::SizeT& count);
} // namespace drawnpose
namespace crosshair
{
bool targetImpl(glm::vec3& from, glm::vec3& dir, glm::vec3& at);
}
namespace held
{
const za::Vector<glm::vec4>& fistImpl(int hand);
void                         traceEntityImpl(int num);
void fistInWorldImpl(int hand, const glm::vec3& pos, const glm::vec3& angles, za::Vector<glm::vec4>& out);
} // namespace held
namespace agfeet
{
bool lookOfImpl(int ent, Look& out);
}
namespace selfshot
{
bool     headsetOwnerImpl(int seat, int entity);
Capsules currentImpl();
} // namespace selfshot
namespace stealth
{
float hostedLightImpl(const qmodel_s* world, const glm::vec3& point);
}
namespace axestick
{
Placement drawnPoseImpl(int seat, int hand, const qmodel_s* model, Pose& out);
}
namespace avatar
{
float embedArmGapCmOfImpl(int seatIndex, int hand);
float embedArmPastCmOfImpl(int seatIndex, int hand);
void  embedArmPastFromOfImpl(int seatIndex, int hand, glm::vec3& seen, glm::vec3& eye);
} // namespace avatar
namespace hitreact
{
bool drawnWeaponImpl(int prop, glm::vec3& at, glm::vec3& fw, glm::vec3& up);
bool drawnWeaponVelImpl(int prop, const glm::vec3& point, glm::vec3& vel);
bool drawnWeaponTurnImpl(int prop, glm::vec3& turn, glm::vec3& off);
bool drawnArmImpl(int ent, int side, glm::vec3& shoulder, glm::vec3& elbow, glm::vec3& hand);
bool drawnHeadImpl(int ent, glm::vec3& head);
bool ragdollWeaponStepImpl(int num, const qmodel_s* src, const qmodel_s* weapon, int side, float scale, rigpose::Rigid& out);
} // namespace hitreact
namespace rig2
{
bool drawnBoneImpl(int num, int b, glm::quat& rot, glm::vec3& pos, bool posedLegs);
}
namespace agarms
{
#ifndef QVR_NO_TESTS
int oldWaysImpl();
#endif
bool drawnArmBoneImpl(int num, const qmodel_s* model, const ragdoll::Rig& rig, int bone, glm::quat& rot, glm::vec3& pos);
bool reachErrImpl(int tag, float& missR, float& missL, float& second, glm::vec3* by);
bool drawnHandFromHeadImpl(int num, int side, glm::vec3& out, int& frame);
} // namespace agarms
namespace physicsview
{
float scaleImpl(int num);
bool  heldVerticesImpl(int h, const qmodel_s* model, za::FunctionRef<void(glm::vec3)> emit);
Head  headImpl();
} // namespace physicsview
namespace adtank
{
int crossLocalHoseImpl(int              seatIndex,
                       int              tank,
                       int              gun,
                       const glm::vec3& p0,
                       const glm::vec3& p1,
                       float            radius,
                       glm::vec3&       at,
                       float&           share);
}
namespace agshotmeasure
{
Observation observedImpl(int num, int prop);
}
namespace armrun::hosted
{
bool runningArmsImpl(int seat);
bool armsInTurnImpl(int seat);
void noteSwishImpl(int seat);
} // namespace armrun::hosted
namespace localeffects
{
bool      connectedImpl();
glm::vec3 revolverImpl(int seat, int what, int entity, int part);
void      throwAimImpl(int seat, int hand, const glm::vec3& at);
glm::vec3 releaseShiftImpl(int seat, int hand);
void      animationImpl(int seat, const char* event, int hand, const char* detail);
selfcollide::FlameTouch flameTouchImpl(int seat, const glm::vec3& a, const glm::vec3& b, float radius, unsigned mask, int hand, int torch);
} // namespace localeffects
namespace ragdoll
{
bool drawnTugStretchImpl(int num, int hand, float& factor, float& gap, float& gapWithout);
}
namespace bloodstream
{
float bladeWoundAgeImpl(int blade);
}
namespace gadget
{
float panelBoardReadImpl(const char* text, float x, float y, float w, float h, int what);
}
namespace shock
{
int surfaceDrawCountImpl();
}
namespace clientview
{
void attachAll()
{
    Hooks h{};
    h.ropes = &climbrope::observation::bindRopes();
#ifndef QVR_NO_TESTS
    h.audioCarve = audio::runCarveProbe;
#endif
    h.mapLoadingWanted           = shaderload::mapLoadingWantedImpl;
    h.mapLoadingFrame            = shaderload::mapLoadingFrameImpl;
    h.mapLoadingDone             = shaderload::mapLoadingDoneImpl;
    h.debugViewInGame            = debugViewInGameImpl;
    h.linesPoint                 = lines::pointImpl;
    h.linesLine                  = lines::lineImpl;
    h.linesSceneLine             = lines::sceneLineImpl;
    h.linesTriangle              = lines::triangleImpl;
    h.text3dQueueOverlay         = text3d::queueOverlayImpl;
    h.stealthDrawMeter           = stealth::drawMeterImpl;
    h.axestickOverlayLines       = axestick::overlayLinesImpl;
    h.tipsClearLocalHistory      = tips::clearLocalHistoryImpl;
    h.cheatsClientParts          = cheats::clientPartsImpl;
    h.adSkyFogInfo               = ad::skyFogInfoImpl;
    h.adTintInfo                 = ad::tintInfoImpl;
    h.highlightsActive           = highlights::activeImpl;
    h.highlightsEvent            = highlights::eventImpl;
    h.ragdollWatchGetup          = ragdoll::watchGetupImpl;
    h.drillObserveCarve          = drill::observeCarveImpl;
    h.foegrabPrintPins           = foegrab::printPinsImpl;
    h.motionGameClockFixed       = motion::gameClockFixedImpl;
    h.motionPlaybackTarget       = motion::playbackTargetImpl;
    h.motionWantsEvents          = motion::wantsEventsImpl;
    h.motionRecordEvent          = motion::recordEventImpl;
    h.disarmvizOn                = disarmviz::onImpl;
    h.dirparryvizOn              = dirparryviz::onImpl;
    h.dirparryvizObserveSegment  = dirparryviz::observeSegmentImpl;
    h.dirparryvizObserveSpan     = dirparryviz::observeSpanImpl;
    h.dirparryvizObserveVerdict  = dirparryviz::observeVerdictImpl;
    h.meleeshowAdd               = meleeshow::addImpl;
    h.meleeshowHostedFoe         = meleeshow::hostedFoeImpl;
    h.meleeshowFoeDrawnFrames    = meleeshow::foeDrawnFramesImpl;
    h.meleeshowFoeDrawnSegments  = meleeshow::foeDrawnSegmentsImpl;
    h.meleeauditTrail            = meleeaudit::trailImpl;
    h.carveviewReplicaBrushes    = carveview::replicaBrushesImpl;
    h.carveviewThrowIslands      = carveview::throwIslandsImpl;
    h.carveviewBore              = carveview::boreImpl;
    h.carveviewRubbleFx          = carveview::rubbleFxImpl;
    h.carvesupportApplyToSeats   = carvesupport::applyToSeatsImpl;
    h.rigstudioStrikeQuery       = rigstudio::strikeQueryImpl;
    h.rigstudioQcHold            = rigstudio::qcHoldImpl;
    h.posestudioQcHold           = posestudio::qcHoldImpl;
    h.poseliveQcKey              = poselive::qcKeyImpl;
    h.deathstudioHolds           = deathstudio::holdsImpl;
    h.seatobsSignedOn            = seatobs::signedOnImpl;
    h.seatobsAim                 = seatobs::aimImpl;
    h.seatobsDrawnPose           = seatobs::drawnPoseImpl;
    h.seatobsRequestJoin         = seatobs::requestJoinImpl;
    h.permanentDrawnAt           = permanent::drawnAtImpl;
    h.permanentLabelCount        = permanent::labelCountImpl;
    h.playerstepsLocalStep       = playersteps::localStepImpl;
    h.modelcollideLocalContact   = modelcollide::localContactImpl;
    h.flatpressLocalWatch        = flatpress::detail::localWatchImpl;
    h.flatpressLocalFired        = flatpress::detail::localFiredImpl;
    h.flatpressLocalClaim        = flatpress::detail::localClaimImpl;
    h.flatpressSampleArm         = flatpress::detail::sampleArmImpl;
    h.flatpressStepsOf           = flatpress::detail::stepsOfImpl;
    h.flatlegsweepView           = flatlegsweep::viewImpl;
    h.decalsLaidCount            = decals::laidCountImpl;
    h.modelobsStep               = modelobs::stepImpl;
    h.modelobsReacting           = modelobs::reactingImpl;
    h.playerhitDrawnBody         = playerhit::drawnBodyImpl;
    h.disarmviewConnected        = disarmview::connectedImpl;
    h.disarmviewSkinned          = disarmview::skinnedImpl;
    h.disarmviewRenderedVertices = disarmview::renderedVerticesImpl;
    h.drawnposeBone              = drawnpose::boneImpl;
    h.drawnposeSeen              = drawnpose::seenImpl;
    h.drawnposeArmedMesh         = drawnpose::armedMeshImpl;
    h.drawnposeArmedPoints       = drawnpose::armedPointsImpl;
    h.drawnposeArmedMeshView     = drawnpose::armedMeshViewImpl;
    h.drawnposeArmedBox          = drawnpose::armedBoxImpl;
    h.crosshairTarget            = crosshair::targetImpl;
    h.heldFist                   = held::fistImpl;
    h.heldTraceEntity            = held::traceEntityImpl;
    h.agfeetLookOf               = agfeet::lookOfImpl;
    h.heldFistInWorld            = held::fistInWorldImpl;
    h.selfshotHeadsetOwner       = selfshot::headsetOwnerImpl;
    h.selfshotCurrent            = selfshot::currentImpl;
    h.stealthHostedLight         = stealth::hostedLightImpl;
    h.axestickDrawnPose          = axestick::drawnPoseImpl;
    h.avatarEmbedArmGapCmOf      = avatar::embedArmGapCmOfImpl;
    h.avatarEmbedArmPastCmOf     = avatar::embedArmPastCmOfImpl;
    h.avatarEmbedArmPastFromOf   = avatar::embedArmPastFromOfImpl;
    h.hitreactDrawnWeapon        = hitreact::drawnWeaponImpl;
    h.hitreactDrawnWeaponVel     = hitreact::drawnWeaponVelImpl;
    h.hitreactDrawnWeaponTurn    = hitreact::drawnWeaponTurnImpl;
    h.hitreactDrawnArm           = hitreact::drawnArmImpl;
    h.hitreactDrawnHead          = hitreact::drawnHeadImpl;
    h.hitreactRagdollWeaponStep  = hitreact::ragdollWeaponStepImpl;
    h.rig2DrawnBone              = rig2::drawnBoneImpl;
#ifndef QVR_NO_TESTS
    h.agarmsOldWays = agarms::oldWaysImpl;
#endif
    h.agarmsDrawnArmBone      = agarms::drawnArmBoneImpl;
    h.agarmsReachErr          = agarms::reachErrImpl;
    h.agarmsDrawnHandFromHead = agarms::drawnHandFromHeadImpl;
    h.strikeHand              = [](physicsview::StrikeHand& out)
    {
        const auto& st = hands::current();
        out.pos        = st.pos[HAND_MAIN];
        // Strike with the weapon tip when one is available, otherwise the fist.
        out.point   = st.muzzleValid[HAND_MAIN] ? st.muzzle[HAND_MAIN] : out.pos;
        out.tracked = st.unresolvedPos[HAND_MAIN];
        out.wall    = handpose::wallPush(HAND_MAIN);
    };
    h.physicsviewScale         = physicsview::scaleImpl;
    h.physicsviewHeldVertices  = physicsview::heldVerticesImpl;
    h.physicsviewHead          = physicsview::headImpl;
    h.adtankCrossLocalHose     = adtank::crossLocalHoseImpl;
    h.agshotmeasureObserved    = agshotmeasure::observedImpl;
    h.armrunRunningArms        = armrun::hosted::runningArmsImpl;
    h.armrunArmsInTurn         = armrun::hosted::armsInTurnImpl;
    h.armrunNoteSwish          = armrun::hosted::noteSwishImpl;
    h.localeffectsConnected    = localeffects::connectedImpl;
    h.localeffectsRevolver     = localeffects::revolverImpl;
    h.localeffectsThrowAim     = localeffects::throwAimImpl;
    h.localeffectsReleaseShift = localeffects::releaseShiftImpl;
    h.localeffectsAnimation    = localeffects::animationImpl;
    h.localeffectsFlameTouch   = localeffects::flameTouchImpl;
    h.ragdollDrawnTugStretch   = ragdoll::drawnTugStretchImpl;
    h.bloodstreamBladeWoundAge = bloodstream::bladeWoundAgeImpl;
    h.gadgetPanelBoardRead     = gadget::panelBoardReadImpl;
    h.shockSurfaceDrawCount    = shock::surfaceDrawCountImpl;
    attach(h);
}
} // namespace clientview
} // namespace qvr
